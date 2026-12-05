// CHECK FOR UPDATES (0.20.0): PR7-S 0.299.1's engine/Updates.h tests (copied from its tests/UpdateTests.cpp, the
// Hub's left out), then PR7-O's own: its source, its .vst3 bundle found from its module, the helper's plan, and the
// SETTINGS page's Updater with the answers handed in (no network: nothing here asks GitHub).
#include <catch2/catch_test_macros.hpp>

#include "engine/Updates.h"
#include "ui/UpdatePanel.h"
#include "ui/ParagonLookAndFeel.h"

#include <thread>

using namespace paragon::updates;

namespace
{
    // Shaped like GitHub's answer (fields we don't read left out): newest first as GitHub gives them,
    // a draft and a prerelease that mustn't count, one release with no Linux zip yet.
    const char* releasesJson = R"([
      { "tag_name": "v0.300.0", "name": "Paragon PR7-S v0.300.0", "draft": true, "prerelease": false,
        "body": "a draft", "html_url": "https://example.com/draft", "assets": [] },
      { "tag_name": "v0.299.0-beta", "name": "beta", "draft": false, "prerelease": true,
        "body": "a prerelease", "html_url": "https://example.com/beta", "assets": [] },
      { "tag_name": "v0.298.0", "name": "Paragon PR7-S v0.298.0", "draft": false, "prerelease": false,
        "html_url": "https://github.com/ARYEZ/Paragon-PR7-S/releases/tag/v0.298.0",
        "body": "\n**Bold news.** The `code` and [a link](https://example.com).\n\n* one\n* two\n\n\n## Installing\n\nDownload the zip.",
        "assets": [
          { "name": "ParagonPR7-S-v0.298.0-Linux.zip", "size": 54139773,
            "browser_download_url": "https://github.com/ARYEZ/Paragon-PR7-S/releases/download/v0.298.0/ParagonPR7-S-v0.298.0-Linux.zip" },
          { "name": "ParagonPR7-S-v0.298.0-Windows.zip", "size": 108371478,
            "browser_download_url": "https://github.com/ARYEZ/Paragon-PR7-S/releases/download/v0.298.0/ParagonPR7-S-v0.298.0-Windows.zip" } ] },
      { "tag_name": "v0.297.0", "name": "Paragon PR7-S v0.297.0", "draft": false, "prerelease": false,
        "body": "## 0.297.0\n- **Seven** things.\n\n## Installing\nnot this", "html_url": "x",
        "assets": [ { "name": "ParagonPR7-S-v0.297.0-Windows.zip", "size": 10, "browser_download_url": "w" } ] },
      { "tag_name": "v0.296.0", "name": "Paragon PR7-S v0.296.0", "draft": false, "prerelease": false,
        "body": "ours", "html_url": "y", "assets": [] },
      { "tag_name": "v0.295.0", "name": "old", "draft": false, "prerelease": false, "body": "older", "html_url": "z", "assets": [] }
    ])";

    UpdateSource sourceAt (const juce::String& version)
    {
        UpdateSource s;
        s.repository = "ARYEZ/Paragon-PR7-S";
        s.product = "Paragon PR7-S";
        s.currentVersion = version;
        return s;
    }
}

TEST_CASE ("PR7-S 0.296.0: versions compare number by number", "[updates]")
{
    CHECK (compareVersions ("0.296.0", "0.300.0") < 0);
    CHECK (compareVersions ("0.300.0", "1.0.0") < 0);
    CHECK (compareVersions ("0.9.10", "0.9.9") > 0);      // (not as text)
    CHECK (compareVersions ("v0.296.0", "0.296.0") == 0);
    CHECK (compareVersions ("1.2", "1.2.0") == 0);
    CHECK (compareVersions ("1.2.3-beta", "1.2.3") == 0);
    CHECK (versionOfTag ("v0.296.0") == "0.296.0");
    CHECK (versionNumbers ("garbage").empty());
}

TEST_CASE ("PR7-S 0.296.0: GitHub's releases read, drafts and prereleases left out", "[updates]")
{
    juce::String error;
    const auto releases = parseReleases (releasesJson, error);
    CHECK (error.isEmpty());
    REQUIRE (releases.size() == 4);
    CHECK (releases[0].version == "0.298.0");
    CHECK (releases[3].version == "0.295.0");
    REQUIRE (releases[0].assets.size() == 2);
    CHECK (releases[0].assets[1].size == 108371478);
    CHECK (releases[0].assetEndingWith ("-Windows.zip")->name == "ParagonPR7-S-v0.298.0-Windows.zip");
    CHECK (releases[0].assetEndingWith ("-macOS.zip") == nullptr);

    // An error object (rate limit) and rubbish say why.
    juce::String limited;
    CHECK (parseReleases (R"({ "message": "API rate limit exceeded" })", limited).empty());
    CHECK (limited.contains ("rate limit"));
    juce::String bad;
    CHECK (parseReleases ("<html>", bad).empty());
    CHECK (bad.isNotEmpty());
}

