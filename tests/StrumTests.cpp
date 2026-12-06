// STRUM (0.25.0; the owner's brief "strum acoustic guitar SFZ libraries"): the strummer's notes (order, timing to the
// sample, velocity, the private fades) and what it does to the sound through the whole plug-in.
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "PluginTestUtils.h"
#include "dsp/sampler/Strum.h"
#include "rigs/Rig.h"

#include <cmath>

using Catch::Matchers::WithinAbs;
using sampler::Strummer;

namespace
{
    constexpr double rate = 48000.0;
    const std::array<int, 6> chordKeys { 40, 45, 50, 55, 59, 64 };   // E2 A2 D3 G3 B3 E4: a guitar's open strings

    struct Played
    {
        int position = 0;
        juce::MidiMessage message;
    };

    // Runs MIDI (absolute sample positions) through a strummer in blocks of `block`, gathering what comes out.
    std::vector<Played> strumThrough (Strummer& strummer, const std::vector<Played>& in, int total, const Strummer::Settings& s,
                                      int block = 256)
    {
        std::vector<Played> out;
        juce::MidiBuffer blockIn, blockOut;
        for (int start = 0; start < total; start += block)
        {
            const auto n = juce::jmin (block, total - start);
            blockIn.clear();
            for (const auto& p : in)
                if (p.position >= start && p.position < start + n)
                    blockIn.addEvent (p.message, p.position - start);
            strummer.process (blockIn, n, blockOut, s);
            for (const auto m : blockOut)
                out.push_back ({ start + m.samplePosition, m.getMessage() });
        }
        return out;
    }

    std::vector<Played> chordThen (int strumKey, int velocity, int strumAt, int chordAt = 0)
    {
        std::vector<Played> in;
        for (auto k : chordKeys)
            in.push_back ({ chordAt, juce::MidiMessage::noteOn (1, k, (juce::uint8) 100) });
        in.push_back ({ strumAt, juce::MidiMessage::noteOn (1, strumKey, (juce::uint8) velocity) });
        return in;
    }

    std::vector<Played> noteOns (const std::vector<Played>& played)
    {
        std::vector<Played> ons;
        for (const auto& p : played)
            if (p.message.isNoteOn())
                ons.push_back (p);
        return ons;
    }

    Strummer::Settings plain (float speedMs = 10.0f)
    {
        Strummer::Settings s;
        s.on = true;
        s.mode = true;
        s.speedMs = speedMs;
        s.speedBy = 0;      // the knob alone
        s.spreadMs = 0.0f;  // no random timing
        s.softenDb = 0.0f;
        s.sampleRate = rate;
        return s;
    }

    // The whole plug-in, each chord key a steady tone at its own level (so each string's start is a step of its own size).
    struct Plugin
    {
        Plugin()
        {
            processor.setPlayConfigDetails (0, 2, rate, 256);
            processor.prepareToPlay (rate, 256);
            std::vector<testkit::Tone> tones;
            for (size_t i = 0; i < chordKeys.size(); ++i)
                tones.push_back ({ chordKeys[i], testkit::tone ([] (double) { return 1.0; }, 1.0, 1.8, 1.0f, 1, rate), 0.0f,
                                   juce::Decibels::gainToDecibels (0.01f * (float) (i + 1)) });
            testkit::useTones (processor, tones);
        }

        std::vector<float> render (const std::vector<Played>& in, int total)
        {
            std::vector<float> out;
            juce::AudioBuffer<float> buffer (2, 256);
            juce::MidiBuffer midi;
            for (int start = 0; start < total; start += 256)
            {
                midi.clear();
                for (const auto& p : in)
                    if (p.position >= start && p.position < start + 256)
                        midi.addEvent (p.message, p.position - start);
                processor.processBlock (buffer, midi);
                for (int i = 0; i < 256; ++i)
                    out.push_back (buffer.getSample (0, i));
            }
            return out;
        }

        ParagonX1AudioProcessor processor;
    };

    // Where the output steps up: each string's first sample, and the step's size.
    std::vector<std::pair<int, float>> stepsIn (const std::vector<float>& out)
    {
        std::vector<std::pair<int, float>> steps;
        for (size_t i = 1; i < out.size(); ++i)
            if (out[i] - out[i - 1] > 0.001f)
                steps.push_back ({ (int) i, out[i] - out[i - 1] });
        return steps;
    }

