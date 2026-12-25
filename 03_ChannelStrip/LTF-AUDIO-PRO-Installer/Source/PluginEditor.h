#pragma once
#include "PluginProcessor.h"

class LtfAudioProEditor : public juce::AudioProcessorEditor
{
public:
    explicit LtfAudioProEditor (LtfAudioProProcessor&);
    ~LtfAudioProEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    LtfAudioProProcessor& processorRef;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LtfAudioProEditor)
};