TEST_CASE ("PR7-S 0.296.0: the answer: newer or not, the notes since ours, the zip for this computer", "[updates]")
{
    juce::String error;
    const auto releases = parseReleases (releasesJson, error);

    const auto ours = answerFrom (sourceAt ("0.296.0"), releases, Platform::windows);
    CHECK (ours.reached);
    CHECK (ours.newer);
    CHECK (ours.newest == "0.298.0");
    REQUIRE (ours.since.size() == 2);   // 0.298.0 and 0.297.0, not ours or older
    CHECK (ours.since[0].version == "0.298.0");
    REQUIRE (ours.asset.has_value());
    CHECK (ours.asset->name.endsWith ("-Windows.zip"));
    CHECK (answerFrom (sourceAt ("0.296.0"), releases, Platform::linux).asset->name.endsWith ("-Linux.zip"));
    const auto mac = answerFrom (sourceAt ("0.296.0"), releases, Platform::mac);
    CHECK (! mac.asset.has_value());
    CHECK (mac.noAsset.contains ("macOS"));

    const auto notes = ours.notesText ("## Installing");
    CHECK (notes.startsWith ("0.298.0\nBold news. The code and a link."));
    CHECK (notes.contains ("- one\n- two"));
    CHECK (notes.contains ("0.297.0\n0.297.0\n- Seven things."));
    CHECK (! notes.contains ("Download the zip"));
    CHECK (! notes.contains ("not this"));
    CHECK (! notes.contains ("**"));

    const auto upToDate = answerFrom (sourceAt ("0.298.0"), releases, Platform::windows);
    CHECK (! upToDate.newer);
    CHECK (upToDate.since.empty());
    CHECK (! upToDate.asset.has_value());
    CHECK (! answerFrom (sourceAt ("0.300.0"), releases, Platform::windows).newer);   // (ahead of the releases: a build here)
}

TEST_CASE ("PR7-S 0.296.0: the helper scripts quote every path and wait for the process", "[updates]")
{
    HelperPlan plan;
    plan.copies.push_back ({ juce::File ("C:\\Users\\Me\\Documents\\Paragon PR7-S\\Updates\\0.298.0"), juce::File ("C:\\Apps\\Paragon PR7-S 100%") });
    plan.waitForPid = 4321;
    plan.thenStart = juce::File ("C:\\Apps\\Paragon PR7-S 100%\\Paragon PR7-S.exe");
    plan.log = juce::File ("C:\\Users\\Me\\Documents\\Paragon PR7-S\\Updates\\update log.txt");
   #if JUCE_WINDOWS
    const auto windows = helperScript (plan, Platform::windows);
    CHECK (windows.contains ("tasklist /FI \"PID eq 4321\""));
    CHECK (windows.contains ("robocopy \"C:\\Users\\Me\\Documents\\Paragon PR7-S\\Updates\\0.298.0\" \"C:\\Apps\\Paragon PR7-S 100%%\" /E"));
    CHECK (windows.contains ("start \"\" \"C:\\Apps\\Paragon PR7-S 100%%\\Paragon PR7-S.exe\""));
    CHECK (windows.contains (">> \"C:\\Users\\Me\\Documents\\Paragon PR7-S\\Updates\\update log.txt\""));
    CHECK (windows.contains ("GEQ 60"));
   #endif
   #if ! JUCE_WINDOWS   // (0.297.1: juce::File turns these paths into Windows ones there, so the text can't match)
    // Linux, with Linux paths (a quote in one).
    HelperPlan linux;
    linux.copies.push_back ({ juce::File ("/home/me/Paragon PR7-S/Updates/0.298.0"), juce::File ("/opt/it's here") });
    linux.waitForPid = 4321;
    linux.thenStart = juce::File ("/opt/it's here/Paragon PR7-S");
    linux.log = juce::File ("/home/me/update log.txt");
    const auto sh = helperScript (linux, Platform::linux);
    CHECK (sh.startsWith ("#!/bin/sh"));
    CHECK (sh.contains ("while kill -0 4321"));
    CHECK (sh.contains ("cp -a '/home/me/Paragon PR7-S/Updates/0.298.0'/. '/opt/it'\\''s here'/"));
    CHECK (sh.contains ("nohup '/opt/it'\\''s here/Paragon PR7-S'"));
    CHECK (sh.contains (">> '/home/me/update log.txt'"));
   #endif
    CHECK (helperScript ({}, Platform::linux).contains ("kill -0") == false);   // (no process: no wait; a plug-in's case)
}