    float rmsOver (const std::vector<float>& out, int from, int to)
    {
        double sum = 0.0;
        for (int i = from; i < to; ++i)
            sum += (double) out[(size_t) i] * out[(size_t) i];
        return (float) std::sqrt (sum / juce::jmax (1, to - from));
    }
}

TEST_CASE ("STRUM 0.25.0: a 6-note chord strummed down starts in pitch order, each the set gap apart, to the sample", "[strum]")
{
    Strummer strummer;
    const auto ons = noteOns (strumThrough (strummer, chordThen (Strummer::downKey, 100, 1000), 8000, plain (10.0f)));
    REQUIRE (ons.size() == 6);
    for (size_t i = 0; i < 6; ++i)
    {
        INFO (i);
        CHECK (ons[i].message.getNoteNumber() == chordKeys[i]);
        CHECK (ons[i].position == 1000 + (int) i * 480);   // the first on the strum key's own sample, then 10 ms apart
        CHECK (ons[i].message.getVelocity() == 100);
    }

    // Across block edges (blocks of 100: strings land in later blocks) the times are the same.
    Strummer again;
    const auto small = noteOns (strumThrough (again, chordThen (Strummer::downKey, 100, 1037), 8000, plain (10.0f), 100));
    REQUIRE (small.size() == 6);
    for (size_t i = 0; i < 6; ++i)
        CHECK (small[i].position == 1037 + (int) i * 480);

    // In the sound: six steps, low string first, each 480 samples after the last.
    Plugin r;
    testkit::set (r.processor, ParamIDs::strumOn, 1.0f);
    testkit::set (r.processor, ParamIDs::strumSpeedBy, 0.0f);
    testkit::set (r.processor, ParamIDs::strumSpeed, 10.0f);
    testkit::set (r.processor, ParamIDs::strumSpread, 0.0f);
    testkit::set (r.processor, ParamIDs::strumSoften, 0.0f);
    const auto steps = stepsIn (r.render (chordThen (Strummer::downKey, 100, 1000), 6000));
    REQUIRE (steps.size() == 6);
    for (size_t i = 0; i < 6; ++i)
    {
        INFO (i);
        CHECK (steps[i].first == 1000 + (int) i * 480);
        if (i > 0)   // (each key's tone is a step of its own size: 1, 2... 6 hundredths)
            CHECK_THAT (steps[i].second / steps[0].second, WithinAbs ((double) (i + 1), 0.05));
    }
}

TEST_CASE ("STRUM 0.25.0: up is the reverse order; at most STRINGS notes, the lowest", "[strum]")
{
    Strummer strummer;
    const auto ons = noteOns (strumThrough (strummer, chordThen (Strummer::upKey, 100, 500), 8000, plain (10.0f)));
    REQUIRE (ons.size() == 6);
    for (size_t i = 0; i < 6; ++i)
    {
        CHECK (ons[i].message.getNoteNumber() == chordKeys[5 - i]);
        CHECK (ons[i].position == 500 + (int) i * 480);
    }

    // Eight keys held: six strings (the lowest six), or seven with STRINGS 7.
    std::vector<Played> eight;
    for (auto k : { 40, 45, 50, 55, 59, 64, 67, 71 })
        eight.push_back ({ 0, juce::MidiMessage::noteOn (1, k, (juce::uint8) 100) });
    eight.push_back ({ 300, juce::MidiMessage::noteOn (1, Strummer::downKey, (juce::uint8) 100) });
    Strummer six;
    const auto sixOns = noteOns (strumThrough (six, eight, 8000, plain()));
    REQUIRE (sixOns.size() == 6);
    CHECK (sixOns.back().message.getNoteNumber() == 64);
    auto sevenStrings = plain();
    sevenStrings.strings = 7;
    Strummer seven;
    const auto sevenOns = noteOns (strumThrough (seven, eight, 8000, sevenStrings));
    REQUIRE (sevenOns.size() == 7);
    CHECK (sevenOns.back().message.getNoteNumber() == 67);
}

