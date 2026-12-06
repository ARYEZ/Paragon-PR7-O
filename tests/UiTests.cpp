// The window: its layout, the pages and their tabs, and the on-screen keyboard.
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "Parameters.h"
#include "PluginEditor.h"
#include "PluginProcessor.h"
#include "PluginTestUtils.h"
#include "library/Library.h"
#include "dsp/mixer/MixerEffects.h"
#include "ui/MixerPage.h"
#include "ui/UpdatePanel.h"
#include "NoteNames.h"
#include "ui/InstrumentPage.h"

using Catch::Matchers::WithinAbs;

namespace
{
    template <typename Type>
    void findAll (juce::Component& parent, std::vector<Type*>& found)
    {
        for (auto* child : parent.getChildren())
        {
            if (auto* match = dynamic_cast<Type*> (child))
                found.push_back (match);
            findAll (*child, found);
        }
    }

    // Every visible component sits inside its parent and has some size.
    void checkLayout (juce::Component& parent, const juce::String& path)
    {
        for (auto* child : parent.getChildren())
        {
            if (! child->isVisible() || dynamic_cast<juce::TooltipWindow*> (child) != nullptr)
                continue;
            // A list's rows are placed by JUCE beyond its visible part, for scrolling; so is a viewport's content.
            if (dynamic_cast<juce::ListBox*> (&parent) != nullptr
                || (parent.getParentComponent() != nullptr && dynamic_cast<juce::Viewport*> (parent.getParentComponent()) != nullptr))
                continue;

            const auto name = path + "/" + (child->getName().isNotEmpty() ? child->getName()
                                                                          : juce::String (typeid (*child).name()));
            INFO (name << " at " << child->getBounds().toString() << " in " << parent.getLocalBounds().toString());
            CHECK_FALSE (child->getBounds().isEmpty());
            CHECK (parent.getLocalBounds().expanded (1).contains (child->getBounds()));
            checkLayout (*child, name);
        }
    }

    float value (ParagonX1AudioProcessor& processor, const juce::String& id)
    {
        return processor.getParameters().getRawParameterValue (id)->load();
    }

    // The control showing `id` in the window, or nullptr.
    ParamControl* controlFor (juce::Component& root, const juce::String& id)
    {
        std::vector<ParamControl*> controls;
        findAll (root, controls);
        for (auto* control : controls)
            if (control->getParameterId() == id)
                return control;
        return nullptr;
    }

    template <typename Type>
    Type* inside (juce::Component& parent)
    {
        std::vector<Type*> found;
        findAll (parent, found);
        return found.empty() ? nullptr : found.front();
    }

    struct Window
    {
        Window()
        {
            editor.reset (processor.createEditor());
            editor->setSize (1600, 900);
            view = dynamic_cast<MainView*> (editor->getChildComponent (0));
            REQUIRE (view != nullptr);
        }
        ParagonX1AudioProcessor processor;
        std::unique_ptr<juce::AudioProcessorEditor> editor;
        MainView* view = nullptr;
    };
}

TEST_CASE ("The window lays out cleanly at every size", "[ui]")
{
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());

    for (const auto width : { 960, 1280, 1920 })
    {
        DYNAMIC_SECTION (width << " wide")
        {
            editor->setSize (width, width * 9 / 16);
            REQUIRE (editor->getWidth() == width);

            // The view is scaled, not re-laid-out: its transform matches the window.
            auto* view = editor->getChildComponent (0);
            REQUIRE (view != nullptr);
            CHECK_THAT (view->getTransform().mat00, WithinAbs ((float) width / (float) MainView::width, 0.001));

            checkLayout (*view, "view");
        }
    }
}

TEST_CASE ("The window opens as big as fits above the taskbar, up to 1824 x 1026", "[ui]")
{
    using Editor = ParagonX1AudioProcessorEditor;
    // 1080p with a 40-pixel taskbar: room left for the DAW's title bar and toolbar.
    const auto fullHd = Editor::openingSize ({ 1920, 1040 });
    CHECK (fullHd == juce::Point<int> (1706, 959));
    CHECK (fullHd.y + 80 <= 1040);
    CHECK (Editor::openingSize ({ 2560, 1400 }) == juce::Point<int> (1824, 1026));
    const auto laptop = Editor::openingSize ({ 1366, 728 });
    CHECK (laptop.x <= 1366 - 40);
    CHECK (laptop.y + 80 <= 728);
    CHECK (Editor::openingSize ({ 800, 600 }).x == 960);   // never below the smallest size
}

TEST_CASE ("The window opens on the INSTRUMENT page; FX, PRESETS and SETTINGS cover it; the keyboard and OUTPUT stay", "[ui]")
{
    Window w;
    auto* keyboard = inside<juce::MidiKeyboardComponent> (*w.view);
    REQUIRE (keyboard != nullptr);
    CHECK_FALSE (keyboard->isVisible());   // hidden when the window opens (0.21.0)
    CHECK (keyboard->getRangeStart() == 21);
    CHECK (keyboard->getRangeEnd() == 108);
    CHECK (w.view->getPage() == MainView::Page::instrument);
    CHECK (w.view->getInstrumentPage().isVisible());
    checkLayout (*w.view, "instrument");

    // The five tabs (0.15.0: MIXER after INSTRUMENT), side by side in the header, the shown page's lit.
    std::vector<juce::Button*> tabs;
    for (const auto* id : { "instrumentTab", "mixerTab", "fxTab", "presetsTab", "settingsTab" })
    {
        auto* tab = dynamic_cast<juce::Button*> (w.view->findChildWithID (id));
        INFO (id);
        REQUIRE (tab != nullptr);
        CHECK (tab->getBottom() < 64);
        CHECK (tab->getWidth() > 135);   // (five across the group: wide enough for INSTRUMENT with its icon)
        if (! tabs.empty())
            CHECK (tab->getX() >= tabs.back()->getRight());
        tabs.push_back (tab);
    }
    CHECK (tabs[0]->getToggleState());

    const std::pair<MainView::Page, int> pages[] = { { MainView::Page::mixer, 1 }, { MainView::Page::fx, 2 }, { MainView::Page::presets, 3 },
                                                     { MainView::Page::settings, 4 } };
    for (const auto& [page, tab] : pages)
    {
        INFO (tab);
        w.view->showPage (page);
        CHECK_FALSE (w.view->getInstrumentPage().isVisible());
        CHECK_FALSE (keyboard->isVisible());   // (as it was: a page doesn't show or hide it)
        CHECK (tabs[(size_t) tab]->getToggleState());
        checkLayout (*w.view, "page");
    }
    CHECK (w.view->getFxPage().isVisible() == false);   // SETTINGS shown last
    tabs[0]->onClick();   // as clicking INSTRUMENT does
    CHECK (w.view->getInstrumentPage().isVisible());
}

