#include "StrumView.h"

#include "NoteNames.h"
#include "Parameters.h"
#include "ui/DockPanels.h"
#include "ui/ParagonLookAndFeel.h"

namespace
{
    using sampler::Strummer;
    // What each strum key does, at its standard place (STRUM KEYS moves the five together: `base` - 24 added).
    const std::array<std::pair<int, const char*>, 5> strumKeys { { { Strummer::downKey, "DOWN" }, { Strummer::upKey, "UP" },
                                                                   { Strummer::mutedDownKey, "MUTED DOWN" },
                                                                   { Strummer::mutedUpKey, "MUTED UP" }, { Strummer::chokeKey, "CHOKE" } } };
    bool isBlack (int note) { const auto n = note % 12; return n == 1 || n == 3 || n == 6 || n == 8 || n == 10; }

    // The keyboard drawn: C1 to C7 (C4 naming), widened by whole octaves to take in the strum keys and the instrument's
    // articulation keys wherever they are.
    struct Range { int low = 24, high = 96; };
    Range rangeFor (int base, const sampler::Program* program)
    {
        Range r;
        r.low = juce::jmin (r.low, base);
        r.high = juce::jmax (r.high, base + 11);
        if (program != nullptr)
            for (const auto& a : program->articulations)
            {
                r.low = juce::jmin (r.low, a.lo);
                r.high = juce::jmax (r.high, a.hi);
            }
        r.low = juce::jmax (0, r.low - r.low % 12);
        r.high = juce::jmin (127, r.high + (11 - r.high % 12));
        return r;
    }
    int numWhites (Range r) { auto n = 0; for (int k = r.low; k <= r.high; ++k) n += isBlack (k) ? 0 : 1; return n; }
}

int StrumView::keyBase() const
{
    return Strummer::keyBaseFor (juce::roundToInt (processor.getParameters().getRawParameterValue (ParamIDs::strumKeys)->load()));
}

bool StrumView::isArticulationKey (int key) const
{
    const auto program = processor.getProgram();
    if (program != nullptr)
        for (const auto& a : program->articulations)
            if (key >= a.lo && key <= a.hi)
                return true;
    return false;
}

StrumView::StrumView (ParagonX1AudioProcessor& p) : processor (p)
{
    auto& state = processor.getParameters();
    onKey.setName ("STRUM ON");
    modeKey.setName ("STRUM MODE");
    for (auto* key : { &onKey, &modeKey })
    {
        key->getProperties().set (ParagonLookAndFeel::pedalButtonProperty, true);
        key->setClickingTogglesState (false);
        addAndMakeVisible (*key);
    }
    onKey.setTooltip ("STRUM: the strum keys play the held chord one string after another, like a pick across the strings (off: "
                      "PR7-O plays as before)");
    modeKey.setTooltip ("STRUM MODE: held keys only set the chord and stay silent until a strum key plays them (off: they sound "
                        "as usual, and the strum keys add strums)");
    onAttachment = std::make_unique<juce::ParameterAttachment> (*state.getParameter (ParamIDs::strumOn), [this] (float v)
    {
        onKey.setToggleState (v > 0.5f, juce::dontSendNotification);
        repaint();
    });
    modeAttachment = std::make_unique<juce::ParameterAttachment> (*state.getParameter (ParamIDs::strumMode), [this] (float v)
    {
        modeKey.setToggleState (v > 0.5f, juce::dontSendNotification);
        repaint();
    });
    onKey.onClick = [this] { onAttachment->setValueAsCompleteGesture (onKey.getToggleState() ? 0.0f : 1.0f); };
    modeKey.onClick = [this] { modeAttachment->setValueAsCompleteGesture (modeKey.getToggleState() ? 0.0f : 1.0f); };
    onAttachment->sendInitialUpdate();
    modeAttachment->sendInitialUpdate();

    struct Spec { const char* id; const char* label; const char* tip; };
    const Spec specs[] = {
        { ParamIDs::strumSpeed, "SPEED", "The gap between strings, 5 to 40 ms (at a strum key's velocity 64, when velocity sets it)" },
        { ParamIDs::strumSpeedBy, "SPEED SET BY", "KNOB: the gap is SPEED's. VELOCITY: a harder strum is quicker (twice as quick at "
                                                  "127, half at 1). CONTROLLER: the CC's value does the same" },
        { ParamIDs::strumCC, "CC", "The controller that sets the speed (with SPEED SET BY on Controller)" },
        { ParamIDs::strumSpread, "SPREAD", "A little random timing on each string (up to this many ms either way), so repeated "
                                           "strums don't sound machine-made. Off: exact" },
        { ParamIDs::strumSoften, "LAST STRINGS", "How much softer the strum's last string is (the ones between in step)" },
        { ParamIDs::strumStrings, "STRINGS", "At most this many notes a strum, the lowest held: a guitar's six strings, or seven" },
        { ParamIDs::strumKeys, "STRUM KEYS", "Where the five strum keys sit: STANDARD (from C1, MIDI 24), an octave or two lower, or "
                                             "at the TOP (from MIDI 96). Move them when the instrument's own keys (its notes or "
                                             "articulation keys) are where they are" },
    };
    for (const auto& spec : specs)
    {
        auto control = std::make_unique<ParamControl> (state, spec.id, spec.label, spec.tip);
        control->setPedal();
        addAndMakeVisible (*control);
        controls.push_back (std::move (control));
    }
    startTimerHz (15);
}

