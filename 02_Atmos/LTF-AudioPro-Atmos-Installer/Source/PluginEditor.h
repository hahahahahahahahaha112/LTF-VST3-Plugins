#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class LTFAudioProEditor : public juce::AudioProcessorEditor
{
public:
    explicit LTFAudioProEditor (LTFAudioProProcessor&);
    ~LTFAudioProEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    LTFAudioProProcessor& processorRef;
    juce::Slider inputGainSlider;
    juce::Slider monitorSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inputAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> monitorAttach;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LTFAudioProEditor)
};
