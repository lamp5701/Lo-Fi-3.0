#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

LoFiAudioProcessor::LoFiAudioProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout LoFiAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // NOISE
    params.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("noiseOn", 1), "Noise On", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("noiseLevel", 1), "Noise Level",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 25.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("noiseTone", 1), "Noise Tone",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 55.0f));

    // WOBBLE
    params.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("wobbleOn", 1), "Wobble On", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("wobbleSpeed", 1), "Wobble Speed",
        juce::NormalisableRange<float>(0.1f, 10.0f, 0.05f, 0.6f), 1.8f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("wobbleDepth", 1), "Wobble Depth",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 30.0f));

    // DISTORT
    params.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("distortOn", 1), "Distort On", false));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("distortType", 1), "Distort Type",
        juce::StringArray { "TAPE", "TUBE", "CRUSH", "CLIP" }, 0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("distortDrive", 1), "Distort Drive",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 35.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("distortTone", 1), "Distort Tone",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 65.0f));

    // DIGITAL
    params.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("digitalOn", 1), "Digital On", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("digitalBits", 1), "Digital Bits",
        juce::NormalisableRange<float>(4.0f, 24.0f, 0.5f), 12.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("digitalRate", 1), "Digital Rate",
        juce::NormalisableRange<float>(1000.0f, 44100.0f, 10.0f, 0.45f), 16000.0f));

    // SPACE
    params.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("spaceOn", 1), "Space On", false));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("spaceType", 1), "Space Type",
        juce::StringArray { "HALL", "PLATE", "SPRING", "ROOM" }, 0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("spaceDecay", 1), "Space Decay",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 45.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("spaceLevel", 1), "Space Level",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 30.0f));

    // MAGNETIC
    params.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("magneticOn", 1), "Magnetic On", false));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("magneticWear", 1), "Magnetic Wear",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 40.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("magneticWow", 1), "Magnetic Wow",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 25.0f));

    // FILTER
    params.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("filterOn", 1), "Filter On", false));
    params.push_back(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID("filterType", 1), "Filter Type",
        juce::StringArray { "LOW PASS", "HIGH PASS", "BAND PASS" }, 0));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("filterFreq", 1), "Filter Freq",
        juce::NormalisableRange<float>(60.0f, 18000.0f, 1.0f, 0.35f), 3800.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("filterReso", 1), "Filter Reso",
        juce::NormalisableRange<float>(0.5f, 8.0f, 0.05f, 0.7f), 1.4f));

    // MASTER
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("masterMix", 1), "Mix / Magnitude",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.5f), 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID("masterOut", 1), "Output",
        juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterBool>(juce::ParameterID("bypass", 1), "Bypass", false));

    return { params.begin(), params.end() };
}

void LoFiAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;

    for (auto& dl : delayLines)
        dl.assign(kDelayBufSize, 0.0f);
    delayWriteIdx = 0;
    wobblePhase = 0.0;
    magWowPhase = 0.0;
    heldSample = { 0.0f, 0.0f };
    sampleHoldPhase = 0.0;
    clipHoldCounter = 0;

    juce::dsp::ProcessSpec monoSpec;
    monoSpec.sampleRate = currentSampleRate;
    monoSpec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    monoSpec.numChannels = 1;

    for (size_t ch = 0; ch < 2; ++ch)
    {
        noiseToneFilters[ch].prepare(monoSpec);
        distortToneFilters[ch].prepare(monoSpec);
        magWearFilters[ch].prepare(monoSpec);
    }

    juce::dsp::ProcessSpec stereoSpec;
    stereoSpec.sampleRate = currentSampleRate;
    stereoSpec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    stereoSpec.numChannels = 2;

    spaceReverb.prepare(stereoSpec);
    loFiFilter.prepare(stereoSpec);
    reverbBuffer.setSize(2, juce::jmax(1, samplesPerBlock));
}

