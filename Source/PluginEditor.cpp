#include "PluginEditor.h"

void GreenDriveLookAndFeel::drawRotarySlider (juce::Graphics& g,
                                              int x, int y, int width, int height,
                                              float sliderPosProportional,
                                              float rotaryStartAngle,
                                              float rotaryEndAngle,
                                              juce::Slider& slider)
{
    juce::ignoreUnused (slider);

    const float boundsSize = static_cast<float> (std::min (width, height));
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float radius = boundsSize * 0.37f;
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    // Outer scale tick marks (11 classic ticks: 0..10)
    const float tickOuter = radius + 10.5f;
    const float tickInner = radius + 5.0f;
    for (int i = 0; i <= 10; ++i)
    {
        const float frac = static_cast<float> (i) / 10.0f;
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == 5 || i == 10);
        g.setColour (major ? juce::Colour (0xfff4efe0) : juce::Colour (0xff9ec7ae));
        g.drawLine (cx + std::cos (a) * tickInner,
                    cy + std::sin (a) * tickInner,
                    cx + std::cos (a) * (major ? tickOuter + 2.0f : tickOuter),
                    cy + std::sin (a) * (major ? tickOuter + 2.0f : tickOuter),
                    major ? 2.0f : 1.2f);
    }

    // Soft drop shadow
    g.setColour (juce::Colours::black.withAlpha (0.50f));
    g.fillEllipse (cx - radius + 2.0f, cy - radius + 4.0f, radius * 2.0f, radius * 2.0f);

    // Outer fluted skirt
    juce::ColourGradient skirtGrad (juce::Colour (0xff2b2e33), cx, cy - radius,
                                    juce::Colour (0xff0e1012), cx, cy + radius, false);
    g.setGradientFill (skirtGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    g.setColour (juce::Colour (0xff4e545c));
    g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.4f);

    // Inner brushed top cap
    const float capR = radius * 0.72f;
    juce::ColourGradient capGrad (juce::Colour (0xff3c4046), cx - capR * 0.4f, cy - capR * 0.6f,
                                  juce::Colour (0xff191b1f), cx + capR * 0.4f, cy + capR * 0.7f, false);
    g.setGradientFill (capGrad);
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);

    g.setColour (juce::Colour (0xff676e78).withAlpha (0.7f));
    g.drawEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 1.0f);

    // Crisp cream pointer line
    const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
    const float pStart = radius * 0.18f;
    const float pEnd   = radius * 0.90f;
    g.setColour (juce::Colour (0xfff6f2e4));
    g.drawLine (cx + std::cos (ptrAngle) * pStart,
                cy + std::sin (ptrAngle) * pStart,
                cx + std::cos (ptrAngle) * pEnd,
                cy + std::sin (ptrAngle) * pEnd,
                3.0f);
}

void GreenDriveLookAndFeel::drawLinearSlider (juce::Graphics& g,
                                              int x, int y, int width, int height,
                                              float sliderPos,
                                              float minSliderPos,
                                              float maxSliderPos,
                                              const juce::Slider::SliderStyle style,
                                              juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style, slider);

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float trackTop = static_cast<float> (y) - 3.0f;
    const float trackBottom = static_cast<float> (y + height) + 3.0f;

    // Recessed vertical fader slot
    g.setColour (juce::Colour (0xff071b10));
    g.fillRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f);

    g.setColour (juce::Colour (0xff2c5d41));
    g.drawRoundedRectangle (cx - 3.0f, trackTop, 6.0f, trackBottom - trackTop, 2.5f, 1.0f);

    // Center detent tick (0 dB) aligned exactly to midpoint
    const float midY = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    g.setColour (juce::Colour (0xffb7dfc6));
    g.drawLine (cx - 12.0f, midY, cx - 5.0f, midY, 1.2f);
    g.drawLine (cx + 5.0f, midY, cx + 12.0f, midY, 1.2f);

    // Molded black slider cap centered pixel-for-pixel on sliderPos
    const float capW = 24.0f;
    const float capH = 16.0f;
    const float capX = cx - capW * 0.5f;
    const float capY = sliderPos - capH * 0.5f;

    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillRoundedRectangle (capX + 1.5f, capY + 2.5f, capW, capH, 2.5f);

    juce::ColourGradient capGrad (juce::Colour (0xff3c4046), capX, capY,
                                  juce::Colour (0xff17191c), capX, capY + capH, false);
    g.setGradientFill (capGrad);
    g.fillRoundedRectangle (capX, capY, capW, capH, 2.5f);

    g.setColour (juce::Colour (0xff5a6069));
    g.drawRoundedRectangle (capX, capY, capW, capH, 2.5f, 1.0f);

    // Warm amber indicator line for the 666 Hz Shelf section
    g.setColour (juce::Colour (0xffffb84d));
    g.fillRect (capX + 2.0f, sliderPos - 1.1f, capW - 4.0f, 2.2f);
}

