#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

#include <array>
#include <atomic>
#include <cstdint>

// STRUM (PR7-O 0.25.0; the owner's brief "strum acoustic guitar SFZ libraries", our own design and code). A chord played
// on a sampler starts every note on the same sample, like a keyboard; a real strum hits the strings one after another.
// The Strummer sits between the MIDI and the sampler and rewrites the notes:
//
// - STRUM off: everything passes through untouched (the sampler plays as before).
// - STRUM on: the strum keys (notes 24-31: DOWN, UP, MUTED DOWN, MUTED UP, CHOKE) never reach the sampler. Pressing one
//   plays the keys held (the chord; not the instrument's keyswitches), ordered by pitch as strings would be (a sampler
//   knows nothing of strings): at most STRINGS of them (6, or 7), the lowest; DOWN low to high, UP high to low. The first
//   note sounds on the strum key's own sample; each next one the gap later (SPEED, set by the knob alone, or scaled by
//   the strum key's velocity or a controller: 2x quicker at 127, 2x slower at 1, the knob at 64), plus up to +-SPREAD ms
//   of random timing (never before the string before it). Each note's velocity is the strum key's, the last string up to
//   LAST STRINGS dB softer.
// - STRUM MODE (with STRUM on): held keys only set the chord and make no sound; off, they sound as usual and the strum
//   keys add strums.
// - A string struck again fades its last note over `refadeSeconds` (8 ms) as the new one starts, as a real string's
//   vibration stops when it's struck again. MUTED strums are short: played under the instrument's muted articulation
//   when it has one (`mutedSwitch`), else each note fades `mutedFadeSeconds` after `mutedHoldSeconds`. CHOKE fades
//   everything sounding over `chokeSeconds`. Letting go of the whole chord lets the strings go (their usual release),
//   as lifting the fretting hand damps them.
//
// Quick fades and the muted articulation reach the sampler as small private SysEx messages (`command`), placed on the
// exact sample like the notes: sampler::Sampler acts on them in its own MIDI loop.
namespace sampler
{
    struct Program;

    class Strummer
    {
    public:
        // The strum keys at their standard place (STRUM KEYS "Standard", the lowest at MIDI 24). 0.26.0: STRUM KEYS moves the
        // five together (`keyBase`, the place of DOWN): an instrument's own articulation keys can sit on 24-31 (the MDM
        // guitar's A0-A1 switches). These constants stay the strummer's names for what each does.
        static constexpr int downKey = 24, upKey = 26, mutedDownKey = 28, mutedUpKey = 29, chokeKey = 31;
        static constexpr int lowestStrumKey = downKey, highestStrumKey = chokeKey;
        static bool isStrumKey (int note, int keyBase = downKey) noexcept { return roleOf (note, keyBase) >= 0; }
        // A key played -> what it does (downKey...chokeKey), or -1 when it isn't a strum key where they are now.
        static int roleOf (int note, int keyBase = downKey) noexcept
        {
            const auto role = note - keyBase + downKey;
            return role == downKey || role == upKey || role == mutedDownKey || role == mutedUpKey || role == chokeKey ? role : -1;
        }
        // STRUM KEYS' choices (strumKeysNames, by index): where DOWN is.
        static constexpr int keyBases[] = { 24, 12, 0, 96 };
        static int keyBaseFor (int choice) noexcept { return keyBases[juce::jlimit (0, 3, choice)]; }
        static constexpr int maxStrings = 7;
        static constexpr double refadeSeconds = 0.008, chokeSeconds = 0.010, mutedHoldSeconds = 0.045, mutedFadeSeconds = 0.025;

        struct Settings
        {
            bool on = false, mode = true;
            float speedMs = 12.0f;
            int speedBy = 1;           // 0 the knob alone, 1 the strum key's velocity, 2 a controller
            int cc = 21;
            float spreadMs = 2.0f;
            float softenDb = 2.0f;     // the last string this much softer (the others in between)
            int strings = 6;
            int keyBase = downKey;     // STRUM KEYS: where DOWN is (the others follow it)
            int mutedSwitch = -1;      // the instrument's muted articulation's keyswitch, if it has one
            double sampleRate = 48000.0;
            const Program* program = nullptr;   // (its keyswitch keys aren't chord notes)
        };

        // The gap between strings for a strum key's velocity (or the controller's value), as SPEED SET BY says.
        static double gapMs (const Settings&, int velocity, int controllerValue) noexcept;

        // The private messages to the sampler: 0x7D (non-commercial) "P7O", a command and two bytes.
        enum class Command : uint8_t { fadeKey = 1, fadeAll = 2, useSwitch = 3 };
        static juce::MidiMessage command (Command, int a, int b) noexcept;
        static bool readCommand (const juce::MidiMessage&, Command&, int& a, int& b) noexcept;

        // Rewrites one block's MIDI (positions 0..numSamples-1) into `out` (cleared first). Notes due after this block
        // are kept for the next ones.
        Strummer() noexcept { reset(); }

        void process (const juce::MidiBuffer& in, int numSamples, juce::MidiBuffer& out, const Settings&) noexcept;
        void reset() noexcept;

        // The last strum, for the screen (any thread): its notes in the order played and their times (ms after the first).
        struct Shown
        {
            int count = 0;
            bool up = false, muted = false;
            std::array<int, maxStrings> notes {};
            std::array<float, maxStrings> ms {};
        };
        Shown getShown() const noexcept;
        int getShownSerial() const noexcept { return shownSerial.load(); }
        int getPendingCount() const noexcept { return numPending; }   // (tests)

    private:
        enum class Kind : uint8_t { noteOn, noteOff, fadeKey, fadeAll, useSwitch };
        struct Event
        {
            int64_t at = 0;
            Kind kind = Kind::noteOn;
            int8_t note = 0, channel = 1, string = -1;
            uint8_t velocity = 0, arg = 0;
        };

        void add (const Event&) noexcept;
        void emit (const Event&, juce::MidiBuffer& out, int position) noexcept;
        void flushUntil (int64_t until, juce::MidiBuffer& out) noexcept;   // pending events before `until`
        void strum (int key, int velocity, int channel, int64_t at, const Settings&, juce::MidiBuffer& out) noexcept;
        void letStringsGo (int64_t at, juce::MidiBuffer& out) noexcept;
        void cancelPending (Kind, int note) noexcept;
        int heldCount() const noexcept;

        std::array<Event, 512> pending {};
        int numPending = 0;
        std::array<bool, 128> held {};            // chord keys down (strum keys and keyswitches aside)
        std::array<int8_t, maxStrings> stringNote {};   // what each string sounds (-1: nothing)
        std::array<int8_t, maxStrings> stringChannel {};
        int64_t clock = 0, blockStart = 0;
        int lastController = 64;
        bool wasOn = false;
        juce::Random random { 0x5747 };

        mutable juce::SpinLock shownLock;
        Shown shown;
        std::atomic<int> shownSerial { 0 };
    };
}
