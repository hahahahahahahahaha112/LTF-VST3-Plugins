#include "PluginEditor.h"

LTFAudioProEditor::LTFAudioProEditor (LTFAudioProProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    setSize (1200, 720);

    inputGainSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    inputGainSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 72, 20);
    addAndMakeVisible (inputGainSlider);
    inputAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "inputGain", inputGainSlider);

    monitorSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    monitorSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 72, 20);
    addAndMakeVisible (monitorSlider);
    monitorAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processorRef.apvts, "monitorLevel", monitorSlider);
}

void LTFAudioProEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff16191d));
    g.setColour (juce::Colour (0xffbfff00));
    g.setFont (juce::FontOptions (22.0f, juce::Font::bold));
    g.drawText ("LTF AUDIO PRO — ADM AUTHORING // DOLBY ATMOS SUITE", 24, 18, getWidth() - 48, 32, juce::Justification::left);

    g.setColour (juce::Colour (0xff9aa4b0));
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("Cubase VST3 Native Host Wrapper — Hubungkan UI Standalone HTML dengan WebBrowserComponent jika diperlukan.", 24, 52, getWidth() - 48, 20, juce::Justification::left);
}

void LTFAudioProEditor::resized()
{
    inputGainSlider.setBounds (60, 140, 140, 140);
    monitorSlider.setBounds (240, 140, 140, 140);
}
