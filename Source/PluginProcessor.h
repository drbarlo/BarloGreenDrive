#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "OverdriveDSP.h"
#include <array>
#include <memory>

class BarloGreenDriveAudioProcessor : public juce::AudioProcessor
{
public:
    BarloGreenDriveAudioProcessor();
    ~BarloGreenDriveAudioProcessor() override = default;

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
    double getTailLengthSeconds() const override { return 0.01; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    juce::AudioProcessorValueTreeState apvts;

    std::atomic<float>* driveParam     = nullptr;
    std::atomic<float>* toneParam      = nullptr;
    std::atomic<float>* levelParam     = nullptr;
    std::atomic<float>* shelfLowParam  = nullptr;
    std::atomic<float>* shelfHighParam = nullptr;
    std::atomic<float>* modeParam      = nullptr; // 0 = 808, 1 = ODR-1
    std::atomic<float>* bassCutParam   = nullptr; // 0 = Stock, 1 = Bass Cut
    std::atomic<float>* activeParam    = nullptr; // 1 = Active, 0 = Bypassed

    juce::SmoothedValue<float> smoothDrive;
    juce::SmoothedValue<float> smoothTone;
    juce::SmoothedValue<float> smoothShelfLowDb;
    juce::SmoothedValue<float> smoothShelfHighDb;
    juce::SmoothedValue<float> smoothLevelGain;
    juce::SmoothedValue<float> smoothModeMix;
    juce::SmoothedValue<float> smoothBypassMix;

    std::array<OverdriveChannel, 2> odChannels;
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;
    juce::AudioBuffer<float> dryBuffer;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloGreenDriveAudioProcessor)
};
