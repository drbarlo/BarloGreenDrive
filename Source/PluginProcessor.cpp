#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
inline float mapLevelKnobToGain (float level0to10) noexcept
{
    const float norm = juce::jlimit (0.0f, 1.0f, level0to10 * 0.1f);
    if (norm < 0.005f)
        return 0.0f;

    if (norm <= 0.5f)
    {
        const float t = norm * 2.0f;
        return t * t;
    }

    const float boostDb = (norm - 0.5f) * 2.0f * 16.0f; // 0 dB .. +16 dB
    return juce::Decibels::decibelsToGain (boostDb);
}
} // namespace

BarloGreenDriveAudioProcessor::BarloGreenDriveAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    driveParam     = apvts.getRawParameterValue ("drive");
    toneParam      = apvts.getRawParameterValue ("tone");
    levelParam     = apvts.getRawParameterValue ("level");
    shelfLowParam  = apvts.getRawParameterValue ("shelfLow666");
    shelfHighParam = apvts.getRawParameterValue ("shelfHigh666");
    modeParam      = apvts.getRawParameterValue ("mode");
    bassCutParam   = apvts.getRawParameterValue ("bassCut");
    activeParam    = apvts.getRawParameterValue ("active");
}

juce::AudioProcessorValueTreeState::ParameterLayout BarloGreenDriveAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    auto knobRange  = juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f);
    auto shelfRange = juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f);

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("drive", 1), "Drive", knobRange, 3.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("tone", 1), "Tone / Spectrum", knobRange, 5.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("level", 1), "Level", knobRange, 5.5f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfLow666", 1),
        "Low Shelf <666 Hz",
        shelfRange,
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("shelfHigh666", 1),
        "High Shelf >666 Hz",
        shelfRange,
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("mode", 1),
        "Circuit Mode",
        juce::StringArray { "TS-808", "ODR-1" },
        0));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("bassCut", 1),
        "Bass Cut",
        false));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("active", 1),
        "Active",
        true));

    return { params.begin(), params.end() };
}

bool BarloGreenDriveAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto mainOut = layouts.getMainOutputChannelSet();
    const auto mainIn  = layouts.getMainInputChannelSet();

    if (mainOut != juce::AudioChannelSet::mono() && mainOut != juce::AudioChannelSet::stereo())
        return false;

    return mainOut == mainIn;
}

void BarloGreenDriveAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    const int numChInt = juce::jlimit (1, 2, getTotalNumInputChannels());
    const auto numCh = static_cast<size_t> (numChInt);
    const int maxBlock = std::max (1, samplesPerBlock);

    dryBuffer.setSize (numChInt, maxBlock, false, true, true);

    // 4x oversampling for zero-aliasing Shockley diode clipping
    oversampling = std::make_unique<juce::dsp::Oversampling<float>> (
        numCh,
        2,
        juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR,
        true);

    oversampling->initProcessing (static_cast<size_t> (maxBlock));
    setLatencySamples (static_cast<int> (std::round (oversampling->getLatencyInSamples())));

    const double osRate = sampleRate * static_cast<double> (oversampling->getOversamplingFactor());

    for (auto& ch : odChannels)
        ch.prepare (osRate);

    smoothDrive.reset (osRate, 0.015);
    smoothDrive.setCurrentAndTargetValue (driveParam->load() * 0.1f);

    smoothTone.reset (osRate, 0.015);
    smoothTone.setCurrentAndTargetValue (toneParam->load() * 0.1f);

    smoothShelfLowDb.reset (osRate, 0.015);
    smoothShelfLowDb.setCurrentAndTargetValue (shelfLowParam->load());

    smoothShelfHighDb.reset (osRate, 0.015);
    smoothShelfHighDb.setCurrentAndTargetValue (shelfHighParam->load());

    smoothLevelGain.reset (osRate, 0.015);
    smoothLevelGain.setCurrentAndTargetValue (mapLevelKnobToGain (levelParam->load()));

    smoothModeMix.reset (osRate, 0.012);
    smoothModeMix.setCurrentAndTargetValue (modeParam->load() > 0.5f ? 1.0f : 0.0f);

    smoothBypassMix.reset (sampleRate, 0.010);
    smoothBypassMix.setCurrentAndTargetValue (activeParam->load() > 0.5f ? 1.0f : 0.0f);
}