StrumView::~StrumView() = default;

void StrumView::visibilityChanged()
{
    if (isVisible())
        startTimerHz (15);
    else
        stopTimer();
}

void StrumView::timerCallback()
{
    const auto program = processor.getProgram();
    const auto low = program != nullptr ? program->lowestKey() : -1;
    const auto high = program != nullptr ? program->highestKey() : -1;
    const auto octave = notenames::middleCOctave.load();
    const auto speedBy = juce::roundToInt (processor.getParameters().getRawParameterValue (ParamIDs::strumSpeedBy)->load());
    if (speedBy != shownSpeedBy)
    {
        shownSpeedBy = speedBy;
        layoutControls();
    }
    const auto serial = processor.getStrummer().getShownSerial();
    const auto base = keyBase();
    if (serial != shownSerial || low != shownLow || high != shownHigh || octave != shownOctave || base != shownBase)
    {
        shownBase = base;
        shownSerial = serial;
        shownLow = low;
        shownHigh = high;
        shownOctave = octave;
        repaint();
    }
}

bool StrumView::showsOverlapWarning() const
{
    return ! overlapping().isEmpty();
}

// The strum keys (where they are now) the instrument also uses: "notes", "articulation keys", or empty.
juce::String StrumView::overlapping() const
{
    const auto program = processor.getProgram();
    if (program == nullptr)
        return {};
    auto notes = false, switches = false;
    const auto base = keyBase();
    for (const auto& [key, name] : strumKeys)
    {
        juce::ignoreUnused (name);
        const auto k = key - Strummer::downKey + base;
        notes = notes || ! program->byKey[(size_t) k].empty();
        switches = switches || isArticulationKey (k);
    }
    return switches ? juce::String ("ARTICULATION KEYS") : notes ? juce::String ("NOTES") : juce::String();
}

juce::Rectangle<int> StrumView::keyboardArea() const
{
    const auto w = getWidth();
    return { juce::jmin (340, w / 4), 104, w - juce::jmin (340, w / 4) - 40, 70 };
}

void StrumView::resized()
{
    layoutControls();
}

void StrumView::layoutControls()
{
    onKey.setBounds (40, 150, 56, 50);
    modeKey.setBounds (160, 150, 56, 50);
    const auto keys = keyboardArea();
    auto row = juce::Rectangle<int> (keys.getX(), keys.getBottom() + 52, 560, juce::jmax (110, getHeight() - keys.getBottom() - 64));
    const auto ccShown = shownSpeedBy == 2;
    if (controls.size() > 6)
        controls[6]->setBounds (32, juce::jmax (300, getHeight() - 112), 150, 96);   // STRUM KEYS: the left column, under the keys
    for (size_t i = 0; i < juce::jmin<size_t> (6, controls.size()); ++i)
    {
        auto& c = *controls[i];
        if (i == 2)
        {
            c.setVisible (ccShown);
            if (! ccShown)
                continue;
        }
        c.setBounds (row.removeFromLeft (i == 1 ? 130 : 96));
        row.removeFromLeft (8);
    }
}

