#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <array>
#include "PluginProcessor.h"

class LtfLimeLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    LtfLimeLookAndFeel();
    void drawRotarySlider(juce::Graphics&, int x, int y, int width, int height,
                          float sliderPos, float startAngle, float endAngle, juce::Slider&) override;
};

class LTFAudioProEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit LTFAudioProEditor(LTFAudioProProcessor&);
    ~LTFAudioProEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    LTFAudioProProcessor& processor;
    LtfLimeLookAndFeel ltfLook;

    juce::ComboBox presetBox;
    juce::ToggleButton bypassBtn { "BYPASS" };
    juce::ToggleButton autoCarveBtn { "AUTO-CARVE" };
    juce::Slider lowCutSlider, highCutSlider, tiltSlider, outputGainSlider;
    std::array<juce::Slider, 8> freqSliders, gainSliders, qSliders;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAtt, autoCarveAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lcAtt, hcAtt, tiltAtt, outAtt;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 8> fAtt, gAtt, qAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LTFAudioProEditor)
};