TEST_CASE ("PR7-S 0.296.0: a folder tried for writing, a zip unpacked and the program found in it", "[updates]")
{
    const juce::TemporaryFile temp;
    const auto folder = temp.getFile();
    REQUIRE (folder.createDirectory());
    CHECK (canWriteTo (folder));
    CHECK (folder.getNumberOfChildFiles (juce::File::findFilesAndDirectories) == 0);   // (the probe removed)
    CHECK (! canWriteTo (folder.getChildFile ("missing")));

    // A zip shaped as a release's: the program, a .vst3 folder, the icons.
    const auto source = folder.getChildFile ("source");
    source.getChildFile ("Paragon PR7-S.exe").create();
    source.getChildFile ("Paragon PR7-S.exe").replaceWithText ("the program");
    source.getChildFile ("Paragon PR7-K.vst3").getChildFile ("Contents").getChildFile ("x86_64-win").createDirectory();
    source.getChildFile ("Paragon PR7-K.vst3").getChildFile ("Contents").getChildFile ("x86_64-win").getChildFile ("Paragon PR7-K.vst3").replaceWithText ("synth");
    juce::ZipFile::Builder builder;
    for (const auto& entry : juce::RangedDirectoryIterator (source, true, "*", juce::File::findFiles))
        builder.addFile (entry.getFile(), 6, entry.getFile().getRelativePathFrom (source).replaceCharacter ('\\', '/'));
    const auto zip = folder.getChildFile ("ParagonPR7-S-v0.298.0-Windows.zip");
    {
        juce::FileOutputStream out (zip);
        REQUIRE (builder.writeToStream (out, nullptr));
    }
    const auto into = folder.getChildFile ("0.298.0");
    into.getChildFile ("leftover.txt").create();   // (emptied first)
    juce::String error;
    REQUIRE (extractZip (zip, into, error));
    CHECK (error.isEmpty());
    CHECK (! into.getChildFile ("leftover.txt").exists());
    CHECK (into.getChildFile ("Paragon PR7-S.exe").loadFileAsString() == "the program");
    CHECK (findFileNamed (into, "Paragon PR7-K.vst3").loadFileAsString() == "synth");   // (the file inside the bundle)
    CHECK (findFileNamed (into, "Paragon PR7-S.exe") == into.getChildFile ("Paragon PR7-S.exe"));
    CHECK (findFileNamed (into, "nothing") == juce::File());

    // A broken zip says so.
    const auto broken = folder.getChildFile ("broken.zip");
    broken.replaceWithText ("not a zip");
    juce::String brokenError;
    CHECK (! extractZip (broken, folder.getChildFile ("b"), brokenError));
    CHECK (brokenError.isNotEmpty());
}

#if ! JUCE_WINDOWS
TEST_CASE ("PR7-S 0.296.0: the Linux helper waits for the process, copies, starts the program", "[updates]")
{
    const juce::TemporaryFile temp;
    const auto folder = temp.getFile();
    const auto from = folder.getChildFile ("new version"), to = folder.getChildFile ("app's folder");
    from.getChildFile ("sub").createDirectory();
    from.getChildFile ("prog").replaceWithText ("#!/bin/sh\ntouch \"$(dirname \"$0\")/started\"\n", false, false, "\n");
    from.getChildFile ("sub").getChildFile ("lib.so").replaceWithText ("new");
    to.createDirectory();
    to.getChildFile ("prog").replaceWithText ("old");
    to.getChildFile ("keep.txt").replaceWithText ("mine");

    juce::ChildProcess sleeper;   // (a process the helper must wait for: it says its own id first, then sleeps)
    REQUIRE (sleeper.start (juce::StringArray { "/bin/sh", "-c", "echo $$; exec sleep 1" }));
    HelperPlan plan;
    plan.copies.push_back ({ from, to });
    // (0.298.0: read from the sleeper itself. pgrep on its parent found nothing on CI's Linux runner.)
    juce::String said;
    char buffer[1];   // (one byte at a time: JUCE reads the pipe with fread, which waits for the whole buffer or the end)
    for (int i = 0; i < 100 && ! said.containsChar ('\n'); ++i)
    {
        const auto got = sleeper.readProcessOutput (buffer, (int) sizeof (buffer));
        if (got > 0)
            said += juce::String::fromUTF8 (buffer, got);
        else
            juce::Thread::sleep (10);
    }
    const auto sleeperId = said.trim().getIntValue();
    REQUIRE (sleeperId > 0);
    plan.waitForPid = sleeperId;
    plan.thenStart = to.getChildFile ("prog");
    plan.log = folder.getChildFile ("update log.txt");
    const auto script = folder.getChildFile ("update.sh");
    script.replaceWithText (helperScript (plan, Platform::linux), false, false, "\n");   // (JUCE writes \r\n unless told: sh reads it as part of the names)
    // (reaped as it ends: a finished child nobody has waited for is a zombie, and kill -0 still finds it)
    std::thread reaper ([&sleeper] { sleeper.waitForProcessToFinish (10000); });
    const auto started = juce::Time::getMillisecondCounterHiRes();
    juce::ChildProcess helper;
    REQUIRE (helper.start (juce::StringArray { "/bin/sh", script.getFullPathName() }));
    helper.waitForProcessToFinish (20000);
    reaper.join();
    INFO (script.loadFileAsString() + "\n---\n" + plan.log.loadFileAsString());
    CHECK (juce::Time::getMillisecondCounterHiRes() - started > 500.0);   // (it waited for the sleeper)
    CHECK (helper.getExitCode() == 0);
    CHECK (to.getChildFile ("sub").getChildFile ("lib.so").loadFileAsString() == "new");
    CHECK (to.getChildFile ("keep.txt").loadFileAsString() == "mine");
    for (int i = 0; i < 50 && ! to.getChildFile ("started").exists(); ++i)
        juce::Thread::sleep (50);
    CHECK (to.getChildFile ("started").exists());
    CHECK (plan.log.loadFileAsString().contains ("Copied."));
}
#endif

