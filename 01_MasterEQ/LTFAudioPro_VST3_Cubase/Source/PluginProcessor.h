#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>
#include "AntiClashEngine.h"
#include "Presets.h"

class LTFAudioProProcessor final : public juce::AudioProcessor
{
public:
    LTFAudioProProcessor();
    ~LTFAudioProProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return static_cast<int>(ltf::kFactoryPresets.size()); }
    int getCurrentProgram() override { return currentPresetIndex; }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() noexcept { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    std::atomic<float> inputPeakDb  { -60.0f };
    std::atomic<float> outputPeakDb { -60.0f };
    std::atomic<float> maskingDb    { 0.0f };

private:
    using StereoFilter = juce::dsp::ProcessorDuplicator<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Coefficients<float>>;

    void updateFilters();
    void applyPresetToAPVTS(int index);

    juce::AudioProcessorValueTreeState apvts;
    StereoFilter lowCut;
    StereoFilter highCut;
    StereoFilter tiltLow;
    StereoFilter tiltHigh;
    std::array<StereoFilter, 8> bands;

    double currentSampleRate = 48000.0;
    int currentPresetIndex = 4; // GTR - Fuzz Heavy
    float envFollower = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LTFAudioProProcessor)
};