void StrumView::paint (juce::Graphics& g)
{
    const auto bounds = getLocalBounds();
    DockStyle::drawPanel (g, bounds.toFloat());
    const auto on = onKey.getToggleState();

    // The title and what it does.
    auto title = juce::Rectangle<int> (32, 30, 260, 40);
    g.setFont (juce::FontOptions (30.0f, juce::Font::bold).withStyle ("Bold Italic"));
    ParagonColours::setTextFill (g, ParagonColours::accent, title);
    g.drawText ("STRUM", title, juce::Justification::centredLeft);
    g.setColour (ParagonColours::text.withAlpha (0.75f));
    g.setFont (juce::FontOptions (11.0f));
    g.drawFittedText ("Hold a chord, then press a strum key: its notes play one after another, low to high or high to low, "
                      "like a pick across the strings.", { 32, 72, juce::jmin (290, keyboardArea().getX() - 50), 60 },
                      juce::Justification::topLeft, 4);
    g.drawFittedText ("STRUM MODE: held keys stay silent and only set the chord. Off: they sound as usual and the strum keys add "
                      "strums.", { 32, 228, juce::jmin (290, keyboardArea().getX() - 50), 60 }, juce::Justification::topLeft, 4);
    g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    for (auto* key : { &onKey, &modeKey })
    {
        g.setColour (ParagonColours::text.withAlpha (0.9f));
        g.drawText (key->getName(), key->getBounds().withSizeKeepingCentre (120, 14).translated (0, key->getHeight() / 2 + 14),
                    juce::Justification::centred);
    }
    if (! on)
    {
        g.setColour (ParagonColours::textDim);
        g.drawFittedText ("STRUM is off: PR7-O plays as before.", { 32, 270, 290, 20 }, juce::Justification::topLeft, 1);
    }
    if (controls.size() > 6)
    {
        g.setColour (ParagonColours::text.withAlpha (0.75f));
        g.setFont (juce::FontOptions (11.0f));
        const auto at = controls[6]->getBounds();
        g.drawFittedText ("Move all five strum keys when the instrument uses those keys itself.",
                          { at.getRight() + 10, at.getY() + 22, juce::jmin (150, keyboardArea().getX() - at.getRight() - 30), 50 },
                          juce::Justification::topLeft, 3);
    }

    // The keyboard: the strum keys lit and numbered, the instrument's notes bracketed.
    const auto keys = keyboardArea().toFloat();
    const auto program = processor.getProgram();
    const auto base = keyBase();
    const auto range = rangeFor (base, program.get());
    const auto lowKey = range.low, highKey = range.high;
    const auto strumAt = [base] (int standardKey) { return standardKey - Strummer::downKey + base; };
    const auto whites = numWhites (range);
    const auto ww = keys.getWidth() / (float) whites;
    std::array<float, 128> x {};
    auto i = 0;
    for (int k = lowKey; k <= highKey; ++k)
        if (! isBlack (k))
            x[(size_t) k] = keys.getX() + (float) i++ * ww;
    const auto low = program != nullptr ? program->lowestKey() : -1;
    const auto high = program != nullptr ? program->highestKey() : -1;
    const auto plays = [&] (int k) { return program != nullptr && k >= 0 && k < 128 && ! program->byKey[(size_t) k].empty(); };
    for (int k = lowKey; k <= highKey; ++k)
    {
        if (isBlack (k))
            continue;
        const auto key = juce::Rectangle<float> (x[(size_t) k], keys.getY(), ww - 1.5f, keys.getHeight());
        if (Strummer::isStrumKey (k, base))
            ParagonColours::setFill (g, ParagonColours::familyOrange, key, true, on ? 1.15f : 0.55f);
        else if (isArticulationKey (k))
            ParagonColours::setFill (g, ParagonColours::familyPink, key, true, 0.75f);
        else
            g.setColour (plays (k) ? ParagonColours::metalLight : juce::Colour (0xff2c2226));
        g.fillRoundedRectangle (key, 2.0f);
    }
    for (int k = lowKey; k <= highKey; ++k)
    {
        if (! isBlack (k))
            continue;
        const auto key = juce::Rectangle<float> (x[(size_t) k - 1] + ww * 0.65f, keys.getY(), ww * 0.7f, keys.getHeight() * 0.62f);
        if (isArticulationKey (k))
            ParagonColours::setFill (g, ParagonColours::familyPink, key, true, 0.45f);
        else
            g.setColour (plays (k) ? juce::Colour (0xff141012) : juce::Colour (0xff0d0a0b));
        g.fillRoundedRectangle (key, 1.5f);
    }
    g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    auto number = 1;
    for (const auto& [k, name] : strumKeys)
    {
        juce::ignoreUnused (name);
        g.setColour (juce::Colour (0xff1a0a0c));
        g.drawText (juce::String (number++), juce::Rectangle<float> (x[(size_t) strumAt (k)], keys.getBottom() - 18.0f, ww - 1.5f, 14.0f),
                    juce::Justification::centred);
    }
    // Brackets over the keys: the strum keys, and the instrument's notes.
    const auto bracket = [&g] (float from, float to, float y, juce::Colour colour, const juce::String& text)
    {
        juce::Path p;
        p.startNewSubPath (from, y + 8.0f);
        p.lineTo (from, y);
        p.lineTo (to, y);
        p.lineTo (to, y + 8.0f);
        const auto area = juce::Rectangle<float> (from, y - 18.0f, to - from, 16.0f);
        ParagonColours::setFill (g, colour, area.withHeight (26.0f));
        g.strokePath (p, juce::PathStrokeType (1.0f));
        g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
        ParagonColours::setTextFill (g, colour, area);
        g.drawText (text, area.expanded (40.0f, 0.0f), juce::Justification::centred);
    };
    const auto leftOf = [&] (int k) { return isBlack (k) ? x[(size_t) k - 1] + ww * 0.65f : x[(size_t) k]; };
    const auto rightOf = [&] (int k) { return isBlack (k) ? x[(size_t) k - 1] + ww * 1.35f : x[(size_t) k] + ww; };
    const auto strumFrom = x[(size_t) strumAt (Strummer::downKey)], strumTo = x[(size_t) strumAt (Strummer::chokeKey)] + ww;
    bracket (strumFrom, strumTo, keys.getY() - 14.0f, ParagonColours::familyOrange, "STRUM KEYS");
    // (brackets never run into the strum keys' own)
    const auto clearOfStrum = [&] (float from, float to) -> std::pair<float, float>
    {
        if (to <= strumFrom - ww || from >= strumTo + ww)
            return { from, to };
        return from < strumFrom ? std::pair<float, float> { from, strumFrom - ww } : std::pair<float, float> { strumTo + ww, to };
    };
    if (program != nullptr && ! program->articulations.empty())
    {
        auto lo = 127, hi = 0;
        for (const auto& a : program->articulations)
        {
            lo = juce::jmin (lo, a.lo);
            hi = juce::jmax (hi, a.hi);
        }
        const auto [from, to] = clearOfStrum (leftOf (lo), rightOf (hi));
        if (to - from > ww * 2.0f)
            bracket (from, to, keys.getY() - 14.0f, ParagonColours::familyPink, "ARTICULATION KEYS");
    }
    if (low >= 0)
    {
        const auto [from, to] = clearOfStrum (leftOf (juce::jlimit (lowKey, highKey, low)), rightOf (juce::jlimit (lowKey, highKey, high)));
        bracket (from, to, keys.getY() - 14.0f, ParagonColours::familyPink,
                 "THE INSTRUMENT'S NOTES (" + notenames::name (low) + " TO " + notenames::name (high) + "): HOLD A CHORD HERE");
    }

    // The legend: each strum key's number, name (NOTE NAMES) and what it does.
    auto legend = juce::Rectangle<float> (keys.getX(), keys.getBottom() + 10.0f, keys.getWidth(), 18.0f);
    number = 1;
    for (const auto& [k, name] : strumKeys)
    {
        const auto text = juce::String (number++) + "  " + notenames::name (strumAt (k)) + "  " + name;
        g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
        const auto w = juce::GlyphArrangement::getStringWidth (g.getCurrentFont(), text) + 16.0f;
        const auto chip = legend.removeFromLeft (w);
        legend.removeFromLeft (8.0f);
        g.setColour (juce::Colour (0xff1a0c10));
        g.fillRoundedRectangle (chip, 3.0f);
        ParagonColours::setFill (g, ParagonColours::familyOrange, chip);
        g.drawRoundedRectangle (chip.reduced (0.5f), 3.0f, 1.0f);
        ParagonColours::setTextFill (g, ParagonColours::familyOrange, chip);
        g.drawText (text, chip, juce::Justification::centred);
    }
    if (showsOverlapWarning())
    {
        g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
        const auto area = juce::Rectangle<float> (legend.getX() + 6.0f, legend.getY(), legend.getWidth() - 6.0f, 18.0f);
        ParagonColours::setTextFill (g, ParagonColours::accent, area);
        g.drawText ("THE INSTRUMENT'S " + overlapping() + " ARE ON THE STRUM KEYS: MOVE THEM WITH STRUM KEYS", area,
                    juce::Justification::centredLeft);
    }

    // The last strum: a neon line a string, a dot where each sounded.
    const auto shown = processor.getStrummer().getShown();
    auto lanes = juce::Rectangle<float> ((float) getWidth() - 470.0f, keys.getBottom() + 58.0f, 420.0f, 6.0f * 22.0f);
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    g.setColour (ParagonColours::text.withAlpha (0.85f));
    const auto caption = shown.count == 0 ? juce::String ("THE LAST STRUM'S STRINGS SHOW HERE")
                       : "LAST STRUM: " + juce::String (shown.muted ? "MUTED " : "") + (shown.up ? "UP" : "DOWN")
                         + ", " + juce::String (shown.ms[(size_t) shown.count - 1], 1) + " MS FIRST TO LAST";
    g.drawText (caption, lanes.withHeight (14.0f).translated (0.0f, -24.0f), juce::Justification::centredLeft);
    const auto span = juce::jmax (40.0f, shown.count > 0 ? shown.ms[(size_t) shown.count - 1] * 1.15f : 60.0f);
    std::array<int, Strummer::maxStrings> byPitch {};
    for (int s = 0; s < shown.count; ++s)
        byPitch[(size_t) s] = shown.notes[(size_t) s];
    std::sort (byPitch.begin(), byPitch.begin() + shown.count);
    const auto rows = juce::jmax (6, shown.count);
    for (int r = 0; r < rows; ++r)
    {
        const auto y = lanes.getY() + (float) r * (lanes.getHeight() / (float) (rows - 1));
        const auto line = juce::Rectangle<float> (lanes.getX(), y - 0.7f, lanes.getWidth(), 1.4f);
        ParagonColours::setFill (g, ParagonColours::familyPink, line, false, 0.9f);
        g.fillRect (line);
        if (r < shown.count)
        {
            const auto note = byPitch[(size_t) r];
            g.setColour (ParagonColours::text.withAlpha (0.8f));
            g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
            g.drawText (notenames::name (note), juce::Rectangle<float> (lanes.getX() - 44.0f, y - 7.0f, 40.0f, 14.0f), juce::Justification::centredRight);
            for (int s = 0; s < shown.count; ++s)
                if (shown.notes[(size_t) s] == note)
                {
                    const auto dx = lanes.getX() + 12.0f + (lanes.getWidth() - 24.0f) * shown.ms[(size_t) s] / span;
                    ParagonColours::setFill (g, ParagonColours::familyOrange, juce::Rectangle<float> (dx - 10.0f, y - 10.0f, 20.0f, 20.0f), false, 0.6f);
                    g.fillEllipse (dx - 9.0f, y - 9.0f, 18.0f, 18.0f);
                    g.setColour (ParagonColours::metalLight);
                    g.fillEllipse (dx - 5.0f, y - 5.0f, 10.0f, 10.0f);
                }
        }
    }
    g.setColour (ParagonColours::text.withAlpha (0.7f));
    g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
    g.drawText ("0 MS", juce::Rectangle<float> (lanes.getX(), lanes.getBottom() + 6.0f, 60.0f, 12.0f), juce::Justification::centredLeft);
    g.drawText (juce::String (juce::roundToInt (span)) + " MS", juce::Rectangle<float> (lanes.getRight() - 60.0f, lanes.getBottom() + 6.0f, 60.0f, 12.0f),
                juce::Justification::centredRight);
}
