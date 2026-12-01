#include "InstrumentFace.h"

#include "Parameters.h"
#include "PluginProcessor.h"
#include "ui/Finish.h"
#include "ui/LedDisplay.h"
#include "ui/PedalBody.h"
#include "ui/ParagonLookAndFeel.h"

namespace
{
    // The face's layout, in its own units: 1476 x 372 (PR7-K's SynthFace exactly).
    constexpr float faceWidth = 1476.0f, faceHeight = 372.0f;
    const juce::Rectangle<float> screenBox { 438.0f, 30.0f, 600.0f, 142.0f };   // (the mock-up's: STAGE printed under it)
    constexpr float presetKeysX = 1136.0f, keysY = 92.0f, keyW = 44.0f, keyH = 50.0f, keyStep = 58.0f;
}

//==============================================================================
FaceWheel::FaceWheel (const juce::String& wheelName, float restValue) : name (wheelName), rest (restValue), value (restValue)
{
    setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
}

juce::Rectangle<float> FaceWheel::slotArea() const
{
    auto area = getLocalBounds().toFloat();
    area.removeFromBottom (22.0f);   // the name
    return area.withSizeKeepingCentre (juce::jmin (area.getWidth(), 46.0f), area.getHeight());
}

void FaceWheel::setValue (float newValue, bool notify)
{
    newValue = juce::jlimit (0.0f, 1.0f, newValue);
    if (juce::approximatelyEqual (newValue, value))
        return;
    value = newValue;
    repaint();
    if (notify && onChange)
        onChange (value);
}

void FaceWheel::mouseDown (const juce::MouseEvent&)
{
    dragging = true;
    dragStartValue = value;
}

void FaceWheel::mouseDrag (const juce::MouseEvent& e)
{
    const auto travel = juce::jmax (40.0f, slotArea().getHeight() * 0.9f);
    setValue (dragStartValue - (float) e.getDistanceFromDragStartY() / travel, true);
}

void FaceWheel::paint (juce::Graphics& g)
{
    // The slot: a dark well cut into the face, a chrome lip round it.
    const auto slot = slotArea();
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillRoundedRectangle (slot.translated (0.0f, 2.0f), 7.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffe9dde3), slot.getX(), slot.getY(), juce::Colour (0xff3e3238), slot.getX(), slot.getBottom(), false));
    g.fillRoundedRectangle (slot, 7.0f);
    const auto well = slot.reduced (3.0f);
    g.setColour (juce::Colour (0xff050405));
    g.fillRoundedRectangle (well, 5.0f);

    // The wheel: the tread of PR7-G's expression pedal wrapped round a wheel, its ribs' tops in the neon on the neon
    // finishes, bunching and darkening towards the top and bottom where it curves away, rolling as it's turned.
    const auto wheel = well.reduced (4.0f, 6.0f);
    juce::Path tread;
    tread.addRoundedRectangle (wheel, 4.0f);
    const auto neonRibs = Finish::neonRings();
    g.setColour (juce::Colour (0xff1a1618));
    g.fillPath (tread);
    {
        juce::Graphics::ScopedSaveState clip (g);
        g.reduceClipRegion (tread);
        const auto spacing = juce::jmax (2.5f, wheel.getHeight() * 0.025f);
        const auto roll = std::fmod (value * wheel.getHeight() * 1.6f, spacing);
        for (auto y = wheel.getY() - spacing + roll; y < wheel.getBottom() + spacing; y += spacing)
        {
            const auto t = juce::jlimit (-1.0f, 1.0f, (y - wheel.getCentreY()) / (wheel.getHeight() * 0.5f));
            const auto curved = wheel.getCentreY() + wheel.getHeight() * 0.5f * std::sin (t * 1.2f) / std::sin (1.2f);
            const auto pitch = spacing * std::cos (t * 1.2f);
            if (neonRibs)
            {
                g.setGradientFill (Finish::neonGradient (wheel.getX(), wheel.getRight()));
                g.fillRect (wheel.getX(), curved, wheel.getWidth(), pitch * 0.3f);
                g.setColour (juce::Colours::black.withAlpha (0.5f));
                g.fillRect (wheel.getX(), curved + pitch * 0.3f, wheel.getWidth(), pitch * 0.2f);
                continue;
            }
            g.setColour (juce::Colours::white.withAlpha (0.08f));
            g.fillRect (wheel.getX(), curved, wheel.getWidth(), pitch * 0.18f);
            g.setColour (juce::Colours::black.withAlpha (0.45f));
            g.fillRect (wheel.getX(), curved + pitch * 0.18f, wheel.getWidth(), pitch * 0.3f);
        }
        juce::ColourGradient shade (juce::Colours::black.withAlpha (0.6f), 0.0f, wheel.getY(), juce::Colours::black.withAlpha (0.65f), 0.0f, wheel.getBottom(), false);
        shade.addColour (0.18, juce::Colours::black.withAlpha (0.08f));
        shade.addColour (0.4, juce::Colours::white.withAlpha (0.06f));
        shade.addColour (0.6, juce::Colours::black.withAlpha (0.0f));
        shade.addColour (0.85, juce::Colours::black.withAlpha (0.2f));
        g.setGradientFill (shade);
        g.fillPath (tread);
    }
    g.setColour (ParagonColours::glow.withAlpha (0.28f));
    g.strokePath (tread, juce::PathStrokeType (1.2f));

    // The light: a neon line along the slot's side, as high as the wheel is turned.
    const auto lit = well.withTrimmedTop (well.getHeight() * (1.0f - value));
    g.setColour (ParagonColours::accent.withAlpha (0.25f));
    g.fillRect (juce::Rectangle<float> (well.getRight() - 2.5f, lit.getY(), 2.5f, lit.getHeight()).expanded (1.5f, 0.0f));
    g.setColour (ParagonColours::accent);
    g.fillRect (juce::Rectangle<float> (well.getRight() - 2.0f, lit.getY(), 1.5f, lit.getHeight()));

    g.setColour (Finish::ink());
    g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    g.drawText (name, getLocalBounds().removeFromBottom (18), juce::Justification::centred, false);
}

