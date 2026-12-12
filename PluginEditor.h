#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class LoFiLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider& slider) override;

    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
};

class LoFiAudioProcessorEditor : public juce::AudioProcessorEditor,
                                 private juce::Timer
{
public:
    explicit LoFiAudioProcessorEditor(LoFiAudioProcessor&);
    ~LoFiAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void refreshPresetList(const juce::String& selectName = {});
    void applyFactoryPreset(int presetId);
    void promptAndSavePreset();
    void drawFilterCurve(juce::Graphics& g, juce::Rectangle<float> bounds) const;
    void drawLedMeter(juce::Graphics& g, juce::Rectangle<float> bounds, float level) const;

    LoFiAudioProcessor& audioProcessor;
    LoFiLookAndFeel lofiLnf;
    juce::Image bgPlate;

    float smoothedL = 0.0f;
    float smoothedR = 0.0f;

    // 7 Module Power Buttons + Bypass
    juce::ToggleButton noiseOnBtn, wobbleOnBtn, distortOnBtn, digitalOnBtn;
    juce::ToggleButton spaceOnBtn, magneticOnBtn, filterOnBtn, bypassBtn;

    // 16 Rotary Knobs
    juce::Slider noiseLevelSlider, noiseToneSlider;
    juce::Slider wobbleSpeedSlider, wobbleDepthSlider;
    juce::Slider distortDriveSlider, distortToneSlider;
    juce::Slider digitalBitsSlider, digitalRateSlider;
    juce::Slider spaceDecaySlider, spaceLevelSlider;
    juce::Slider magWearSlider, magWowSlider;
    juce::Slider filterFreqSlider, filterResoSlider;
    juce::Slider masterMixSlider, masterOutSlider;

    // Dropdowns & Top Bar
    juce::ComboBox presetBox, distortTypeBox, spaceTypeBox, filterTypeBox;
    juce::TextButton initBtn, saveBtn;

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<ButtonAtt> noiseOnAtt, wobbleOnAtt, distortOnAtt, digitalOnAtt;
    std::unique_ptr<ButtonAtt> spaceOnAtt, magneticOnAtt, filterOnAtt, bypassAtt;

    std::unique_ptr<SliderAtt> noiseLevelAtt, noiseToneAtt;
    std::unique_ptr<SliderAtt> wobbleSpeedAtt, wobbleDepthAtt;
    std::unique_ptr<SliderAtt> distortDriveAtt, distortToneAtt;
    std::unique_ptr<SliderAtt> digitalBitsAtt, digitalRateAtt;
    std::unique_ptr<SliderAtt> spaceDecayAtt, spaceLevelAtt;
    std::unique_ptr<SliderAtt> magWearAtt, magWowAtt;
    std::unique_ptr<SliderAtt> filterFreqAtt, filterResoAtt;
    std::unique_ptr<SliderAtt> masterMixAtt, masterOutAtt;

    std::unique_ptr<ComboAtt> distortTypeAtt, spaceTypeAtt, filterTypeAtt;

    static constexpr int kNumFactoryPresets = 6;
    juce::StringArray userPresetNames;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LoFiAudioProcessorEditor)
};
