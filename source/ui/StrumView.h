#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "PluginProcessor.h"
#include "ui/SynthControls.h"

#include <memory>
#include <vector>

// THE STRUM TAB (PR7-O 0.25.0; the owner's brief, after the mock-up: "Build it"): the front panel's view for STRUM, beside
// ARTWORK / STAGE / REGIONS. STRUM ON and STRUM MODE (pedal keys); a keyboard with the strum keys (sampler::Strummer's,
// numbered, named under it as NOTE NAMES says) and the loaded instrument's notes bracketed (a warning when they reach the
// strum keys); SPEED, SPEED SET BY, its CC (shown for Controller), SPREAD, LAST STRINGS, STRINGS; and the last strum's
// strings, each a neon line with a dot where it sounded (ms after the first).
class StrumView final : public juce::Component, private juce::Timer
{
public:
    explicit StrumView (ParagonX1AudioProcessor&);
    ~StrumView() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;

    // (tests)
    juce::TextButton& getOnKey() noexcept { return onKey; }
    juce::TextButton& getModeKey() noexcept { return modeKey; }
    int getNumControls() const noexcept { return (int) controls.size(); }
    ParamControl& getControl (int i) noexcept { return *controls[(size_t) i]; }
    bool showsOverlapWarning() const;
    juce::String overlapping() const;   // what of the instrument's is on the strum keys: "NOTES", "ARTICULATION KEYS" or empty
    juce::Rectangle<int> keyboardArea() const;   // where the keyboard is drawn

private:
    void timerCallback() override;
    void layoutControls();
    int keyBase() const;                     // where DOWN is now (STRUM KEYS)
    bool isArticulationKey (int key) const;  // one of the loaded instrument's articulation (keyswitch) keys

    ParagonX1AudioProcessor& processor;
    juce::TextButton onKey, modeKey;   // (pedal keys: their names painted under them)
    std::unique_ptr<juce::ParameterAttachment> onAttachment, modeAttachment;
    std::vector<std::unique_ptr<ParamControl>> controls;   // SPEED, SPEED SET BY, CC, SPREAD, LAST STRINGS, STRINGS
    int shownSerial = -1, shownLow = -1, shownHigh = -1, shownOctave = -1, shownSpeedBy = -1, shownBase = -1;
};