TEST_CASE ("PR7-S 0.299.1: the Windows helper runs through cmd.exe, its path quoted twice", "[updates]")
{
    using namespace paragon::updates;
    // cmd /c takes away the outer pair of quotes, so a path with spaces needs two pairs.
    CHECK (helperCommandLine ("C:\\Users\\me\\Documents\\Paragon PR7-S\\Updates\\update.cmd")
           == "/d /c \"\"C:\\Users\\me\\Documents\\Paragon PR7-S\\Updates\\update.cmd\"\"");
}

//==============================================================================
// PR7-O's own.
namespace
{
    // PR7-O's releases as GitHub lists them (CI's zip names), newest first; one older than the running version.
    const char* pr7oJson = R"([
      { "tag_name": "v9.1.0", "name": "Paragon PR7-O v9.1.0", "draft": false, "prerelease": false,
        "body": "**Faster.** A new thing.\n\n## Installing\n\nDownload the zip.", "html_url": "a",
        "assets": [
          { "name": "ParagonPR7-O-v9.1.0-Linux-VST3.zip", "size": 30000000, "browser_download_url": "https://example.com/l.zip" },
          { "name": "ParagonPR7-O-v9.1.0-Windows-VST3.zip", "size": 40000000, "browser_download_url": "https://example.com/w.zip" } ] },
      { "tag_name": "v9.0.0", "name": "Paragon PR7-O v9.0.0", "draft": false, "prerelease": false,
        "body": "## 9.0.0\n- Older news.", "html_url": "b", "assets": [] },
      { "tag_name": "v0.1.0", "name": "Paragon PR7-O v0.1.0", "draft": false, "prerelease": false,
        "body": "the first", "html_url": "c", "assets": [] }
    ])";

    Answer pr7oAnswer (const juce::String& version)
    {
        juce::String error;
        auto source = pluginUpdates::source();
        source.currentVersion = version;
        return answerFrom (source, parseReleases (pr7oJson, error));
    }

    // A folder shaped as an installed or unpacked bundle: Contents/<arch>/<module> holding `text`.
    void makeBundle (const juce::File& bundle, const juce::String& text)
    {
        const auto arch = bundle.getChildFile ("Contents").getChildFile ("x86_64-linux");
        REQUIRE (arch.createDirectory());
        REQUIRE (arch.getChildFile ("Paragon PR7-O.so").replaceWithText (text));
    }

    juce::String moduleText (const juce::File& bundle)
    {
        return bundle.getChildFile ("Contents").getChildFile ("x86_64-linux").getChildFile ("Paragon PR7-O.so").loadFileAsString();
    }
}

TEST_CASE ("0.20.0: PR7-O's update source: its repository, version, zips and folder", "[updates]")
{
    const auto source = pluginUpdates::source();
    CHECK (source.repository == "ARYEZ/Paragon-PR7-O");
    CHECK (source.product == "Paragon PR7-O");
    CHECK (source.currentVersion == JucePlugin_VersionString);
    CHECK (source.releasesUrl() == "https://api.github.com/repos/ARYEZ/Paragon-PR7-O/releases?per_page=30");
    CHECK (source.assetEndingFor (Platform::windows) == "-Windows-VST3.zip");
    CHECK (source.assetEndingFor (Platform::linux) == "-Linux-VST3.zip");
    CHECK (source.assetEndingFor (Platform::mac).isEmpty());
    CHECK (source.notesEndAt == "## Installing");   // (CI adds .github/release-install.md, which starts with it)
    CHECK (source.downloadFolder == juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                                        .getChildFile ("Paragon").getChildFile ("Paragon PR7-O").getChildFile ("Updates"));

    // The zip for each computer picked from PR7-O's own asset names; the notes stop at "## Installing".
    const auto answer = pr7oAnswer ("9.0.0");
    REQUIRE (answer.newer);
    CHECK (answer.newest == "9.1.0");
    CHECK (answerFrom (source, answer.since, Platform::windows).asset->name == "ParagonPR7-O-v9.1.0-Windows-VST3.zip");
    CHECK (answerFrom (source, answer.since, Platform::linux).asset->name == "ParagonPR7-O-v9.1.0-Linux-VST3.zip");
    CHECK (! answerFrom (source, answer.since, Platform::mac).asset.has_value());
    CHECK (answer.notesText (source.notesEndAt).contains ("Faster. A new thing."));
    CHECK (! answer.notesText (source.notesEndAt).contains ("Download the zip"));
}

