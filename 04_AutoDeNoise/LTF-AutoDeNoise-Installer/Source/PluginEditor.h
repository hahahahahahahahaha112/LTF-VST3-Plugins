#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class LtfLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider&) override;
};

class LtfAudioProAutoDeNoiseEditor : public juce::AudioProcessorEditor,
                                     private juce::Timer
{
public:
    explicit LtfAudioProAutoDeNoiseEditor(LtfAudioProAutoDeNoiseProcessor&);
    ~LtfAudioProAutoDeNoiseEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void setupKnob(juce::Slider& s, const juce::String& suffix);

    LtfAudioProAutoDeNoiseProcessor& proc;
    LtfLookAndFeel ltfLook;

    juce::ComboBox presetBox;
    juce::TextButton btnA { "A" }, btnB { "B" }, btnBypass { "BYPASS" };
    juce::TextButton btnLearn { "LEARN / AUTO DETECT" };
    juce::TextButton btnClean { "CLEAN OUTPUT" }, btnNoiseOnly { "NOISE ONLY" };
    juce::ToggleButton autoAdaptiveToggle { "AUTO ADAPTIVE" };

    juce::Slider inputGain, outputGain, amountDial, voicePreservation, noiseFloor, smoothing, tonalRestore, transientBoost;

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;
    std::unique_ptr<SliderAtt> attIn, attOut, attAmt, attVoice, attFloor, attSmooth, attTonal, attTrans;
    std::unique_ptr<ButtonAtt> attBypass, attAuto, attNoiseOnly;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LtfAudioProAutoDeNoiseEditor)
};