//==============================================================================
InstrumentFace::InstrumentFace (ParagonX1AudioProcessor& processorToUse) : processor (processorToUse)
{
    using namespace ParamIDs;
    const std::vector<std::tuple<const char*, const char*, const char*>> table {
        { instLevel, "LEVEL", "The instrument's level (as the rack's LEVEL)." },
        { instPan, "PAN", "Where the instrument sits, left to right." },
        { stageMic, "MIC", "THE STAGE: how far the microphones stand in front of the orchestra (with STAGE on)." },
        { stageRoomLevel, "ROOM", "THE STAGE: how loud the room's reflections and tail are." },
        { stageDecay, "DECAY", "THE STAGE: the room's ring, shorter or longer." },
        { instRelease, "RELEASE", "How long notes ring after you let go: times the instrument's own release." },
        { instGlide, "GLIDE", "How long a joined note slides to its pitch (with LEGATO on, in the rack)." },
    };
    for (const auto& [id, name, tip] : table)
    {
        auto knob = std::make_unique<ParamControl> (processor.getParameters(), id, name, tip);
        knob->setPedal();
        addAndMakeVisible (*knob);
        knobs.push_back (std::move (knob));
    }

    for (auto* button : { &previous, &next })
    {
        button->getProperties().set (ParagonLookAndFeel::pedalButtonProperty, true);
        addAndMakeVisible (*button);
    }
    previous.setTooltip ("The previous preset");
    next.setTooltip ("The next preset");
    previous.onClick = [this] { if (onPrevious) onPrevious(); };
    next.onClick = [this] { if (onNext) onNext(); };

    modWheel.setTooltip ("The mod wheel (MIDI controller 1): dynamics, for instruments and presets that play them on the wheel. "
                         "Your keyboard's wheel moves it too.");
    exprWheel.setTooltip ("Expression (MIDI controller 11), like a keyboard's expression pedal: the level, swelling and fading. "
                          "Double-click: back to full.");
    modWheel.onChange = [this] (float v) { processor.setScreenModWheel (v); };
    exprWheel.onChange = [this] (float v) { processor.setScreenExpression (v); };
    addAndMakeVisible (modWheel);
    addAndMakeVisible (exprWheel);

    startTimerHz (30);
}

float InstrumentFace::topHeight() const noexcept
{
    const auto sx = (float) getWidth() / faceWidth;
    return (float) getHeight() > faceHeight * sx * 1.33f ? faceHeight * sx : (float) getHeight();
}

void InstrumentFace::setScreen (const Screen& newScreen)
{
    if (newScreen == screen)
        return;
    if (newScreen.notes != screen.notes)
        tickerOffset = 0.0f;
    screen = newScreen;
    repaint (screenArea);
}

void InstrumentFace::timerCallback()
{
    if (! modWheel.isBeingDragged())
        modWheel.setValue (processor.getModWheelPosition(), false);
    if (! exprWheel.isBeingDragged())
        exprWheel.setValue (processor.getExpressionPosition(), false);
    if (screen.notes.isEmpty() || ! isShowing())
        return;
    tickerOffset += 1.2f;
    repaint (screenArea);
}

void InstrumentFace::mouseUp (const juce::MouseEvent& e)
{
    if (screenArea.contains (e.getPosition()) && onScreenClicked)
        onScreenClicked();
}