TEST_CASE ("SHOW / HIDE KEYBOARD 0.21.0: the window opens hidden at PR7-K's 16:9 size; the pages take the keyboard's place", "[ui]")
{
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    auto* view = dynamic_cast<MainView*> (editor->getChildComponent (0));
    REQUIRE (view != nullptr);
    CHECK_FALSE (view->isKeyboardShown());
    CHECK_FALSE (view->getKeyboard().isVisible());
    CHECK (view->getHeight() == MainView::height);
    const auto width = editor->getWidth();
    CHECK (std::abs (editor->getHeight() - width * 900 / MainView::width) <= 1);
    // PR7-K's opening sizes: 1824 x 1026 at most, the 16:9 that fits above a 1080p taskbar, 960 x 540 at least.
    CHECK (ParagonX1AudioProcessorEditor::openingSize ({ 0, 0, 3840, 2100 }) == juce::Point<int> (1824, 1026));
    CHECK (ParagonX1AudioProcessorEditor::openingSize ({ 0, 0, 1920, 1040 }) == juce::Point<int> (1706, 959));
    CHECK (ParagonX1AudioProcessorEditor::openingSize ({ 0, 0, 800, 500 }) == juce::Point<int> (960, 540));

    juce::TextButton* button = nullptr;
    std::vector<juce::TextButton*> buttons;
    findAll (*view, buttons);
    for (auto* b : buttons)
        if (b->getButtonText() == "SHOW\nKEYBOARD")
            button = b;
    REQUIRE (button != nullptr);
    CHECK (button->isVisible());
    CHECK (button->getX() > 1480);
    CHECK (button->getBottom() > 850);   // (at the foot of the taller OUTPUT strip)
    const auto tallPages = view->getInstrumentPage().getHeight();
    CHECK (tallPages == 672 + MainView::stripHeight);
    checkLayout (*view, "hidden");

    button->onClick();
    CHECK (view->isKeyboardShown());
    CHECK (view->getKeyboard().isVisible());
    CHECK (button->getButtonText() == "HIDE\nKEYBOARD");
    CHECK (view->getHeight() == MainView::height);   // the window doesn't change
    CHECK (editor->getWidth() == width);
    CHECK (std::abs (editor->getHeight() - width * 900 / MainView::width) <= 1);
    CHECK (view->getInstrumentPage().getHeight() == 672);
    CHECK (button->getBottom() <= view->getKeyboard().getY());
    checkLayout (*view, "shown");

    button->onClick();
    CHECK_FALSE (view->getKeyboard().isVisible());
    CHECK (view->getInstrumentPage().getHeight() == tallPages);
}

TEST_CASE ("Notes from the keyboard play the instrument; its keys are where it plays", "[ui]")
{
    Window w;
    w.processor.setPlayConfigDetails (0, 2, 48000.0, 256);
    w.processor.prepareToPlay (48000.0, 256);

    juce::AudioBuffer<float> buffer (2, 256);
    juce::MidiBuffer midi;
    w.processor.processBlock (buffer, midi);
    CHECK (buffer.getMagnitude (0, 256) == 0.0f);   // silence: no instrument, no key

    // An instrument on 48 to 72 only.
    auto program = sampler::programFrom (testkit::sine (220.0), 60);
    program->regions[0].loKey = 48;
    program->regions[0].hiKey = 72;
    program->index();
    w.processor.setProgram (std::move (program));
    CHECK (w.processor.getProgram()->plays (60));
    CHECK_FALSE (w.processor.getProgram()->plays (80));

    w.processor.getKeyboardState().noteOn (1, 62, 0.9f);   // as clicking the key does
    for (int block = 0; block < 4; ++block)
        w.processor.processBlock (buffer, midi);
    CHECK (buffer.getMagnitude (0, 256) > 0.05f);
    CHECK (w.processor.getSampler().getActiveVoices() == 1);
    CHECK (w.processor.getSampler().isKeyHeld (62));
    w.processor.getKeyboardState().noteOff (1, 62, 0.0f);
    for (int block = 0; block < 40; ++block)
        w.processor.processBlock (buffer, midi);
    CHECK (w.processor.getSampler().getActiveVoices() == 0);   // released

    w.processor.getKeyboardState().noteOn (1, 80, 0.9f);   // outside its keys: nothing
    for (int block = 0; block < 10; ++block)
        w.processor.processBlock (buffer, midi);
    CHECK (buffer.getMagnitude (0, 256) == 0.0f);
    CHECK (w.processor.getSampler().getActiveVoices() == 0);
}

TEST_CASE ("THE INSTRUMENT page: empty, then what an instrument holds; LOAD and CLEAR", "[ui]")
{
    Window w;
    auto& page = w.view->getInstrumentPage();
    CHECK (page.getInfoText().contains ("SFZ"));
    CHECK_FALSE (page.getClearButton().isEnabled());

    auto program = std::make_shared<sampler::Program>();
    program->name = "Violins";
    for (int layer = 0; layer < 3; ++layer)
        for (int rr = 1; rr <= 2; ++rr)
        {
            sampler::Region r;
            r.sample = testkit::sine (220.0, 0.2);
            r.loKey = 55;
            r.hiKey = 96;
            r.loVel = 1 + layer * 43;
            r.hiVel = layer == 2 ? 127 : 43 + layer * 43;
            r.seqLength = 2;
            r.seqPosition = rr;
            program->regions.push_back (r);
        }
    program->unread.add ("loop_mode=loop_continuous (6)");
    program->numFiles = 6;
    program->index();
    w.processor.setProgram (program, "/libraries/violins.sfz");
    page.refresh();
    const auto info = page.getInfoText();
    INFO (info);
    CHECK (info.contains ("REGIONS   6"));
    CHECK (info.contains ("3 velocity layers, 2 round robins"));
    CHECK (info.contains ("loop_mode=loop_continuous"));
    CHECK (page.getClearButton().isEnabled());
    page.getClearButton().onClick();
    CHECK (w.processor.getProgram() == nullptr);
    CHECK (w.processor.getInstrumentFile().isEmpty());
    CHECK (InstrumentPage::isInstrumentFile (juce::File ("/x/strings.sfz")));
    CHECK (InstrumentPage::isInstrumentFile (juce::File ("/x/cello.WAV")));
    CHECK_FALSE (InstrumentPage::isInstrumentFile (juce::File ("/x/notes.txt")));
}

namespace
{
    bool inFamily (juce::Colour c)
    {
        // Greys, near black and near white (onyx, pearl) or a hue from pink (318) through red to orange (42).
        const auto hue = c.getHue() * 360.0f;
        return c.getSaturation() < 0.25f || c.getBrightness() < 0.15f || (c.getSaturation() < 0.12f && c.getBrightness() > 0.85f)
            || hue >= 318.0f || hue <= 42.0f;
    }
}

