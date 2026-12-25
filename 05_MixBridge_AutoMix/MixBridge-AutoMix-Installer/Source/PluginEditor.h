#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class MixBridgeAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit MixBridgeAudioProcessorEditor (MixBridgeAudioProcessor&);
    ~MixBridgeAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    MixBridgeAudioProcessor& processorRef;
    juce::ComboBox genreBox;
    juce::TextButton autoMixButton { "Analisis & Auto-Mix" };
    juce::ToggleButton bypassButton { "Bypass" };

    juce::Slider lowSlider, lowMidSlider, presSlider, airSlider, threshSlider, driveSlider, widthSlider;
    juce::Label meterLabel;

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAtt> lowAtt, lowMidAtt, presAtt, airAtt, threshAtt, driveAtt, widthAtt;
    std::unique_ptr<ButtonAtt> bypassAtt;

    void timerCallback() override;
    void styleKnob (juce::Slider& s, const juce::String& suffix);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MixBridgeAudioProcessorEditor)
};
