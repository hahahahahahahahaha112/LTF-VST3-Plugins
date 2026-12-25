#include "PluginEditor.h"

LtfAudioProEditor::LtfAudioProEditor (LtfAudioProProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    setSize (1180, 620);
}

void LtfAudioProEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff1d2024));
    g.setColour (juce::Colour (0xffbfff00));
    g.setFont (juce::FontOptions (22.0f, juce::Font::bold));
    g.drawText ("LTF AUDIO PRO — VST3 Channel Strip", 24, 16, 460, 32, juce::Justification::left);

    g.setColour (juce::Colours::lightgrey);
    g.setFont (juce::FontOptions (13.0f));
    g.drawText ("Ready for Cubase. Attach juce::WebBrowserComponent or custom LookAndFeel knobs to apvts.",
                24, 56, 720, 24, juce::Justification::left);
}

void LtfAudioProEditor::resized() {}