void BarloGreenDriveAudioProcessor::releaseResources()
{
    for (auto& ch : odChannels)
        ch.reset();

    if (oversampling != nullptr)
        oversampling->reset();
}

void BarloGreenDriveAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                  juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const int totalNumInputChannels  = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, numSamples);

    if (numSamples == 0 || oversampling == nullptr)
        return;

    const int numChannels = juce::jlimit (1, 2, totalNumInputChannels);

    smoothDrive.setTargetValue (juce::jlimit (0.0f, 1.0f, driveParam->load() * 0.1f));
    smoothTone.setTargetValue (juce::jlimit (0.0f, 1.0f, toneParam->load() * 0.1f));
    smoothShelfLowDb.setTargetValue (shelfLowParam->load());
    smoothShelfHighDb.setTargetValue (shelfHighParam->load());
    smoothLevelGain.setTargetValue (mapLevelKnobToGain (levelParam->load()));
    smoothModeMix.setTargetValue (modeParam->load() > 0.5f ? 1.0f : 0.0f);

    const bool bassCut  = (bassCutParam->load() > 0.5f);
    const bool isActive = (activeParam->load() > 0.5f);
    smoothBypassMix.setTargetValue (isActive ? 1.0f : 0.0f);

    const bool needsDryMix = (! isActive) || smoothBypassMix.isSmoothing();
    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int ch = 0; ch < numChannels; ++ch)
            dryBuffer.copyFrom (ch, 0, buffer, ch, 0, numSamples);
    }

    // Upsample 4x
    juce::dsp::AudioBlock<float> baseBlock (buffer.getArrayOfWritePointers(),
                                            static_cast<size_t> (numChannels),
                                            static_cast<size_t> (numSamples));
    auto osBlock = oversampling->processSamplesUp (baseBlock);
    const auto osNumSamples = static_cast<int> (osBlock.getNumSamples());

    for (int s = 0; s < osNumSamples; ++s)
    {
        const float d      = smoothDrive.getNextValue();
        const float t      = smoothTone.getNextValue();
        const float shLow  = smoothShelfLowDb.getNextValue();
        const float shHigh = smoothShelfHighDb.getNextValue();
        const float lvl    = smoothLevelGain.getNextValue();
        const float m      = smoothModeMix.getNextValue();

        for (int ch = 0; ch < numChannels; ++ch)
        {
            float* ptr = osBlock.getChannelPointer (static_cast<size_t> (ch));
            ptr[s] = odChannels[static_cast<size_t> (ch)].processSample (
                ptr[s], d, t, shLow, shHigh, lvl, m, bassCut);
        }
    }

    // Downsample back to host rate
    oversampling->processSamplesDown (baseBlock);

    // Clickless true-bypass crossfade
    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int s = 0; s < numSamples; ++s)
        {
            const float wet = smoothBypassMix.getNextValue();
            const float dry = 1.0f - wet;
            for (int ch = 0; ch < numChannels; ++ch)
            {
                float* outPtr = buffer.getWritePointer (ch);
                const float* dryPtr = dryBuffer.getReadPointer (ch);
                outPtr[s] = outPtr[s] * wet + dryPtr[s] * dry;
            }
        }
    }
    else
    {
        smoothBypassMix.skip (numSamples);
    }
}

juce::AudioProcessorEditor* BarloGreenDriveAudioProcessor::createEditor()
{
    return new BarloGreenDriveAudioProcessorEditor (*this);
}

void BarloGreenDriveAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void BarloGreenDriveAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BarloGreenDriveAudioProcessor();
}
