#include "PluginProcessor.h"
#include "PluginEditor.h"

LTFAudioProProcessor::LTFAudioProProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::create7point1point4(), true)
                        .withOutput ("Output", juce::AudioChannelSet::create7point1point4(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout LTFAudioProProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("inputGain",    "Input Gain (dB)",    -24.0f, 12.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("roomGain",     "Room Gain (dB)",     -12.0f, 12.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("monitorLevel", "Monitor Level (dB)",  -6.0f, 10.0f, 2.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("stereoTrim",   "Stereo Trim (dB)",   -12.0f, 12.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqLow",        "Room EQ Low (dB)",   -12.0f, 12.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqMid",        "Room EQ Mid (dB)",   -12.0f, 12.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("eqHigh",       "Room EQ High (dB)",  -12.0f, 12.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("bypass",       "Bypass",              false));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("autoPan",      "Auto Pan",            true));
    return { p.begin(), p.end() };
}

void LTFAudioProProcessor::prepareToPlay (double, int) {}
void LTFAudioProProcessor::releaseResources() {}

bool LTFAudioProProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    if (out != layouts.getMainInputChannelSet())
        return false;

    return out == juce::AudioChannelSet::stereo()
        || out == juce::AudioChannelSet::create7point1point2()
        || out == juce::AudioChannelSet::create7point1point4();
}

void LTFAudioProProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    if (*apvts.getRawParameterValue ("bypass") > 0.5f)
        return;

    const float inDb  = *apvts.getRawParameterValue ("inputGain");
    const float rmDb  = *apvts.getRawParameterValue ("roomGain");
    const float monDb = *apvts.getRawParameterValue ("monitorLevel");
    const float linearGain = juce::Decibels::decibelsToGain (inDb + rmDb * 0.5f + monDb * 0.25f);

    buffer.applyGain (juce::jlimit (0.0f, 4.0f, linearGain));
}

juce::AudioProcessorEditor* LTFAudioProProcessor::createEditor()
{
    return new LTFAudioProEditor (*this);
}

void LTFAudioProProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void LTFAudioProProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LTFAudioProProcessor();
}
