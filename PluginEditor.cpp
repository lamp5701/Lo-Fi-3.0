#include "PluginEditor.h"
#include "BinaryData.h"
#include <cmath>

void LoFiLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                       float sliderPos, float rotaryStartAngle,
                                       float rotaryEndAngle, juce::Slider&)
{
    const float radius = static_cast<float>(juce::jmin(width, height)) * 0.45f;
    const float cx = static_cast<float>(x) + static_cast<float>(width) * 0.5f;
    const float cy = static_cast<float>(y) + static_cast<float>(height) * 0.5f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    g.setColour(juce::Colours::black.withAlpha(0.75f));
    g.fillEllipse(cx - radius + 1.5f, cy - radius + 2.5f, radius * 2.0f, radius * 2.0f);

    juce::ColourGradient skirtGrad(juce::Colour(0xFF2E2E33), cx - radius, cy - radius,
                                   juce::Colour(0xFF0A0A0C), cx + radius, cy + radius, false);
    g.setGradientFill(skirtGrad);
    g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    g.setColour(juce::Colour(0xFF45454C));
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.0f);

    const float capR = radius * 0.65f;
    juce::ColourGradient goldGrad(juce::Colour(0xFFF6DE9C), cx - capR, cy - capR,
                                  juce::Colour(0xFF8A6520), cx + capR, cy + capR, false);
    g.setGradientFill(goldGrad);
    g.fillEllipse(cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);
    g.setColour(juce::Colour(0xFFD7B264));
    g.drawEllipse(cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 0.9f);

    const float pLen = capR * 0.88f;
    g.setColour(juce::Colour(0xFF17120A));
    g.drawLine(cx + std::sin(angle) * (capR * 0.12f), cy - std::cos(angle) * (capR * 0.12f),
               cx + std::sin(angle) * pLen, cy - std::cos(angle) * pLen, 2.2f);
}

void LoFiLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                       bool isHover, bool)
{
    const auto bounds = button.getLocalBounds().toFloat();
    const bool on = button.getToggleState();
    const auto id = button.getComponentID();

    if (id == "bypass")
    {
        if (on)
        {
            g.setColour(juce::Colour(0xFFB91C1C).withAlpha(0.82f));
            g.fillRoundedRectangle(bounds, 4.0f);
            g.setColour(juce::Colours::white);
            g.setFont(juce::Font(juce::FontOptions(10.5f).withStyle("Bold")));
            g.drawText("BYPASSED", bounds, juce::Justification::centred);
        }
        else if (isHover)
        {
            g.setColour(juce::Colours::white.withAlpha(0.12f));
            g.fillRoundedRectangle(bounds, 4.0f);
        }
        return;
    }

    // Module power switch pill
    if (on)
    {
        g.setColour(juce::Colour(0xFFFFB74D).withAlpha(0.28f));
        g.fillRoundedRectangle(bounds.expanded(2.0f), 5.0f);
        juce::ColourGradient glow(juce::Colour(0xFFFFDF8E), bounds.getX(), bounds.getY(),
                                  juce::Colour(0xFFD9821E), bounds.getX(), bounds.getBottom(), false);
        g.setGradientFill(glow);
        g.fillRoundedRectangle(bounds.reduced(1.0f), 4.0f);
        g.setColour(juce::Colour(0xFFFFF3C4));
        g.drawRoundedRectangle(bounds.reduced(1.0f), 4.0f, 1.0f);
    }
    else
    {
        g.setColour(juce::Colour(0xFF1A1917));
        g.fillRoundedRectangle(bounds.reduced(1.0f), 4.0f);
        g.setColour(juce::Colour(0xFF4B4230));
        g.drawRoundedRectangle(bounds.reduced(1.0f), 4.0f, 1.0f);
        if (isHover)
        {
            g.setColour(juce::Colours::white.withAlpha(0.08f));
            g.fillRoundedRectangle(bounds.reduced(1.0f), 4.0f);
        }
    }
}