TEST_CASE ("0.20.0: the .vst3 bundle found from the plug-in's module path", "[updates]")
{
    const juce::TemporaryFile temp;
    const auto vst3 = temp.getFile().getChildFile ("VST3 folder");
    const auto bundle = vst3.getChildFile ("Paragon PR7-O.vst3");
    // Linux: the module is a .so inside the bundle.
    CHECK (pluginUpdates::bundleOf (bundle.getChildFile ("Contents").getChildFile ("x86_64-linux").getChildFile ("Paragon PR7-O.so")) == bundle);
    // Windows: the module has the bundle's name too ("....vst3" inside "....vst3"): the folder, not the module.
    CHECK (pluginUpdates::bundleOf (bundle.getChildFile ("Contents").getChildFile ("x86_64-win").getChildFile ("Paragon PR7-O.vst3")) == bundle);
    // A single-file .vst3 (no bundle) and a module elsewhere: none.
    CHECK (pluginUpdates::bundleOf (vst3.getChildFile ("Paragon PR7-O.vst3")) == juce::File());
    CHECK (pluginUpdates::bundleOf (temp.getFile().getChildFile ("bin").getChildFile ("ParagonX1Tests")) == juce::File());
    // The tests aren't in a bundle: the plug-in's own lookup finds none here.
    CHECK (pluginUpdates::loadedBundle() == juce::File());
   #if JUCE_WINDOWS
    CHECK (pluginUpdates::bundleOf (juce::File ("C:\\Program Files\\Common Files\\VST3\\Paragon PR7-O.vst3\\Contents\\x86_64-win\\Paragon PR7-O.vst3"))
           == juce::File ("C:\\Program Files\\Common Files\\VST3\\Paragon PR7-O.vst3"));
   #else
    CHECK (pluginUpdates::bundleOf (juce::File ("/home/me/.vst3/Paragon PR7-O.vst3/Contents/x86_64-linux/Paragon PR7-O.so"))
           == juce::File ("/home/me/.vst3/Paragon PR7-O.vst3"));
   #endif
}

TEST_CASE ("0.20.0: the helper's plan waits for the DAW, copies the bundle over the loaded one, starts nothing", "[updates]")
{
    const juce::TemporaryFile temp;
    const auto newBundle = temp.getFile().getChildFile ("Updates").getChildFile ("9.1.0").getChildFile ("Paragon PR7-O.vst3");
    const auto loaded = temp.getFile().getChildFile ("VST3").getChildFile ("Paragon PR7-O.vst3");
    const auto plan = pluginUpdates::installPlan (newBundle, loaded, 4321, temp.getFile().getChildFile ("Updates"));
    REQUIRE (plan.copies.size() == 1);
    CHECK (plan.copies[0].from == newBundle);
    CHECK (plan.copies[0].to == loaded);
    CHECK (plan.waitForPid == 4321);
    CHECK (plan.waitSeconds == 7 * 24 * 60 * 60);   // (a DAW stays open for hours)
    CHECK (plan.thenStart == juce::File());
    CHECK (plan.log == temp.getFile().getChildFile ("Updates").getChildFile ("update log.txt"));
    const auto windows = helperScript (plan, Platform::windows);
    CHECK (windows.contains ("tasklist /FI \"PID eq 4321\""));
    CHECK (windows.contains ("robocopy "));   // (the bundle is a folder: its contents, /E)
    CHECK (windows.contains ("GEQ 604800"));
    CHECK (! windows.contains ("start \"\""));
    const auto sh = helperScript (plan, Platform::linux);
    CHECK (sh.contains ("while kill -0 4321"));
    CHECK (sh.contains ("cp -a "));
    CHECK (! sh.contains ("nohup"));
}

#if ! JUCE_WINDOWS
TEST_CASE ("0.20.0: the Linux helper swaps the bundle once the process it waits for has ended", "[updates]")
{
    const juce::TemporaryFile temp;
    const auto folder = temp.getFile();
    const auto downloads = folder.getChildFile ("Updates");
    const auto newBundle = downloads.getChildFile ("9.1.0").getChildFile ("Paragon PR7-O.vst3");
    const auto loaded = folder.getChildFile ("my vst3's").getChildFile ("Paragon PR7-O.vst3");
    makeBundle (newBundle, "new");
    makeBundle (loaded, "old");

    juce::ChildProcess daw;   // (stands in for the DAW: says its id, then runs 1 s)
    REQUIRE (daw.start (juce::StringArray { "/bin/sh", "-c", "echo $$; exec sleep 1" }));
    juce::String said;
    char buffer[1];
    for (int i = 0; i < 100 && ! said.containsChar ('\n'); ++i)
    {
        const auto got = daw.readProcessOutput (buffer, (int) sizeof (buffer));
        if (got > 0)
            said += juce::String::fromUTF8 (buffer, got);
        else
            juce::Thread::sleep (10);
    }
    const auto pid = said.trim().getIntValue();
    REQUIRE (pid > 0);
    const auto plan = pluginUpdates::installPlan (newBundle, loaded, pid, downloads);
    REQUIRE (downloads.createDirectory());
    const auto script = downloads.getChildFile ("update.sh");
    script.replaceWithText (helperScript (plan, Platform::linux), false, false, "\n");
    std::thread reaper ([&daw] { daw.waitForProcessToFinish (10000); });
    const auto started = juce::Time::getMillisecondCounterHiRes();
    juce::ChildProcess helper;
    REQUIRE (helper.start (juce::StringArray { "/bin/sh", script.getFullPathName() }));
    // While the "DAW" runs, the old bundle stays.
    juce::Thread::sleep (300);
    CHECK (moduleText (loaded) == "old");
    helper.waitForProcessToFinish (20000);
    reaper.join();
    INFO (plan.log.loadFileAsString());
    CHECK (juce::Time::getMillisecondCounterHiRes() - started > 500.0);
    CHECK (helper.getExitCode() == 0);
    CHECK (moduleText (loaded) == "new");
    CHECK (plan.log.loadFileAsString().contains ("Copied."));
}
#endif