TEST_CASE ("COLOURS: the look-and-feel's, the keyboard's, the region map's and every pixel of the INSTRUMENT page are the family's", "[colours][ui]")
{
    ParagonLookAndFeel look;
    for (const int id : { (int) juce::Slider::thumbColourId, (int) juce::Slider::trackColourId, (int) juce::Slider::rotarySliderFillColourId,
                           (int) juce::ToggleButton::tickColourId, (int) juce::TextEditor::highlightColourId, (int) juce::ScrollBar::thumbColourId,
                           (int) juce::ComboBox::arrowColourId, (int) juce::ListBox::backgroundColourId, (int) juce::TreeView::selectedItemBackgroundColourId })
    {
        INFO ("colour id " << juce::String::toHexString (id));
        CHECK (inFamily (look.findColour (id)));
    }
    for (const auto c : { ParagonColours::comp, ParagonColours::modulation, ParagonColours::delay, ParagonColours::reverb,
                          ParagonColours::filterPitch, ParagonColours::glitch, ParagonColours::pitch, ParagonColours::loFi })
        CHECK (inFamily (c));
    for (int v = 1; v <= 127; ++v)   // the region map's boxes, by velocity
        CHECK (inFamily (ParagonColours::velocityColour ((float) v / 127.0f)));

    // The page with an instrument and a chord sounding, drawn: no pixel outside the family. 0.5.0: also with each
    // string instrument's picture (VSCO 2 CE's names) and a section's (its parts lit, notes on their strings).
    Window w;
    w.processor.setPlayConfigDetails (0, 2, 48000.0, 256);
    w.processor.prepareToPlay (48000.0, 256);
    const auto scan = [&w] (std::initializer_list<int> notes, const juce::String& what)
    {
        w.view->getInstrumentPage().refresh();
        for (const auto note : notes)
            w.processor.getKeyboardState().noteOn (1, note, 0.8f);
        juce::AudioBuffer<float> buffer (2, 256);
        juce::MidiBuffer midi;
        for (int block = 0; block < 10; ++block)
            w.processor.processBlock (buffer, midi);
        juce::Thread::sleep (300);
        juce::Timer::callPendingTimersSynchronously();
        const auto image = w.editor->createComponentSnapshot (w.editor->getLocalBounds());
        auto outside = 0;
        juce::String examples;
        for (int y = 0; y < image.getHeight(); y += 2)
            for (int x = 0; x < image.getWidth(); x += 2)
                if (const auto c = image.getPixelAt (x, y); ! inFamily (c))
                {
                    if (++outside <= 6)
                        examples << " (" << x << "," << y << ") #" << c.toDisplayString (false) << " hue " << juce::roundToInt (c.getHue() * 360.0f)
                                 << " sat " << juce::String (c.getSaturation(), 2) << " bri " << juce::String (c.getBrightness(), 2) << ";";
                }
        INFO (what << ": " << outside << " pixels outside the family's colours:" << examples);
        CHECK (outside == 0);
        w.processor.getKeyboardState().allNotesOff (1);
        for (int block = 0; block < 4; ++block)
            w.processor.processBlock (buffer, midi);
    };
    for (const auto* name : { "a", "ViolinEns-KS", "ViolaEns-KS", "CelloEns-KS", "Contrabass-KS" })
    {
        auto program = sampler::programFrom (testkit::sine (220.0), 60);
        program->name = name;
        program->regions[0].loKey = 28;
        program->regions[0].hiKey = 96;
        program->index();
        w.processor.setProgram (std::move (program), juce::String ("/libraries/") + name + ".sfz");
        scan ({ 48, 55, 64, 76 }, name);
    }
    CHECK (w.view->getInstrumentPage().isShowingPicture());   // (the last: a picture)

    juce::TemporaryFile folder;
    const auto dir = folder.getFile();
    dir.createDirectory();
    testkit::writeWav (dir.getChildFile ("t.wav"), *testkit::sine (220.0, 1.0), 24);
    juce::StringArray files;
    for (const auto& [name, low, high] : { std::tuple { "Contrabass", 28, 60 }, std::tuple { "CelloEns", 36, 77 },
                                           std::tuple { "ViolaEns", 48, 86 }, std::tuple { "ViolinEns", 55, 96 } })
    {
        dir.getChildFile (juce::String (name) + ".sfz").replaceWithText ("<region> sample=t.wav lokey=" + juce::String (low) + " hikey="
                                                                         + juce::String (high) + " pitch_keycenter=60\n");
        files.add (dir.getChildFile (juce::String (name) + ".sfz").getFullPathName());
    }
    w.processor.loadSection (sampler::section::fromFiles (files));
    REQUIRE (w.processor.waitForInstrument());
    scan ({ 30, 40, 50, 70 }, "the section");
    CHECK (w.view->getInstrumentPage().getGroupArt().getGroup() == library::Section::strings);

    // 0.19.0: every group's artwork on the front panel, each in the family's colours.
    for (const auto* name : { "TrumpetSus", "Trumpets Sustain", "FluteSusVib", "Flutes Sustain", "Cello Solo Sustain", "Bass Solo Sustain", "Clarinet Solo Sustain", "Timpani", "Grand Piano", "Choir Aahs", "Lewis E Pyle Violin (Lite)", "Orchestra Hit" })
    {
        auto program = sampler::programFrom (testkit::sine (220.0), 60);
        program->name = name;
        program->regions[0].loKey = 28;
        program->regions[0].hiKey = 96;
        program->index();
        w.processor.setProgram (std::move (program), juce::String ("/libraries/") + name + ".sfz");
        w.view->getInstrumentPage().refresh();
        w.view->getInstrumentPage().getGroupArt().finishFadeForTest();
        scan ({ 48, 55 }, name);
    }
    CHECK (w.view->getInstrumentPage().getGroupArt().getGroup() == library::Section::other);
    CHECK (w.view->getInstrumentPage().getGroupArt().getSolo() == orchestra::Solo::none);

    // 0.23.0: the Pyle violin shows the SOLO VIOLIN picture, and the screen says so.
    {
        auto program = sampler::programFrom (testkit::sine (440.0), 69);
        program->name = "Lewis E Pyle Violin (Lite)";
        w.processor.setProgram (std::move (program), "/libraries/Lewis E Pyle Violin (Lite) [SFZ]/Lewis E Pyle Violin (Lite).sfz");
        auto& page = w.view->getInstrumentPage();
        page.refresh();
        juce::Timer::callPendingTimersSynchronously();
        CHECK (page.getGroupArt().getGroup() == library::Section::strings);
        CHECK (page.getGroupArt().getSolo() == orchestra::Solo::violin);
        CHECK (page.getFace().getScreen().group == "SOLO VIOLIN");
    }

    // 0.25.0: a guitar: SOLO GUITAR; the STRUM tab, its keys switching STRUM and STRUM MODE, in the family's colours too.
    {
        auto& page = w.view->getInstrumentPage();
        auto program = sampler::programFrom (testkit::sine (220.0), 60);
        program->name = "Acoustic Guitar";
        program->regions[0].loKey = 40;
        program->regions[0].hiKey = 88;
        program->index();
        w.processor.setProgram (std::move (program), "/libraries/Acoustic Guitar.sfz");
        page.refresh();
        juce::Timer::callPendingTimersSynchronously();
        CHECK (page.getGroupArt().getGroup() == library::Section::keys);
        CHECK (page.getGroupArt().getSolo() == orchestra::Solo::guitar);
        CHECK (page.getFace().getScreen().group == "ACOUSTIC GUITAR");
        CHECK (page.getStrumTab().isVisible());
        page.chooseStrum();
        CHECK (page.isShowingStrum());
        CHECK_FALSE (page.isShowingPicture());
        auto& strum = page.getStrumView();
        CHECK_FALSE (strum.showsOverlapWarning());   // (its notes start at 40, over the strum keys' 24-31)
        CHECK (strum.getNumControls() == 7);   // (0.26.0: STRUM KEYS the seventh)
        auto* on = w.processor.getParameters().getParameter (ParamIDs::strumOn);
        auto* mode = w.processor.getParameters().getParameter (ParamIDs::strumMode);
        CHECK (on->getValue() < 0.5f);
        strum.getOnKey().onClick();
        CHECK (on->getValue() > 0.5f);
        CHECK (strum.getOnKey().getToggleState());
        CHECK (mode->getValue() > 0.5f);
        strum.getModeKey().onClick();
        CHECK (mode->getValue() < 0.5f);
        strum.getModeKey().onClick();
        CHECK (mode->getValue() > 0.5f);
        scan ({ 52, 55, 59, 64 }, "the STRUM tab");
        CHECK (page.isShowingStrum());
        page.chooseRegions (false);
        CHECK (page.isShowingPicture());
        strum.getOnKey().onClick();
        CHECK (on->getValue() < 0.5f);

        // An instrument with notes on the strum keys: the tab says so.
        auto low = sampler::programFrom (testkit::sine (220.0), 60);
        low->name = "Low Piano";
        low->regions[0].loKey = 21;
        low->regions[0].hiKey = 108;
        low->index();
        w.processor.setProgram (std::move (low), "/libraries/Low Piano.sfz");
        CHECK (strum.showsOverlapWarning());
        CHECK (strum.overlapping() == "NOTES");

        // 0.26.0: the MDM guitar's layout (notes from E2, articulation keys on the white keys 21-33): on Standard the tab
        // names the clash; STRUM KEYS an octave down clears it; drawn in the family's colours either way.
        auto mdm = sampler::programFrom (testkit::sine (220.0), 60);
        mdm->name = "MDM Acoustic Guitar F";
        mdm->regions[0].loKey = 40;
        mdm->regions[0].hiKey = 84;
        mdm->swLoKey = 21;
        mdm->swHiKey = 33;
        for (const auto k : { 33, 31, 29, 28, 26, 24, 23, 21 })
            mdm->articulations.push_back ({ k, k, "Articulation " + juce::String (k) });
        mdm->index();
        w.processor.setProgram (std::move (mdm), "/libraries/MDM Acoustic Guitar F.sfz");
        CHECK (strum.overlapping() == "ARTICULATION KEYS");
        auto& keysMenu = strum.getControl (6);
        CHECK (keysMenu.isVisible());
        testkit::set (w.processor, ParamIDs::strumKeys, 1.0f);
        CHECK_FALSE (strum.showsOverlapWarning());
        page.chooseStrum();
        scan ({ 52, 55, 59, 64 }, "the STRUM tab, STRUM KEYS an octave down");
        testkit::set (w.processor, ParamIDs::strumKeys, 3.0f);   // Top: clear of E2-C6 too
        CHECK_FALSE (strum.showsOverlapWarning());
        testkit::set (w.processor, ParamIDs::strumKeys, 0.0f);
        scan ({ 52, 55, 59, 64 }, "the STRUM tab, the clash shown");
    }
}