LoFiAudioProcessorEditor::LoFiAudioProcessorEditor(LoFiAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    bgPlate = juce::ImageCache::getFromMemory(BinaryData::bg_plate_png, BinaryData::bg_plate_pngSize);

    auto setupKnob = [this](juce::Slider& s)
    {
        s.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        s.setLookAndFeel(&lofiLnf);
        addAndMakeVisible(s);
    };

    for (auto* s : { &noiseLevelSlider, &noiseToneSlider,
                     &wobbleSpeedSlider, &wobbleDepthSlider,
                     &distortDriveSlider, &distortToneSlider,
                     &digitalBitsSlider, &digitalRateSlider,
                     &spaceDecaySlider, &spaceLevelSlider,
                     &magWearSlider, &magWowSlider,
                     &filterFreqSlider, &filterResoSlider,
                     &masterMixSlider, &masterOutSlider })
        setupKnob(*s);

    for (auto* b : { &noiseOnBtn, &wobbleOnBtn, &distortOnBtn, &digitalOnBtn,
                     &spaceOnBtn, &magneticOnBtn, &filterOnBtn })
    {
        b->setComponentID("module");
        b->setLookAndFeel(&lofiLnf);
        addAndMakeVisible(b);
    }

    bypassBtn.setComponentID("bypass");
    bypassBtn.setLookAndFeel(&lofiLnf);
    addAndMakeVisible(bypassBtn);

    initBtn.setButtonText("INIT");
    saveBtn.setButtonText("SAVE");
    for (auto* tb : { &initBtn, &saveBtn })
    {
        tb->setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
        tb->setColour(juce::TextButton::textColourOffId, juce::Colours::transparentBlack);
        addAndMakeVisible(tb);
    }

    initBtn.onClick = [this]
    {
        applyFactoryPreset(1);
        presetBox.setSelectedId(1, juce::dontSendNotification);
    };
    saveBtn.onClick = [this] { promptAndSavePreset(); };

    auto styleBox = [this](juce::ComboBox& box)
    {
        box.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF161618));
        box.setColour(juce::ComboBox::textColourId, juce::Colour(0xFFE5C376));
        box.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xFF5A4B2C));
        addAndMakeVisible(box);
    };

    distortTypeBox.addItem("TAPE", 1);
    distortTypeBox.addItem("TUBE", 2);
    distortTypeBox.addItem("CRUSH", 3);
    distortTypeBox.addItem("CLIP", 4);
    styleBox(distortTypeBox);

    spaceTypeBox.addItem("HALL", 1);
    spaceTypeBox.addItem("PLATE", 2);
    spaceTypeBox.addItem("SPRING", 3);
    spaceTypeBox.addItem("ROOM", 4);
    styleBox(spaceTypeBox);

    filterTypeBox.addItem("LOW PASS", 1);
    filterTypeBox.addItem("HIGH PASS", 2);
    filterTypeBox.addItem("BAND PASS", 3);
    styleBox(filterTypeBox);

    styleBox(presetBox);
    refreshPresetList();
    presetBox.setSelectedId(1, juce::dontSendNotification);
    presetBox.onChange = [this]
    {
        const int id = presetBox.getSelectedId();
        if (id >= 1 && id <= kNumFactoryPresets)
        {
            applyFactoryPreset(id);
        }
        else if (id > kNumFactoryPresets)
        {
            const int idx = id - kNumFactoryPresets - 1;
            if (idx >= 0 && idx < userPresetNames.size())
                audioProcessor.loadPresetFromDisk(userPresetNames[idx]);
        }
    };

    noiseOnAtt    = std::make_unique<ButtonAtt>(audioProcessor.apvts, "noiseOn", noiseOnBtn);
    wobbleOnAtt   = std::make_unique<ButtonAtt>(audioProcessor.apvts, "wobbleOn", wobbleOnBtn);
    distortOnAtt  = std::make_unique<ButtonAtt>(audioProcessor.apvts, "distortOn", distortOnBtn);
    digitalOnAtt  = std::make_unique<ButtonAtt>(audioProcessor.apvts, "digitalOn", digitalOnBtn);
    spaceOnAtt    = std::make_unique<ButtonAtt>(audioProcessor.apvts, "spaceOn", spaceOnBtn);
    magneticOnAtt = std::make_unique<ButtonAtt>(audioProcessor.apvts, "magneticOn", magneticOnBtn);
    filterOnAtt   = std::make_unique<ButtonAtt>(audioProcessor.apvts, "filterOn", filterOnBtn);
    bypassAtt     = std::make_unique<ButtonAtt>(audioProcessor.apvts, "bypass", bypassBtn);

    noiseLevelAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "noiseLevel", noiseLevelSlider);
    noiseToneAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "noiseTone", noiseToneSlider);
    wobbleSpeedAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "wobbleSpeed", wobbleSpeedSlider);
    wobbleDepthAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "wobbleDepth", wobbleDepthSlider);
    distortDriveAtt = std::make_unique<SliderAtt>(audioProcessor.apvts, "distortDrive", distortDriveSlider);
    distortToneAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "distortTone", distortToneSlider);
    digitalBitsAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "digitalBits", digitalBitsSlider);
    digitalRateAtt  = std::make_unique<SliderAtt>(audioProcessor.apvts, "digitalRate", digitalRateSlider);
    spaceDecayAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "spaceDecay", spaceDecaySlider);
    spaceLevelAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "spaceLevel", spaceLevelSlider);
    magWearAtt      = std::make_unique<SliderAtt>(audioProcessor.apvts, "magneticWear", magWearSlider);
    magWowAtt       = std::make_unique<SliderAtt>(audioProcessor.apvts, "magneticWow", magWowSlider);
    filterFreqAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "filterFreq", filterFreqSlider);
    filterResoAtt   = std::make_unique<SliderAtt>(audioProcessor.apvts, "filterReso", filterResoSlider);
    masterMixAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "masterMix", masterMixSlider);
    masterOutAtt    = std::make_unique<SliderAtt>(audioProcessor.apvts, "masterOut", masterOutSlider);

    distortTypeAtt = std::make_unique<ComboAtt>(audioProcessor.apvts, "distortType", distortTypeBox);
    spaceTypeAtt   = std::make_unique<ComboAtt>(audioProcessor.apvts, "spaceType", spaceTypeBox);
    filterTypeAtt  = std::make_unique<ComboAtt>(audioProcessor.apvts, "filterType", filterTypeBox);

    setSize(1024, 576);
    startTimerHz(45);
}

