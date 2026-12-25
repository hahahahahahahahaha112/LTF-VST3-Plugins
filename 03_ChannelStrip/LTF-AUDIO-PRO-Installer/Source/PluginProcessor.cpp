#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

LtfAudioProProcessor::LtfAudioProProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    oversampler = std::make_unique<juce::dsp::Oversampling<float>>(
        2, 2, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true);
}

juce::AudioProcessorValueTreeState::ParameterLayout LtfAudioProProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("bypass",       "Bypass",       false));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("drive",        "Drive",        0.0f, 10.0f, 5.8f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("trim",         "Trim",        -18.0f, 18.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("tubeMode",     "Tube Mode",    true));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("boost",        "Preamp Boost", false));

    p.push_back (std::make_unique<juce::AudioParameterBool>  ("eqLowOn",      "Low On",       true));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqLowGain",    "Low Gain",    -15.0f, 15.0f, -1.5f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqLowFreq",    "Low Freq",     25.0f, 450.0f, 95.0f));

    p.push_back (std::make_unique<juce::AudioParameterBool>  ("eqLmOn",       "LowMid On",    true));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqLmGain",     "LowMid Gain", -15.0f, 15.0f, -3.2f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqLmFreq",     "LowMid Freq", 120.0f, 2500.0f, 460.0f));

    p.push_back (std::make_unique<juce::AudioParameterBool>  ("eqHmOn",       "HighMid On",   true));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqHmGain",     "HighMid Gain",-15.0f, 15.0f, 1.2f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqHmFreq",     "HighMid Freq", 500.0f, 9000.0f, 2800.0f));

    p.push_back (std::make_unique<juce::AudioParameterBool>  ("eqHiOn",       "High On",      true));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqHiGain",     "High Gain",   -15.0f, 15.0f, 4.5f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqHiFreq",     "High Freq",   2000.0f, 20000.0f, 6200.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("compThresh",   "Threshold",   -40.0f,  0.0f, -15.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("compRatio",    "Ratio",         1.0f, 20.0f, 3.5f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("compAttack",   "Attack",        0.1f, 100.0f, 12.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("compRelease",  "Release",      10.0f, 1200.0f, 160.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("compMakeup",   "Makeup",        0.0f, 24.0f, 4.2f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("oversampling", "Oversampling", true));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("warmth",       "Warmth",        0.0f, 10.0f, 6.4f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("sidechain",    "Sidechain",    false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("output",       "Output",      -24.0f, 12.0f, 0.5f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("mix",          "Mix",           0.0f, 100.0f, 85.0f));

    return { p.begin(), p.end() };
}

void LtfAudioProProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) samplesPerBlock, (juce::uint32) getTotalNumOutputChannels() };
    eqLow.prepare (spec);
    eqLowMid.prepare (spec);
    eqHighMid.prepare (spec);
    eqHigh.prepare (spec);
    compressor.prepare (spec);
    oversampler->initProcessing ((size_t) samplesPerBlock);
    dryBuffer.setSize (getTotalNumOutputChannels(), samplesPerBlock);
    updateFilters();
}

void LtfAudioProProcessor::releaseResources()
{
    oversampler->reset();
}

bool LtfAudioProProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet()  == juce::AudioChannelSet::stereo();
}

float LtfAudioProProcessor::saturate (float x, float drive, float warmth, bool tubeMode) noexcept
{
    const float k = 1.0f + drive * 0.42f + warmth * 0.34f;
    if (tubeMode)
    {
        const float bias = 0.08f * (warmth / 10.0f);
        const float norm = std::max (0.25f, std::tanh (k));
        return (std::tanh ((x + bias) * k) - std::tanh (bias * k)) / norm;
    }
    const float norm = std::max (0.25f, std::atan (k * 1.15f));
    return std::atan (x * k * 1.15f) / norm;
}

void LtfAudioProProcessor::updateFilters()
{
    const float lowG  = apvts.getRawParameterValue ("eqLowOn")->load()  > 0.5f ? apvts.getRawParameterValue ("eqLowGain")->load()  : 0.0f;
    const float lmG   = apvts.getRawParameterValue ("eqLmOn")->load()   > 0.5f ? apvts.getRawParameterValue ("eqLmGain")->load()   : 0.0f;
    const float hmG   = apvts.getRawParameterValue ("eqHmOn")->load()   > 0.5f ? apvts.getRawParameterValue ("eqHmGain")->load()   : 0.0f;
    const float hiG   = apvts.getRawParameterValue ("eqHiOn")->load()   > 0.5f ? apvts.getRawParameterValue ("eqHiGain")->load()   : 0.0f;

    *eqLow.state     = *juce::dsp::IIR::Coefficients<float>::makeLowShelf  (currentSampleRate, apvts.getRawParameterValue ("eqLowFreq")->load(), 0.72f, juce::Decibels::decibelsToGain (lowG));
    *eqLowMid.state  = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(currentSampleRate, apvts.getRawParameterValue ("eqLmFreq")->load(),  1.35f, juce::Decibels::decibelsToGain (lmG));
    *eqHighMid.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(currentSampleRate, apvts.getRawParameterValue ("eqHmFreq")->load(),  1.10f, juce::Decibels::decibelsToGain (hmG));
    *eqHigh.state    = *juce::dsp::IIR::Coefficients<float>::makeHighShelf (currentSampleRate, apvts.getRawParameterValue ("eqHiFreq")->load(),  0.78f, juce::Decibels::decibelsToGain (hiG));
}

void LtfAudioProProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    if (numSamples == 0) return;

    meterInL.store (juce::Decibels::gainToDecibels (buffer.getRMSLevel (0, 0, numSamples), -60.0f));
    meterInR.store (juce::Decibels::gainToDecibels (buffer.getRMSLevel (1, 0, numSamples), -60.0f));

    if (apvts.getRawParameterValue ("bypass")->load() > 0.5f)
    {
        meterOutL.store (meterInL.load());
        meterOutR.store (meterInR.load());
        meterGrDb.store (0.0f);
        return;
    }

    dryBuffer.makeCopyOf (buffer, true);
    updateFilters();

    const float drive    = apvts.getRawParameterValue ("drive")->load();
    const float trimGain = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("trim")->load()
                         + (apvts.getRawParameterValue ("boost")->load() > 0.5f ? 6.0f : 0.0f));
    const float warmth   = apvts.getRawParameterValue ("warmth")->load();
    const bool  tubeMode = apvts.getRawParameterValue ("tubeMode")->load() > 0.5f;
    const bool  osOn     = apvts.getRawParameterValue ("oversampling")->load() > 0.5f;
    const float outGain  = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("output")->load());
    const float makeup   = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("compMakeup")->load());
    const float mix      = apvts.getRawParameterValue ("mix")->load() * 0.01f;

    buffer.applyGain (trimGain);

    // EQ Stage
    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> ctx (block);
    eqLow.process (ctx);
    eqLowMid.process (ctx);
    eqHighMid.process (ctx);
    eqHigh.process (ctx);

    // Compressor Stage
    const float scOffset = apvts.getRawParameterValue ("sidechain")->load() > 0.5f ? 3.5f : 0.0f;
    compressor.setThreshold (juce::jlimit (-40.0f, 0.0f, apvts.getRawParameterValue ("compThresh")->load() + scOffset));
    compressor.setRatio (apvts.getRawParameterValue ("compRatio")->load());
    compressor.setAttack (apvts.getRawParameterValue ("compAttack")->load());
    compressor.setRelease (apvts.getRawParameterValue ("compRelease")->load());
    compressor.process (ctx);
    buffer.applyGain (makeup);

    // Tube / Solid-State Saturation Stage (with optional 4x oversampling)
    if (osOn)
    {
        auto osBlock = oversampler->processSamplesUp (block);
        for (size_t ch = 0; ch < osBlock.getNumChannels(); ++ch)
            for (size_t i = 0; i < osBlock.getNumSamples(); ++i)
                osBlock.setSample ((int) ch, (int) i, saturate (osBlock.getSample ((int) ch, (int) i), drive, warmth, tubeMode));
        oversampler->processSamplesDown (block);
    }
    else
    {
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            for (int i = 0; i < numSamples; ++i)
                buffer.setSample (ch, i, saturate (buffer.getSample (ch, i), drive, warmth, tubeMode));
    }

    // Dry / Wet blend + Output Gain
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        const float* dry = dryBuffer.getReadPointer (ch);
        float* wet = buffer.getWritePointer (ch);
        for (int i = 0; i < numSamples; ++i)
            wet[i] = (wet[i] * mix + dry[i] * (1.0f - mix)) * outGain;
    }

    meterOutL.store (juce::Decibels::gainToDecibels (buffer.getRMSLevel (0, 0, numSamples), -60.0f));
    meterOutR.store (juce::Decibels::gainToDecibels (buffer.getRMSLevel (1, 0, numSamples), -60.0f));
}

void LtfAudioProProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void LtfAudioProProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessorEditor* LtfAudioProProcessor::createEditor()
{
    return new LtfAudioProEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LtfAudioProProcessor();
}