TEST_CASE ("THE INSTRUMENT page 0.2.0: an instrument's articulations, named as the keyboard names keys; clicking switches; the map shows the one chosen", "[ui][keyswitch]")
{
    Window w;
    w.processor.setPlayConfigDetails (0, 2, 48000.0, 256);
    w.processor.prepareToPlay (48000.0, 256);
    auto program = std::make_shared<sampler::Program>();
    for (const auto sw : { 36, 37 })
        for (int rr = 1; rr <= (sw == 36 ? 1 : 3); ++rr)
        {
            sampler::Region r;
            r.sample = testkit::sine (220.0, 0.3);
            r.loKey = 55;
            r.hiKey = 70;
            r.swLoLast = r.swHiLast = sw;
            r.seqLength = sw == 36 ? 1 : 3;
            r.seqPosition = rr;
            program->regions.push_back (r);
        }
    program->swLoKey = 36;
    program->swHiKey = 39;
    program->swDefault = 36;
    program->articulations = { { 36, 36, "C2 Sustain Vibrato" }, { 37, 37, "C#2 Spiccato" } };   // labels in SFZ's naming
    sampler::prepareRegions (*program);
    program->index();
    w.processor.setProgram (program, "/libraries/ks.sfz");
    auto& page = w.view->getInstrumentPage();
    page.refresh();
    REQUIRE (page.getNumArticulations() == 2);
    notenames::middleCOctave = 3;   // NOTE NAMES: C3 (Cubase): note 36 is C1
    CHECK (articulationName (program->articulations[0]) == "C1 Sustain Vibrato");
    notenames::middleCOctave = 4;
    CHECK (articulationName (program->articulations[0]) == "C2 Sustain Vibrato");
    notenames::middleCOctave = 3;
    CHECK (articulationName ({ 40, 40, "Legato" }) == "Legato");   // a label without its key's name stays as it is
    // Clicking the second switches (at the next block).
    page.getArticulationButton (1).onClick();
    juce::AudioBuffer<float> buffer (2, 256);
    juce::MidiBuffer midi;
    w.processor.processBlock (buffer, midi);
    CHECK (w.processor.getKeyswitch() == 37);
    juce::Thread::sleep (300);
    juce::Timer::callPendingTimersSynchronously();
    CHECK (page.getArticulationButton (1).getToggleState());
    CHECK_FALSE (page.getArticulationButton (0).getToggleState());
    CHECK (page.getInfoText().contains ("3 round robins"));
    // Its keyswitch is kept with the project.
    juce::MemoryBlock state;
    w.processor.getStateInformation (state);
    const auto xml = juce::AudioProcessor::getXmlFromBinary (state.getData(), (int) state.getSize());
    REQUIRE (xml != nullptr);
    const auto* instrument = xml->getChildByName ("Instrument");
    REQUIRE (instrument != nullptr);
    CHECK (instrument->getIntAttribute ("keyswitch") == 37);
}

TEST_CASE ("THE INSTRUMENT page 0.4.0: a section's SPLITS, a row a part; - / + move a split a semitone, each part keeping a key", "[ui][section]")
{
    juce::TemporaryFile folder;
    const auto dir = folder.getFile();
    dir.createDirectory();
    testkit::writeWav (dir.getChildFile ("t.wav"), *testkit::sine (220.0, 0.3), 24);
    dir.getChildFile ("Basses.sfz").replaceWithText ("<region> sample=t.wav lokey=28 hikey=55 pitch_keycenter=40\n");
    dir.getChildFile ("Cellos.sfz").replaceWithText ("<region> sample=t.wav lokey=36 hikey=70 pitch_keycenter=48\n");
    dir.getChildFile ("Violins.sfz").replaceWithText ("<region> sample=t.wav lokey=55 hikey=96 pitch_keycenter=69\n");
    Window w;
    auto& page = w.view->getInstrumentPage();
    CHECK (page.getNumSplitRows() == 0);
    CHECK (page.getNewSectionButton().isVisible());
    CHECK (page.isInterestedInFileDrag ({ dir.getChildFile ("Basses.sfz").getFullPathName(), dir.getChildFile ("Cellos.sfz").getFullPathName() }));
    CHECK_FALSE (page.isInterestedInFileDrag ({ dir.getChildFile ("Basses.sfz").getFullPathName(), dir.getChildFile ("t.wav").getFullPathName() }));

    // Dropped together: a section, its parts low to high.
    page.filesDropped ({ dir.getChildFile ("Violins.sfz").getFullPathName(), dir.getChildFile ("Basses.sfz").getFullPathName(),
                         dir.getChildFile ("Cellos.sfz").getFullPathName() }, 0, 0);
    REQUIRE (w.processor.waitForInstrument());
    page.refresh();
    REQUIRE (page.getNumSplitRows() == 3);
    CHECK (page.getSplitRowText (0) == "BASSES " + notenames::name (28) + " to " + notenames::name (35));
    CHECK (page.getSplitRowText (1) == "CELLOS " + notenames::name (36) + " to " + notenames::name (54));
    CHECK (page.getSplitRowText (2) == "VIOLINS " + notenames::name (55) + " to " + notenames::name (96));

    // The split under the violins up 2 (the cellos play 2 keys more), shown at once, loaded after a moment.
    CHECK (page.moveSplit (2, 1));
    CHECK (page.moveSplit (2, 1));
    CHECK (page.getSplitRowText (1).endsWith (notenames::name (56)));
    CHECK (w.processor.getSection()->parts[1].high == 54);   // not yet
    page.applyPendingSplits();
    REQUIRE (w.processor.waitForInstrument());
    CHECK (w.processor.getSection()->parts[1].high == 56);
    CHECK (w.processor.getSection()->parts[2].low == 57);
    // Each part keeps a key: the basses' split can't go under their lowest, nor the first row move at all.
    CHECK_FALSE (page.moveSplit (0, 1));
    for (int i = 0; i < 7; ++i)
        page.moveSplit (1, -1);
    CHECK_FALSE (page.moveSplit (1, -1));
    CHECK (page.getSplitRowText (0).endsWith (notenames::name (28)));   // the basses down to one key
    page.applyPendingSplits();
    REQUIRE (w.processor.waitForInstrument());
    CHECK (w.processor.getSection()->parts[0].high == 28);

    // The page's name for it: its parts'.
    page.refresh();
    CHECK (page.getInfoText().contains ("REGIONS"));
    CHECK (w.processor.getProgram()->name == "Basses + Cellos + Violins");
}