LoFiAudioProcessorEditor::~LoFiAudioProcessorEditor()
{
    for (auto* s : { &noiseLevelSlider, &noiseToneSlider,
                     &wobbleSpeedSlider, &wobbleDepthSlider,
                     &distortDriveSlider, &distortToneSlider,
                     &digitalBitsSlider, &digitalRateSlider,
                     &spaceDecaySlider, &spaceLevelSlider,
                     &magWearSlider, &magWowSlider,
                     &filterFreqSlider, &filterResoSlider,
                     &masterMixSlider, &masterOutSlider })
        s->setLookAndFeel(nullptr);

    for (auto* b : { &noiseOnBtn, &wobbleOnBtn, &distortOnBtn, &digitalOnBtn,
                     &spaceOnBtn, &magneticOnBtn, &filterOnBtn, &bypassBtn })
        b->setLookAndFeel(nullptr);
}

void LoFiAudioProcessorEditor::refreshPresetList(const juce::String& selectName)
{
    presetBox.clear(juce::dontSendNotification);
    presetBox.addItem("Default", 1);
    presetBox.addItem("Warm Cassette", 2);
    presetBox.addItem("Dusty Vinyl", 3);
    presetBox.addItem("8-Bit Crunch", 4);
    presetBox.addItem("Dreamy Hall", 5);
    presetBox.addItem("Radio Telephone", 6);

    userPresetNames = audioProcessor.getSavedUserPresetNames();
    int selectedId = 0;
    for (int i = 0; i < userPresetNames.size(); ++i)
    {
        const int id = kNumFactoryPresets + 1 + i;
        presetBox.addItem("User: " + userPresetNames[i], id);
        if (selectName.isNotEmpty() && userPresetNames[i] == selectName)
            selectedId = id;
    }

    if (selectedId > 0)
        presetBox.setSelectedId(selectedId, juce::dontSendNotification);
}

void LoFiAudioProcessorEditor::promptAndSavePreset()
{
    auto* dialog = new juce::AlertWindow("Save Lo Fi Preset",
                                         "Enter a name for your preset (saved in Documents\\M32 Producciones\\Lo Fi\\Presets):",
                                         juce::MessageBoxIconType::NoIcon);
    dialog->addTextEditor("presetName", "My LoFi Preset", "Preset Name:");
    dialog->addButton("Save", 1, juce::KeyPress(juce::KeyPress::returnKey));
    dialog->addButton("Cancel", 0, juce::KeyPress(juce::KeyPress::escapeKey));

    dialog->enterModalState(true, juce::ModalCallbackFunction::create([this, dialog](int result)
    {
        if (result == 1)
        {
            const auto name = dialog->getTextEditorContents("presetName").trim();
            if (name.isNotEmpty() && audioProcessor.savePresetToDisk(name))
                refreshPresetList(name);
        }
        delete dialog;
    }), false);
}