BarloGreenDriveAudioProcessorEditor::BarloGreenDriveAudioProcessorEditor (BarloGreenDriveAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);
    setSize (496, 580);

    auto& apvts = audioProcessor.getAPVTS();

    configureKnob (driveKnob, 3.0);
    configureKnob (toneKnob, 5.0);
    configureKnob (levelKnob, 5.5);
    configureShelfFader (shelfLowSlider);
    configureShelfFader (shelfHighSlider);

    addAndMakeVisible (driveKnob);
    addAndMakeVisible (toneKnob);
    addAndMakeVisible (levelKnob);
    addAndMakeVisible (shelfLowSlider);
    addAndMakeVisible (shelfHighSlider);

    driveAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "drive", driveKnob);
    toneAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "tone", toneKnob);
    levelAttach     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "level", levelKnob);
    shelfLowAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfLow666", shelfLowSlider);
    shelfHighAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "shelfHigh666", shelfHighSlider);

    flatShelfButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff0e3c22));
    flatShelfButton.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffffd370));
    flatShelfButton.onClick = [this]() { resetShelvesFlat(); };
    addAndMakeVisible (flatShelfButton);

    isOdrMode = (apvts.getRawParameterValue ("mode")->load() > 0.5f);
    isBassCut = (apvts.getRawParameterValue ("bassCut")->load() > 0.5f);
    isActive  = (apvts.getRawParameterValue ("active")->load() > 0.5f);

    startTimerHz (24);
}

BarloGreenDriveAudioProcessorEditor::~BarloGreenDriveAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void BarloGreenDriveAudioProcessorEditor::configureKnob (juce::Slider& knob, double defaultVal)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    knob.setDoubleClickReturnValue (true, defaultVal);
    knob.setPopupDisplayEnabled (true, true, this);
    knob.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                              juce::MathConstants<float>::pi * 2.75f,
                              true);
}

void BarloGreenDriveAudioProcessorEditor::configureShelfFader (juce::Slider& fader)
{
    fader.setSliderStyle (juce::Slider::LinearVertical);
    fader.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    fader.setDoubleClickReturnValue (true, 0.0);
    fader.setPopupDisplayEnabled (true, true, this);
    fader.setTextValueSuffix (" dB");
    fader.setVelocityBasedMode (false);
}

void BarloGreenDriveAudioProcessorEditor::resetShelvesFlat()
{
    auto& apvts = audioProcessor.getAPVTS();
    if (auto* lo = apvts.getParameter ("shelfLow666"))
        lo->setValueNotifyingHost (lo->convertTo0to1 (0.0f));
    if (auto* hi = apvts.getParameter ("shelfHigh666"))
        hi->setValueNotifyingHost (hi->convertTo0to1 (0.0f));
}

void BarloGreenDriveAudioProcessorEditor::timerCallback()
{
    auto& apvts = audioProcessor.getAPVTS();
    const bool nowOdr    = (apvts.getRawParameterValue ("mode")->load() > 0.5f);
    const bool nowCut    = (apvts.getRawParameterValue ("bassCut")->load() > 0.5f);
    const bool nowActive = (apvts.getRawParameterValue ("active")->load() > 0.5f);

    if (nowOdr != isOdrMode || nowCut != isBassCut || nowActive != isActive)
    {
        isOdrMode = nowOdr;
        isBassCut = nowCut;
        isActive  = nowActive;
        repaint();
    }
}

void BarloGreenDriveAudioProcessorEditor::mouseDown (const juce::MouseEvent& e)
{
    auto& apvts = audioProcessor.getAPVTS();
    const auto pos = e.getPosition();

    if (modeSwitchBounds.contains (pos))
    {
        if (auto* param = apvts.getParameter ("mode"))
        {
            const bool nextOdr = ! (apvts.getRawParameterValue ("mode")->load() > 0.5f);
            param->setValueNotifyingHost (nextOdr ? 1.0f : 0.0f);
            isOdrMode = nextOdr;
            repaint();
        }
    }
    else if (bassSwitchBounds.contains (pos))
    {
        if (auto* param = apvts.getParameter ("bassCut"))
        {
            const bool nextCut = ! (apvts.getRawParameterValue ("bassCut")->load() > 0.5f);
            param->setValueNotifyingHost (nextCut ? 1.0f : 0.0f);
            isBassCut = nextCut;
            repaint();
        }
    }
    else if (stompBounds.contains (pos))
    {
        if (auto* param = apvts.getParameter ("active"))
        {
            const bool nextActive = ! (apvts.getRawParameterValue ("active")->load() > 0.5f);
            param->setValueNotifyingHost (nextActive ? 1.0f : 0.0f);
            isActive = nextActive;
            repaint();
        }
    }
}

