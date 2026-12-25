#include "PluginEditor.h"

LtfLimeLookAndFeel::LtfLimeLookAndFeel()
{
    setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff141618));
    setColour(juce::ComboBox::textColourId, juce::Colour(0xffe8ecef));
    setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff35393f));
}

void LtfLimeLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                                          float sliderPos, float startAngle, float endAngle, juce::Slider&)
{
    const float radius = std::min(w, h) * 0.42f;
    const float cx = x + w * 0.5f;
    const float cy = y + h * 0.5f;
    const float angle = startAngle + sliderPos * (endAngle - startAngle);

    juce::Path bgArc, valArc;
    bgArc.addCentredArc(cx, cy, radius + 4.0f, radius + 4.0f, 0.0f, startAngle, endAngle, true);
    g.setColour(juce::Colour(0xff0b0d0f));
    g.strokePath(bgArc, juce::PathStrokeType(3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    valArc.addCentredArc(cx, cy, radius + 4.0f, radius + 4.0f, 0.0f, startAngle, angle, true);
    g.setColour(juce::Colour(0xffc5f71c));
    g.strokePath(valArc, juce::PathStrokeType(3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::ColourGradient knobGrad(juce::Colour(0xff3e4247), cx - radius * 0.4f, cy - radius * 0.4f,
                                  juce::Colour(0xff181a1d), cx + radius * 0.5f, cy + radius * 0.5f, true);
    g.setGradientFill(knobGrad);
    g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    g.setColour(juce::Colour(0xff0a0b0d));
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.5f);

    juce::Path pointer;
    pointer.addRoundedRectangle(-1.4f, -radius + 3.0f, 2.8f, radius * 0.55f, 1.2f);
    pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(cx, cy));
    g.setColour(juce::Colour(0xffdfff6e));
    g.fillPath(pointer);
}

LTFAudioProEditor::LTFAudioProEditor(LTFAudioProProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setLookAndFeel(&ltfLook);
    setSize(1080, 620);

    for (int i = 0; i < static_cast<int>(ltf::kFactoryPresets.size()); ++i)
        presetBox.addItem(ltf::kFactoryPresets[static_cast<size_t>(i)].name, i + 1);
    presetBox.setSelectedId(processor.getCurrentProgram() + 1, juce::dontSendNotification);
    presetBox.onChange = [this] { processor.setCurrentProgram(presetBox.getSelectedId() - 1); };
    addAndMakeVisible(presetBox);

    addAndMakeVisible(bypassBtn);
    addAndMakeVisible(autoCarveBtn);
    bypassAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.getAPVTS(), "bypass", bypassBtn);
    autoCarveAtt = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(p.getAPVTS(), "autoCarve", autoCarveBtn);

    auto setupKnob = [&](juce::Slider& s) {
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 68, 16);
        addAndMakeVisible(s);
    };

    setupKnob(lowCutSlider); setupKnob(highCutSlider); setupKnob(tiltSlider); setupKnob(outputGainSlider);
    lcAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.getAPVTS(), "lowCutFreq", lowCutSlider);
    hcAtt   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.getAPVTS(), "highCutFreq", highCutSlider);
    tiltAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.getAPVTS(), "tilt", tiltSlider);
    outAtt  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.getAPVTS(), "outputGain", outputGainSlider);

    for (int i = 0; i < 8; ++i)
    {
        const auto pfx = "b" + juce::String(i + 1) + "_";
        setupKnob(freqSliders[i]);
        setupKnob(gainSliders[i]);
        setupKnob(qSliders[i]);
        fAtt[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.getAPVTS(), pfx + "freq", freqSliders[i]);
        gAtt[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.getAPVTS(), pfx + "gain", gainSliders[i]);
        qAtt[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.getAPVTS(), pfx + "q", qSliders[i]);
    }

    startTimerHz(30);
}

LTFAudioProEditor::~LTFAudioProEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

void LTFAudioProEditor::timerCallback()
{
    repaint(0, 56, getWidth(), 210);
}

void LTFAudioProEditor::paint(juce::Graphics& g)
{
    juce::ColourGradient bg(juce::Colour(0xff292d31), 0, 0, juce::Colour(0xff141618), 0, static_cast<float>(getHeight()), false);
    g.setGradientFill(bg);
    g.fillAll();

    g.setColour(juce::Colour(0xffc5f71c));
    g.setFont(juce::FontOptions(20.0f, juce::Font::bold));
    g.drawText("LTF AUDIO PRO", 20, 12, 260, 26, juce::Justification::centredLeft);

    g.setColour(juce::Colour(0xff9aa3ab));
    g.setFont(juce::FontOptions(11.0f));
    g.drawText("MASTER EQ // ANTI-CLASH PRESET SUITE", 20, 34, 300, 16, juce::Justification::centredLeft);

    // Analyzer frame
    const auto plot = juce::Rectangle<int>(20, 62, getWidth() - 40, 200);
    g.setColour(juce::Colour(0xff111315));
    g.fillRoundedRectangle(plot.toFloat(), 6.0f);
    g.setColour(juce::Colour(0xff2d3137));
    g.drawRoundedRectangle(plot.toFloat(), 6.0f, 1.0f);

    // Zero dB line
    g.setColour(juce::Colour(0xff3c4248));
    g.drawHorizontalLine(plot.getCentreY(), static_cast<float>(plot.getX() + 10), static_cast<float>(plot.getRight() - 10));

    // Composite lime curve readout
    juce::Path curve;
    for (int px = 0; px < plot.getWidth() - 20; px += 4)
    {
        const float norm = static_cast<float>(px) / static_cast<float>(plot.getWidth() - 20);
        const float hz = 20.0f * std::pow(1000.0f, norm);
        float sumDb = 0.0f;
        for (int i = 0; i < 8; ++i)
        {
            const float f0 = static_cast<float>(freqSliders[i].getValue());
            const float gn = static_cast<float>(gainSliders[i].getValue());
            const float q  = static_cast<float>(qSliders[i].getValue());
            const float oct = std::log2(hz / std::max(20.0f, f0));
            sumDb += gn * std::exp(-(oct * oct) * (q * 1.4f));
        }
        const float py = plot.getCentreY() - juce::jlimit(-15.0f, 15.0f, sumDb) * (plot.getHeight() * 0.44f / 15.0f);
        if (px == 0) curve.startNewSubPath(static_cast<float>(plot.getX() + 10 + px), py);
        else curve.lineTo(static_cast<float>(plot.getX() + 10 + px), py);
    }
    g.setColour(juce::Colour(0xffc5f71c));
    g.strokePath(curve, juce::PathStrokeType(2.2f));
}

void LTFAudioProEditor::resized()
{
    presetBox.setBounds(330, 16, 260, 28);
    bypassBtn.setBounds(610, 16, 95, 28);
    autoCarveBtn.setBounds(715, 16, 125, 28);

    lowCutSlider.setBounds(20, 290, 88, 92);
    highCutSlider.setBounds(getWidth() - 108, 290, 88, 92);
    tiltSlider.setBounds(getWidth() - 108, 396, 88, 92);
    outputGainSlider.setBounds(getWidth() - 108, 502, 88, 92);

    const int startX = 122;
    const int availW = getWidth() - 246;
    const int colW = availW / 8;
    for (int i = 0; i < 8; ++i)
    {
        const int x = startX + i * colW;
        freqSliders[i].setBounds(x, 290, colW - 6, 92);
        gainSliders[i].setBounds(x, 396, colW - 6, 92);
        qSliders[i].setBounds(x, 502, colW - 6, 92);
    }
}