TEST_CASE ("THE INSTRUMENT page 0.14.0: articulations and splits on the rack's ARTICULATIONS page, plain part names, the panel the page's width", "[ui][section]")
{
    // The owner: "the keyswitch box ... can become a 2nd page in the rack unit ... we can stretch out the tron display of
    // our stage and use all the space"; then "show plain section names".
    CHECK (library::partLabel ("ViolinEns-KS") == "Violins");
    CHECK (library::partLabel ("ViolaEns-KS") == "Violas");
    CHECK (library::partLabel ("CelloEns-KS") == "Cellos");
    CHECK (library::partLabel ("Contrabass-KS") == "Basses");
    CHECK (library::partLabel ("1st Violins KS") == "1st Violins");
    CHECK (library::partLabel ("Mystery Pad-KS") == "Mystery Pad");   // a name the table doesn't know: itself, no "-KS"

    juce::TemporaryFile folder;
    const auto dir = folder.getFile();
    dir.createDirectory();
    testkit::writeWav (dir.getChildFile ("t.wav"), *testkit::sine (220.0, 0.3), 24);
    const juce::String switches = "<group> sw_lokey=96 sw_hikey=97 sw_default=96 sw_last=96 sw_label=c7 Sustain\n<region> sample=t.wav lokey=%lo hikey=%hi\n"
                                  "<group> sw_lokey=96 sw_hikey=97 sw_last=97 sw_label=c#7 Pizzicato\n<region> sample=t.wav lokey=%lo hikey=%hi\n";
    dir.getChildFile ("Contrabass-KS.sfz").replaceWithText (switches.replace ("%lo", "28").replace ("%hi", "55"));
    dir.getChildFile ("ViolinEns-KS.sfz").replaceWithText (switches.replace ("%lo", "55").replace ("%hi", "90"));
    Window w;
    auto& page = w.view->getInstrumentPage();
    auto& rack = page.getRack();
    page.filesDropped ({ dir.getChildFile ("ViolinEns-KS.sfz").getFullPathName(), dir.getChildFile ("Contrabass-KS.sfz").getFullPathName() }, 0, 0);
    REQUIRE (w.processor.waitForInstrument());
    page.refresh();

    // The articulations: keys on the rack, shown on its ARTICULATIONS page only (the SWITCHES key), inside the unit.
    REQUIRE (page.getNumArticulations() == 2);
    REQUIRE (page.getNumSplitRows() == 2);
    auto& sustain = page.getArticulationButton (0);
    CHECK (sustain.getParentComponent() == &rack);
    rack.setPage (InstrumentRack::Page::playing);
    CHECK_FALSE (sustain.isVisible());
    rack.getPageKey (InstrumentRack::Page::articulations).onClick();
    CHECK (rack.getPage() == InstrumentRack::Page::articulations);
    CHECK (sustain.isVisible());
    CHECK (page.getArticulationButton (1).isVisible());
    CHECK (rack.getLocalBounds().contains (sustain.getBounds()));
    CHECK (rack.getLocalBounds().contains (page.getArticulationButton (1).getBounds()));
    CHECK (sustain.getRight() < page.getArticulationButton (1).getX());   // side by side

    // The splits, with plain names (no "-KS", the section's word), on the same page.
    CHECK (page.getSplitRowText (0).startsWith ("BASSES "));
    CHECK (page.getSplitRowText (1).startsWith ("VIOLINS "));
    rack.setPage (InstrumentRack::Page::stage);
    rack.setPage (InstrumentRack::Page::articulations);

    // No left panel: the picture panel (here the stage) runs the page's width; the info text goes with REGIONS.
    page.chooseStage();
    CHECK (page.getStageView().getWidth() > page.getFace().getPanelArea().getWidth() - 20);   // (0.19.0: the front panel's panel)
    page.chooseRegions (true);
    CHECK (page.getInfoText().contains ("REGIONS"));
}

TEST_CASE ("THE MIXER tab 0.15.0: a strip per part and the section's; its keys, fader, knobs and effect editor set the processor's strips; family colours", "[ui][mixer]")
{
    juce::TemporaryFile folder;
    const auto dir = folder.getFile();
    dir.createDirectory();
    testkit::writeWav (dir.getChildFile ("t.wav"), *testkit::sine (220.0, 0.3), 24);
    dir.getChildFile ("CelloEns-KS.sfz").replaceWithText ("<region> sample=t.wav lokey=36 hikey=59\n");
    dir.getChildFile ("ViolinEns-KS.sfz").replaceWithText ("<region> sample=t.wav lokey=60 hikey=90\n");
    Window w;
    auto& page = w.view->getMixerPage();
    page.refresh();
    CHECK (page.getNumStrips() == 0);   // nothing loaded: no strips
    w.processor.loadSection (sampler::section::fromFiles ({ dir.getChildFile ("CelloEns-KS.sfz").getFullPathName(),
                                                            dir.getChildFile ("ViolinEns-KS.sfz").getFullPathName() }));
    REQUIRE (w.processor.waitForInstrument());
    juce::Timer::callPendingTimersSynchronously();
    page.refresh();
    juce::Timer::callPendingTimersSynchronously();
    w.view->showPage (MainView::Page::mixer);
    CHECK (page.isVisible());
    REQUIRE (page.getNumStrips() == 3);
    CHECK (page.getStripName (0) == "CELLOS");   // plain names (library::partLabel)
    CHECK (page.getStripName (1) == "VIOLINS");
    CHECK (page.getStripName (2) == "SECTION");
    for (int i = 0; i < 3; ++i)
        CHECK (page.getLocalBounds().contains (page.getStripBounds (i)));

    // The keys: MUTE on the violins' strip, SOLO on the cellos'; the section has no SOLO.
    page.getKey (1, MixerPage::Key::mute).onClick();
    CHECK (w.processor.getStrip ("ViolinEns-KS").mute);
    page.getKey (0, MixerPage::Key::solo).onClick();
    CHECK (w.processor.getStrip ("CelloEns-KS").solo);
    CHECK_FALSE (page.getKey (2, MixerPage::Key::solo).isVisible());
    // The fader and a knob.
    page.moveFader (0, -7.5f);
    CHECK (std::abs (w.processor.getStrip ("CelloEns-KS").levelDb + 7.5f) < 1.0e-4f);
    page.getPanKnob (2).setValue (0.4, juce::sendNotificationSync);
    CHECK (std::abs (w.processor.getSectionStrip().pan - 0.4f) < 1.0e-4f);

    // An effect chosen into a slot (as its list does), its editor, a knob there, ON, REMOVE.
    page.chooseEffect (1, 0, mixerfx::eq);
    CHECK (w.processor.getStrip ("ViolinEns-KS").fx[0].type == mixerfx::eq);
    page.openEditor (1, 0);
    REQUIRE (page.isEditorOpen());
    REQUIRE (page.getEditorKnobCount() == (int) mixerfx::paramsOf (mixerfx::eq).size() + 1);   // its settings and OUTPUT
    page.getEditorKnob (0).setValue (400.0, juce::sendNotificationSync);   // LOW CUT
    CHECK (std::abs (w.processor.getStrip ("ViolinEns-KS").fx[0].values[0] - 400.0f) < 0.5f);
    page.getEffectKey (1, 0).onClick();   // the slot's key: off
    CHECK_FALSE (w.processor.getStrip ("ViolinEns-KS").fx[0].on);

    // Shown again after a change elsewhere (an undo): the strip follows.
    auto cellos = w.processor.getStrip ("CelloEns-KS");
    cellos.mute = true;
    w.processor.setStrip ("CelloEns-KS", cellos);
    juce::Timer::callPendingTimersSynchronously();
    page.refresh();
    CHECK (page.getKey (0, MixerPage::Key::mute).getToggleState());

    // Every pixel of the page (the strips, then the editor over them) in the family's colours.
    for (const auto editorOpen : { false, true })
    {
        if (! editorOpen)
            page.closeEditor();
        else
            page.openEditor (1, 0);
        const auto image = w.editor->createComponentSnapshot (w.editor->getLocalBounds());
        auto outside = 0;
        juce::String examples;
        for (int y = 0; y < image.getHeight(); y += 2)
            for (int x = 0; x < image.getWidth(); x += 2)
                if (const auto c = image.getPixelAt (x, y); ! inFamily (c) && ++outside <= 6)
                    examples << " (" << x << "," << y << ") #" << c.toDisplayString (false) << " hue " << juce::roundToInt (c.getHue() * 360.0f) << ";";
        INFO ((editorOpen ? "editor open" : "strips") << ": " << outside << " pixels outside:" << examples);
        CHECK (outside == 0);
    }
    page.removeEffectForTest (1, 0);
    CHECK_FALSE (w.processor.getStrip ("ViolinEns-KS").fx[0].isLoaded());
    CHECK_FALSE (page.isEditorOpen());
}