TEST_CASE ("0.20.0: the SETTINGS page's key, the quiet check, the answer's panel", "[updates]")
{
    Updater updater (false);
    updater.currentVersion = "9.0.0";
    auto& panel = updater.getPanel();
    CHECK (updater.getCheckKey().getButtonText() == "CHECK FOR UPDATES");
    CHECK (! updater.checkIfDue());   // (never in tests: not in a host, no settings file)
    CHECK (! updater.isChecking());
    CHECK (! updater.isShowingPanel());

    // A quiet check finding nothing: nothing shown, nothing lit.
    updater.currentVersion = "9.1.0";
    updater.showAnswer (pr7oAnswer ("9.1.0"), true);
    CHECK (! updater.isShowingPanel());
    CHECK (! updater.isKeyLit());

    // A quiet check finding a newer one: only the key lit (and its line), no panel.
    updater.currentVersion = "9.0.0";
    updater.showAnswer (pr7oAnswer ("9.0.0"), true);
    CHECK (! updater.isShowingPanel());
    CHECK (updater.isKeyLit());
    CHECK (updater.getCheckKey().getButtonText() == "UPDATE READY");
    CHECK (updater.getLastLine() == "9.1.0 IS OUT (YOU HAVE 9.0.0)");

    // The lit key shows the answer: the notes and UPDATE / DOWNLOAD ONLY / LATER.
    updater.getCheckKey().onClick();
    CHECK (updater.isShowingPanel());
    CHECK (panel.getState() == UpdatePanel::State::ready);
    CHECK (panel.getTitle() == "9.1.0 IS READY");
    CHECK (panel.getNotes().contains ("Faster."));
    CHECK (panel.getUpdateKey().isVisible());
    CHECK (panel.getDownloadKey().isVisible());
    CHECK (panel.getLaterKey().isVisible());
    CHECK (panel.getUpdateKey().isEnabled() == (thisPlatform() != Platform::mac));
    panel.getLaterKey().onClick();
    CHECK (! updater.isShowingPanel());
    CHECK (updater.isKeyLit());   // (LATER: still lit)

    // Up to date, and a failed check.
    updater.currentVersion = "9.1.0";
    updater.showAnswer (pr7oAnswer ("9.1.0"), false);
    CHECK (panel.getState() == UpdatePanel::State::upToDate);
    CHECK (panel.getTitle() == "UP TO DATE: 9.1.0");
    CHECK (panel.getCheckAgainKey().isVisible());
    CHECK (! panel.getUpdateKey().isVisible());
    CHECK (! updater.isKeyLit());
    Answer failed;
    failed.error = "Couldn't reach GitHub";
    updater.showAnswer (failed, false);
    CHECK (panel.getState() == UpdatePanel::State::failed);
    CHECK (panel.getSubtitle().contains ("COULDN'T REACH GITHUB"));
    panel.getCloseKey().onClick();
    CHECK (! updater.isShowingPanel());

    // The download's bar and CANCEL.
    std::atomic<double> progress { 0.25 };
    panel.showDownloading ("Downloading x", [&progress] { return progress.load(); });
    CHECK (panel.getCancelKey().isVisible());
    CHECK (! panel.getLaterKey().isVisible());
    CHECK (panel.getStatus() == "DOWNLOADING X");
}

