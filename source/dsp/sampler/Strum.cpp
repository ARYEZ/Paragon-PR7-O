#include "Strum.h"

#include "Sfz.h"

#include <cmath>

namespace sampler
{
    double Strummer::gapMs (const Settings& s, int velocity, int controllerValue) noexcept
    {
        const auto by = s.speedBy == 1 ? velocity : s.speedBy == 2 ? controllerValue : 64;
        // Harder (or higher) is quicker: 127 halves the knob's gap, 1 doubles it, 64 is the knob's.
        const auto factor = s.speedBy == 0 ? 1.0 : std::pow (2.0, (64.0 - juce::jlimit (1, 127, by)) / 63.0);
        return juce::jlimit (1.0, 100.0, (double) s.speedMs * factor);
    }

    juce::MidiMessage Strummer::command (Command c, int a, int b) noexcept
    {
        const uint8_t data[] = { 0x7D, 'P', '7', 'O', (uint8_t) c, (uint8_t) (a & 0x7F), (uint8_t) (b & 0x7F) };
        return juce::MidiMessage::createSysExMessage (data, (int) sizeof (data));
    }

    bool Strummer::readCommand (const juce::MidiMessage& m, Command& c, int& a, int& b) noexcept
    {
        if (! m.isSysEx() || m.getSysExDataSize() != 7)
            return false;
        const auto* d = m.getSysExData();
        if (d[0] != 0x7D || d[1] != 'P' || d[2] != '7' || d[3] != 'O' || d[4] < 1 || d[4] > 3)
            return false;
        c = (Command) d[4];
        a = d[5];
        b = d[6];
        return true;
    }

    void Strummer::reset() noexcept
    {
        numPending = 0;
        held.fill (false);
        stringNote.fill (-1);
        stringChannel.fill (1);
        clock = 0;
        lastController = 64;
        wasOn = false;
    }

    int Strummer::heldCount() const noexcept
    {
        auto n = 0;
        for (auto h : held)
            n += h ? 1 : 0;
        return n;
    }

    void Strummer::add (const Event& e) noexcept
    {
        if (numPending >= (int) pending.size())
            return;   // (512 events waiting: a strum per sample; drop rather than allocate)
        // Kept in time order (stable: an event joins after those at its time).
        auto i = numPending;
        while (i > 0 && pending[(size_t) i - 1].at > e.at)
        {
            pending[(size_t) i] = pending[(size_t) i - 1];
            --i;
        }
        pending[(size_t) i] = e;
        ++numPending;
    }

    void Strummer::cancelPending (Kind kind, int note) noexcept
    {
        auto kept = 0;
        for (int i = 0; i < numPending; ++i)
        {
            const auto& e = pending[(size_t) i];
            if (! (e.kind == kind && (note < 0 || e.note == note)))
                pending[(size_t) kept++] = e;
        }
        numPending = kept;
    }

    void Strummer::emit (const Event& e, juce::MidiBuffer& out, int position) noexcept
    {
        const auto ms = [] (double seconds) { return juce::jlimit (1, 127, (int) std::lround (seconds * 1000.0)); };
        switch (e.kind)
        {
            case Kind::noteOn:
            {
                // A string struck again: its last note fades as this one starts (as does the same pitch left on another
                // string by the last chord).
                if (e.string >= 0)
                {
                    const auto fade = [&] (int note)
                    {
                        out.addEvent (command (Command::fadeKey, note, ms (refadeSeconds)), position);
                        cancelPending (Kind::fadeKey, note);
                    };
                    if (const auto old = stringNote[(size_t) e.string]; old >= 0)
                        fade (old);
                    for (int s = 0; s < maxStrings; ++s)
                        if (s != e.string && stringNote[(size_t) s] == e.note)
                        {
                            if (stringNote[(size_t) e.string] != e.note)
                                fade (e.note);
                            stringNote[(size_t) s] = -1;
                        }
                    stringNote[(size_t) e.string] = e.note;
                    stringChannel[(size_t) e.string] = e.channel;
                }
                out.addEvent (juce::MidiMessage::noteOn (e.channel, e.note, (juce::uint8) e.velocity), position);
                break;
            }
            case Kind::noteOff:
                out.addEvent (juce::MidiMessage::noteOff (e.channel, e.note), position);
                break;
            case Kind::fadeKey:   // (a MUTED strum's note, cut short)
                out.addEvent (command (Command::fadeKey, e.note, e.arg), position);
                for (auto& n : stringNote)
                    if (n == e.note)
                        n = -1;
                break;
            case Kind::fadeAll:
                out.addEvent (command (Command::fadeAll, 0, e.arg), position);
                break;
            case Kind::useSwitch:
                out.addEvent (command (Command::useSwitch, e.note, 0), position);
                break;
        }
    }