TEST_CASE ("THE INSTRUMENT page 0.5.0: PR7-I's rack holds its knobs, menus and keys; the picture (0.19.0: the group's artwork) or the region map", "[ui][rack]")
{
    Window w;
    auto& page = w.view->getInstrumentPage();
    auto& rack = page.getRack();
    page.setRackShown (true);   // (0.19.0: behind SHOW RACK)
    // The knobs, menus and keys are the rack's, in its cells; PLAYING shows the playing ones, ROUTING the rest.
    CHECK (page.getLoadButton().getParentComponent() == &rack);
    CHECK (page.getNewSectionButton().getParentComponent() == &rack);
    CHECK (page.getClearButton().getParentComponent() == &rack);
    const auto shownOnRack = [&rack]
    {
        juce::StringArray names;
        for (auto* c : rack.getChildren())
            if (auto* control = dynamic_cast<ParamControl*> (c); control != nullptr && control->isVisible())
                names.add (control->getParameterId());
        return names;
    };
    CHECK (rack.getPage() == InstrumentRack::Page::playing);
    CHECK (shownOnRack() == juce::StringArray { ParamIDs::instLevel, ParamIDs::instPan, ParamIDs::instTranspose, ParamIDs::instTune,
                                                ParamIDs::instRelease, ParamIDs::instVoices, ParamIDs::instGlide, ParamIDs::instDynamics });
    rack.getPageKey (InstrumentRack::Page::routing).onClick();
    CHECK (rack.getPage() == InstrumentRack::Page::routing);
    CHECK (shownOnRack() == juce::StringArray { ParamIDs::instSendDelay, ParamIDs::instSendReverb, ParamIDs::instInsert });
    for (auto* c : rack.getChildren())
        if (c->isVisible())
        {
            INFO (c->getName() << " " << c->getBounds().toString());
            CHECK (rack.getLocalBounds().contains (c->getBounds()));
        }
    rack.setPage (InstrumentRack::Page::playing);
    CHECK (rack.getScreen().name == "NO INSTRUMENT");

    // A cello: its picture, the screen naming it; REGIONS shows the map instead.
    const auto make = [] (const juce::String& name, int low, int high)
    {
        auto program = std::make_shared<sampler::Program>();
        program->name = name;
        sampler::Region r;
        r.sample = testkit::sine (220.0, 0.2);
        r.loKey = low;
        r.hiKey = high;
        program->regions.push_back (r);
        program->index();
        return program;
    };
    w.processor.setProgram (make ("CelloEns", 36, 76), "/libraries/CelloEns.sfz");
    page.refresh();
    CHECK (page.getGroupArt().getGroup() == library::Section::strings);   // (0.19.0: the group's artwork)
    CHECK (page.isShowingPicture());
    CHECK (rack.getScreen().name == "CELLOENS");
    CHECK (rack.getScreen().line2 == "/libraries/CelloEns.sfz");
    page.chooseRegions (true);
    CHECK_FALSE (page.isShowingPicture());
    page.chooseRegions (false);
    CHECK (page.isShowingPicture());

    // Timpani: 0.19.0: the percussion's artwork.
    w.processor.setProgram (make ("Timpani-Rolls", 40, 60), "/libraries/Timpani-Rolls.sfz");
    page.refresh();
    CHECK (page.getGroupArt().getGroup() == library::Section::percussion);
    CHECK (page.isShowingPicture());

    // AUTO SUSTAIN's key follows the parameter and sets it.
    auto* autoSustain = w.processor.getParameters().getParameter (ParamIDs::instAutoSustain);
    const auto before = autoSustain->getValue() > 0.5f;
    for (auto* c : rack.getChildren())
        if (auto* key = dynamic_cast<juce::TextButton*> (c); key != nullptr && key->getTooltip().startsWith ("AUTO SUSTAIN"))
        {
            CHECK (key->getToggleState() == before);
            key->onClick();
        }
    CHECK ((autoSustain->getValue() > 0.5f) != before);

    // 0.7.0: LEGATO's key beside it, off by default, sets its parameter; GLIDE a seventh knob, inside the rack.
    auto* legato = w.processor.getParameters().getParameter (ParamIDs::instLegato);
    CHECK (legato->getValue() < 0.5f);
    auto legatoKeys = 0;
    for (auto* c : rack.getChildren())
        if (auto* key = dynamic_cast<juce::TextButton*> (c); key != nullptr && key->getTooltip().startsWith ("LEGATO"))
        {
            ++legatoKeys;
            CHECK (key->isVisible());
            CHECK_FALSE (key->getToggleState());
            CHECK_FALSE (key->getBounds().intersects (rack.pageKeyCell (0)));
            key->onClick();
            CHECK (key->getToggleState());
        }
    CHECK (legatoKeys == 1);
    CHECK (legato->getValue() > 0.5f);
    CHECK (rack.getLocalBounds().contains (rack.knobCell (InstrumentRack::numKnobs - 1)));
    CHECK (w.processor.getParameters().getParameter (ParamIDs::instGlide)->getCurrentValueAsText() == "Off");
}

