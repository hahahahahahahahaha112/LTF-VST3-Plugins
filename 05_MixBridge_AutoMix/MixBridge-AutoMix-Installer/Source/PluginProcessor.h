#pragma once
#include <JuceHeader.h>
#include <atomic>
#include "AutoMixPresets.h"

class MixBridgeAudioProcessor : public juce::AudioProcessor
{
public:
    MixBridgeAudioProcessor();
    ~MixBridgeAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    void runAutoMixAnalysis (int genreIndex);
    float getMeasuredRmsDb() const noexcept { return measuredRmsDb.load(); }
    float getMeasuredPeakDb() const noexcept { return measuredPeakDb.load(); }

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    using Filter = juce::dsp::IIR::Filter<float>;
    using Coeffs = juce::dsp::IIR::Coefficients<float>;

    juce::dsp::ProcessorDuplicator<Filter, Coeffs> hpfFilter, lowShelf, lowMidBell, midBell, presenceBell, airShelf;
    Filter sideMonoHpf;
    juce::dsp::Compressor<float> compressor;
    juce::dsp::Limiter<float> limiter;
    juce::dsp::Gain<float> inputGain, compMakeup, limiterDrive;

    double currentSampleRate = 48000.0;
    std::atomic<float> measuredRmsDb { -60.0f };
    std::atomic<float> measuredPeakDb { -60.0f };

    // Running acoustic accumulators for real-time Auto-Mix analysis
    std::atomic<double> accSumSq { 0.0 };
    std::atomic<float> accPeak { 0.0f };
    std::atomic<int> accSamples { 0 };

    void updateDspCoefficients();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MixBridgeAudioProcessor)
};