TEST_CASE ("STRUM 0.25.0: velocity (or the CC) sets the gap; SPREAD stays within its ms; LAST STRINGS softer", "[strum]")
{
    auto byVelocity = plain (12.0f);
    byVelocity.speedBy = 1;
    const auto gapOf = [&] (int velocity, const Strummer::Settings& s)
    {
        Strummer strummer;
        const auto ons = noteOns (strumThrough (strummer, chordThen (Strummer::downKey, velocity, 200), 12000, s));
        REQUIRE (ons.size() == 6);
        return (ons[5].position - ons[0].position) / 5.0;
    };
    CHECK_THAT (gapOf (64, byVelocity), WithinAbs (12.0 * 48.0, 1.0));          // the knob's gap at 64
    CHECK_THAT (gapOf (127, byVelocity), WithinAbs (6.0 * 48.0, 1.0));          // hard: twice as quick
    CHECK_THAT (gapOf (1, byVelocity), WithinAbs (24.0 * 48.0, 1.0));           // soft: twice as slow
    CHECK (gapOf (110, byVelocity) < gapOf (40, byVelocity));
    CHECK_THAT (gapOf (1, plain (12.0f)), WithinAbs (12.0 * 48.0, 1.0));        // the knob alone: velocity doesn't

    // By a controller: its value as velocity was.
    auto byCC = plain (12.0f);
    byCC.speedBy = 2;
    byCC.cc = 21;
    Strummer cc;
    auto in = chordThen (Strummer::downKey, 64, 400);
    in.insert (in.begin(), { 0, juce::MidiMessage::controllerEvent (1, 21, 127) });
    const auto ccOns = noteOns (strumThrough (cc, in, 12000, byCC));
    REQUIRE (ccOns.size() == 6);
    CHECK (ccOns[1].position - ccOns[0].position == 288);   // 6 ms

    // SPREAD: every string within +-3 ms of its even place, in order, the first exactly on time.
    auto spread = plain (10.0f);
    spread.spreadMs = 3.0f;
    for (int round = 0; round < 20; ++round)
    {
        Strummer s;
        const auto ons = noteOns (strumThrough (s, chordThen (Strummer::downKey, 100, 100), 8000, spread));
        REQUIRE (ons.size() == 6);
        CHECK (ons[0].position == 100);
        for (size_t i = 1; i < 6; ++i)
        {
            CHECK (std::abs (ons[i].position - (100 + (int) i * 480)) <= 144);
            CHECK (ons[i].position > ons[i - 1].position);
        }
    }

    // LAST STRINGS: the last string's velocity that many dB softer (velocity's level is its square).
    auto softer = plain();
    softer.softenDb = 6.0f;
    Strummer s;
    const auto ons = noteOns (strumThrough (s, chordThen (Strummer::downKey, 100, 100), 8000, softer));
    REQUIRE (ons.size() == 6);
    CHECK (ons[0].message.getVelocity() == 100);
    CHECK (ons[5].message.getVelocity() == (int) std::lround (100.0 * std::pow (10.0, -6.0 / 40.0)));
    CHECK (ons[3].message.getVelocity() < ons[1].message.getVelocity());
}

