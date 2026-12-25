#include "PluginEditor.h"

void LtfLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                      float sliderPos, float startAngle, float endAngle, juce::Slider&)
{
    const float radius = juce::jmin(width, height) * 0.44f;
    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.5f;
    const float angle = startAngle + sliderPos * (endAngle - startAngle);

    juce::Path bgArc, valArc;
    bgArc.addCentredArc(cx, cy, radius, radius, 0.0f, startAngle, endAngle, true);
    g.setColour(juce::Colour(0xff23272c));
    g.strokePath(bgArc, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    valArc.addCentredArc(cx, cy, radius, radius, 0.0f, startAngle, angle, true);
    g.setColour(juce::Colour(0xffbfff00));
    g.strokePath(valArc, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float capR = radius * 0.78f;
    juce::ColourGradient grad(juce::Colour(0xff464b52), cx - capR * 0.4f, cy - capR * 0.4f,
                              juce::Colour(0xff141619), cx + capR * 0.6f, cy + capR * 0.6f, true);
    g.setGradientFill(grad);
    g.fillEllipse(cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);
    g.setColour(juce::Colour(0xff5a616a));
    g.drawEllipse(cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 1.2f);

    juce::Path pointer;
    pointer.addRoundedRectangle(-1.5f, -capR + 4.0f, 3.0f, capR * 0.42f, 1.5f);
    g.setColour(juce::Colour(0xffbfff00));
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(cx, cy));
}

LtfAudioProAutoDeNoiseEditor::LtfAudioProAutoDeNoiseEditor(LtfAudioProAutoDeNoiseProcessor& p)
    : AudioProcessorEditor(&p), proc(p)
{
    setLookAndFeel(&ltfLook);
    setSize(980, 560);

    for (int i = 0; i < 5; ++i)
        presetBox.addItem(proc.getProgramName(i), i + 1);
    presetBox.setSelectedId(1);
    presetBox.onChange = [this] { proc.setCurrentProgram(presetBox.getSelectedId() - 1); };
    addAndMakeVisible(presetBox);

    btnA.onClick = [this] { proc.switchAbSlot(0); };
    btnB.onClick = [this] { proc.switchAbSlot(1); };
    btnLearn.onClick = [this] { proc.triggerLearn(); };
    btnBypass.setClickingTogglesState(true);
    btnNoiseOnly.setClickingTogglesState(true);
    btnClean.onClick = [this] { btnNoiseOnly.setToggleState(false, juce::sendNotification); };

    for (auto* b : { &btnA, &btnB, &btnBypass, &btnLearn, &btnClean, &btnNoiseOnly })
    {
        b->setColour(juce::TextButton::buttonColourId, juce::Colour(0xff2a2e33));
        b->setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff3c5210));
        b->setColour(juce::TextButton::textColourOnId, juce::Colour(0xffbfff00));
        addAndMakeVisible(b);
    }
    addAndMakeVisible(autoAdaptiveToggle);

    setupKnob(inputGain, " dB");
    setupKnob(outputGain, " dB");
    setupKnob(amountDial, "%");
    setupKnob(tonalRestore, "%");
    setupKnob(transientBoost, "%");

    for (auto* s : { &voicePreservation, &noiseFloor, &smoothing })
    {
        s->setSliderStyle(juce::Slider::LinearHorizontal);
        s->setTextBoxStyle(juce::Slider::TextBoxRight, false, 48, 20);
        s->setColour(juce::Slider::trackColourId, juce::Colour(0xffbfff00));
        addAndMakeVisible(s);
    }

    attIn = std::make_unique<SliderAtt>(proc.apvts, "inputGain", inputGain);
    attOut = std::make_unique<SliderAtt>(proc.apvts, "outputGain", outputGain);
    attAmt = std::make_unique<SliderAtt>(proc.apvts, "amount", amountDial);
    attVoice = std::make_unique<SliderAtt>(proc.apvts, "voicePreservation", voicePreservation);
    attFloor = std::make_unique<SliderAtt>(proc.apvts, "noiseFloor", noiseFloor);
    attSmooth = std::make_unique<SliderAtt>(proc.apvts, "smoothing", smoothing);
    attTonal = std::make_unique<SliderAtt>(proc.apvts, "tonalRestore", tonalRestore);
    attTrans = std::make_unique<SliderAtt>(proc.apvts, "transientBoost", transientBoost);
    attBypass = std::make_unique<ButtonAtt>(proc.apvts, "bypass", btnBypass);
    attAuto = std::make_unique<ButtonAtt>(proc.apvts, "autoAdaptive", autoAdaptiveToggle);
    attNoiseOnly = std::make_unique<ButtonAtt>(proc.apvts, "noiseOnly", btnNoiseOnly);

    startTimerHz(30);
}

LtfAudioProAutoDeNoiseEditor::~LtfAudioProAutoDeNoiseEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

void LtfAudioProAutoDeNoiseEditor::setupKnob(juce::Slider& s, const juce::String& suffix)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 64, 18);
    s.setTextValueSuffix(suffix);
    addAndMakeVisible(s);
}

