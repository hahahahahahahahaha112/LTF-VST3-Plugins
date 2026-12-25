#include "PluginEditor.h"

MixBridgeAudioProcessorEditor::MixBridgeAudioProcessorEditor (MixBridgeAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    setSize (760, 420);
    setResizable (true, true);
    setResizeLimits (640, 360, 1280, 760);

    for (size_t i = 0; i < MixBridgePresets::kGenres.size(); ++i)
        genreBox.addItem (MixBridgePresets::kGenres[i].name, static_cast<int> (i) + 1);
    genreBox.setSelectedId (1);
    addAndMakeVisible (genreBox);

    autoMixButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xfff59e0b));
    autoMixButton.setColour (juce::TextButton::textColourOffId, juce::Colour (0xff0c0f14));
    autoMixButton.onClick = [this] { processorRef.runAutoMixAnalysis (genreBox.getSelectedItemIndex()); };
    addAndMakeVisible (autoMixButton);

    addAndMakeVisible (bypassButton);
    bypassAtt = std::make_unique<ButtonAtt> (processorRef.apvts, "bypass", bypassButton);

    styleKnob (lowSlider, " dB");
    styleKnob (lowMidSlider, " dB");
    styleKnob (presSlider, " dB");
    styleKnob (airSlider, " dB");
    styleKnob (threshSlider, " dB");
    styleKnob (driveSlider, " dB");
    styleKnob (widthSlider, " %");

    lowAtt    = std::make_unique<SliderAtt> (processorRef.apvts, "lowGain", lowSlider);
    lowMidAtt = std::make_unique<SliderAtt> (processorRef.apvts, "lowMidGain", lowMidSlider);
    presAtt   = std::make_unique<SliderAtt> (processorRef.apvts, "presGain", presSlider);
    airAtt    = std::make_unique<SliderAtt> (processorRef.apvts, "airGain", airSlider);
    threshAtt = std::make_unique<SliderAtt> (processorRef.apvts, "compThresh", threshSlider);
    driveAtt  = std::make_unique<SliderAtt> (processorRef.apvts, "limDrive", driveSlider);
    widthAtt  = std::make_unique<SliderAtt> (processorRef.apvts, "width", widthSlider);

    meterLabel.setColour (juce::Label::textColourId, juce::Colour (0xff8a95a6));
    meterLabel.setFont (juce::FontOptions (13.0f));
    addAndMakeVisible (meterLabel);

    startTimerHz (15);
}

void MixBridgeAudioProcessorEditor::styleKnob (juce::Slider& s, const juce::String& suffix)
{
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 72, 20);
    s.setTextValueSuffix (suffix);
    s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xfff59e0b));
    s.setColour (juce::Slider::thumbColourId, juce::Colour (0xfffbbf24));
    addAndMakeVisible (s);
}

void MixBridgeAudioProcessorEditor::timerCallback()
{
    const float rms = processorRef.getMeasuredRmsDb();
    const float peak = processorRef.getMeasuredPeakDb();
    meterLabel.setText ("RMS: " + juce::String (rms, 1) + " dB   |   Peak: " + juce::String (peak, 1) + " dB", juce::dontSendNotification);
}

void MixBridgeAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff0c0f14));
    g.setColour (juce::Colour (0xff151a24));
    g.fillRoundedRectangle (getLocalBounds().toFloat().reduced (16.0f), 8.0f);

    g.setColour (juce::Colour (0xffe8ecf2));
    g.setFont (juce::FontOptions (20.0f).withStyle ("Bold"));
    g.drawText ("MixBridge AutoMix", 32, 26, 320, 30, juce::Justification::left);

    g.setColour (juce::Colour (0xff8a95a6));
    g.setFont (juce::FontOptions (12.0f));
    const char* labels[] = { "Low", "Low-Mid", "Presence", "Air", "Comp Thr", "Lim Drive", "Width" };
    for (int i = 0; i < 7; ++i)
        g.drawText (labels[i], 32 + i * 100, 128, 90, 18, juce::Justification::centred);
}

void MixBridgeAudioProcessorEditor::resized()
{
    genreBox.setBounds (32, 72, 220, 32);
    autoMixButton.setBounds (266, 72, 180, 32);
    bypassButton.setBounds (620, 72, 100, 32);
    meterLabel.setBounds (32, 348, 420, 26);

    juce::Slider* sliders[] = { &lowSlider, &lowMidSlider, &presSlider, &airSlider, &threshSlider, &driveSlider, &widthSlider };
    for (int i = 0; i < 7; ++i)
        sliders[i]->setBounds (32 + i * 100, 154, 90, 128);
}