TEST_CASE ("STRUM 0.25.0: STRUM MODE: held keys silent until a strum; off, they sound and strums add to them", "[strum]")
{
    Plugin r;
    testkit::set (r.processor, ParamIDs::strumOn, 1.0f);
    testkit::set (r.processor, ParamIDs::strumSpeedBy, 0.0f);
    testkit::set (r.processor, ParamIDs::strumSpread, 0.0f);
    auto out = r.render (chordThen (Strummer::downKey, 100, 4000), 9000);
    CHECK (rmsOver (out, 0, 4000) == 0.0f);        // the chord held: nothing
    CHECK (rmsOver (out, 6000, 8000) > 0.01f);      // strummed: all six

    // STRUM MODE off: the held keys sound at once (as without STRUM).
    Plugin open;
    testkit::set (open.processor, ParamIDs::strumOn, 1.0f);
    testkit::set (open.processor, ParamIDs::strumMode, 0.0f);
    out = open.render (chordThen (Strummer::downKey, 100, 4000), 6000);
    CHECK (rmsOver (out, 500, 3500) > 0.01f);

    // The strum keys never sound, and an instrument's keyswitch keys aren't chord notes (they still switch).
    Strummer strummer;
    auto program = std::make_shared<sampler::Program>();
    program->swLoKey = 36;
    program->swHiKey = 37;
    auto s = plain();
    s.program = program.get();
    std::vector<Played> in { { 0, juce::MidiMessage::noteOn (1, 36, (juce::uint8) 100) }, { 0, juce::MidiMessage::noteOn (1, 52, (juce::uint8) 100) },
                             { 100, juce::MidiMessage::noteOn (1, Strummer::downKey, (juce::uint8) 100) } };
    const auto played = strumThrough (strummer, in, 4000, s);
    const auto ons = noteOns (played);
    REQUIRE (ons.size() == 2);
    CHECK (ons[0].message.getNoteNumber() == 36);    // the keyswitch passed on at once
    CHECK (ons[0].position == 0);
    CHECK (ons[1].message.getNoteNumber() == 52);    // the only chord note
    for (const auto& p : played)
        CHECK_FALSE ((p.message.isNoteOnOrOff() && Strummer::isStrumKey (p.message.getNoteNumber())));
}

TEST_CASE ("STRUM 0.25.0: a re-strum fades each string's last note within 8 ms; CHOKE silences everything within 10 ms", "[strum]")
{
    // The notes: the second strum fades each string's note as that string is struck again.
    {
        Strummer strummer;
        auto in = chordThen (Strummer::downKey, 100, 100);
        in.push_back ({ 20000, juce::MidiMessage::noteOn (1, Strummer::downKey, (juce::uint8) 100) });
        const auto played = strumThrough (strummer, in, 30000, plain (10.0f));
        auto fades = 0;
        for (const auto& p : played)
        {
            Strummer::Command c;
            int a = 0, b = 0;
            if (Strummer::readCommand (p.message, c, a, b) && c == Strummer::Command::fadeKey)
            {
                ++fades;
                const auto string = (int) (std::find (chordKeys.begin(), chordKeys.end(), a) - chordKeys.begin());
                CHECK (p.position == 20000 + string * 480);   // as its string is struck again
                CHECK (b == 8);
            }
        }
        CHECK (fades == 6);
    }

    // The sound: one string held ringing, struck again: its first note gone 8 ms after the second starts.
    Plugin r;
    testkit::set (r.processor, ParamIDs::strumOn, 1.0f);
    testkit::set (r.processor, ParamIDs::strumSpeedBy, 0.0f);
    testkit::set (r.processor, ParamIDs::strumSpread, 0.0f);
    std::vector<Played> in { { 0, juce::MidiMessage::noteOn (1, 64, (juce::uint8) 100) },
                             { 1000, juce::MidiMessage::noteOn (1, Strummer::downKey, (juce::uint8) 100) },
                             { 20000, juce::MidiMessage::noteOn (1, Strummer::downKey, (juce::uint8) 100) } };
    auto out = r.render (in, 30000);
    const auto level = out[10000];
    CHECK (level > 0.01f);
    // Two notes of one tone overlap only for the fade: by 8 ms after the re-strum it's one note's level again.
    CHECK_THAT (out[20000 + 384 + 50], WithinAbs (level, level * 0.02));
    CHECK (out[20000 + 192] > level * 1.2f);    // (half way through the fade both are heard)

    // CHOKE: the strummed chord gone within 10 ms.
    Plugin c;
    testkit::set (c.processor, ParamIDs::strumOn, 1.0f);
    testkit::set (c.processor, ParamIDs::strumSpread, 0.0f);
    auto choked = chordThen (Strummer::downKey, 100, 1000);
    choked.push_back ({ 20000, juce::MidiMessage::noteOn (1, Strummer::chokeKey, (juce::uint8) 100) });
    out = c.render (choked, 26000);
    CHECK (rmsOver (out, 18000, 20000) > 0.01f);
    CHECK (rmsOver (out, 20000 + 480 + 10, 24000) == 0.0f);

    // MUTED: short (no muted articulation: each note fades after 45 ms over 25 ms).
    Plugin m;
    testkit::set (m.processor, ParamIDs::strumOn, 1.0f);
    testkit::set (m.processor, ParamIDs::strumSpread, 0.0f);
    testkit::set (m.processor, ParamIDs::strumSpeedBy, 0.0f);
    out = m.render ({ { 0, juce::MidiMessage::noteOn (1, 64, (juce::uint8) 100) },
                      { 1000, juce::MidiMessage::noteOn (1, Strummer::mutedDownKey, (juce::uint8) 100) } }, 12000);
    CHECK (out[1000 + 1000] > 0.01f);                 // sounding 20 ms in
    CHECK (rmsOver (out, 1000 + 3500, 12000) == 0.0f);   // gone by 73 ms
}