void BarloGreenDriveAudioProcessorEditor::drawToggleSwitch (juce::Graphics& g,
                                                            juce::Rectangle<int> area,
                                                            const juce::String& topLabel,
                                                            const juce::String& bottomLabel,
                                                            bool isBottomSelected,
                                                            juce::Colour activeAccent)
{
    const auto f = area.toFloat();
    const float cx = f.getCentreX();
    const float cy = f.getCentreY();

    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    g.setColour (! isBottomSelected ? activeAccent : juce::Colour (0xff8db39b));
    g.drawText (topLabel, area.getX(), area.getY(), area.getWidth(), 18, juce::Justification::centred);

    g.setColour (isBottomSelected ? activeAccent : juce::Colour (0xff8db39b));
    g.drawText (bottomLabel, area.getX(), area.getBottom() - 18, area.getWidth(), 18, juce::Justification::centred);

    // Chrome hex nut / mounting collar
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillEllipse (cx - 12.5f, cy - 11.0f, 25.0f, 25.0f);

    juce::ColourGradient nutGrad (juce::Colour (0xffd8dce0), cx - 10.0f, cy - 10.0f,
                                  juce::Colour (0xff6f767e), cx + 10.0f, cy + 10.0f, false);
    g.setGradientFill (nutGrad);
    g.fillEllipse (cx - 12.0f, cy - 12.0f, 24.0f, 24.0f);

    g.setColour (juce::Colour (0xff1a1d20));
    g.fillEllipse (cx - 7.0f, cy - 7.0f, 14.0f, 14.0f);

    // Metallic bat lever pointing UP or DOWN
    const float tipY = isBottomSelected ? (cy + 12.5f) : (cy - 12.5f);
    juce::ColourGradient batGrad (juce::Colour (0xfff4f7fa), cx - 4.0f, cy,
                                  juce::Colour (0xff7e8690), cx + 4.0f, tipY, false);
    g.setGradientFill (batGrad);
    g.drawLine (cx, cy, cx, tipY, 5.5f);
    g.fillEllipse (cx - 4.2f, tipY - 4.2f, 8.4f, 8.4f);
}

void BarloGreenDriveAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());

    // Classic boutique metallic emerald / TS-808 green enamel chassis
    juce::ColourGradient chassisGrad (juce::Colour (0xff238650), 0.0f, 0.0f,
                                      juce::Colour (0xff0e4628), 0.0f, h, false);
    g.setGradientFill (chassisGrad);
    g.fillAll();

    // Machined outer chamfer border
    g.setColour (juce::Colour (0xff4eb078).withAlpha (0.55f));
    g.drawRoundedRectangle (7.0f, 7.0f, w - 14.0f, h - 14.0f, 16.0f, 2.0f);
    g.setColour (juce::Colour (0xff072414).withAlpha (0.85f));
    g.drawRoundedRectangle (9.0f, 9.0f, w - 18.0f, h - 18.0f, 14.0f, 1.5f);

    // Top left subtle Dr. Barlo mark
    g.setColour (juce::Colour (0xffcde8d7));
    g.setFont (juce::Font (juce::FontOptions (13.0f, juce::Font::bold)));
    g.drawText ("DR. BARLO", 24, 21, 120, 22, juce::Justification::centredLeft);

    // Top Jewel LED (Bright Green in 808 mode, Warm Amber/Gold in ODR-1 mode)
    const float ledX = w * 0.5f;
    const float ledY = 32.0f;
    const juce::Colour ledCol = isOdrMode ? juce::Colour (0xffffb830) : juce::Colour (0xff4dff78);

    if (isActive)
    {
        juce::ColourGradient glow (ledCol.withAlpha (0.72f), ledX, ledY,
                                   ledCol.withAlpha (0.0f), ledX + 22.0f, ledY, true);
        g.setGradientFill (glow);
        g.fillEllipse (ledX - 22.0f, ledY - 22.0f, 44.0f, 44.0f);
    }

    g.setColour (juce::Colour (0xffaeb6be));
    g.fillEllipse (ledX - 9.0f, ledY - 9.0f, 18.0f, 18.0f);
    g.setColour (juce::Colour (0xff121518));
    g.fillEllipse (ledX - 7.0f, ledY - 7.0f, 14.0f, 14.0f);
    g.setColour (isActive ? ledCol : ledCol.darker (2.5f).withAlpha (0.45f));
    g.fillEllipse (ledX - 5.5f, ledY - 5.5f, 11.0f, 11.0f);
    if (isActive)
    {
        g.setColour (juce::Colours::white.withAlpha (0.88f));
        g.fillEllipse (ledX - 2.5f, ledY - 3.2f, 3.6f, 3.6f);
    }

    // Main dark emerald recessed control plate
    const auto controlPlate = juce::Rectangle<float> (20.0f, 56.0f, w - 40.0f, 304.0f);
    g.setColour (juce::Colour (0xff0b331d).withAlpha (0.78f));
    g.fillRoundedRectangle (controlPlate, 12.0f);
    g.setColour (juce::Colour (0xff3c9c66).withAlpha (0.48f));
    g.drawRoundedRectangle (controlPlate, 12.0f, 1.4f);

    // Vertical divider separating Overdrive Bay (left) from 666 Hz Split Shelf Bay (right)
    const int bayDividerX = 320;
    g.setColour (juce::Colour (0xff3c9c66).withAlpha (0.50f));
    g.drawVerticalLine (bayDividerX, controlPlate.getY() + 14.0f, controlPlate.getBottom() - 14.0f);

    // Bay section headers
    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff9ec7ae));
    g.drawText ("OVERDRIVE CIRCUIT", 20, 66, bayDividerX - 20, 16, juce::Justification::centred);

    g.setColour (juce::Colour (0xffffb84d));
    g.drawText ("666 Hz SHELF", bayDividerX, 66, static_cast<int> (controlPlate.getRight()) - bayDividerX, 16, juce::Justification::centred);

    // Left Bay knob labels
    g.setColour (juce::Colour (0xfff6f2e4));
    g.setFont (juce::Font (juce::FontOptions (13.0f, juce::Font::bold)));
    g.drawText ("DRIVE", driveKnob.getX(), driveKnob.getY() - 18, driveKnob.getWidth(), 16, juce::Justification::centred);
    g.drawText ("LEVEL", levelKnob.getX(), levelKnob.getY() - 18, levelKnob.getWidth(), 16, juce::Justification::centred);

    g.setColour (isOdrMode ? juce::Colour (0xffffd370) : juce::Colour (0xfff6f2e4));
    g.drawText (isOdrMode ? "SPECTRUM" : "TONE",
                toneKnob.getX() - 14, toneKnob.getBottom() + 2, toneKnob.getWidth() + 28, 16,
                juce::Justification::centred);

    // Draw the two tactile hardware toggle switches
    drawToggleSwitch (g, modeSwitchBounds, "808", "ODR-1", isOdrMode,
                      isOdrMode ? juce::Colour (0xffffd370) : juce::Colour (0xff80ff9f));

    drawToggleSwitch (g, bassSwitchBounds, "STOCK", "BASS CUT", isBassCut,
                      juce::Colour (0xfff6f2e4));

    // Right Bay: 666 Hz Split Shelf dB grid (pixel-aligned with kThumbRadius = 12)
    const float gridTop = static_cast<float> (shelfLowSlider.getY() + GreenDriveLookAndFeel::kThumbRadius);
    const float gridBottom = static_cast<float> (shelfLowSlider.getBottom() - GreenDriveLookAndFeel::kThumbRadius);
    const float scaleXLeft = static_cast<float> (shelfLowSlider.getX()) - 4.0f;
    const float scaleXRight = static_cast<float> (shelfHighSlider.getRight()) + 4.0f;

    const std::array<int, 5> dbMarks = { 12, 6, 0, -6, -12 };
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));

    for (size_t i = 0; i < dbMarks.size(); ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (dbMarks.size() - 1);
        const float yPos = gridTop + frac * (gridBottom - gridTop);
        const bool isZero = (dbMarks[i] == 0);

        g.setColour (isZero ? juce::Colour (0xff8cc4a2) : juce::Colour (0xff1d5c39));
        g.drawHorizontalLine (static_cast<int> (std::round (yPos)), scaleXLeft, scaleXRight);

        g.setColour (isZero ? juce::Colour (0xfff6f2e4) : juce::Colour (0xff9ec7ae));
        const juce::String txt = (dbMarks[i] > 0 ? "+" : "") + juce::String (dbMarks[i]);
        g.drawText (txt, bayDividerX + 4, static_cast<int> (std::round (yPos)) - 7, 32, 14, juce::Justification::centredRight);
    }

    // 666 Hz Shelf labels under sliders
    const int shelfLabelY = shelfLowSlider.getBottom() + 10;
    g.setFont (juce::Font (juce::FontOptions (12.5f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffffb84d));
    g.drawText ("<666", shelfLowSlider.getX() - 4, shelfLabelY, shelfLowSlider.getWidth() + 8, 20, juce::Justification::centred);
    g.drawText ("666>", shelfHighSlider.getX() - 4, shelfLabelY, shelfHighSlider.getWidth() + 8, 20, juce::Justification::centred);

    // Pedal title & boutique silkscreen graphics (pure ASCII - zero Windows locale glitches)
    g.setColour (juce::Colour (0xfff6f2e4));
    g.setFont (juce::Font (juce::FontOptions (25.0f, juce::Font::bold)));
    g.drawText ("GREEN DRIVE", 20, 372, static_cast<int> (w) - 40, 30, juce::Justification::centred);

    g.setColour (juce::Colour (0xffb7dfc6));
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    g.drawText ("808 / ODR-1 DUAL OVERDRIVE   |   666 Hz SPLIT SHELF",
                20, 404, static_cast<int> (w) - 40, 18, juce::Justification::centred);

    // Thin cream pinstripe divider
    g.setColour (juce::Colour (0xfff6f2e4).withAlpha (0.28f));
    g.drawHorizontalLine (428, 44.0f, w - 44.0f);

    // Classic boutique chrome stomp footswitch
    const float sx = static_cast<float> (stompBounds.getCentreX());
    const float sy = static_cast<float> (stompBounds.getCentreY());

    g.setColour (juce::Colours::black.withAlpha (0.50f));
    g.fillEllipse (sx - 34.0f, sy - 30.0f, 68.0f, 68.0f);

    juce::ColourGradient washerGrad (juce::Colour (0xffeceff2), sx - 24.0f, sy - 24.0f,
                                     juce::Colour (0xff788088), sx + 24.0f, sy + 24.0f, false);
    g.setGradientFill (washerGrad);
    g.fillEllipse (sx - 32.0f, sy - 32.0f, 64.0f, 64.0f);

    g.setColour (juce::Colour (0xff4e545c));
    g.drawEllipse (sx - 24.0f, sy - 24.0f, 48.0f, 48.0f, 2.0f);

    juce::ColourGradient btnGrad (juce::Colour (0xfff8fafc), sx - 12.0f, sy - 14.0f,
                                  juce::Colour (0xff8c949e), sx + 14.0f, sy + 14.0f, false);
    g.setGradientFill (btnGrad);
    g.fillEllipse (sx - 18.0f, sy - 18.0f, 36.0f, 36.0f);
    g.setColour (juce::Colour (0xff3a4046));
    g.drawEllipse (sx - 18.0f, sy - 18.0f, 36.0f, 36.0f, 1.5f);

    // Status caption under stomp switch (pure ASCII)
    g.setColour (isActive ? juce::Colour (0xfff6f2e4) : juce::Colour (0xff8ab49b));
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    const juce::String statusTxt = isActive
        ? (isOdrMode ? "ENGAGED  |  ODR-1 SPECTRUM" : "ENGAGED  |  TS-808 CIRCUIT")
        : "TRUE BYPASS  (CLICK FOOTSWITCH)";
    g.drawText (statusTxt, 20, 544, static_cast<int> (w) - 40, 20, juce::Justification::centred);
}

