#include "PluginProcessor.h"
#include "PluginEditor.h"

LTFAudioProProcessor::LTFAudioProProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "LTF_PARAMS", createParameterLayout())
{
    applyPresetToAPVTS(currentPresetIndex);
}

juce::AudioProcessorValueTreeState::ParameterLayout LTFAudioProProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("lowCutFreq", 1), "Low Cut",
        juce::NormalisableRange<float>(20.0f, 400.0f, 0.1f, 0.35f), 56.0f));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("lowCutOn", 1), "Low Cut On", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("highCutFreq", 1), "High Cut",
        juce::NormalisableRange<float>(2000.0f, 20000.0f, 1.0f, 0.35f), 18500.0f));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("highCutOn", 1), "High Cut On", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("tilt", 1), "Tilt",
        juce::NormalisableRange<float>(-6.0f, 6.0f, 0.05f), 0.80f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("dynamicEq", 1), "Dynamic EQ",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 62.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("outputGain", 1), "Output Gain",
        juce::NormalisableRange<float>(-18.0f, 18.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("bypass", 1), "Bypass", false));
    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("autoCarve", 1), "Auto-Carve", true));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("sensitivity", 1), "Sensitivity",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 68.0f));

    for (int i = 0; i < 8; ++i)
    {
        const auto pfx = "b" + juce::String(i + 1) + "_";
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(pfx + "freq", 1), "Band " + juce::String(i + 1) + " Freq",
            juce::NormalisableRange<float>(20.0f, 20000.0f, 0.1f, 0.25f), 1000.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(pfx + "gain", 1), "Band " + juce::String(i + 1) + " Gain",
            juce::NormalisableRange<float>(-15.0f, 15.0f, 0.05f), 0.0f));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(pfx + "q", 1), "Band " + juce::String(i + 1) + " Q",
            juce::NormalisableRange<float>(0.3f, 12.0f, 0.01f, 0.4f), 1.4f));
        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID(pfx + "type", 1), "Band " + juce::String(i + 1) + " Type",
            juce::StringArray{ "Bell", "LowShelf", "HighShelf", "Notch", "LowCut", "HighCut" }, 0));
        params.push_back(std::make_unique<juce::AudioParameterBool>(
            juce::ParameterID(pfx + "dyn", 1), "Band " + juce::String(i + 1) + " DynLink", true));
    }

    return { params.begin(), params.end() };
}

void LTFAudioProProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = std::max(8000.0, sampleRate);
    juce::dsp::ProcessSpec spec { currentSampleRate,
                                  static_cast<juce::uint32>(std::max(1, samplesPerBlock)),
                                  static_cast<juce::uint32>(std::max(1, getTotalNumOutputChannels())) };
    lowCut.prepare(spec);
    highCut.prepare(spec);
    tiltLow.prepare(spec);
    tiltHigh.prepare(spec);
    for (auto& b : bands) b.prepare(spec);
    updateFilters();
}

void LTFAudioProProcessor::releaseResources() {}

bool LTFAudioProProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}

void LTFAudioProProcessor::updateFilters()
{
    const auto lcOn = apvts.getRawParameterValue("lowCutOn")->load() > 0.5f;
    const auto lcHz = ltf::clampSafe(apvts.getRawParameterValue("lowCutFreq")->load(), 20.0f, 400.0f);
    *lowCut.state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(currentSampleRate, lcOn ? lcHz : 10.0f, 0.707f);

    const auto hcOn = apvts.getRawParameterValue("highCutOn")->load() > 0.5f;
    const auto hcHz = ltf::clampSafe(apvts.getRawParameterValue("highCutFreq")->load(), 2000.0f, 20000.0f);
    *highCut.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass(currentSampleRate, hcOn ? hcHz : static_cast<float>(currentSampleRate * 0.48), 0.707f);

    const auto tiltDb = ltf::clampSafe(apvts.getRawParameterValue("tilt")->load(), -6.0f, 6.0f);
    *tiltLow.state  = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(currentSampleRate, 720.0f, 0.707f, juce::Decibels::decibelsToGain(-tiltDb * 1.1f));
    *tiltHigh.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate, 1400.0f, 0.707f, juce::Decibels::decibelsToGain(tiltDb * 1.1f));

    const float dynAmount = ltf::clampSafe(apvts.getRawParameterValue("dynamicEq")->load() / 100.0f, 0.0f, 1.0f);
    const bool autoCarve  = apvts.getRawParameterValue("autoCarve")->load() > 0.5f;

    float totalDuck = 0.0f;
    for (int i = 0; i < 8; ++i)
    {
        const auto pfx = "b" + juce::String(i + 1) + "_";
        const float freq = ltf::clampSafe(apvts.getRawParameterValue(pfx + "freq")->load(), 20.0f, static_cast<float>(currentSampleRate * 0.47));
        const float gain = ltf::clampSafe(apvts.getRawParameterValue(pfx + "gain")->load(), -15.0f, 15.0f);
        const float q    = ltf::clampSafe(apvts.getRawParameterValue(pfx + "q")->load(), 0.3f, 12.0f);
        const int type   = static_cast<int>(apvts.getRawParameterValue(pfx + "type")->load());
        const bool dyn   = apvts.getRawParameterValue(pfx + "dyn")->load() > 0.5f;

        const float duck = (dyn && autoCarve) ? -envFollower * dynAmount * 3.5f : 0.0f;
        totalDuck += std::abs(duck);
        const float linG = juce::Decibels::decibelsToGain(ltf::clampSafe(gain + duck, -18.0f, 18.0f));

        switch (type)
        {
            case 1: *bands[i].state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(currentSampleRate, freq, q, linG); break;
            case 2: *bands[i].state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate, freq, q, linG); break;
            case 3: *bands[i].state = *juce::dsp::IIR::Coefficients<float>::makeNotch(currentSampleRate, freq, q); break;
            case 4: *bands[i].state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(currentSampleRate, freq, q); break;
            case 5: *bands[i].state = *juce::dsp::IIR::Coefficients<float>::makeLowPass(currentSampleRate, freq, q); break;
            default: *bands[i].state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(currentSampleRate, freq, q, linG); break;
        }
    }
    maskingDb.store(totalDuck / 8.0f);
}

void LTFAudioProProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const auto totalIn  = getTotalNumInputChannels();
    const auto totalOut = getTotalNumOutputChannels();
    for (auto ch = totalIn; ch < totalOut; ++ch) buffer.clear(ch, 0, buffer.getNumSamples());

    const float inMag = buffer.getMagnitude(0, buffer.getNumSamples());
    inputPeakDb.store(juce::Decibels::gainToDecibels(inMag, -60.0f));

    if (apvts.getRawParameterValue("bypass")->load() > 0.5f)
    {
        outputPeakDb.store(inputPeakDb.load());
        maskingDb.store(0.0f);
        return;
    }

    // Smooth envelope for dynamic anti-clash attenuation
    const float rms = buffer.getRMSLevel(0, 0, buffer.getNumSamples());
    const float targetEnv = ltf::clampSafe(rms * 2.2f, 0.0f, 1.0f);
    envFollower = envFollower * 0.85f + targetEnv * 0.15f;

    updateFilters();

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    lowCut.process(context);
    for (auto& b : bands) b.process(context);
    highCut.process(context);
    tiltLow.process(context);
    tiltHigh.process(context);

    const float outGainDb = ltf::clampSafe(apvts.getRawParameterValue("outputGain")->load(), -18.0f, 18.0f);
    buffer.applyGain(juce::Decibels::decibelsToGain(outGainDb));

    const float outMag = buffer.getMagnitude(0, buffer.getNumSamples());
    outputPeakDb.store(juce::Decibels::gainToDecibels(outMag, -60.0f));
}

void LTFAudioProProcessor::setCurrentProgram(int index)
{
    if (index < 0 || index >= static_cast<int>(ltf::kFactoryPresets.size())) return;
    currentPresetIndex = index;
    applyPresetToAPVTS(index);
}

const juce::String LTFAudioProProcessor::getProgramName(int index)
{
    if (index < 0 || index >= static_cast<int>(ltf::kFactoryPresets.size())) return {};
    return ltf::kFactoryPresets[static_cast<size_t>(index)].name;
}

void LTFAudioProProcessor::applyPresetToAPVTS(int index)
{
    const auto& p = ltf::kFactoryPresets[static_cast<size_t>(index)];
    auto setF = [&](const juce::String& id, float val) {
        if (auto* param = apvts.getParameter(id))
            param->setValueNotifyingHost(param->convertTo0to1(val));
    };
    setF("lowCutFreq", p.lowCutFreq);
    setF("lowCutOn", p.lowCutEnabled ? 1.0f : 0.0f);
    setF("highCutFreq", p.highCutFreq);
    setF("highCutOn", p.highCutEnabled ? 1.0f : 0.0f);
    setF("tilt", p.tilt);
    setF("dynamicEq", p.dynamicEq);
    setF("outputGain", p.outputGain);
    setF("sensitivity", p.sensitivity);

    for (int i = 0; i < 8; ++i)
    {
        const auto pfx = "b" + juce::String(i + 1) + "_";
        const auto& b = p.bands[static_cast<size_t>(i)];
        setF(pfx + "freq", b.freqHz);
        setF(pfx + "gain", b.gainDb);
        setF(pfx + "q", b.q);
        setF(pfx + "type", static_cast<float>(b.type));
        setF(pfx + "dyn", b.dynamicLink ? 1.0f : 0.0f);
    }
}

void LTFAudioProProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void LTFAudioProProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessorEditor* LTFAudioProProcessor::createEditor()
{
    return new LTFAudioProEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LTFAudioProProcessor();
}