void LoFiAudioProcessor::releaseResources()
{
    for (auto& dl : delayLines)
        std::fill(dl.begin(), dl.end(), 0.0f);
    spaceReverb.reset();
    loFiFilter.reset();
}

bool LoFiAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& mainOut = layouts.getMainOutputChannelSet();
    if (mainOut != juce::AudioChannelSet::mono() && mainOut != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == mainOut;
}

float LoFiAudioProcessor::nextNoiseSample() noexcept
{
    rngState ^= rngState << 13;
    rngState ^= rngState >> 17;
    rngState ^= rngState << 5;
    return (static_cast<float>(rngState & 0xFFFFu) / 32768.0f) - 1.0f;
}

float LoFiAudioProcessor::readCubicDelay(int ch, double delaySamples) const noexcept
{
    const auto& buf = delayLines[static_cast<size_t>(ch)];
    const double clamped = juce::jlimit(1.0, static_cast<double>(kDelayBufSize - 4), delaySamples);
    double readPos = static_cast<double>(delayWriteIdx) - clamped;
    while (readPos < 0.0)
        readPos += static_cast<double>(kDelayBufSize);

    const int idx1 = static_cast<int>(readPos) % kDelayBufSize;
    const float frac = static_cast<float>(readPos - std::floor(readPos));

    const int idx0 = (idx1 - 1 + kDelayBufSize) % kDelayBufSize;
    const int idx2 = (idx1 + 1) % kDelayBufSize;
    const int idx3 = (idx1 + 2) % kDelayBufSize;

    const float y0 = buf[static_cast<size_t>(idx0)];
    const float y1 = buf[static_cast<size_t>(idx1)];
    const float y2 = buf[static_cast<size_t>(idx2)];
    const float y3 = buf[static_cast<size_t>(idx3)];

    const float c0 = y1;
    const float c1 = 0.5f * (y2 - y0);
    const float c2 = y0 - 2.5f * y1 + 2.0f * y2 - 0.5f * y3;
    const float c3 = 0.5f * (y3 - y0) + 1.5f * (y1 - y2);

    return ((c3 * frac + c2) * frac + c1) * frac + c0;
}

void LoFiAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int totalIn = getTotalNumInputChannels();
    const int totalOut = getTotalNumOutputChannels();
    for (int ch = totalIn; ch < totalOut; ++ch)
        buffer.clear(ch, 0, buffer.getNumSamples());

    const int numChannels = juce::jmin(2, totalOut);
    const int numSamples = buffer.getNumSamples();
    if (numChannels == 0 || numSamples == 0)
        return;

    const bool isBypassed = apvts.getRawParameterValue("bypass")->load() > 0.5f;
    if (isBypassed)
    {
        const float pL = buffer.getMagnitude(0, 0, numSamples);
        const float pR = numChannels > 1 ? buffer.getMagnitude(1, 0, numSamples) : pL;
        leftLevel.store(juce::jlimit(0.0f, 1.0f, pL), std::memory_order_relaxed);
        rightLevel.store(juce::jlimit(0.0f, 1.0f, pR), std::memory_order_relaxed);
        if (clipHoldCounter > 0) clipHoldCounter = juce::jmax(0, clipHoldCounter - numSamples);
        return;
    }

    const float magMix = apvts.getRawParameterValue("masterMix")->load() / 100.0f;
    const float outGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("masterOut")->load());

    const bool noiseOn = apvts.getRawParameterValue("noiseOn")->load() > 0.5f;
    const float noiseLvl = (apvts.getRawParameterValue("noiseLevel")->load() / 100.0f) * 0.045f * magMix;
    const float noiseTone = apvts.getRawParameterValue("noiseTone")->load() / 100.0f;

    const bool wobbleOn = apvts.getRawParameterValue("wobbleOn")->load() > 0.5f;
    const float wobbleSpeed = apvts.getRawParameterValue("wobbleSpeed")->load();
    const float wobbleDepth = (apvts.getRawParameterValue("wobbleDepth")->load() / 100.0f) * magMix;

    const bool distortOn = apvts.getRawParameterValue("distortOn")->load() > 0.5f;
    const int distortType = static_cast<int>(apvts.getRawParameterValue("distortType")->load());
    const float distortDrive = (apvts.getRawParameterValue("distortDrive")->load() / 100.0f) * magMix;
    const float distortTone = apvts.getRawParameterValue("distortTone")->load() / 100.0f;

    const bool digitalOn = apvts.getRawParameterValue("digitalOn")->load() > 0.5f;
    const float digitalBits = apvts.getRawParameterValue("digitalBits")->load();
    const float digitalRate = apvts.getRawParameterValue("digitalRate")->load();

    const bool spaceOn = apvts.getRawParameterValue("spaceOn")->load() > 0.5f;
    const int spaceType = static_cast<int>(apvts.getRawParameterValue("spaceType")->load());
    const float spaceDecay = apvts.getRawParameterValue("spaceDecay")->load() / 100.0f;
    const float spaceLevel = (apvts.getRawParameterValue("spaceLevel")->load() / 100.0f) * magMix;

    const bool magOn = apvts.getRawParameterValue("magneticOn")->load() > 0.5f;
    const float magWear = (apvts.getRawParameterValue("magneticWear")->load() / 100.0f) * magMix;
    const float magWow = (apvts.getRawParameterValue("magneticWow")->load() / 100.0f) * magMix;

    const bool filterOn = apvts.getRawParameterValue("filterOn")->load() > 0.5f;
    const int filterType = static_cast<int>(apvts.getRawParameterValue("filterType")->load());
    const float filterFreq = apvts.getRawParameterValue("filterFreq")->load();
    const float filterReso = apvts.getRawParameterValue("filterReso")->load();

    // Update filter coefficients
    if (noiseOn)
    {
        const float nCut = 900.0f + noiseTone * 11000.0f;
        auto nc = juce::dsp::IIR::Coefficients<float>::makeLowPass(currentSampleRate, nCut);
        for (int ch = 0; ch < numChannels; ++ch)
            noiseToneFilters[static_cast<size_t>(ch)].coefficients = nc;
    }

    if (distortOn)
    {
        const float dCut = 1800.0f + distortTone * 15000.0f;
        auto dc = juce::dsp::IIR::Coefficients<float>::makeLowPass(currentSampleRate, dCut);
        for (int ch = 0; ch < numChannels; ++ch)
            distortToneFilters[static_cast<size_t>(ch)].coefficients = dc;
    }

    if (magOn)
    {
        const float mCut = 18000.0f - magWear * 15000.0f;
        auto mc = juce::dsp::IIR::Coefficients<float>::makeLowPass(currentSampleRate, mCut);
        for (int ch = 0; ch < numChannels; ++ch)
            magWearFilters[static_cast<size_t>(ch)].coefficients = mc;
    }

    const bool useDelayMod = (wobbleOn && wobbleDepth > 0.001f) || (magOn && magWow > 0.001f);
    const double baseDelay = useDelayMod ? (0.015 * currentSampleRate) : 0.0;
    const double wobInc = juce::MathConstants<double>::twoPi * static_cast<double>(wobbleSpeed) / currentSampleRate;
    const double magInc = juce::MathConstants<double>::twoPi * 0.65 / currentSampleRate;
    const double wobDepthSmp = wobbleOn ? (static_cast<double>(wobbleDepth) * 0.007 * currentSampleRate) : 0.0;
    const double magDepthSmp = magOn ? (static_cast<double>(magWow) * 0.005 * currentSampleRate) : 0.0;

    const float quantLevels = std::pow(2.0f, juce::jlimit(4.0f, 24.0f, digitalBits) - 1.0f);
    const double rateStep = juce::jlimit(0.01, 1.0, static_cast<double>(digitalRate) / currentSampleRate);

    for (int n = 0; n < numSamples; ++n)
    {
        if (useDelayMod)
        {
            wobblePhase += wobInc;
            if (wobblePhase > juce::MathConstants<double>::twoPi) wobblePhase -= juce::MathConstants<double>::twoPi;
            magWowPhase += magInc;
            if (magWowPhase > juce::MathConstants<double>::twoPi) magWowPhase -= juce::MathConstants<double>::twoPi;
        }

        const double modDelayL = baseDelay
            + std::sin(wobblePhase) * wobDepthSmp
            + std::sin(magWowPhase) * magDepthSmp;
        const double modDelayR = baseDelay
            + std::sin(wobblePhase + 0.55) * wobDepthSmp
            + std::sin(magWowPhase + 0.35) * magDepthSmp;

        bool updateHold = false;
        if (digitalOn)
        {
            sampleHoldPhase += rateStep;
            if (sampleHoldPhase >= 1.0)
            {
                sampleHoldPhase -= 1.0;
                updateHold = true;
            }
        }

        const float rawNoise = noiseOn ? nextNoiseSample() : 0.0f;

        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* data = buffer.getWritePointer(ch);
            float s = data[n];

            // 1. Wobble + Magnetic Wow delay modulation
            delayLines[static_cast<size_t>(ch)][static_cast<size_t>(delayWriteIdx)] = s;
            if (useDelayMod)
                s = readCubicDelay(ch, ch == 0 ? modDelayL : modDelayR);

            // 2. Magnetic Wear
            if (magOn && magWear > 0.005f)
                s = magWearFilters[static_cast<size_t>(ch)].processSample(s);

            // 3. Distort (Tape, Tube, Crush, Clip)
            if (distortOn && distortDrive > 0.005f)
            {
                const float gain = 1.0f + distortDrive * 10.0f;
                float d = s * gain;
                if (distortType == 0) // Tape
                    d = std::tanh(d) / std::tanh(juce::jmax(0.6f, gain * 0.5f));
                else if (distortType == 1) // Tube (asymmetric)
                    d = std::tanh(d + 0.12f * d * d) / std::tanh(juce::jmax(0.6f, gain * 0.5f));
                else if (distortType == 2) // Crush
                    d = std::round(d * 8.0f) / 8.0f;
                else // Clip
                    d = juce::jlimit(-0.85f, 0.85f, d) / 0.85f;

                s = distortToneFilters[static_cast<size_t>(ch)].processSample(d);
            }

            // 4. Digital Bitcrusher & Sample-Rate Reducer
            if (digitalOn)
            {
                if (updateHold)
                {
                    float q = std::round(s * quantLevels) / quantLevels;
                    heldSample[static_cast<size_t>(ch)] = q;
                }
                s = s * (1.0f - magMix) + heldSample[static_cast<size_t>(ch)] * magMix;
            }

            // 5. Noise (vinyl hiss + subtle crackle)
            if (noiseOn && noiseLvl > 0.0001f)
            {
                float nSig = noiseToneFilters[static_cast<size_t>(ch)].processSample(rawNoise) * noiseLvl;
                s += nSig;
            }

            data[n] = s;
        }

        delayWriteIdx = (delayWriteIdx + 1) % kDelayBufSize;
    }

    // 6. Space Reverb
    if (spaceOn && spaceLevel > 0.005f)
    {
        juce::dsp::Reverb::Parameters rp;
        rp.roomSize = juce::jlimit(0.15f, 0.96f, 0.25f + spaceDecay * 0.68f + (spaceType == 0 ? 0.12f : 0.0f));
        rp.damping = spaceType == 1 ? 0.25f : (spaceType == 2 ? 0.65f : 0.45f);
        rp.width = spaceType == 2 ? 0.45f : 0.9f;
        rp.wetLevel = spaceLevel * 0.65f;
        rp.dryLevel = 1.0f;
        spaceReverb.setParameters(rp);

        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        spaceReverb.process(ctx);
    }

    // 7. Lo-Fi Filter
    if (filterOn)
    {
        if (filterType == 0)
            loFiFilter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
        else if (filterType == 1)
            loFiFilter.setType(juce::dsp::StateVariableTPTFilterType::highpass);
        else
            loFiFilter.setType(juce::dsp::StateVariableTPTFilterType::bandpass);

        loFiFilter.setCutoffFrequency(juce::jlimit(40.0f, static_cast<float>(currentSampleRate * 0.45), filterFreq));
        loFiFilter.setResonance(juce::jlimit(0.5f, 8.0f, filterReso));

        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> ctx(block);
        loFiFilter.process(ctx);
    }

    // Master Output Gain & Metering
    buffer.applyGain(outGain);

    float peakL = 0.0f;
    float peakR = 0.0f;
    for (int n = 0; n < numSamples; ++n)
    {
        auto* lPtr = buffer.getWritePointer(0);
        if (std::abs(lPtr[n]) >= 0.99f)
            clipHoldCounter = static_cast<int>(currentSampleRate * 0.8);
        lPtr[n] = juce::jlimit(-1.0f, 1.0f, lPtr[n]);
        peakL = juce::jmax(peakL, std::abs(lPtr[n]));

        if (numChannels > 1)
        {
            auto* rPtr = buffer.getWritePointer(1);
            if (std::abs(rPtr[n]) >= 0.99f)
                clipHoldCounter = static_cast<int>(currentSampleRate * 0.8);
            rPtr[n] = juce::jlimit(-1.0f, 1.0f, rPtr[n]);
            peakR = juce::jmax(peakR, std::abs(rPtr[n]));
        }
        else
        {
            peakR = peakL;
        }
    }

    if (clipHoldCounter > 0)
        clipHoldCounter = juce::jmax(0, clipHoldCounter - numSamples);

    leftLevel.store(juce::jlimit(0.0f, 1.0f, peakL), std::memory_order_relaxed);
    rightLevel.store(juce::jlimit(0.0f, 1.0f, peakR), std::memory_order_relaxed);
}

