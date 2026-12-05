#include "GroupArt.h"

#include "OrchestraImages.h"
#include "dsp/sampler/Section.h"
#include "ui/ParagonLookAndFeel.h"

#include <array>
#include <map>

const juce::var& orchestra::geometry()
{
    static const auto parsed = juce::JSON::parse (juce::String::fromUTF8 (OrchestraImages::orchestra_json, OrchestraImages::orchestra_jsonSize));
    return parsed;
}

// Every hue into the family's range once more as a picture loads, as PR7-D's kit view does: a colour outside 318 through
// 0 to 42 degrees goes to the nearer end, 6 degrees inside it (8-bit rounding moves a colour set exactly to its end a
// little past it; drawn bigger on Windows' renderer, a pale 43-degree pixel showed at 4).
juce::Image orchestra::inFamily (juce::Image image)
{
    if (image.isNull())
        return image;
    image = image.convertedToFormat (juce::Image::ARGB);
    juce::Image::BitmapData pixels (image, juce::Image::BitmapData::readWrite);
    for (int y = 0; y < pixels.height; ++y)
        for (int x = 0; x < pixels.width; ++x)
        {
            const auto c = pixels.getPixelColour (x, y);
            const auto hue = c.getHue() * 360.0f;
            if (c.getSaturation() > 0.0f && hue > 36.0f && hue < 324.0f)
                pixels.setPixelColour (x, y, c.withHue ((hue - 36.0f < 324.0f - hue ? 36.0f : 324.0f) / 360.0f));
        }
    return image;
}

namespace
{
    // A path's file name without extension and its folder's name, from a full path or a library reference.
    std::pair<juce::String, juce::String> nameAndFolder (const juce::String& path)
    {
        const auto clean = path.replaceCharacter ('\\', '/');
        const auto file = clean.fromLastOccurrenceOf ("/", false, false);
        const auto folderPath = clean.upToLastOccurrenceOf ("/", false, false);
        const auto folder = folderPath.fromLastOccurrenceOf ("/", false, false);
        return { file.upToLastOccurrenceOf (".", false, false).isEmpty() ? file : file.upToLastOccurrenceOf (".", false, false), folder };
    }

    library::Section sectionOfPath (const juce::String& path)
    {
        const auto [name, folder] = nameAndFolder (path);
        return library::sectionOf (sampler::section::labelOf (name), folder);
    }
}

std::optional<library::Section> orchestra::groupOf (const juce::String& instrument)
{
    if (instrument.trim().isEmpty())
        return std::nullopt;
    if (const auto section = sampler::section::fromText (instrument))
    {
        if (section->parts.empty())
            return std::nullopt;
        std::array<int, library::numSections> counts {};
        for (const auto& part : section->parts)
            ++counts[(size_t) sectionOfPath (part.file)];
        auto best = 0;
        for (int s = 1; s < library::numSections; ++s)
            if (counts[(size_t) s] > counts[(size_t) best])
                best = s;
        return (library::Section) best;
    }
    return sectionOfPath (instrument);
}

juce::String orchestra::groupName (library::Section s)
{
    switch (s)
    {
        case library::Section::strings:    return "STRINGS";
        case library::Section::brass:      return "BRASS";
        case library::Section::woodwinds:  return "WOODWINDS";
        case library::Section::percussion: return "PERCUSSION";
        case library::Section::keys:       return "KEYS & HARP";
        case library::Section::choir:      return "CHOIR";
        case library::Section::other:      return "FX & HITS";
    }
    return {};
}

juce::Image orchestra::pictureFor (library::Section s)
{
    static std::map<library::Section, juce::Image> cache;
    if (const auto it = cache.find (s); it != cache.end())
        return it->second;
    static const char* names[] = { "strings_jpg", "brass_jpg", "woodwinds_jpg", "percussion_jpg", "keys_jpg", "choir_jpg", "fx_jpg" };
    int size = 0;
    const auto* data = OrchestraImages::getNamedResource (names[(int) s], size);
    auto image = data != nullptr ? inFamily (juce::ImageFileFormat::loadFrom (data, (size_t) size)) : juce::Image();
    cache[s] = image;
    return image;
}

