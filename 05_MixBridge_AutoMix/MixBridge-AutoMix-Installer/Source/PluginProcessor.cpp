#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

MixBridgeAudioProcessor::MixBridgeAudioProcessor()
    : AudioProcessor (BusesProperties()
                      .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "MIXBRIDGE_STATE", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout MixBridgeAudioProcessor::createParameterLayout()
{
    using P = juce::AudioParameterFloat;
    using B = juce::AudioParameterBool;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<B> ("bypass", "Bypass", false));
    params.push_back (std::make_unique<P> ("inputTrim", "Input Trim (dB)", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), MixBridgePresets::kDefaultInputTrimDb));
    params.push_back (std::make_unique<P> ("hpfFreq", "HPF Freq (Hz)", juce::NormalisableRange<float> (20.0f, 250.0f, 1.0f, 0.4f), MixBridgePresets::kDefaultHpfHz));
    params.push_back (std::make_unique<P> ("lowGain", "Low Shelf (dB)", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), MixBridgePresets::kDefaultLowGainDb));
    params.push_back (std::make_unique<P> ("lowMidGain", "Low-Mid 340Hz (dB)", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), MixBridgePresets::kDefaultLowMidGainDb));
    params.push_back (std::make_unique<P> ("midGain", "Mid 1.15kHz (dB)", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), MixBridgePresets::kDefaultMidGainDb));
    params.push_back (std::make_unique<P> ("presGain", "Presence 3.8kHz (dB)", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), MixBridgePresets::kDefaultPresGainDb));
    params.push_back (std::make_unique<P> ("airGain", "Air 10.5kHz (dB)", juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), MixBridgePresets::kDefaultAirGainDb));
    params.push_back (std::make_unique<P> ("compThresh", "Comp Threshold (dB)", juce::NormalisableRange<float> (-40.0f, 0.0f, 0.1f), MixBridgePresets::kDefaultCompThreshDb));
    params.push_back (std::make_unique<P> ("compRatio", "Comp Ratio", juce::NormalisableRange<float> (1.0f, 12.0f, 0.1f), MixBridgePresets::kDefaultCompRatio));
    params.push_back (std::make_unique<P> ("compAttack", "Comp Attack (ms)", juce::NormalisableRange<float> (0.5f, 100.0f, 0.5f), MixBridgePresets::kDefaultCompAttackMs));
    params.push_back (std::make_unique<P> ("compRelease", "Comp Release (ms)", juce::NormalisableRange<float> (20.0f, 600.0f, 1.0f), MixBridgePresets::kDefaultCompReleaseMs));
    params.push_back (std::make_unique<P> ("compMakeup", "Comp Makeup (dB)", juce::NormalisableRange<float> (0.0f, 18.0f, 0.1f), MixBridgePresets::kDefaultCompMakeupDb));
    params.push_back (std::make_unique<P> ("width", "Stereo Width (%)", juce::NormalisableRange<float> (0.0f, 180.0f, 1.0f), MixBridgePresets::kDefaultWidthPercent));
    params.push_back (std::make_unique<P> ("monoBelow", "Mono Below (Hz)", juce::NormalisableRange<float> (20.0f, 300.0f, 1.0f), MixBridgePresets::kDefaultMonoBelowHz));
    params.push_back (std::make_unique<P> ("limDrive", "Limiter Drive (dB)", juce::NormalisableRange<float> (0.0f, 18.0f, 0.1f), MixBridgePresets::kDefaultLimiterDrive));
    params.push_back (std::make_unique<P> ("limCeiling", "Limiter Ceiling (dB)", juce::NormalisableRange<float> (-6.0f, -0.1f, 0.1f), MixBridgePresets::kDefaultLimiterCeil));

    return { params.begin(), params.end() };
}

void MixBridgeAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (samplesPerBlock), static_cast<juce::uint32> (getTotalNumOutputChannels()) };

    inputGain.prepare (spec);
    hpfFilter.prepare (spec);
    lowShelf.prepare (spec);
    lowMidBell.prepare (spec);
    midBell.prepare (spec);
    presenceBell.prepare (spec);
    airShelf.prepare (spec);
    sideMonoHpf.prepare ({ sampleRate, static_cast<juce::uint32> (samplesPerBlock), 1 });
    compressor.prepare (spec);
    compMakeup.prepare (spec);
    limiterDrive.prepare (spec);
    limiter.prepare (spec);

    updateDspCoefficients();
}

void MixBridgeAudioProcessor::releaseResources() {}

bool MixBridgeAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}