TEST_CASE ("STRUM 0.25.0: letting go of the chord lets the strings go; STRUM off passes everything through as before", "[strum]")
{
    Strummer strummer;
    auto in = chordThen (Strummer::downKey, 100, 100);
    for (auto k : chordKeys)
        in.push_back ({ 9000, juce::MidiMessage::noteOff (1, k) });
    const auto played = strumThrough (strummer, in, 12000, plain());
    auto offs = 0;
    for (const auto& p : played)
        if (p.message.isNoteOff())
        {
            ++offs;
            CHECK (p.position == 9000);
        }
    CHECK (offs == 6);

    // STRUM off: the MIDI out is the MIDI in, event for event (the strum keys play as notes).
    Strummer off;
    Strummer::Settings offSettings;
    std::vector<Played> mixed { { 0, juce::MidiMessage::noteOn (1, 60, (juce::uint8) 90) }, { 7, juce::MidiMessage::controllerEvent (1, 1, 30) },
                                { 300, juce::MidiMessage::noteOn (1, Strummer::downKey, (juce::uint8) 100) }, { 900, juce::MidiMessage::noteOff (1, 60) } };
    const auto through = strumThrough (off, mixed, 2000, offSettings);
    REQUIRE (through.size() == mixed.size());
    for (size_t i = 0; i < mixed.size(); ++i)
    {
        CHECK (through[i].position == mixed[i].position);
        CHECK (through[i].message.getDescription() == mixed[i].message.getDescription());
    }

    // ...and the plug-in's sound with STRUM off is the sound without any strummer: the chord at once, sample for sample.
    Plugin a, b;
    const auto chord = chordThen (60, 100, 3000);
    const auto withOff = a.render (chord, 6000);
    testkit::set (b.processor, ParamIDs::strumOn, 1.0f);
    testkit::set (b.processor, ParamIDs::strumOn, 0.0f);
    const auto again = b.render (chord, 6000);
    REQUIRE (withOff.size() == again.size());
    auto differ = 0;
    for (size_t i = 0; i < withOff.size(); ++i)
        differ += withOff[i] != again[i] ? 1 : 0;
    CHECK (differ == 0);
    CHECK (withOff[0] > 0.001f);          // the whole chord from its first sample...
    CHECK (stepsIn (withOff).empty());    // ...with no string coming later
}