TEST_CASE ("THE INSTRUMENT page 0.19.0: the group of an instrument or section; every group's artwork in the family's hues", "[ui][art][colours]")
{
    using library::Section;
    CHECK_FALSE (orchestra::groupOf ({}).has_value());
    CHECK (orchestra::groupOf ("/lib/ViolinEns-KS.sfz") == Section::strings);
    CHECK (orchestra::groupOf ("/lib/03 Trumpet Sustain.dspreset") == Section::brass);
    CHECK (orchestra::groupOf ("{sfz:vpo}/Woodwinds/flute-SOLO-sustain.sfz") == Section::woodwinds);
    CHECK (orchestra::groupOf ("/lib/Timpani.sfz") == Section::percussion);
    CHECK (orchestra::groupOf ("/lib/Harp.sfz") == Section::keys);
    CHECK (orchestra::groupOf ("/lib/Choir Aahs.sfz") == Section::choir);
    // A section: the group with the most parts (a tie: the first of strings, brass, woodwinds...).
    sampler::section::Section mixed;
    mixed.parts = { { "/lib/TromboneSus.sfz", 30, 50 }, { "/lib/CelloEns-KS.sfz", 51, 60 }, { "/lib/TrumpetSus.sfz", 61, 90 } };
    CHECK (orchestra::groupOf (mixed.toText()) == Section::brass);
    mixed.parts.pop_back();
    CHECK (orchestra::groupOf (mixed.toText()) == Section::strings);
    CHECK (orchestra::groupName (Section::keys) == "KEYS & HARP");
    CHECK (orchestra::groupName (Section::other) == "FX & HITS");

    // 0.23.0: a solo violin's own picture: one file whose name reads as a solo violin, or the Pyle violin; never a
    // section, an ensemble or another solo instrument (they keep their group's).
    using orchestra::Solo;
    CHECK (orchestra::soloOf ("/lib/SViolinVib.sfz") == Solo::violin);
    CHECK (orchestra::soloOf ("/lib/Violin Solo Sustain.sfz") == Solo::violin);
    CHECK (orchestra::soloOf ("{sfz:vpo}/Strings/violin-SOLO-sustain.sfz") == Solo::violin);
    CHECK (orchestra::soloOf ("{sfz:Lewis E Pyle Violin (Lite) [SFZ]}/Lewis E Pyle Violin (Lite).sfz") == Solo::violin);
    CHECK (orchestra::soloOf ("/lib/ViolinEns-KS.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("/lib/1st Violins Sustain.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("/lib/SCello.sfz") == Solo::cello);   // (0.23.0: none; 0.24.0 has its picture)
    CHECK (orchestra::soloOf ({}) == Solo::none);
    sampler::section::Section solos;
    solos.parts = { { "/lib/SViolinVib.sfz", 50, 70 }, { "/lib/SViolinVib.sfz", 71, 100 } };
    CHECK (orchestra::soloOf (solos.toText()) == Solo::none);
    CHECK (orchestra::soloName (Solo::violin) == "SOLO VIOLIN");

    // 0.24.0: nine more, by the three libraries' own names.
    CHECK (orchestra::soloOf ("/sso/Strings/Cello Solo Sustain.sfz") == Solo::cello);
    CHECK (orchestra::soloOf ("{sfz:vpo}/Strings/cello-SOLO-sustain.sfz") == Solo::cello);
    CHECK (orchestra::soloOf ("/sso/Strings/Viola Solo Sustain.sfz") == Solo::viola);
    CHECK (orchestra::soloOf ("/sso/Strings/Bass Solo Sustain.sfz") == Solo::bass);
    CHECK (orchestra::soloOf ("{sfz:vpo}/Strings/bass-SOLO-sustain.sfz") == Solo::bass);
    CHECK (orchestra::soloOf ("/sso/Brass/Trumpet Solo Sustain.sfz") == Solo::trumpet);
    CHECK (orchestra::soloOf ("/sso/Brass/Horn Solo Legato.sfz") == Solo::horn);
    CHECK (orchestra::soloOf ("/sso/Brass/Tenor Trombone Solo Sustain.sfz") == Solo::trombone);
    CHECK (orchestra::soloOf ("{sfz:vpo}/Woodwinds/flute-SOLO-sustain.sfz") == Solo::flute);
    CHECK (orchestra::soloOf ("/sso/Woodwinds/Oboe Solo Sustain.sfz") == Solo::oboe);
    CHECK (orchestra::soloOf ("/sso/Woodwinds/Clarinet Solo Sustain.sfz") == Solo::clarinet);
    // Wind players named in the singular are single players (VSCO's)...
    CHECK (orchestra::soloOf ("{sfz:vsco}/TrumpetSus.sfz") == Solo::trumpet);
    CHECK (orchestra::soloOf ("{sfz:vsco}/FHornSus.sfz") == Solo::horn);
    CHECK (orchestra::soloOf ("{sfz:vsco}/TromboneVib.sfz") == Solo::trombone);
    CHECK (orchestra::soloOf ("{sfz:vsco}/FluteSusVib.sfz") == Solo::flute);
    CHECK (orchestra::soloOf ("{sfz:vsco}/OboeSusNV.sfz") == Solo::oboe);
    CHECK (orchestra::soloOf ("{sfz:vsco}/Clarinet-KS.sfz") == Solo::clarinet);
    // ...but not plurals, sections, organ stops, ensembles of strings, or instruments without a solo picture.
    CHECK (orchestra::soloOf ("/sso/Brass/Trumpets Sustain.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("/sso/Woodwinds/Flutes KS.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("{sfz:vpo}/Brass/trumpet-SEC-sustain.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("{sfz:vpo}/Brass/french-horn-SEC-staccato.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("/sso/Organ/Great - Flute 4ft.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("/sso/Organ/Swell - Oboe 8ft.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("{sfz:vsco}/CelloEns-KS.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("{sfz:vpo}/Strings/cello-SEC-sustain.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("{sfz:vpo}/Woodwinds/english-horn-SOLO-sustain.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("/sso/Brass/Bass Trombone Solo Sustain.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("{sfz:vsco}/FluteSoft.sfz") == Solo::flute);   // ("ft" but no stop length)
    // 0.25.0: guitars (KEYS & HARP; one guitar: SOLO GUITAR), not a bass guitar or an ensemble of them.
    CHECK (orchestra::groupOf ("/lib/MDM Acoustic Guitar v1.0 F.sfz") == Section::keys);
    CHECK (orchestra::soloOf ("/lib/MDM Acoustic Guitar v1.0 F.sfz") == Solo::guitar);
    CHECK (orchestra::soloOf ("/lib/Nylon Guitar Sustain.sfz") == Solo::guitar);
    CHECK (orchestra::soloOf ("/lib/Guitar Solo.sfz") == Solo::guitar);
    CHECK (orchestra::soloOf ("/lib/Guitars Ensemble.sfz") == Solo::none);
    CHECK (orchestra::soloOf ("/lib/Bass Guitar Fingered.sfz") == Solo::none);
    CHECK (orchestra::soloName (Solo::guitar) == "ACOUSTIC GUITAR");
    CHECK (orchestra::soloOf ("/lib/Electric Guitar Clean.sfz") == Solo::none);   // (0.25.1: the picture says acoustic)
    CHECK (orchestra::groupOf ("/lib/Electric Guitar Clean.sfz") == Section::keys);
    CHECK (orchestra::soloName (Solo::bass) == "SOLO BASS");
    CHECK (orchestra::soloName (Solo::clarinet) == "SOLO CLARINET");

    // Every picture loads, 2136 x 428, inside 322-38 degrees (blending inside that arc stays in it however a
    // renderer scales the picture; 8-bit rounding allowed, dark pixels can't tint).
    for (int s = 0; s < library::numSections + orchestra::numSolos; ++s)   // (then the solo pictures: 0.23.0, 0.24.0)
    {
        const auto solo = (Solo) (s - library::numSections + 1);
        const auto image = s < library::numSections ? orchestra::pictureFor ((Section) s) : orchestra::pictureFor (solo);
        INFO ((s < library::numSections ? orchestra::groupName ((Section) s) : orchestra::soloName (solo)));
        REQUIRE (image.isValid());
        CHECK (image.getWidth() == 2136);
        CHECK (image.getHeight() == 428);
        auto outside = 0;
        const juce::Image::BitmapData pixels (image, juce::Image::BitmapData::readOnly);
        for (int y = 0; y < pixels.height; ++y)
            for (int x = 0; x < pixels.width; ++x)
            {
                const auto c = pixels.getPixelColour (x, y);
                const auto hue = c.getHue() * 360.0f;
                const auto slack = 1.0f + 60.0f / (255.0f * juce::jmax (1.0e-3f, c.getSaturation() * c.getBrightness()));
                if (c.getBrightness() > 0.12f && c.getSaturation() > 0.0f && hue > 38.0f + slack && hue < 322.0f - slack)
                    ++outside;
            }
        CHECK (outside == 0);
    }
}

TEST_CASE ("THE INSTRUMENT page 0.19.0: the front panel by default (PR7-K's), its screen, PRESET keys and knobs; SHOW RACK swaps the rack in", "[ui][face]")
{
    Window w;
    auto& page = w.view->getInstrumentPage();
    auto& face = page.getFace();
    CHECK (face.isVisible());
    CHECK_FALSE (page.getRack().isVisible());
    CHECK_FALSE (page.isRackShown());
    CHECK (page.getGroupArt().isVisible());
    CHECK (face.getPanelArea().contains (page.getGroupArt().getBounds()));
    juce::Timer::callPendingTimersSynchronously();
    CHECK (face.getScreen().group == "NO INSTRUMENT");
    CHECK (face.getScreen().name == w.processor.getCurrentRig().name.toUpperCase());

    // Its knobs are the parameters'.
    juce::StringArray ids;
    for (int i = 0; i < face.getNumKnobs(); ++i)
    {
        ids.add (face.getKnob (i).getParameterId());
        CHECK (face.getLocalBounds().contains (face.getKnob (i).getBounds()));
    }
    CHECK (ids == juce::StringArray { ParamIDs::instLevel, ParamIDs::instPan, ParamIDs::stageMic, ParamIDs::stageRoomLevel,
                                      ParamIDs::stageDecay, ParamIDs::instRelease, ParamIDs::instGlide });

    // A brass section: its group on the screen and its artwork.
    auto program = sampler::programFrom (testkit::sine (220.0), 60);
    program->name = "Trumpets Sustain";
    w.processor.setProgram (std::move (program), "/libraries/Trumpets Sustain.sfz");
    page.refresh();
    juce::Timer::callPendingTimersSynchronously();
    CHECK (face.getScreen().group == "BRASS");
    CHECK (page.getGroupArt().getGroup() == library::Section::brass);
    CHECK (page.getGroupArt().getSolo() == orchestra::Solo::none);
    // 0.24.0: one trumpet (VSCO's names it in the singular): SOLO TRUMPET.
    program = sampler::programFrom (testkit::sine (220.0), 60);
    program->name = "TrumpetSus";
    w.processor.setProgram (std::move (program), "/libraries/TrumpetSus.sfz");
    page.refresh();
    juce::Timer::callPendingTimersSynchronously();
    CHECK (face.getScreen().group == "SOLO TRUMPET");
    CHECK (page.getGroupArt().getSolo() == orchestra::Solo::trumpet);

    // PRESET down steps to the next preset (the screen follows: its slot and name).
    const auto before = w.processor.getCurrentRig().name;
    face.getNextButton().onClick();
    CHECK (w.processor.getCurrentRig().name != before);
    page.refresh();   // (the page's timer does this each tick)
    CHECK (face.getScreen().name == w.processor.getCurrentRig().name.toUpperCase());
    CHECK (face.getScreen().slot.isNotEmpty());

    // The screen clicked: the PRESETS tab.
    face.onScreenClicked();
    CHECK (w.view->getPage() == MainView::Page::presets);
    w.view->showPage (MainView::Page::instrument);

    // SHOW RACK: the rack, the views under it; again: the front panel.
    page.setRackShown (true);
    CHECK (page.getRack().isVisible());
    CHECK_FALSE (face.isVisible());
    CHECK (page.getGroupArt().getY() >= page.getRack().getBottom());
    page.setRackShown (false);
    CHECK (face.isVisible());
}

TEST_CASE ("0.21.1: the SETTINGS tab's dot shows while an update waits unseen, and goes once SETTINGS is opened", "[ui][updates]")
{
    Window w;
    auto& updater = w.view->getSettingsPage().getUpdater();
    updater.currentVersion = "9.0.0";
    const auto releases = [] (const juce::String& newest)
    {
        juce::String error;
        auto source = pluginUpdates::source();
        source.currentVersion = "9.0.0";
        const auto json = "[ { \"tag_name\": \"v" + newest + "\", \"draft\": false, \"prerelease\": false, \"body\": \"news\", "
                          "\"html_url\": \"a\", \"assets\": [] } ]";
        return paragon::updates::answerFrom (source, paragon::updates::parseReleases (json, error));
    };
    const auto dotPixelsLit = [&w]
    {
        // The dot's pixels: bright, in the family's hues (pink 318 through red to orange 42).
        const auto area = w.view->updateDotArea().getSmallestIntegerContainer();
        const auto image = w.view->createComponentSnapshot (area, true, 1.0f);
        int lit = 0;
        for (int y = 0; y < image.getHeight(); ++y)
            for (int x = 0; x < image.getWidth(); ++x)
            {
                const auto c = image.getPixelAt (x, y);
                const auto hue = c.getHue() * 360.0f;
                if (c.getSaturation() > 0.6f && c.getBrightness() > 0.5f)
                {
                    CHECK ((hue >= 318.0f || hue <= 42.0f));
                    ++lit;
                }
            }
        return lit;
    };

    // Nothing waiting: no dot.
    w.view->refreshUpdateDot();
    CHECK_FALSE (w.view->isShowingUpdateDot());
    const auto plain = dotPixelsLit();

    // The daily check finds a newer one (it only lights SETTINGS' key): the dot shows on every page but SETTINGS.
    updater.showAnswer (releases ("9.1.0"), true);
    REQUIRE (updater.isKeyLit());
    w.view->refreshUpdateDot();
    CHECK (w.view->isShowingUpdateDot());
    CHECK (dotPixelsLit() > plain + 20);
    w.view->showPage (MainView::Page::fx);
    CHECK (w.view->isShowingUpdateDot());

    // SETTINGS opened: gone, and it stays gone on the other pages while the same update waits.
    w.view->showPage (MainView::Page::settings);
    CHECK_FALSE (w.view->isShowingUpdateDot());
    w.view->showPage (MainView::Page::instrument);
    w.view->refreshUpdateDot();
    CHECK_FALSE (w.view->isShowingUpdateDot());
    CHECK (updater.isKeyLit());   // (the key itself stays lit until they update)

    // A newer one found while the key is still lit: the dot comes back for it.
    updater.showAnswer (releases ("9.1.5"), true);
    w.view->refreshUpdateDot();
    CHECK (w.view->isShowingUpdateDot());
    w.view->showPage (MainView::Page::settings);
    CHECK_FALSE (w.view->isShowingUpdateDot());
    w.view->showPage (MainView::Page::instrument);

    // A newer one found while SETTINGS is open: seen at once, no dot.
    w.view->showPage (MainView::Page::settings);
    updater.showAnswer (releases ("9.1.7"), true);
    w.view->refreshUpdateDot();
    w.view->showPage (MainView::Page::mixer);
    CHECK_FALSE (w.view->isShowingUpdateDot());

    // Up to date again, then a newer one found later: the dot comes back.
    updater.showAnswer (releases ("9.0.0"), true);
    w.view->refreshUpdateDot();
    CHECK_FALSE (w.view->isShowingUpdateDot());
    updater.showAnswer (releases ("9.2.0"), true);
    w.view->refreshUpdateDot();
    CHECK (w.view->isShowingUpdateDot());
}
