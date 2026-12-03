#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "library/Library.h"

// THE GROUP ARTWORK (PR7-O 0.19.0; the owner: "mimic what we did with the synthesizer and use artwork for each of the
// instrument groups", after the mock-ups: "Build it"; PR7-K 1.32.0's faceplate pictures). A wide neon picture for each
// instrument group (STRINGS, BRASS, WOODWINDS, PERCUSSION, KEYS & HARP, CHOIR, FX & HITS: plain names, each in its own
// lettering, our own scenes; resources/orchestra/groups, made by its art.py), shown on the INSTRUMENT page for the
// group of whatever is loaded. A section shows the group most of its parts are in (a tie: the first in that order).
// The old instrument pictures (OrchestraView, 0.5.0-0.12.0) are gone: "we're going to go in another direction".
namespace orchestra
{
    // What the stage picture needs from the old pictures' file: its grid (orchestra.json), and a picture's every hue
    // pulled into the family's range (JPEG moves a few colours a few degrees past it).
    const juce::var& geometry();
    juce::Image inFamily (juce::Image);

    // The group of an instrument as PR7-O keeps it (a file's path, a library reference or a section's text); none
    // for nothing loaded.
    std::optional<library::Section> groupOf (const juce::String& instrument);
    juce::String groupName (library::Section);   // as its picture says it ("KEYS & HARP", "FX & HITS")
    juce::Image pictureFor (library::Section);   // (cached; 2136 x 428)

    // 0.23.0 (the owner: "specific artwork for solo instruments like the lewis Pyle violin"): a solo instrument's own
    // picture, shown instead of its group's; 0.24.0 nine more (after the mock-ups: "Build it"). One file, never a section:
    // - its name reads as that solo instrument (the library's word table says "Solo Violin", "Solo Cello", "Solo Bass",
    //   "Solo Trumpet"...: VSCO's "SViolin...", Sonatina's "Cello Solo ...", VPO's "cello-SOLO-..."); or the Pyle violin
    //   (one player, though its name doesn't say solo);
    // - or a trumpet, horn, trombone, flute, oboe or clarinet named in the singular: wind players play one to a part, so
    //   VSCO's "TrumpetSus", "FHornSus", "FluteSusVib" are single players. Plurals ("Trumpets Sustain"), sections ("-SEC",
    //   "Ens", "a2"...) and organ stops ("Great - Flute 4ft") keep their group's.
    // Others (bass trombone, tuba, piccolo, English horn, bassoon...) keep their group's picture.
    // 0.25.0: SOLO GUITAR (with STRUM; shown as ACOUSTIC GUITAR since 0.25.1, electric guitars excluded): a guitar file is a single player unless it says otherwise ("Guitars", "Ens").
    enum class Solo { none, violin, viola, cello, bass, trumpet, horn, trombone, flute, oboe, clarinet, guitar };
    inline constexpr int numSolos = 11;          // (not counting none)
    Solo soloOf (const juce::String& instrument);
    juce::String soloName (Solo);                // "SOLO VIOLIN", "SOLO CELLO"... (empty for none)
    juce::Image pictureFor (Solo);               // (cached; 2136 x 428; none: no picture)
}

// The picture panel: the group's picture behind glass, edged in the family's neon (PR7-K's EnvelopeGrid::paintPicture),
// a change fading over a quarter of a second; nothing loaded: the empty glass and a word on how to load.
class GroupArt final : public juce::Component,
                       private juce::Timer
{
public:
    GroupArt();
    // The group's picture, or a solo instrument's own when `solo` isn't none.
    void setGroup (std::optional<library::Section>, orchestra::Solo solo = orchestra::Solo::none);
    std::optional<library::Section> getGroup() const noexcept { return group; }
    orchestra::Solo getSolo() const noexcept { return solo; }
    void finishFadeForTest() { fadeIn = 1.0f; fadingOut = {}; stopTimer(); }
    void paint (juce::Graphics&) override;

private:
    void timerCallback() override;
    void paintPicture (juce::Graphics&, const juce::Image&, float alpha) const;
    std::optional<library::Section> group;
    orchestra::Solo solo = orchestra::Solo::none;
    juce::Image picture, fadingOut;
    float fadeIn = 1.0f;
};
