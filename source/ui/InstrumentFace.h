#pragma once

#include "ui/SynthControls.h"

#include <juce_audio_processors/juce_audio_processors.h>

class ParagonX1AudioProcessor;

// A performance wheel on the front panel (PR7-K 0.49.0's, ported unchanged): a ridged black wheel in a slot, lit
// orange from below as it's turned, its name under it. Drag up and down; double-click returns it to its rest.
class FaceWheel final : public juce::Component,
                        public juce::SettableTooltipClient
{
public:
    FaceWheel (const juce::String& name, float rest);
    float getValue() const noexcept { return value; }
    void setValue (float, bool notify);
    bool isBeingDragged() const noexcept { return dragging; }
    std::function<void (float)> onChange;

    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override { dragging = false; }
    void mouseDoubleClick (const juce::MouseEvent&) override { setValue (rest, true); }

private:
    juce::String name;
    float rest, value, dragStartValue = 0.0f;
    bool dragging = false;
    juce::Rectangle<float> slotArea() const;
};

// THE FRONT PANEL (PR7-O 0.19.0; the owner: "completely mimic the faceplate of the pr7k for the layout"; PR7-K's
// SynthFace, laid out the same, 1476 x 372 units at the top): the PR7 badge (ORCHESTRA INSTRUMENT), the floor unit's
// LCD with the preset's slot and group, its name and its notes scrolling (click: PRESETS), PRESET up / down beside
// it; WHEELS (MOD: controller 1, EXPR: controller 11), PLAYING (LEVEL, PAN), STAGE (MIC, ROOM, DECAY) under the
// screen, NOTES (RELEASE, GLIDE). Taller than that it's the full faceplate: a neon seam, then the panel the INSTRUMENT
// page puts the group's picture, the stage or the region map in (getPanelArea). The rest is in the rack (SHOW RACK).
class InstrumentFace final : public juce::Component,
                             private juce::Timer
{
public:
    explicit InstrumentFace (ParagonX1AudioProcessor&);

    struct Screen
    {
        juce::String slot;    // "VP01", empty for an unsaved sound
        juce::String group;   // "STRINGS"... (empty: nothing loaded)
        juce::String name;
        juce::String notes;
        bool modified = false;
        bool operator== (const Screen&) const = default;
    };
    void setScreen (const Screen&);
    const Screen& getScreen() const noexcept { return screen; }

    std::function<void()> onPrevious, onNext, onScreenClicked;

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseUp (const juce::MouseEvent&) override;

    juce::Rectangle<int> getPanelArea() const noexcept { return panelArea; }   // under the seam (empty: no panel)
    juce::Rectangle<int> getScreenArea() const noexcept { return screenArea; }
    FaceWheel& getModWheel() noexcept { return modWheel; }
    FaceWheel& getExpressionWheel() noexcept { return exprWheel; }
    juce::TextButton& getPreviousButton() noexcept { return previous; }
    juce::TextButton& getNextButton() noexcept { return next; }
    int getNumKnobs() const noexcept { return (int) knobs.size(); }
    ParamControl& getKnob (int i) noexcept { return *knobs[(size_t) i]; }

private:
    void timerCallback() override;   // the notes scroll; the wheels follow the keyboard's
    void paintScreen (juce::Graphics&) const;
    float topHeight() const noexcept;

    ParagonX1AudioProcessor& processor;
    FaceWheel modWheel { "MOD", 0.0f }, exprWheel { "EXPR", 1.0f };
    std::vector<std::unique_ptr<ParamControl>> knobs;   // LEVEL, PAN, MIC, ROOM, DECAY, RELEASE, GLIDE
    juce::TextButton previous { juce::CharPointer_UTF8 ("\xe2\x96\xb2") }, next { juce::CharPointer_UTF8 ("\xe2\x96\xbc") };
    juce::Rectangle<int> screenArea, panelArea;
    Screen screen;
    float tickerOffset = 0.0f;
    juce::Image grain;
};