juce::File LoFiAudioProcessor::getPresetDirectory()
{
    auto docs = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
    auto dir = docs.getChildFile("M32 Producciones").getChildFile("Lo Fi").getChildFile("Presets");
    if (!dir.exists())
        dir.createDirectory();
    return dir;
}

bool LoFiAudioProcessor::savePresetToDisk(const juce::String& presetName) const
{
    auto cleanName = presetName.trim();
    if (cleanName.isEmpty())
        cleanName = "User Preset";

    auto file = getPresetDirectory().getChildFile(cleanName + ".xml");
    auto state = apvts.copyState();
    if (auto xml = state.createXml())
        return xml->writeTo(file);
    return false;
}

bool LoFiAudioProcessor::loadPresetFromDisk(const juce::String& presetName)
{
    auto file = getPresetDirectory().getChildFile(presetName + ".xml");
    if (!file.existsAsFile())
        return false;

    if (auto xml = juce::XmlDocument::parse(file))
    {
        if (xml->hasTagName(apvts.state.getType()))
        {
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
            return true;
        }
    }
    return false;
}

juce::StringArray LoFiAudioProcessor::getSavedUserPresetNames() const
{
    juce::StringArray names;
    for (const auto& f : getPresetDirectory().findChildFiles(juce::File::findFiles, false, "*.xml"))
        names.add(f.getFileNameWithoutExtension());
    names.sort(true);
    return names;
}

juce::AudioProcessorEditor* LoFiAudioProcessor::createEditor()
{
    return new LoFiAudioProcessorEditor(*this);
}

void LoFiAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void LoFiAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LoFiAudioProcessor();
}
