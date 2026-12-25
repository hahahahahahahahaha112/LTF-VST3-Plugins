#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

LtfAudioProAutoDeNoiseProcessor::LtfAudioProAutoDeNoiseProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
    for (auto& v : dryScope) v.store(0.0f, std::memory_order_relaxed);
    for (auto& v : wetScope) v.store(0.0f, std::memory_order_relaxed);
    abSlots[0] = apvts.copyState();
    abSlots[1] = apvts.copyState();
}

juce::AudioProcessorValueTreeState::ParameterLayout
LtfAudioProAutoDeNoiseProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back(std::make_unique<juce::AudioParameterFloat>("inputGain", "Input Gain", -24.0f, 12.0f, 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("outputGain", "Output Gain", -24.0f, 12.0f, 0.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("amount", "Auto De-Noise Amount", 0.0f, 100.0f, 78.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("voicePreservation", "Voice Preservation", 0.0f, 100.0f, 82.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("noiseFloor", "Noise Floor Sensitivity", 0.0f, 100.0f, 48.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("smoothing", "Smoothing", 0.0f, 100.0f, 64.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("tonalRestore", "Tonal Restore", 0.0f, 100.0f, 46.0f));
    p.push_back(std::make_unique<juce::AudioParameterFloat>("transientBoost", "Transient Boost", 0.0f, 100.0f, 58.0f));
    p.push_back(std::make_unique<juce::AudioParameterBool>("autoAdaptive", "Auto Adaptive", true));
    p.push_back(std::make_unique<juce::AudioParameterChoice>("quickMode", "Quick AI Mode",
        juce::StringArray{ "Speech Enhance", "Transparent / Natural", "Max Isolation" }, 0));
    p.push_back(std::make_unique<juce::AudioParameterBool>("noiseOnly", "Noise Only Listen", false));
    p.push_back(std::make_unique<juce::AudioParameterBool>("bypass", "Bypass", false));
    return { p.begin(), p.end() };
}

void LtfAudioProAutoDeNoiseProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = currentSampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(juce::jmax(1, samplesPerBlock));
    spec.numChannels = static_cast<juce::uint32>(juce::jmax(1, getTotalNumOutputChannels()));

    windHighPass.prepare(spec);
    notch50Hz.prepare(spec);
    notch60Hz.prepare(spec);
    hissHighShelf.prepare(spec);
    tonalRestorePeak.prepare(spec);
    transientBoostShelf.prepare(spec);

    *notch50Hz.state = *juce::dsp::IIR::Coefficients<float>::makeNotch(currentSampleRate, 50.0f, 14.0f);
    *notch60Hz.state = *juce::dsp::IIR::Coefficients<float>::makeNotch(currentSampleRate, 60.0f, 14.0f);
    dryCopy.setSize(getTotalNumOutputChannels(), samplesPerBlock);
}

void LtfAudioProAutoDeNoiseProcessor::releaseResources()
{
    dryCopy.setSize(0, 0);
}

bool LtfAudioProAutoDeNoiseProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    if (out != juce::AudioChannelSet::mono() && out != juce::AudioChannelSet::stereo())
        return false;
    return out == layouts.getMainInputChannelSet();
}

void LtfAudioProAutoDeNoiseProcessor::triggerLearn()
{
    learnSamplesRemaining = static_cast<int>(currentSampleRate * 1.5);
    learningActive.store(true, std::memory_order_relaxed);
}

void LtfAudioProAutoDeNoiseProcessor::switchAbSlot(int slotIndex)
{
    const int safeSlot = juce::jlimit(0, 1, slotIndex);
    if (safeSlot == currentAbSlot) return;
    abSlots[currentAbSlot] = apvts.copyState();
    currentAbSlot = safeSlot;
    apvts.replaceState(abSlots[currentAbSlot].createCopy());
}

void LtfAudioProAutoDeNoiseProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();
    if (numSamples == 0 || numChannels == 0) return;

    const float inGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("inputGain")->load());
    const float outGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("outputGain")->load());
    const float amount = apvts.getRawParameterValue("amount")->load() * 0.01f;
    const float voicePreserve = apvts.getRawParameterValue("voicePreservation")->load() * 0.01f;
    const float floorSens = apvts.getRawParameterValue("noiseFloor")->load() * 0.01f;
    const float smoothing = apvts.getRawParameterValue("smoothing")->load() * 0.01f;
    const float tonal = apvts.getRawParameterValue("tonalRestore")->load() * 0.01f;
    const float transient = apvts.getRawParameterValue("transientBoost")->load() * 0.01f;
    const bool autoAdaptive = apvts.getRawParameterValue("autoAdaptive")->load() > 0.5f;
    const bool noiseOnly = apvts.getRawParameterValue("noiseOnly")->load() > 0.5f;
    const bool bypassed = apvts.getRawParameterValue("bypass")->load() > 0.5f;

    buffer.applyGain(inGain);

    // Keep clean dry reference for bypass & noise-only residual extraction
    dryCopy.makeCopyOf(buffer, true);

    float inPeak = 0.0f;
    for (int ch = 0; ch < numChannels; ++ch)
        inPeak = juce::jmax(inPeak, buffer.getMagnitude(ch, 0, numSamples));
    meterInputPeak.store(inPeak, std::memory_order_relaxed);

    if (bypassed)
    {
        buffer.applyGain(outGain);
        meterOutputPeak.store(inPeak * outGain, std::memory_order_relaxed);
        return;
    }

    // Update DSP filter coefficients safely
    const float hpFreq = 40.0f + amount * 80.0f + floorSens * 30.0f;
    *windHighPass.state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(currentSampleRate, hpFreq, 0.707f);
    const float hissCutDb = -(amount * (10.0f + floorSens * 8.0f)) * (1.0f - voicePreserve * 0.42f);
    *hissHighShelf.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        currentSampleRate, 5600.0f, 0.707f, juce::Decibels::decibelsToGain(hissCutDb));
    *tonalRestorePeak.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(
        currentSampleRate, 2200.0f, 0.9f, juce::Decibels::decibelsToGain((tonal - 0.35f) * 6.5f));
    *transientBoostShelf.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        currentSampleRate, 4600.0f, 0.75f, juce::Decibels::decibelsToGain((transient - 0.35f) * 5.5f));

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    windHighPass.process(context);
    notch50Hz.process(context);
    notch60Hz.process(context);
    hissHighShelf.process(context);

    // Smooth adaptive envelope noise suppressor
    const float attackCoeff = 0.04f;
    const float releaseCoeff = 0.0008f + (1.0f - smoothing) * 0.008f;
    const float maxAtten = 1.0f - amount * (0.94f - voicePreserve * 0.25f);

    float outPeak = 0.0f;
    for (int i = 0; i < numSamples; ++i)
    {
        float monoAbs = 0.0f;
        for (int ch = 0; ch < numChannels; ++ch)
            monoAbs += std::abs(buffer.getSample(ch, i));
        monoAbs /= static_cast<float>(numChannels);

        envelopeFast += (monoAbs - envelopeFast) * (monoAbs > envelopeFast ? attackCoeff : releaseCoeff);

        if (learnSamplesRemaining > 0)
        {
            learnedFloor = 0.999f * learnedFloor + 0.001f * monoAbs;
            if (--learnSamplesRemaining == 0)
                learningActive.store(false, std::memory_order_relaxed);
        }
        else if (autoAdaptive && monoAbs < envelopeNoiseFloor * 1.4f)
        {
            envelopeNoiseFloor = 0.9995f * envelopeNoiseFloor + 0.0005f * monoAbs;
        }

        const float activeFloor = juce::jmax(0.0005f, (autoAdaptive ? envelopeNoiseFloor : learnedFloor) * (1.2f + floorSens * 3.8f));
        const float ratio = envelopeFast / activeFloor;
        float gainScale = 1.0f;
        if (ratio < 1.0f)
            gainScale = maxAtten;
        else if (ratio < 2.5f)
            gainScale = maxAtten + ((ratio - 1.0f) / 1.5f) * (1.0f - maxAtten);

        for (int ch = 0; ch < numChannels; ++ch)
            buffer.setSample(ch, i, buffer.getSample(ch, i) * gainScale);
    }

    tonalRestorePeak.process(context);
    transientBoostShelf.process(context);

    // Optional Noise Only residual delta monitoring
    if (noiseOnly)
    {
        for (int ch = 0; ch < numChannels; ++ch)
        {
            for (int i = 0; i < numSamples; ++i)
                buffer.setSample(ch, i, dryCopy.getSample(ch, i) - buffer.getSample(ch, i));
        }
    }

    buffer.applyGain(outGain);

    for (int i = 0; i < numSamples; i += 4)
    {
        dryScope[scopeWriteIndex].store(dryCopy.getSample(0, i), std::memory_order_relaxed);
        wetScope[scopeWriteIndex].store(buffer.getSample(0, i), std::memory_order_relaxed);
        scopeWriteIndex = (scopeWriteIndex + 1) % scopeSize;
    }

    for (int ch = 0; ch < numChannels; ++ch)
        outPeak = juce::jmax(outPeak, buffer.getMagnitude(ch, 0, numSamples));

    const float floorDb = juce::Decibels::gainToDecibels(juce::jmax(envelopeNoiseFloor, 1e-4f));
    const float signalDb = juce::Decibels::gainToDecibels(juce::jmax(inPeak, 1e-4f));
    meterOutputPeak.store(outPeak, std::memory_order_relaxed);
    meterNoiseFloorDb.store(floorDb, std::memory_order_relaxed);
    meterSnrDb.store(juce::jlimit(0.0f, 60.0f, signalDb - floorDb), std::memory_order_relaxed);
    detectedHum.store(floorDb > -52.0f, std::memory_order_relaxed);
    detectedHiss.store(amount > 0.35f, std::memory_order_relaxed);
    detectedWind.store(floorSens > 0.62f, std::memory_order_relaxed);
}