TEST_CASE ("0.20.0: UPDATE: the helper started when the plug-in's folder can be written, else the folder shown", "[updates]")
{
    const juce::TemporaryFile temp;
    const auto folder = temp.getFile();
    REQUIRE (folder.createDirectory());
    const auto settingsFile = folder.getChildFile ("test.settings");
    const auto unpacked = folder.getChildFile ("Updates").getChildFile ("9.1.0");
    makeBundle (unpacked.getChildFile ("Paragon PR7-O.vst3"), "new");
    const auto loaded = folder.getChildFile ("VST3").getChildFile ("Paragon PR7-O.vst3");
    makeBundle (loaded, "old");

    Updater updater (false);
    updater.setSettingsFileForTests (settingsFile);
    updater.currentVersion = "9.0.0";
    updater.loadedBundleForTests = loaded;
    std::optional<HelperPlan> started;
    updater.startHelper = [&started] (const HelperPlan& plan, const juce::File&, juce::String&) { started = plan; return true; };
    juce::File opened;
    updater.openFolder = [&opened] (const juce::File& f) { opened = f; };
    updater.showAnswer (pr7oAnswer ("9.0.0"), false);

    // Writable: the helper's plan, the waiting message naming the DAW, the version remembered.
    updater.install (unpacked, "9.1.0");
    REQUIRE (started.has_value());
    CHECK (started->copies[0].from == unpacked.getChildFile ("Paragon PR7-O.vst3"));
    CHECK (started->copies[0].to == loaded);
    CHECK (started->waitForPid == currentProcessId());
    CHECK (started->thenStart == juce::File());
    auto& panel = updater.getPanel();
    CHECK (panel.getState() == UpdatePanel::State::waiting);
    CHECK (panel.getTitle() == "THE UPDATE INSTALLS WHEN YOU CLOSE " + pluginUpdates::hostName().toUpperCase());
    CHECK (opened == juce::File());
    CHECK (moduleText (loaded) == "old");   // (nothing copied now: the helper does it after the DAW)
    CHECK (! updater.isKeyLit());
    {
        juce::PropertiesFile settings (settingsFile, {});
        CHECK (settings.getValue ("updateJustInstalled") == "9.1.0");
        CHECK (settings.getIntValue ("updateWaitingPid") == currentProcessId());
    }

    // The window opened again in the same DAW, before it closed: nothing yet (the helper's still waiting).
    CHECK (! updater.showJustInstalled());

    // Not writable (the folder isn't there: as Program Files without administrator rights): said, the folder opened.
    started.reset();
    updater.loadedBundleForTests = folder.getChildFile ("Program Files").getChildFile ("Paragon PR7-O.vst3");
    updater.install (unpacked, "9.1.0");
    CHECK (! started.has_value());
    CHECK (panel.getState() == UpdatePanel::State::notWritable);
    CHECK (panel.getTitle() == "COPY 9.1.0 BY HAND");
    CHECK (panel.getSubtitle().contains ("CAN'T WRITE TO"));
    CHECK (opened == unpacked);
    CHECK (panel.getOpenFolderKey().isVisible());

    // A zip without the bundle: nothing done.
    const auto empty = folder.getChildFile ("empty");
    REQUIRE (empty.createDirectory());
    updater.install (empty, "9.1.0");
    CHECK (panel.getState() == UpdatePanel::State::ready);
    CHECK (panel.getStatus().contains ("NOTHING WAS CHANGED"));
}

TEST_CASE ("0.20.0: after the update, UPDATED TO once; or why it didn't happen", "[updates]")
{
    const juce::TemporaryFile temp (".settings");
    Updater updater (false);
    updater.setSettingsFileForTests (temp.getFile());
    updater.openFolder = [] (const juce::File&) {};
    CHECK (updater.getAutoUpdates());
    updater.setAutoUpdates (false);
    CHECK (! juce::PropertiesFile (temp.getFile(), {}).getBoolValue ("updateCheckAuto", true));
    CHECK (! updater.getAutoToggle().getToggleState());
    CHECK (! updater.showJustInstalled());   // (nothing installed)

    const auto remember = [&temp] (const juce::String& version, int pid)
    {
        juce::PropertiesFile settings (temp.getFile(), {});
        settings.setValue ("updateJustInstalled", version);
        settings.setValue ("updateWaitingPid", pid);
    };
    // Loaded again (another process) at the new version: "UPDATED TO" once.
    remember ("9.1.0", currentProcessId() + 1);
    updater.currentVersion = "9.1.0";
    CHECK (updater.showJustInstalled());
    CHECK (updater.getPanel().getState() == UpdatePanel::State::installed);
    CHECK (updater.getPanel().getTitle() == "UPDATED TO 9.1.0");
    CHECK (juce::PropertiesFile (temp.getFile(), {}).getValue ("updateJustInstalled").isEmpty());
    CHECK (! updater.showJustInstalled());   // (once)

    // Loaded again but still the old version: it didn't happen; the log named.
    remember ("9.1.0", currentProcessId() + 1);
    updater.currentVersion = "9.0.0";
    CHECK (updater.showJustInstalled());
    CHECK (updater.getPanel().getState() == UpdatePanel::State::notInstalled);
    CHECK (updater.getPanel().getSubtitle().contains ("UPDATE LOG.TXT"));
}

TEST_CASE ("0.20.0: GitHub really asked for PR7-O's releases (needs the internet)", "[.updates-live]")
{
    auto source = pluginUpdates::source();
    source.currentVersion = "0.1.0";
    const auto answer = checkReleases (source);
    INFO (answer.error);
    REQUIRE (answer.reached);
    CHECK (answer.newer);
    REQUIRE (answer.asset.has_value());
    CHECK (answer.asset->size > 1000000);
    std::printf ("Newest: %s, %d newer releases, this computer's zip: %s (%lld bytes)\n",
                 answer.newest.toRawUTF8(), (int) answer.since.size(), answer.asset->name.toRawUTF8(), (long long) answer.asset->size);
}