void LoFiAudioProcessorEditor::applyFactoryPreset(int presetId)
{
    auto setParam = [this](const char* id, float val)
    {
        if (auto* p = audioProcessor.apvts.getParameter(id))
            p->setValueNotifyingHost(p->convertTo0to1(val));
    };

    // Reset all modules OFF first
    for (const char* m : { "noiseOn", "wobbleOn", "distortOn", "digitalOn", "spaceOn", "magneticOn", "filterOn" })
        setParam(m, 0.0f);
    setParam("masterMix", 100.0f);
    setParam("masterOut", 0.0f);

    if (presetId == 2) // Warm Cassette
    {
        setParam("noiseOn", 1.0f); setParam("noiseLevel", 18.0f); setParam("noiseTone", 45.0f);
        setParam("wobbleOn", 1.0f); setParam("wobbleSpeed", 1.2f); setParam("wobbleDepth", 28.0f);
        setParam("distortOn", 1.0f); setParam("distortType", 0.0f); setParam("distortDrive", 30.0f); setParam("distortTone", 55.0f);
        setParam("magneticOn", 1.0f); setParam("magneticWear", 48.0f); setParam("magneticWow", 32.0f);
        setParam("filterOn", 1.0f); setParam("filterType", 0.0f); setParam("filterFreq", 6200.0f); setParam("filterReso", 1.1f);
    }
    else if (presetId == 3) // Dusty Vinyl
    {
        setParam("noiseOn", 1.0f); setParam("noiseLevel", 38.0f); setParam("noiseTone", 65.0f);
        setParam("wobbleOn", 1.0f); setParam("wobbleSpeed", 0.65f); setParam("wobbleDepth", 22.0f);
        setParam("magneticOn", 1.0f); setParam("magneticWear", 35.0f); setParam("magneticWow", 18.0f);
        setParam("filterOn", 1.0f); setParam("filterType", 0.0f); setParam("filterFreq", 4800.0f); setParam("filterReso", 1.4f);
    }
    else if (presetId == 4) // 8-Bit Crunch
    {
        setParam("digitalOn", 1.0f); setParam("digitalBits", 8.0f); setParam("digitalRate", 11025.0f);
        setParam("distortOn", 1.0f); setParam("distortType", 2.0f); setParam("distortDrive", 42.0f); setParam("distortTone", 70.0f);
        setParam("filterOn", 1.0f); setParam("filterType", 0.0f); setParam("filterFreq", 7200.0f); setParam("filterReso", 1.8f);
    }
    else if (presetId == 5) // Dreamy Hall
    {
        setParam("wobbleOn", 1.0f); setParam("wobbleSpeed", 0.9f); setParam("wobbleDepth", 34.0f);
        setParam("spaceOn", 1.0f); setParam("spaceType", 0.0f); setParam("spaceDecay", 68.0f); setParam("spaceLevel", 48.0f);
        setParam("magneticOn", 1.0f); setParam("magneticWear", 40.0f); setParam("magneticWow", 24.0f);
        setParam("filterOn", 1.0f); setParam("filterType", 0.0f); setParam("filterFreq", 5200.0f); setParam("filterReso", 1.2f);
    }
    else if (presetId == 6) // Radio Telephone
    {
        setParam("noiseOn", 1.0f); setParam("noiseLevel", 22.0f); setParam("noiseTone", 78.0f);
        setParam("distortOn", 1.0f); setParam("distortType", 3.0f); setParam("distortDrive", 55.0f); setParam("distortTone", 50.0f);
        setParam("filterOn", 1.0f); setParam("filterType", 2.0f); setParam("filterFreq", 1450.0f); setParam("filterReso", 2.6f);
    }
}

void LoFiAudioProcessorEditor::timerCallback()
{
    smoothedL += (audioProcessor.getLeftLevel() - smoothedL) * 0.35f;
    smoothedR += (audioProcessor.getRightLevel() - smoothedR) * 0.35f;
    repaint();
}

