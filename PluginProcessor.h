#pragma once

#include <JuceHeader.h>
#include <array>
#include <atomic>
#include <vector>

class LoFiAudioProcessor : public juce::AudioProcessor
{
public:
    LoFiAudioProcessor();
    ~LoFiAudioProcessor() override = default;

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
    double getTailLengthSeconds() const override { return 1.5; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts;

    // Persistent preset management on disk
    static juce::File getPresetDirectory();
    bool savePresetToDisk(const juce::String& presetName) const;
    bool loadPresetFromDisk(const juce::String& presetName);
    juce::StringArray getSavedUserPresetNames() const;

    // Metering for UI
    float getLeftLevel() const noexcept { return leftLevel.load(std::memory_order_relaxed); }
    float getRightLevel() const noexcept { return rightLevel.load(std::memory_order_relaxed); }
    bool isClipActive() const noexcept { return clipHoldCounter > 0; }

private:
    double currentSampleRate = 44100.0;

    // Wobble / Magnetic delay buffer (stereo)
    static constexpr int kDelayBufSize = 8192;
    std::array<std::vector<float>, 2> delayLines;
    int delayWriteIdx = 0;
    double wobblePhase = 0.0;
    double magWowPhase = 0.0;

    // Noise generator + tone filter
    uint32_t rngState = 0x9E3779B9u;
    float nextNoiseSample() noexcept;
    std::array<juce::dsp::IIR::Filter<float>, 2> noiseToneFilters;

    // Distort tone filter
    std::array<juce::dsp::IIR::Filter<float>, 2> distortToneFilters;

    // Digital sample-and-hold state
    std::array<float, 2> heldSample { 0.0f, 0.0f };
    double sampleHoldPhase = 0.0;

    // Magnetic wear low-pass
    std::array<juce::dsp::IIR::Filter<float>, 2> magWearFilters;

    // Space reverb
    juce::dsp::Reverb spaceReverb;
    juce::AudioBuffer<float> reverbBuffer;

    // Lo-Fi Filter (StateVariableTPTFilter)
    juce::dsp::StateVariableTPTFilter<float> loFiFilter;

    // Metering
    std::atomic<float> leftLevel { 0.0f };
    std::atomic<float> rightLevel { 0.0f };
    int clipHoldCounter = 0;

    float readCubicDelay(int ch, double delaySamples) const noexcept;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LoFiAudioProcessor)
};