void InstrumentFace::resized()
{
    const auto sx = (float) getWidth() / faceWidth, sy = topHeight() / faceHeight;
    const auto at = [&] (float x, float y, float w, float h)
    {
        return juce::Rectangle<float> (x * sx, y * sy, w * sx, h * sy).toNearestInt();
    };
    screenArea = at (screenBox.getX(), screenBox.getY(), screenBox.getWidth(), screenBox.getHeight());
    previous.setBounds (at (presetKeysX + 52.0f, keysY, keyW, keyH));
    next.setBounds (at (presetKeysX + 52.0f + keyStep, keysY, keyW, keyH));

    // PR7-K's places: the hero knobs either side, lower; three under the screen; the wheels at the left.
    constexpr float knobW = 140.0f, knobH = 146.0f, underY = 205.0f, heroY = 190.0f;
    knobs[0]->setBounds (at (146.0f, heroY, knobW, knobH));    // LEVEL
    knobs[1]->setBounds (at (290.0f, heroY, knobW, knobH));    // PAN
    for (int k = 0; k < 3; ++k)                                 // MIC, ROOM, DECAY
        knobs[(size_t) (2 + k)]->setBounds (at (screenBox.getX() + 30.0f + (float) k * 200.0f, underY, knobW, knobH));
    knobs[5]->setBounds (at (1106.0f, heroY, knobW, knobH));   // RELEASE
    knobs[6]->setBounds (at (1276.0f, heroY, knobW, knobH));   // GLIDE
    modWheel.setBounds (at (34.0f, 192.0f, 44.0f, 152.0f));
    exprWheel.setBounds (at (88.0f, 192.0f, 44.0f, 152.0f));

    // The full faceplate's panel, under the seam, inside the plate's rim.
    const auto top = juce::roundToInt (topHeight());
    panelArea = top < getHeight() ? juce::Rectangle<int> (juce::roundToInt (24.0f * sx), top + 12, getWidth() - juce::roundToInt (48.0f * sx), 0)
                                        .withBottom (getHeight() - 26)
                                  : juce::Rectangle<int>();

    if (getWidth() > 0 && getHeight() > 0)
        grain = Finish::makeSatinGrain (getWidth() * 2, getHeight() * 2, 49);
}

void InstrumentFace::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();
    const auto sx = bounds.getWidth() / faceWidth, sy = topHeight() / faceHeight;
    const auto at = [&] (float x, float y, float w, float h) { return juce::Rectangle<float> (x * sx, y * sy, w * sx, h * sy); };

    // The unit: PR7-G's pearl black (PedalBody::paintUnit), as PR7-K's front panel.
    const auto chassis = bounds.reduced (5.0f);
    const auto plate = chassis.reduced (9.0f).withTrimmedBottom (5.0f);
    PedalBody::paintUnit (g, chassis, plate, [this] (juce::Graphics& gg)
                          {
                              if (grain.isValid())
                                  gg.drawImage (grain, getLocalBounds().toFloat());
                          },
                          { 16.0f, 10.0f, 6.0f, 0.35f });

    // The badge: every PR7's (PARAGON over the PR7-O mark, the 7 in red), what it is printed in red under it.
    PedalBody::paintBadge (g, at (40.0f, 30.0f, 360.0f, 104.0f), "ORCHESTRA INSTRUMENT");

    g.setColour (Finish::printedRed().withAlpha (0.5f));
    g.setFont (juce::FontOptions (10.0f * sy, juce::Font::bold));
    ParagonLookAndFeel::drawStampedText (g, "WHEELS", at (30.0f, 170.0f, 106.0f, 14.0f), juce::Justification::centred, Finish::inkDim());
    ParagonLookAndFeel::drawStampedText (g, "PLAYING", at (146.0f, 170.0f, 284.0f, 14.0f), juce::Justification::centred, Finish::inkDim());
    ParagonLookAndFeel::drawStampedText (g, "NOTES", at (1106.0f, 170.0f, 310.0f, 14.0f), juce::Justification::centred, Finish::inkDim());
    ParagonLookAndFeel::drawStampedText (g, "STAGE", at (438.0f, 180.0f, 600.0f, 14.0f), juce::Justification::centred, Finish::inkDim());
    g.setColour (Finish::inkDim().withAlpha (0.35f));
    g.fillRect (at (30.0f, 186.0f, 106.0f, 1.0f));
    g.fillRect (at (146.0f, 186.0f, 284.0f, 1.0f));
    g.fillRect (at (1106.0f, 186.0f, 310.0f, 1.0f));
    g.fillRect (at (468.0f, 196.0f, 540.0f, 1.0f));
    const auto pairWidth = keyStep + keyW;
    ParagonLookAndFeel::drawStampedText (g, "PRESET", at (presetKeysX + 42.0f, 64.0f, pairWidth + 20.0f, 14.0f), juce::Justification::centred, Finish::inkDim());
    g.fillRect (at (presetKeysX + 42.0f, 80.0f, pairWidth + 20.0f, 1.0f));

    paintScreen (g);

    // The full faceplate: a neon seam between the top part and the panel.
    if (! panelArea.isEmpty())
    {
        const auto y = topHeight() - 2.0f;
        const auto line = juce::Rectangle<float> (28.0f * sx, y, bounds.getWidth() - 56.0f * sx, 2.0f);
        juce::ColourGradient neon (juce::Colour (0xffff2d6e), line.getX(), 0.0f, juce::Colour (0xffff6a24), line.getRight(), 0.0f, false);
        neon.addColour (0.5, juce::Colour (0xffff2a2e));
        for (auto [grow, alpha] : { std::pair { 6.0f, 0.06f }, { 3.0f, 0.14f }, { 1.0f, 0.35f }, { 0.0f, 1.0f } })
        {
            g.setGradientFill (neon);
            g.setOpacity (alpha);
            g.fillRoundedRectangle (line.expanded (grow * 0.3f, grow), 1.0f + grow);
        }
        g.setOpacity (1.0f);
    }
}

