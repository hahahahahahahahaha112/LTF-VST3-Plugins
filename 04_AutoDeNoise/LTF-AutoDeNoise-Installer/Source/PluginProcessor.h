#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <atomic>
#include <array>

class LtfAudioProAutoDeNoiseProcessor : public juce::AudioProcessor
{
public:
    LtfAudioProAutoDeNoiseProcessor();
    ~LtfAudioProAutoDeNoiseProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "LTF AUDIO PRO - AUTO DE-NOISE"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 5; }
    int getCurrentProgram() override { return currentPresetIndex; }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts;

    void triggerLearn();
    void switchAbSlot(int slotIndex);

    // Lock-free telemetry for UI thread
    std::atomic<float> meterInputPeak { 0.0f };
    std::atomic<float> meterOutputPeak { 0.0f };
    std::atomic<float> meterNoiseFloorDb { -58.0f };
    std::atomic<float> meterSnrDb { 24.0f };
    std::atomic<bool> learningActive { false };
    std::atomic<bool> detectedHum { false };
    std::atomic<bool> detectedHiss { false };
    std::atomic<bool> detectedWind { false };

    static constexpr int scopeSize = 256;
    std::array<std::atomic<float>, scopeSize> dryScope {};
    std::array<std::atomic<float>, scopeSize> wetScope {};

private:
    using IIRFilter = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,
                                                     juce::dsp::IIR::Coefficients<float>>;

    IIRFilter windHighPass;
    IIRFilter notch50Hz;
    IIRFilter notch60Hz;
    IIRFilter hissHighShelf;
    IIRFilter tonalRestorePeak;
    IIRFilter transientBoostShelf;

    juce::AudioBuffer<float> dryCopy;
    double currentSampleRate = 44100.0;
    float envelopeFast = 0.0f;
    float envelopeNoiseFloor = 0.002f;
    float learnedFloor = 0.002f;
    int learnSamplesRemaining = 0;
    int scopeWriteIndex = 0;
    int currentPresetIndex = 0;
    int currentAbSlot = 0;
    juce::ValueTree abSlots[2];

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LtfAudioProAutoDeNoiseProcessor)
};