void LtfAudioProAutoDeNoiseProcessor::setCurrentProgram(int index)
{
    currentPresetIndex = juce::jlimit(0, 4, index);
    auto setVal = [this](const char* id, float val) {
        if (auto* param = apvts.getParameter(id))
            param->setValueNotifyingHost(param->convertTo0to1(val));
    };
    switch (currentPresetIndex)
    {
        case 0: setVal("amount", 78); setVal("voicePreservation", 82); setVal("noiseFloor", 48); setVal("smoothing", 64); break;
        case 1: setVal("amount", 72); setVal("voicePreservation", 90); setVal("noiseFloor", 44); setVal("smoothing", 70); break;
        case 2: setVal("amount", 84); setVal("voicePreservation", 80); setVal("noiseFloor", 56); setVal("smoothing", 58); break;
        case 3: setVal("amount", 92); setVal("voicePreservation", 76); setVal("noiseFloor", 68); setVal("smoothing", 54); break;
        case 4: setVal("amount", 88); setVal("voicePreservation", 78); setVal("noiseFloor", 72); setVal("smoothing", 68); break;
        default: break;
    }
}

const juce::String LtfAudioProAutoDeNoiseProcessor::getProgramName(int index)
{
    switch (index)
    {
        case 0: return "Auto Adaptive";
        case 1: return "Auto Voice Clear";
        case 2: return "Auto Podcast";
        case 3: return "Background Hum Kill";
        case 4: return "Outdoor / Wind Cut";
        default: return "Auto Adaptive";
    }
}

void LtfAudioProAutoDeNoiseProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void LtfAudioProAutoDeNoiseProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessorEditor* LtfAudioProAutoDeNoiseProcessor::createEditor()
{
    return new LtfAudioProAutoDeNoiseEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LtfAudioProAutoDeNoiseProcessor();
}