void LtfAudioProAutoDeNoiseEditor::timerCallback()
{
    repaint();
}

void LtfAudioProAutoDeNoiseEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1e2125));
    // Header bar
    g.setColour(juce::Colour(0xff2c3036));
    g.fillRect(0, 0, getWidth(), 62);
    g.setColour(juce::Colour(0xffbfff00));
    g.setFont(juce::FontOptions(22.0f, juce::Font::bold));
    g.drawText("LTF AUDIO PRO", 20, 10, 260, 26, juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xffaeb6be));
    g.setFont(juce::FontOptions(10.5f));
    g.drawText("AUTO DE-NOISE // INTELLIGENT AI RESTORATION", 20, 34, 300, 16, juce::Justification::centredLeft);

    // Dual Waveform Display
    const juce::Rectangle<float> waveRect(216.0f, 82.0f, 548.0f, 188.0f);
    g.setColour(juce::Colour(0xff0f1214));
    g.fillRoundedRectangle(waveRect, 6.0f);
    g.setColour(juce::Colour(0xff3e444b));
    g.drawRoundedRectangle(waveRect, 6.0f, 1.2f);

    juce::Path dryPath, wetPath;
    const float midY = waveRect.getCentreY();
    for (int i = 0; i < LtfAudioProAutoDeNoiseProcessor::scopeSize; ++i)
    {
        const float px = waveRect.getX() + (static_cast<float>(i) / (LtfAudioProAutoDeNoiseProcessor::scopeSize - 1)) * waveRect.getWidth();
        const float dryV = proc.dryScope[i].load(std::memory_order_relaxed);
        const float wetV = proc.wetScope[i].load(std::memory_order_relaxed);
        const float dy = midY - juce::jlimit(-1.0f, 1.0f, dryV) * (waveRect.getHeight() * 0.44f);
        const float wy = midY - juce::jlimit(-1.0f, 1.0f, wetV) * (waveRect.getHeight() * 0.44f);
        if (i == 0) { dryPath.startNewSubPath(px, dy); wetPath.startNewSubPath(px, wy); }
        else { dryPath.lineTo(px, dy); wetPath.lineTo(px, wy); }
    }
    g.setColour(juce::Colour(0x999aa8c7));
    g.strokePath(dryPath, juce::PathStrokeType(1.4f));
    g.setColour(juce::Colour(0xffbfff00));
    g.strokePath(wetPath, juce::PathStrokeType(1.8f));

    // Meters
    const float inLvl = juce::jlimit(0.0f, 1.0f, proc.meterInputPeak.load(std::memory_order_relaxed));
    const float outLvl = juce::jlimit(0.0f, 1.0f, proc.meterOutputPeak.load(std::memory_order_relaxed));
    g.setColour(juce::Colour(0xff101214));
    g.fillRect(884, 412, 14, 110);
    g.fillRect(910, 412, 14, 110);
    g.setColour(juce::Colour(0xffbfff00));
    g.fillRect(884, 412 + static_cast<int>((1.0f - inLvl) * 110.0f), 14, static_cast<int>(inLvl * 110.0f));
    g.fillRect(910, 412 + static_cast<int>((1.0f - outLvl) * 110.0f), 14, static_cast<int>(outLvl * 110.0f));

    g.setColour(juce::Colour(0xffd0d6dc));
    g.setFont(juce::FontOptions(11.0f, juce::Font::bold));
    g.drawText("NOISE FLOOR: " + juce::String(proc.meterNoiseFloorDb.load(), 1) + " dB", 24, 240, 170, 20, juce::Justification::left);
    g.drawText("SNR: " + juce::String(proc.meterSnrDb.load(), 1) + " dB", 24, 270, 170, 20, juce::Justification::left);
    g.drawText(proc.learningActive.load() ? "AI PROFILING NOISE FLOOR..." : "AI ADAPTIVE FILTERING: ACTIVE",
               220, 276, 540, 22, juce::Justification::centred);
}

void LtfAudioProAutoDeNoiseEditor::resized()
{
    presetBox.setBounds(370, 17, 200, 28);
    btnA.setBounds(585, 17, 36, 28);
    btnB.setBounds(624, 17, 36, 28);
    btnBypass.setBounds(674, 17, 78, 28);

    inputGain.setBounds(52, 92, 110, 120);

    autoAdaptiveToggle.setBounds(230, 324, 150, 28);
    btnLearn.setBounds(230, 362, 160, 38);
    amountDial.setBounds(415, 320, 170, 180);

    voicePreservation.setBounds(600, 344, 154, 28);
    noiseFloor.setBounds(600, 400, 154, 28);
    smoothing.setBounds(600, 456, 154, 28);

    tonalRestore.setBounds(818, 92, 110, 115);
    transientBoost.setBounds(818, 214, 110, 115);
    btnClean.setBounds(794, 346, 82, 32);
    btnNoiseOnly.setBounds(884, 346, 82, 32);
    outputGain.setBounds(784, 412, 94, 110);
}