TEST_CASE ("STRUM 0.25.0: off by default; old projects and presets open with STRUM off", "[strum]")
{
    ParagonX1AudioProcessor fresh;
    CHECK (fresh.getParameters().getParameter (ParamIDs::strumOn)->getValue() < 0.5f);
    CHECK (fresh.getParameters().getParameter (ParamIDs::strumMode)->getValue() > 0.5f);

    // An old project (saved before STRUM: no strum parameters in it) on a PR7-O whose STRUM was on.
    ParagonX1AudioProcessor old;
    juce::MemoryBlock state;
    old.getStateInformation (state);
    auto xml = juce::AudioProcessor::getXmlFromBinary (state.getData(), (int) state.getSize());
    REQUIRE (xml != nullptr);
    std::vector<juce::XmlElement*> strumParams;
    for (auto* e : xml->getChildIterator())
        if (e->getStringAttribute ("id").startsWith ("strum"))
            strumParams.push_back (e);
    CHECK_FALSE (strumParams.empty());
    for (auto* e : strumParams)
        xml->removeChildElement (e, true);
    juce::MemoryBlock oldState;
    juce::AudioProcessor::copyXmlToBinary (*xml, oldState);
    ParagonX1AudioProcessor reopened;
    testkit::set (reopened, ParamIDs::strumOn, 1.0f);
    reopened.setStateInformation (oldState.getData(), (int) oldState.getSize());
    CHECK (reopened.getParameters().getParameter (ParamIDs::strumOn)->getValue() < 0.5f);

    // An old preset (no strum parameters in its file), loaded on a PR7-O whose STRUM was on: off again.
    const auto folder = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("ParagonX1StrumTests")
                            .getChildFile (juce::Uuid().toString());
    {
        ParagonX1AudioProcessor p;
        p.useRigFolder (folder);
        auto preset = p.captureRig();
        for (auto it = preset.parameters.begin(); it != preset.parameters.end();)
            it = it->first.startsWith ("strum") ? preset.parameters.erase (it) : std::next (it);
        preset.name = "Old Sound";
        const auto file = p.getRigLibrary().saveAsNew (preset);
        REQUIRE (file.existsAsFile());
        CHECK_FALSE (file.loadFileAsString().contains ("strumOn"));
        testkit::set (p, ParamIDs::strumOn, 1.0f);
        testkit::set (p, ParamIDs::strumKeys, 2.0f);   // (0.26.0: and STRUM KEYS back on Standard)
        const auto* entry = p.getRigLibrary().find (file);
        REQUIRE (entry != nullptr);
        p.loadRig (*entry);
        CHECK (p.getParameters().getParameter (ParamIDs::strumOn)->getValue() < 0.5f);
        CHECK (juce::roundToInt (p.getParameters().getRawParameterValue (ParamIDs::strumKeys)->load()) == 0);
    }
    folder.deleteRecursively();
}

TEST_CASE ("STRUM 0.26.0: STRUM KEYS moves all five together; the keys left behind are chord notes or switches again", "[strum]")
{
    // Each place: DOWN strums low to high from its own key, UP the reverse, CHOKE fades, to the sample; the standard keys
    // (24-31) are then plain chord notes.
    for (int choice = 0; choice < ParamIDs::strumKeysNames.size(); ++choice)
    {
        const auto base = Strummer::keyBaseFor (choice);
        INFO ("STRUM KEYS " << ParamIDs::strumKeysNames[choice] << ", DOWN at " << base);
        CHECK (base == std::array<int, 4> { 24, 12, 0, 96 }[(size_t) choice]);
        CHECK (Strummer::roleOf (base, base) == Strummer::downKey);
        CHECK (Strummer::roleOf (base + 2, base) == Strummer::upKey);
        CHECK (Strummer::roleOf (base + 4, base) == Strummer::mutedDownKey);
        CHECK (Strummer::roleOf (base + 5, base) == Strummer::mutedUpKey);
        CHECK (Strummer::roleOf (base + 7, base) == Strummer::chokeKey);
        for (const auto k : { base + 1, base + 3, base + 6, base - 1, base + 8 })
            CHECK (Strummer::roleOf (k, base) == -1);

        auto s = plain (10.0f);
        s.keyBase = base;
        Strummer down;
        auto in = chordThen (Strummer::downKey, 100, 1000);
        in.back().message = juce::MidiMessage::noteOn (1, base, (juce::uint8) 100);
        auto ons = noteOns (strumThrough (down, in, 8000, s));
        REQUIRE (ons.size() == 6);
        for (size_t i = 0; i < 6; ++i)
        {
            CHECK (ons[i].message.getNoteNumber() == chordKeys[i]);
            CHECK (ons[i].position == 1000 + (int) i * 480);
        }
        Strummer up;
        in.back().message = juce::MidiMessage::noteOn (1, base + 2, (juce::uint8) 100);
        ons = noteOns (strumThrough (up, in, 8000, s));
        REQUIRE (ons.size() == 6);
        CHECK (ons.front().message.getNoteNumber() == chordKeys.back());

        if (base != Strummer::downKey)
        {
            // The standard DOWN key is now a chord note: held (silent in STRUM MODE), then strummed as the lowest string.
            Strummer moved;
            std::vector<Played> notes { { 0, juce::MidiMessage::noteOn (1, 24, (juce::uint8) 100) },
                                        { 0, juce::MidiMessage::noteOn (1, 52, (juce::uint8) 100) },
                                        { 500, juce::MidiMessage::noteOn (1, base, (juce::uint8) 100) } };
            ons = noteOns (strumThrough (moved, notes, 4000, s));
            REQUIRE (ons.size() == 2);
            CHECK (ons[0].message.getNoteNumber() == 24);
            CHECK (ons[0].position == 500);
            CHECK (ons[1].message.getNoteNumber() == 52);
        }
    }

    // The MDM guitar's layout: articulation keys on the white keys A0-A1 (21-33), five of them on the standard strum keys.
    // Standard: 28 strums (MUTED DOWN). Octave down: 28 passes on as the articulation it is, at once; 12 strums.
    auto program = std::make_shared<sampler::Program>();
    program->swLoKey = 21;
    program->swHiKey = 33;
    auto s = plain();
    s.program = program.get();
    std::vector<Played> in { { 0, juce::MidiMessage::noteOn (1, 52, (juce::uint8) 100) },
                             { 100, juce::MidiMessage::noteOn (1, 28, (juce::uint8) 100) },
                             { 1000, juce::MidiMessage::noteOn (1, 12, (juce::uint8) 100) } };
    Strummer standard;
    auto ons = noteOns (strumThrough (standard, in, 4000, s));
    REQUIRE (ons.size() == 1);                       // 28 strummed the chord (52); 12 is nothing there
    CHECK (ons[0].message.getNoteNumber() == 52);
    CHECK (ons[0].position == 100);
    s.keyBase = Strummer::keyBaseFor (1);
    Strummer lower;
    ons = noteOns (strumThrough (lower, in, 4000, s));
    REQUIRE (ons.size() == 2);
    CHECK (ons[0].message.getNoteNumber() == 28);    // the articulation key, passed on on its own sample
    CHECK (ons[0].position == 100);
    CHECK (ons[1].message.getNoteNumber() == 52);    // strummed by 12
    CHECK (ons[1].position == 1000);
}