namespace
{
    struct SoloInfo { orchestra::Solo solo; const char* instrument; const char* name; const char* resource; };
    // By the library's instrument names ("Solo " + the singular; the plural for single wind players).
    const SoloInfo solos[] = {
        { orchestra::Solo::violin,   "Violin",   "SOLO VIOLIN",   "solo_violin_jpg" },
        { orchestra::Solo::viola,    "Viola",    "SOLO VIOLA",    "solo_viola_jpg" },
        { orchestra::Solo::cello,    "Cello",    "SOLO CELLO",    "solo_cello_jpg" },
        { orchestra::Solo::bass,     "Bass",     "SOLO BASS",     "solo_bass_jpg" },
        { orchestra::Solo::trumpet,  "Trumpet",  "SOLO TRUMPET",  "solo_trumpet_jpg" },
        { orchestra::Solo::horn,     "Horn",     "SOLO HORN",     "solo_horn_jpg" },
        { orchestra::Solo::trombone, "Trombone", "SOLO TROMBONE", "solo_trombone_jpg" },
        { orchestra::Solo::flute,    "Flute",    "SOLO FLUTE",    "solo_flute_jpg" },
        { orchestra::Solo::oboe,     "Oboe",     "SOLO OBOE",     "solo_oboe_jpg" },
        { orchestra::Solo::clarinet, "Clarinet", "SOLO CLARINET", "solo_clarinet_jpg" },
        { orchestra::Solo::guitar,   "Guitar",   "ACOUSTIC GUITAR", "solo_guitar_jpg" },
    };
    static_assert (std::size (solos) == orchestra::numSolos);

    const SoloInfo* infoOf (orchestra::Solo s)
    {
        for (const auto& i : solos)
            if (i.solo == s)
                return &i;
        return nullptr;
    }

    // A name that says it's more than one player, or an organ's stop.
    bool namesEnsemble (const juce::String& name, const juce::String& folder)
    {
        auto words = " " + name.toLowerCase().replaceCharacters ("-_()", "    ") + " ";
        for (const auto* w : { " sec ", " section ", " ens ", " ensemble ", " a2 ", " a3 ", " a4 ", " tutti ",
                               " trumpets ", " horns ", " trombones ", " flutes ", " oboes ", " clarinets ", " guitars " })
            if (words.contains (w))
                return true;
        if (name.containsIgnoreCase ("ens-") || name.containsIgnoreCase ("ens ") || name.endsWithIgnoreCase ("ens"))
            return true;
        // Organ stops: "Great - Flute 4ft" in an "Organ" folder (a stop's length: a number, then "ft").
        if (folder.containsIgnoreCase ("organ") || name.containsIgnoreCase ("organ"))
            return true;
        for (int i = 0; i + 2 < name.length() + 1; ++i)
            if (juce::CharacterFunctions::isDigit (name[i]) && name.substring (i + 1).startsWithIgnoreCase ("ft"))
                return true;
        return false;
    }
}

orchestra::Solo orchestra::soloOf (const juce::String& instrument)
{
    if (instrument.trim().isEmpty() || sampler::section::isSection (instrument))
        return Solo::none;
    const auto [name, folder] = nameAndFolder (instrument);
    const auto label = sampler::section::labelOf (name);
    const auto said = library::instrumentOf (label, folder);
    if (said.startsWith ("Solo "))
    {
        for (const auto& i : solos)
            if (said.fromFirstOccurrenceOf ("Solo ", false, false) == i.instrument)
                return i.solo;
        return Solo::none;
    }
    // The Pyle violin (downloads::pyle(), DS01): one player, its name "Lewis E Pyle Violin (Lite)".
    if (name.containsIgnoreCase ("pyle") && name.containsIgnoreCase ("violin"))
        return Solo::violin;
    // Wind players: one to a part unless the name says otherwise.
    static const std::pair<const char*, Solo> winds[] = { { "Trumpets", Solo::trumpet }, { "Horns", Solo::horn },
                                                          { "Trombones", Solo::trombone }, { "Flutes", Solo::flute },
                                                          { "Oboes", Solo::oboe }, { "Clarinets", Solo::clarinet },
                                                          { "Guitars", Solo::guitar } };   // (0.25.0: a guitar, one player)
    // (0.25.1: the picture is named ACOUSTIC GUITAR, so an electric guitar keeps KEYS & HARP's.)
    if (said == "Guitars" && (label.containsIgnoreCase ("electric") || label.containsIgnoreCase ("elec ")))
        return Solo::none;
    for (const auto& [word, solo] : winds)
        if (said == word)
            return namesEnsemble (label, folder) ? Solo::none : solo;
    return Solo::none;
}