void MixBridgeAudioProcessor::updateDspCoefficients()
{
    const float sr = static_cast<float> (currentSampleRate);
    inputGain.setGainDecibels (*apvts.getRawParameterValue ("inputTrim"));

    *hpfFilter.state    = *Coeffs::makeHighPass (sr, *apvts.getRawParameterValue ("hpfFreq"), 0.707f);
    *lowShelf.state     = *Coeffs::makeLowShelf (sr, MixBridgePresets::kDefaultLowFreqHz, 0.7f, juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("lowGain")->load()));
    *lowMidBell.state   = *Coeffs::makePeakFilter (sr, MixBridgePresets::kDefaultLowMidFreqHz, 1.3f, juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("lowMidGain")->load()));
    *midBell.state      = *Coeffs::makePeakFilter (sr, MixBridgePresets::kDefaultMidFreqHz, 1.1f, juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("midGain")->load()));
    *presenceBell.state = *Coeffs::makePeakFilter (sr, MixBridgePresets::kDefaultPresFreqHz, 1.05f, juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("presGain")->load()));
    *airShelf.state     = *Coeffs::makeHighShelf (sr, MixBridgePresets::kDefaultAirFreqHz, 0.7f, juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("airGain")->load()));
    sideMonoHpf.coefficients = Coeffs::makeHighPass (sr, *apvts.getRawParameterValue ("monoBelow"), 0.707f);

    compressor.setThreshold (*apvts.getRawParameterValue ("compThresh"));
    compressor.setRatio (*apvts.getRawParameterValue ("compRatio"));
    compressor.setAttack (*apvts.getRawParameterValue ("compAttack"));
    compressor.setRelease (*apvts.getRawParameterValue ("compRelease"));
    compMakeup.setGainDecibels (*apvts.getRawParameterValue ("compMakeup"));

    limiterDrive.setGainDecibels (*apvts.getRawParameterValue ("limDrive"));
    limiter.setThreshold (*apvts.getRawParameterValue ("limCeiling"));
    limiter.setRelease (80.0f);
}

void MixBridgeAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();

    // Real-time measurement before processing for Auto-Mix button
    float blockPeak = 0.0f;
    double blockSumSq = 0.0;
    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* data = buffer.getReadPointer (ch);
        for (int i = 0; i < numSamples; ++i)
        {
            const float s = data[i];
            blockPeak = std::max (blockPeak, std::abs (s));
            blockSumSq += static_cast<double> (s * s);
        }
    }
    const int totalSamples = std::max (1, numSamples * numChannels);
    const float blockRms = std::sqrt (static_cast<float> (blockSumSq / totalSamples));
    measuredRmsDb.store (juce::Decibels::gainToDecibels (blockRms, -96.0f));
    measuredPeakDb.store (juce::Decibels::gainToDecibels (blockPeak, -96.0f));

    accSumSq.store (accSumSq.load() + blockSumSq);
    accPeak.store (std::max (accPeak.load(), blockPeak));
    accSamples.store (accSamples.load() + totalSamples);

    if (*apvts.getRawParameterValue ("bypass") > 0.5f)
        return;

    updateDspCoefficients();

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);

    inputGain.process (context);
    hpfFilter.process (context);
    lowShelf.process (context);
    lowMidBell.process (context);
    midBell.process (context);
    presenceBell.process (context);
    airShelf.process (context);
    compressor.process (context);
    compMakeup.process (context);

    // Mid/Side Stereo Width + Low Mono-Maker
    if (numChannels == 2)
    {
        const float width = (*apvts.getRawParameterValue ("width")) / 100.0f;
        auto* L = buffer.getWritePointer (0);
        auto* R = buffer.getWritePointer (1);
        for (int i = 0; i < numSamples; ++i)
        {
            const float mid = 0.5f * (L[i] + R[i]);
            float side = 0.5f * (L[i] - R[i]) * width;
            side = sideMonoHpf.processSample (side);
            L[i] = mid + side;
            R[i] = mid - side;
        }
    }

    limiterDrive.process (context);
    limiter.process (context);
}

void MixBridgeAudioProcessor::runAutoMixAnalysis (int genreIndex)
{
    const auto idx = static_cast<size_t> (juce::jlimit (0, static_cast<int> (MixBridgePresets::kGenres.size()) - 1, genreIndex));
    const auto& target = MixBridgePresets::kGenres[idx];

    const int n = std::max (1, accSamples.load());
    const float rmsDb = juce::Decibels::gainToDecibels (std::sqrt (static_cast<float> (accSumSq.load() / n)), -36.0f);
    const float peakDb = juce::Decibels::gainToDecibels (accPeak.load(), -12.0f);

    const float inputTrim = peakDb > -0.5f ? juce::jlimit (-12.0f, 0.0f, -1.5f - peakDb) : 0.0f;
    const float compThresh = juce::jlimit (-32.0f, -4.0f, rmsDb + 1.5f);
    const float driveDb = juce::jlimit (0.0f, 14.0f, target.targetLufs - (rmsDb + inputTrim + 1.5f));

    auto setParam = [this] (const char* id, float value)
    {
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (value));
    };

    setParam ("inputTrim", inputTrim);
    setParam ("lowGain", target.lowShelfDb);
    setParam ("lowMidGain", target.lowMidDb);
    setParam ("presGain", target.presenceDb);
    setParam ("airGain", target.airShelfDb);
    setParam ("compThresh", compThresh);
    setParam ("compRatio", target.compRatio);
    setParam ("compAttack", target.compAttackMs);
    setParam ("compRelease", target.compReleaseMs);
    setParam ("width", target.widthPercent);
    setParam ("monoBelow", target.monoBelowHz);
    setParam ("limDrive", driveDb);
    setParam ("limCeiling", target.ceilingDb);

    // Reset accumulators for next analysis pass
    accSumSq.store (0.0);
    accPeak.store (0.0f);
    accSamples.store (0);
}

void MixBridgeAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MixBridgeAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessorEditor* MixBridgeAudioProcessor::createEditor()
{
    return new MixBridgeAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MixBridgeAudioProcessor();
}