TEST_CASE ("0.20.0: the newest release really downloaded and unpacked, its bundle where UPDATE looks", "[.updates-live]")
{
    const juce::TemporaryFile temp;
    auto source = pluginUpdates::source();
    source.currentVersion = "0.1.0";
    source.downloadFolder = temp.getFile();
    const auto answer = checkReleases (source);
    REQUIRE (answer.asset.has_value());
    juce::String error;
    const auto zip = downloadAsset (*answer.asset, source.downloadFolder, source, error);
    INFO (error);
    REQUIRE (zip.existsAsFile());
    CHECK (zip.getSize() == answer.asset->size);
    const auto into = temp.getFile().getChildFile (answer.newest);
    REQUIRE (extractZip (zip, into, error));
    const auto bundle = into.getChildFile (pluginUpdates::bundleName);
    CHECK (bundle.isDirectory());
    CHECK (pluginUpdates::bundleOf (findFileNamed (bundle, thisPlatform() == Platform::windows ? "Paragon PR7-O.vst3" : "Paragon PR7-O.so")) == bundle);
}

//==============================================================================
// GitHub's web pages when its API says no (Updates.cpp, the family's copy): the API answers 60 requests an hour
// per internet address, shared by every family app on the computer and PR7-U, which asks for all of them at once.
TEST_CASE ("Updates: the web pages stand in when GitHub's API says no", "[updates]")
{
    using namespace paragon::updates;
    const juce::String repo = "ARYEZ/Paragon-Example";

    // The latest release's page names its tag; a repository without one shows its releases list instead.
    REQUIRE (tagFromReleasePage ("<head><meta property=\"og:url\" content=\"/ARYEZ/Paragon-Example/releases/tag/v1.4.0\" />")
             == "v1.4.0");
    REQUIRE (tagFromReleasePage ("<meta property=\"og:url\" content=\"/ARYEZ/Paragon-Example/releases\" />").isEmpty());
    REQUIRE (tagFromReleasePage ("<html>nothing</html>").isEmpty());

    // The files list: every download link once (sizes aren't on the page).
    const auto files = assetsFromFilesList (
        "<a href=\"/ARYEZ/Paragon-Example/releases/download/v1.4.0/Example-v1.4.0-Windows-VST3.zip\" rel=\"nofollow\">"
        "<a href=\"/ARYEZ/Paragon-Example/releases/download/v1.4.0/Example-v1.4.0-Windows-VST3.zip\">"
        "<a href=\"/ARYEZ/Paragon-Example/archive/refs/tags/v1.4.0.zip\">"
        "<a href=\"/ARYEZ/Paragon-Example/releases/download/v1.4.0/Example-v1.4.0-Linux-VST3.zip\">");
    REQUIRE (files.size() == 2);
    CHECK (files[0].name == "Example-v1.4.0-Windows-VST3.zip");
    CHECK (files[0].url == "https://github.com/ARYEZ/Paragon-Example/releases/download/v1.4.0/Example-v1.4.0-Windows-VST3.zip");
    CHECK (files[0].size == 0);

    // The tag's CHANGELOG.md: each version's notes; nothing newer than the tag; the files on the tag's release.
    const juce::String changelog = "# Changelog\n\n## 1.5.0\n\n- Not out yet\n\n## 1.4.0\n\n- **New** sound\n- A fix\n\n"
                                   "## 1.3.2\n\n- Older\n\n## 1.2.0\n\n- Oldest\n";
    const auto releases = releasesFromChangelog (changelog, "v1.4.0", files, repo);
    REQUIRE (releases.size() == 3);
    CHECK (releases[0].version == "1.4.0");
    CHECK (releases[0].notes == "- **New** sound\n- A fix");
    CHECK (releases[0].page == "https://github.com/ARYEZ/Paragon-Example/releases/tag/v1.4.0");
    CHECK (releases[0].assets.size() == 2);
    CHECK (releases[1].version == "1.3.2");
    CHECK (releases[1].assets.empty());

    // The answer from them is the API's: every newer version's notes, the zip for this computer.
    UpdateSource source;
    source.repository = repo;
    source.product = "Paragon Example";
    source.currentVersion = "1.3.0";
    source.windowsAsset = "-Windows-VST3.zip";
    source.linuxAsset = "-Linux-VST3.zip";
    const auto answer = answerFrom (source, releases, Platform::windows);
    CHECK (answer.reached);
    CHECK (answer.newer);
    CHECK (answer.newest == "1.4.0");
    CHECK (answer.since.size() == 2);
    REQUIRE (answer.asset.has_value());
    CHECK (answer.asset->name == "Example-v1.4.0-Windows-VST3.zip");
    CHECK (answer.notesText().contains ("1.3.2"));

    // A CHANGELOG without the tag's section (or none at all): the release is still offered, without notes.
    const auto bare = releasesFromChangelog ({}, "v2.0.0", files, repo);
    REQUIRE (bare.size() == 1);
    CHECK (bare[0].version == "2.0.0");
    CHECK (bare[0].assets.size() == 2);

    CHECK (source.latestPageUrl() == "https://github.com/ARYEZ/Paragon-Example/releases/latest");
    CHECK (source.filesListUrl ("v1.4.0") == "https://github.com/ARYEZ/Paragon-Example/releases/expanded_assets/v1.4.0");
    CHECK (source.changelogUrl ("v1.4.0") == "https://raw.githubusercontent.com/ARYEZ/Paragon-Example/v1.4.0/CHANGELOG.md");
}