TEST_CASE ("STRUM 0.26.0: STRUM KEYS reaches the strummer through the plug-in; old projects open on Standard", "[strum]")
{
    Plugin octave;
    testkit::set (octave.processor, ParamIDs::strumOn, 1.0f);
    testkit::set (octave.processor, ParamIDs::strumKeys, 1.0f);
    CHECK (octave.processor.getStrumSettings().keyBase == 12);
    auto in = chordThen (Strummer::downKey, 100, 1000);
    in.back().message = juce::MidiMessage::noteOn (1, 12, (juce::uint8) 100);
    const auto out = octave.render (in, 8000);
    CHECK (rmsOver (out, 200, 900) < 1.0e-6f);       // STRUM MODE: silent until the strum
    const auto steps = stepsIn (out);
    REQUIRE (! steps.empty());
    CHECK (steps.front().first == 1000);              // the strum on 12's own sample

    ParagonX1AudioProcessor fresh;
    CHECK (juce::roundToInt (fresh.getParameters().getRawParameterValue (ParamIDs::strumKeys)->load()) == 0);
    juce::MemoryBlock state;
    fresh.getStateInformation (state);
    auto xml = juce::AudioProcessor::getXmlFromBinary (state.getData(), (int) state.getSize());
    REQUIRE (xml != nullptr);
    for (auto* e : xml->getChildIterator())
        if (e->getStringAttribute ("id") == ParamIDs::strumKeys)
        {
            xml->removeChildElement (e, true);
            break;
        }
    juce::MemoryBlock oldState;
    juce::AudioProcessor::copyXmlToBinary (*xml, oldState);
    ParagonX1AudioProcessor reopened;
    testkit::set (reopened, ParamIDs::strumKeys, 3.0f);
    reopened.setStateInformation (oldState.getData(), (int) oldState.getSize());
    CHECK (juce::roundToInt (reopened.getParameters().getRawParameterValue (ParamIDs::strumKeys)->load()) == 0);
    CHECK (reopened.getStrumSettings().keyBase == 24);
}