    void Strummer::flushUntil (int64_t until, juce::MidiBuffer& out) noexcept
    {
        // The earliest first, taken off before it's emitted (emitting can cancel others still waiting).
        while (numPending > 0 && pending[0].at < until)
        {
            const auto e = pending[0];
            for (int i = 1; i < numPending; ++i)
                pending[(size_t) i - 1] = pending[(size_t) i];
            --numPending;
            emit (e, out, (int) juce::jmax ((int64_t) 0, e.at - blockStart));
        }
    }

    void Strummer::letStringsGo (int64_t at, juce::MidiBuffer& out) noexcept
    {
        cancelPending (Kind::noteOn, -1);
        cancelPending (Kind::fadeKey, -1);
        const auto position = (int) juce::jmax ((int64_t) 0, at - blockStart);
        for (int s = 0; s < maxStrings; ++s)
            if (const auto n = std::exchange (stringNote[(size_t) s], (int8_t) -1); n >= 0)
                out.addEvent (juce::MidiMessage::noteOff (stringChannel[(size_t) s], n), position);
    }

    void Strummer::strum (int key, int velocity, int channel, int64_t at, const Settings& s, juce::MidiBuffer& out) noexcept
    {
        const auto position = (int) juce::jmax ((int64_t) 0, at - blockStart);
        // A new strum takes over from one still going: its strings not yet struck aren't.
        cancelPending (Kind::noteOn, -1);
        cancelPending (Kind::useSwitch, -1);

        if (key == chokeKey)
        {
            cancelPending (Kind::fadeKey, -1);
            out.addEvent (command (Command::fadeAll, 0, (int) std::lround (chokeSeconds * 1000.0)), position);
            if (s.mutedSwitch >= 0)
                out.addEvent (command (Command::useSwitch, 127, 0), position);
            stringNote.fill (-1);
            return;
        }

        // The chord: the held keys by pitch, the lowest STRINGS of them (a string each, string 0 the lowest).
        std::array<int, maxStrings> chord {};
        auto count = 0;
        const auto strings = juce::jlimit (1, maxStrings, s.strings);
        for (int n = 0; n < 128 && count < strings; ++n)
            if (held[(size_t) n])
                chord[(size_t) count++] = n;
        if (count == 0)
            return;

        const auto up = key == upKey || key == mutedUpKey;
        const auto muted = key == mutedDownKey || key == mutedUpKey;
        const auto rate = s.sampleRate > 0.0 ? s.sampleRate : 48000.0;
        const auto gap = gapMs (s, velocity, lastController);
        const auto spread = juce::jmax (0.0f, s.spreadMs);

        if (s.mutedSwitch >= 0)
            add ({ at, Kind::useSwitch, (int8_t) (muted ? s.mutedSwitch : 127), (int8_t) channel, -1, 0, 0 });

        Shown now;
        now.count = count;
        now.up = up;
        now.muted = muted;
        auto last = at;
        for (int i = 0; i < count; ++i)
        {
            const auto string = up ? count - 1 - i : i;
            const auto note = chord[(size_t) string];
            auto offsetMs = i * gap;
            if (i > 0 && spread > 0.0f)
                offsetMs += (random.nextDouble() * 2.0 - 1.0) * spread;
            auto when = at + (int64_t) std::llround (juce::jmax (0.0, offsetMs) * rate / 1000.0);
            if (i > 0)
                when = juce::jmax (when, last + 1);   // (never before the string before it)
            last = when;
            const auto softer = count > 1 ? s.softenDb * (float) i / (float) (count - 1) : 0.0f;
            // (velocity's level follows its square: a dB softer is 1/40 of a decade of velocity)
            const auto v = juce::jlimit (1, 127, (int) std::lround (velocity * std::pow (10.0, -softer / 40.0)));
            add ({ when, Kind::noteOn, (int8_t) note, (int8_t) channel, (int8_t) string, (uint8_t) v, 0 });
            if (muted && s.mutedSwitch < 0)
                add ({ when + (int64_t) std::llround (mutedHoldSeconds * rate), Kind::fadeKey, (int8_t) note, (int8_t) channel,
                       (int8_t) string, 0, (uint8_t) std::lround (mutedFadeSeconds * 1000.0) });
            now.notes[(size_t) i] = note;
            now.ms[(size_t) i] = (float) ((double) (when - at) * 1000.0 / rate);
        }
        if (muted && s.mutedSwitch >= 0)
            add ({ last, Kind::useSwitch, 127, (int8_t) channel, -1, 0, 0 });
        {
            const juce::SpinLock::ScopedLockType lock (shownLock);
            shown = now;
        }
        ++shownSerial;
        flushUntil (at + 1, out);   // (the first string now: on the strum key's own sample)
    }