void InstrumentFace::paintScreen (juce::Graphics& g) const
{
    const auto size = (float) screenArea.getHeight() / 120.0f;
    const auto glass = LedDisplay::paintScreen (g, screenArea.toFloat(), juce::jlimit (0.8f, 1.6f, size));
    const auto orange = LedDisplay::ledOrange;
    auto content = glass.reduced (glass.getWidth() * 0.035f, glass.getHeight() * 0.1f);

    // Top line: the slot and the group ("VP01 · STRINGS"), EDITED with a dot when the sound has changed.
    auto top = content.removeFromTop (content.getHeight() * 0.22f);
    g.setColour (orange);
    g.setFont (juce::FontOptions (top.getHeight() * 0.85f, juce::Font::bold));
    juce::String slotText = screen.slot.isNotEmpty() ? screen.slot : juce::String ("NOT SAVED");
    if (screen.group.isNotEmpty())
        slotText << "  \xc2\xb7  " << screen.group;
    g.drawText (juce::String (juce::CharPointer_UTF8 (slotText.toRawUTF8())), top, juce::Justification::centredLeft, false);
    if (screen.modified)
    {
        const auto r = top.getHeight() * 0.22f;
        const auto dot = juce::Rectangle<float> (r * 2.0f, r * 2.0f).withCentre ({ top.getRight() - r, top.getCentreY() });
        g.setColour (orange.withAlpha (0.25f));
        g.fillEllipse (dot.expanded (r));
        g.setColour (orange);
        g.fillEllipse (dot);
        g.setFont (juce::FontOptions (top.getHeight() * 0.6f, juce::Font::bold));
        g.drawText ("EDITED", top.withTrimmedRight (r * 3.0f), juce::Justification::centredRight, false);
    }

    // The name, big, with the light bleeding round it.
    auto nameArea = content.removeFromTop (content.getHeight() * 0.62f);
    auto nameFont = juce::FontOptions (nameArea.getHeight() * 0.7f, juce::Font::bold);
    const auto shownName = screen.name.toUpperCase();
    const auto nameWidth = (float) juce::GlyphArrangement::getStringWidthInt (nameFont, shownName);
    if (nameWidth > nameArea.getWidth())
        nameFont = nameFont.withHeight (nameFont.getHeight() * nameArea.getWidth() / nameWidth);
    g.setFont (nameFont);
    g.setColour (orange.withAlpha (0.18f));
    for (const auto offset : { -1.5f, 1.5f })
        g.drawText (shownName, nameArea.translated (offset, 0.0f), juce::Justification::centredLeft, false);
    g.setColour (orange);
    g.drawText (shownName, nameArea, juce::Justification::centredLeft, false);

    // The notes, scrolling right to left in a band at the bottom, round and round.
    if (screen.notes.isNotEmpty())
    {
        const auto band = content;
        g.saveState();
        g.reduceClipRegion (band.toNearestInt());
        const auto font = juce::FontOptions (band.getHeight() * 0.62f);
        g.setFont (font);
        const auto text = screen.notes + "      ";
        const auto width = (float) juce::GlyphArrangement::getStringWidthInt (font, text);
        const auto offset = width > 0.0f ? std::fmod (tickerOffset, width) : 0.0f;
        g.setColour (orange.withAlpha (0.8f));
        for (auto x = band.getX() - offset; x < band.getRight(); x += width)
            g.drawText (text, juce::Rectangle<float> (x, band.getY(), width, band.getHeight()), juce::Justification::centredLeft, false);
        g.restoreState();
    }

    LedDisplay::paintGlassOverlay (g, glass, juce::jlimit (0.8f, 1.6f, size));
}