void LoFiAudioProcessorEditor::drawFilterCurve(juce::Graphics& g, juce::Rectangle<float> bounds) const
{
    const bool active = audioProcessor.apvts.getRawParameterValue("filterOn")->load() > 0.5f;
    const int type = static_cast<int>(audioProcessor.apvts.getRawParameterValue("filterType")->load());
    const float freq = audioProcessor.apvts.getRawParameterValue("filterFreq")->load();
    const float reso = audioProcessor.apvts.getRawParameterValue("filterReso")->load();

    const float normFreq = juce::jlimit(0.05f, 0.95f,
        std::log10(freq / 60.0f) / std::log10(18000.0f / 60.0f));

    juce::Path p;
    const int steps = 64;
    for (int i = 0; i <= steps; ++i)
    {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        const float ratio = std::pow(2.0f, (t - normFreq) * 6.0f);
        float mag = 1.0f;

        if (type == 0) // Low Pass
            mag = 1.0f / std::sqrt(std::pow(1.0f - ratio * ratio, 2.0f) + std::pow(ratio / reso, 2.0f));
        else if (type == 1) // High Pass
            mag = (ratio * ratio) / std::sqrt(std::pow(1.0f - ratio * ratio, 2.0f) + std::pow(ratio / reso, 2.0f));
        else // Band Pass
            mag = (ratio / reso) / std::sqrt(std::pow(1.0f - ratio * ratio, 2.0f) + std::pow(ratio / reso, 2.0f));

        const float yNorm = juce::jlimit(0.05f, 0.95f, 0.35f + 0.45f * std::log10(juce::jlimit(0.05f, 4.0f, mag)));
        const float px = bounds.getX() + 4.0f + t * (bounds.getWidth() - 8.0f);
        const float py = bounds.getBottom() - 4.0f - yNorm * (bounds.getHeight() - 8.0f);

        if (i == 0) p.startNewSubPath(px, py);
        else p.lineTo(px, py);
    }

    g.setColour(active ? juce::Colour(0xFFF5A623) : juce::Colour(0xFF7A6338));
    g.strokePath(p, juce::PathStrokeType(active ? 2.0f : 1.2f));
}

void LoFiAudioProcessorEditor::drawLedMeter(juce::Graphics& g, juce::Rectangle<float> bounds, float level) const
{
    constexpr int segs = 26;
    const float sw = bounds.getWidth() / static_cast<float>(segs);
    const int lit = static_cast<int>(std::round(juce::jlimit(0.0f, 1.0f, level * 1.35f) * segs));

    for (int i = 0; i < segs; ++i)
    {
        auto r = juce::Rectangle<float>(bounds.getX() + static_cast<float>(i) * sw + 1.0f,
                                        bounds.getY(), sw - 2.0f, bounds.getHeight());
        if (i < lit)
        {
            if (i >= 22) g.setColour(juce::Colour(0xFFEF4444));
            else if (i >= 16) g.setColour(juce::Colour(0xFFF59E0B));
            else g.setColour(juce::Colour(0xFF4ADE80));
        }
        else
        {
            g.setColour(juce::Colour(0xFF1E221D));
        }
        g.fillRoundedRectangle(r, 1.0f);
    }
}

void LoFiAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF0E0E10));
    if (bgPlate.isValid())
        g.drawImage(bgPlate, getLocalBounds().toFloat());

    drawFilterCurve(g, { 552.0f, 391.0f, 150.0f, 58.0f });
    drawLedMeter(g, { 764.0f, 469.0f, 198.0f, 10.0f }, smoothedL);
    drawLedMeter(g, { 764.0f, 487.0f, 198.0f, 10.0f }, smoothedR);

    // Clip LED indicator
    const bool clip = audioProcessor.isClipActive();
    g.setColour(clip ? juce::Colour(0xFFFF3B1F) : juce::Colour(0xFFF59E0B).withAlpha(0.7f));
    g.fillEllipse(749.0f, 521.0f, 12.0f, 12.0f);

    // Live value readouts below knobs
    auto drawVal = [&g](float cx, float y, const juce::String& txt)
    {
        const juce::Rectangle<float> r(cx - 26.0f, y, 52.0f, 12.0f);
        g.setColour(juce::Colour(0xFF141416).withAlpha(0.88f));
        g.fillRoundedRectangle(r, 2.0f);
        g.setColour(juce::Colour(0xFFE5C376));
        g.setFont(juce::Font(juce::FontOptions(9.5f)));
        g.drawText(txt, r, juce::Justification::centred);
    };

    auto get = [this](const char* id) { return audioProcessor.apvts.getRawParameterValue(id)->load(); };

    drawVal(120.0f, 286.0f, juce::String(static_cast<int>(std::round(get("noiseLevel")))) + "%");
    drawVal(216.0f, 286.0f, juce::String(static_cast<int>(std::round(get("noiseTone")))) + "%");
    drawVal(350.0f, 286.0f, juce::String(get("wobbleSpeed"), 1) + " Hz");
    drawVal(445.0f, 286.0f, juce::String(static_cast<int>(std::round(get("wobbleDepth")))) + "%");
    drawVal(574.0f, 286.0f, juce::String(static_cast<int>(std::round(get("distortDrive")))) + "%");
    drawVal(669.0f, 286.0f, juce::String(static_cast<int>(std::round(get("distortTone")))) + "%");
    drawVal(801.0f, 286.0f, juce::String(get("digitalBits"), 1) + " bit");
    drawVal(898.0f, 286.0f, juce::String(get("digitalRate") / 1000.0f, 1) + " kHz");

    drawVal(120.0f, 483.0f, juce::String(static_cast<int>(std::round(get("spaceDecay")))) + "%");
    drawVal(215.0f, 483.0f, juce::String(static_cast<int>(std::round(get("spaceLevel")))) + "%");
    drawVal(350.0f, 483.0f, juce::String(static_cast<int>(std::round(get("magneticWear")))) + "%");
    drawVal(446.0f, 483.0f, juce::String(static_cast<int>(std::round(get("magneticWow")))) + "%");

    const float freq = get("filterFreq");
    drawVal(585.0f, 529.0f, freq >= 1000.0f ? (juce::String(freq / 1000.0f, 1) + " kHz")
                                            : (juce::String(static_cast<int>(std::round(freq))) + " Hz"));
    drawVal(665.0f, 529.0f, juce::String(get("filterReso"), 1));

    drawVal(804.0f, 449.0f, juce::String(static_cast<int>(std::round(get("masterMix")))) + "%");
    drawVal(913.0f, 449.0f, juce::String(get("masterOut"), 1) + " dB");
}

void LoFiAudioProcessorEditor::resized()
{
    presetBox.setBounds(578, 43, 210, 28);
    initBtn.setBounds(805, 43, 48, 28);
    saveBtn.setBounds(862, 43, 48, 28);
    bypassBtn.setBounds(922, 43, 64, 28);

    noiseOnBtn.setBounds(78, 129, 34, 21);
    wobbleOnBtn.setBounds(304, 129, 34, 21);
    distortOnBtn.setBounds(531, 129, 34, 21);
    digitalOnBtn.setBounds(759, 129, 34, 21);
    spaceOnBtn.setBounds(78, 326, 34, 21);
    magneticOnBtn.setBounds(304, 326, 34, 21);
    filterOnBtn.setBounds(531, 326, 34, 21);

    distortTypeBox.setBounds(612, 160, 58, 20);
    spaceTypeBox.setBounds(160, 358, 56, 20);
    filterTypeBox.setBounds(614, 358, 76, 20);

    // 16 Rotary Knobs (verified centered coordinates)
    noiseLevelSlider.setBounds(120 - 22, 233 - 22, 44, 44);
    noiseToneSlider.setBounds(216 - 22, 233 - 22, 44, 44);
    wobbleSpeedSlider.setBounds(350 - 22, 233 - 22, 44, 44);
    wobbleDepthSlider.setBounds(445 - 22, 233 - 22, 44, 44);
    distortDriveSlider.setBounds(574 - 22, 233 - 22, 44, 44);
    distortToneSlider.setBounds(669 - 22, 233 - 22, 44, 44);
    digitalBitsSlider.setBounds(801 - 22, 233 - 22, 44, 44);
    digitalRateSlider.setBounds(898 - 22, 233 - 22, 44, 44);

    spaceDecaySlider.setBounds(120 - 22, 431 - 22, 44, 44);
    spaceLevelSlider.setBounds(215 - 22, 431 - 22, 44, 44);
    magWearSlider.setBounds(350 - 22, 432 - 22, 44, 44);
    magWowSlider.setBounds(446 - 22, 432 - 22, 44, 44);

    filterFreqSlider.setBounds(585 - 14, 497 - 14, 28, 28);
    filterResoSlider.setBounds(665 - 14, 497 - 14, 28, 28);

    masterMixSlider.setBounds(804 - 29, 397 - 29, 58, 58);
    masterOutSlider.setBounds(913 - 22, 398 - 22, 44, 44);
}
