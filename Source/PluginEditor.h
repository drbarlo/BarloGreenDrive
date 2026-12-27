#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <memory>

class GreenDriveLookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int kThumbRadius = 12;

    int getSliderThumbRadius (juce::Slider&) override { return kThumbRadius; }

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;
};

class BarloGreenDriveAudioProcessorEditor : public juce::AudioProcessorEditor,
                                            private juce::Timer
{
public:
    explicit BarloGreenDriveAudioProcessorEditor (BarloGreenDriveAudioProcessor&);
    ~BarloGreenDriveAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& e) override;

private:
    void timerCallback() override;
    void configureKnob (juce::Slider& knob, double defaultVal);
    void configureShelfFader (juce::Slider& fader);
    void resetShelvesFlat();
    void drawToggleSwitch (juce::Graphics& g,
                           juce::Rectangle<int> area,
                           const juce::String& topLabel,
                           const juce::String& bottomLabel,
                           bool isBottomSelected,
                           juce::Colour activeAccent);

    BarloGreenDriveAudioProcessor& audioProcessor;
    GreenDriveLookAndFeel lnf;

    juce::Slider driveKnob;
    juce::Slider toneKnob;
    juce::Slider levelKnob;
    juce::Slider shelfLowSlider;
    juce::Slider shelfHighSlider;

    juce::TextButton flatShelfButton { "FLAT 666" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> driveAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> toneAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> levelAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfLowAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> shelfHighAttach;

    juce::Rectangle<int> modeSwitchBounds;
    juce::Rectangle<int> bassSwitchBounds;
    juce::Rectangle<int> stompBounds;

    bool isOdrMode = false;
    bool isBassCut = false;
    bool isActive  = true;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloGreenDriveAudioProcessorEditor)
};