    void Strummer::process (const juce::MidiBuffer& in, int numSamples, juce::MidiBuffer& out, const Settings& s) noexcept
    {
        out.clear();
        blockStart = clock;
        if (! s.on)
        {
            if (wasOn)
            {
                // Switched off: the strings let go, nothing more to come, the muted articulation back.
                numPending = 0;
                letStringsGo (clock, out);
                if (s.mutedSwitch >= 0)
                    out.addEvent (command (Command::useSwitch, 127, 0), 0);
                held.fill (false);
                wasOn = false;
            }
            for (const auto metadata : in)
                out.addEvent (metadata.getMessage(), metadata.samplePosition);
            clock += numSamples;
            return;
        }
        wasOn = true;

        for (const auto metadata : in)
        {
            const auto position = juce::jlimit (0, juce::jmax (0, numSamples - 1), metadata.samplePosition);
            const auto at = clock + position;
            flushUntil (at + 1, out);   // (what's due by now first)
            const auto message = metadata.getMessage();
            if (message.isController() && message.getControllerNumber() == s.cc)
                lastController = message.getControllerValue();
            const auto isSwitch = [&s] (int n) { return s.program != nullptr && s.program->isKeyswitch (n); };
            if (message.isNoteOn())
            {
                const auto n = message.getNoteNumber();
                if (const auto role = roleOf (n, s.keyBase); role >= 0)
                    strum (role, message.getVelocity(), message.getChannel(), at, s, out);
                else if (isSwitch (n))
                    out.addEvent (message, position);
                else
                {
                    held[(size_t) n] = true;
                    if (! s.mode)
                        out.addEvent (message, position);
                }
            }
            else if (message.isNoteOff())
            {
                const auto n = message.getNoteNumber();
                if (isStrumKey (n, s.keyBase))
                    continue;   // (a strum key let go: the strings ring on)
                if (isSwitch (n))
                {
                    out.addEvent (message, position);
                    continue;
                }
                held[(size_t) n] = false;
                if (! s.mode)
                    out.addEvent (message, position);
                if (heldCount() == 0)
                    letStringsGo (at, out);   // (the fretting hand lifted)
            }
            else
                out.addEvent (message, position);
        }
        flushUntil (clock + numSamples, out);
        clock += numSamples;
    }

    Strummer::Shown Strummer::getShown() const noexcept
    {
        const juce::SpinLock::ScopedLockType lock (shownLock);
        return shown;
    }
}