void BarloGreenDriveAudioProcessorEditor::resized()
{
    flatShelfButton.setBounds (getWidth() - 98, 20, 76, 24);

    // Left Bay (x = 20..320, center = 170)
    const int knobSize = 96;
    driveKnob.setBounds (34, 108, knobSize, knobSize);
    levelKnob.setBounds (320 - 14 - knobSize, 108, knobSize, knobSize); // x = 210..306

    toneKnob.setBounds (170 - 44, 152, 88, 88); // x = 126..214

    modeSwitchBounds = juce::Rectangle<int> (42, 248, 84, 84);
    bassSwitchBounds = juce::Rectangle<int> (212, 248, 88, 84);

    // Right Bay (x = 320..476): 2 vertical 666 Hz shelf faders
    // Height = 204 px, kThumbRadius = 12 px -> exact 180 px active travel (45 px per 6 dB)
    const int shelfY = 104;
    const int shelfH = 204;
    const int shelfW = 50;
    shelfLowSlider.setBounds  (362, shelfY, shelfW, shelfH);
    shelfHighSlider.setBounds (416, shelfY, shelfW, shelfH);

    // Bottom chrome stomp switch centered on pedal
    stompBounds = juce::Rectangle<int> ((getWidth() - 96) / 2, 444, 96, 96);
}