juce::String orchestra::soloName (Solo s)
{
    const auto* i = infoOf (s);
    return i != nullptr ? juce::String (i->name) : juce::String();
}

juce::Image orchestra::pictureFor (Solo s)
{
    static std::map<Solo, juce::Image> cache;
    const auto* info = infoOf (s);
    if (info == nullptr)
        return {};
    if (const auto it = cache.find (s); it != cache.end())
        return it->second;
    int size = 0;
    const auto* data = OrchestraImages::getNamedResource (info->resource, size);
    auto image = data != nullptr ? inFamily (juce::ImageFileFormat::loadFrom (data, (size_t) size)) : juce::Image();
    cache[s] = image;
    return image;
}

//==============================================================================
GroupArt::GroupArt()
{
    setInterceptsMouseClicks (false, false);
}

void GroupArt::setGroup (std::optional<library::Section> newGroup, orchestra::Solo newSolo)
{
    if (! newGroup.has_value())
        newSolo = orchestra::Solo::none;
    if (newGroup == group && newSolo == solo)
        return;
    group = newGroup;
    solo = newSolo;
    fadingOut = picture;
    picture = solo != orchestra::Solo::none ? orchestra::pictureFor (solo)
            : group ? orchestra::pictureFor (*group) : juce::Image();
    fadeIn = 0.0f;
    startTimerHz (30);
    repaint();
}

void GroupArt::timerCallback()
{
    fadeIn = juce::jmin (1.0f, fadeIn + 1.0f / 8.0f);   // a quarter of a second
    if (fadeIn >= 1.0f)
    {
        fadingOut = {};
        stopTimer();
    }
    repaint();
}

void GroupArt::paintPicture (juce::Graphics& g, const juce::Image& image, float alpha) const
{
    const auto screen = getLocalBounds().toFloat().reduced (1.0f);
    constexpr float corner = 11.0f;
    juce::Path glass;
    glass.addRoundedRectangle (screen, corner);
    {
        juce::Graphics::ScopedSaveState clip (g);
        g.reduceClipRegion (glass);
        // The banners' own dark red behind (a panel taller than a banner, as under the rack, shows it above and below:
        // the picture is never cropped at its sides, where its name and scene are; a wider one crops a little top
        // and bottom).
        g.setColour (juce::Colour (0xff170a0e).withAlpha (alpha));
        g.fillRect (screen);
        if (image.isValid())
        {
            const auto wider = screen.getWidth() / screen.getHeight() >= (float) image.getWidth() / (float) image.getHeight();
            g.setOpacity (alpha);
            g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
            g.drawImage (image, screen, wider ? juce::RectanglePlacement (juce::RectanglePlacement::centred | juce::RectanglePlacement::fillDestination)
                                              : juce::RectanglePlacement (juce::RectanglePlacement::centred));
        }
    }
    juce::ColourGradient neon (juce::Colour (0xffff2d6e).withAlpha (0.85f * alpha), screen.getX(), 0.0f,
                               juce::Colour (0xffff6a24).withAlpha (0.85f * alpha), screen.getRight(), 0.0f, false);
    neon.addColour (0.5, juce::Colour (0xffff2a2e).withAlpha (0.85f * alpha));
    g.setGradientFill (neon);
    g.strokePath (glass, juce::PathStrokeType (1.6f));
}

void GroupArt::paint (juce::Graphics& g)
{
    if (fadingOut.isValid() && fadeIn < 1.0f)
    {
        paintPicture (g, fadingOut, 1.0f);
        paintPicture (g, picture, fadeIn);
    }
    else
        paintPicture (g, picture, 1.0f);

    if (! group)
    {
        // Nothing loaded: the empty glass, and where to start.
        auto area = getLocalBounds().toFloat();
        g.setFont (juce::FontOptions (juce::jmax (14.0f, area.getHeight() * 0.09f), juce::Font::bold));
        ParagonColours::setTextFill (g, ParagonColours::accent, area);
        g.drawText ("NO INSTRUMENT", area.withTrimmedBottom (area.getHeight() * 0.12f), juce::Justification::centred, false);
        g.setFont (juce::FontOptions (juce::jmax (11.0f, area.getHeight() * 0.045f)));
        g.setColour (ParagonColours::text.withAlpha (0.7f));
        g.drawText ("PRESETS (the screen) or SHOW RACK, then LOAD", area.withTrimmedTop (area.getHeight() * 0.2f),
                    juce::Justification::centred, false);
    }
}
