#pragma once

#include "engine/Updates.h"

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include <memory>
#include <optional>

// CHECK FOR UPDATES (0.20.0, the owner asked for it in every PR7 plug-in, as PR7-S 0.296.0-0.299.1 has it).
// engine/Updates.h (PR7-S's, unchanged) asks GitHub, downloads and unpacks; this file is the plug-in's side:
//
// - `pluginUpdates`: what PR7-O says about itself (its repository, name, version, zips, download folder) and the
//   pieces of the swap a plug-in needs (its own .vst3 bundle found from its module, the DAW's name, the helper's plan).
// - `UpdatePanel`: the answer shown over the SETTINGS page (PR7-S's page, in PR7-O's look), with the download's bar
//   and CANCEL, and the install's outcome.
// - `Updater`: the SETTINGS page's CHECK FOR UPDATES key, its once-a-day setting, and the work (PR7-S's Hub's).
//
// A plug-in can't replace itself while the DAW has it loaded (Windows locks the file), so UPDATE unpacks the zip and
// starts PR7-S's helper script: it waits for the DAW's process (ours: the plug-in lives in it) to end, then copies the
// new Paragon PR7-O.vst3 over the loaded one. It restarts nothing. The next time PR7-O loads, "UPDATED TO x" once.
namespace pluginUpdates
{
    inline const juce::String bundleName = "Paragon PR7-O.vst3";   // the folder in the release zip, and the one installed

    // PR7-O's source: ARYEZ/Paragon-PR7-O, its version, "-Windows-VST3.zip" / "-Linux-VST3.zip", no macOS zip, and
    // Documents/Paragon/Paragon PR7-O/Updates to download into.
    paragon::updates::UpdateSource source();

    // The .vst3 bundle (folder) holding a module: from "<VST3>/Paragon PR7-O.vst3/Contents/x86_64-win/Paragon PR7-O.vst3"
    // (Windows: the module has the bundle's name too) or ".../Contents/x86_64-linux/Paragon PR7-O.so", the folder
    // "<VST3>/Paragon PR7-O.vst3". None when the module isn't in one (a single-file .vst3). By path only: nothing read.
    juce::File bundleOf (const juce::File& module);
    // This plug-in's own bundle: bundleOf (currentExecutableFile, which is the plug-in's module inside a host).
    juce::File loadedBundle();

    // The DAW's name for the messages: JUCE's name for a host it knows, else its program's file name, else "your DAW".
    juce::String hostName();

    // The DAW can stay open for hours: the helper waits up to a week for it (PR7-S's 60 s suits a program that quits
    // itself at once).
    constexpr int helperWaitSeconds = 7 * 24 * 60 * 60;

    // The helper's work: wait for `pid` (the DAW), copy the unpacked bundle's contents over the loaded one, log into
    // the download folder's "update log.txt"; start nothing afterwards.
    paragon::updates::HelperPlan installPlan (const juce::File& newBundle, const juce::File& loaded, int pid,
                                              const juce::File& downloadFolder);
}

//==============================================================================
class UpdatePanel final : public juce::Component,
                          private juce::Timer
{
public:
    enum class State { idle, checking, upToDate, ready, failed, downloading, downloaded, waiting, notWritable, installed, notInstalled };

    UpdatePanel();

    void showChecking();
    void showAnswer (const paragon::updates::Answer&, const juce::String& currentVersion, const juce::String& notesEndAt);
    void showFailed (const juce::String& why);
    // The download: `progress` read by the panel's timer (0..1, -1 when the size isn't known), CANCEL calls onCancel.
    void showDownloading (const juce::String& what, std::function<double()> progress);
    void showDownloaded (const juce::File& zip);
    void showWaiting (const juce::String& version, const juce::String& host);
    void showNotWritable (const juce::String& version, const juce::File& loaded, const juce::File& unpacked);
    void showInstalled (const juce::String& version);
    void showNotInstalled (const juce::String& version, const juce::String& why);
    void backToReady (const juce::String& status);   // (a download failed or was cancelled: the answer again, a line why)
    void setStatus (const juce::String&);

    State getState() const noexcept { return state; }
    juce::String getTitle() const { return title; }
    juce::String getSubtitle() const { return subtitle; }
    juce::String getNotes() const { return notes.getText(); }
    juce::String getStatus() const { return status; }
    double getShownProgress() const noexcept { return shownProgress; }
    juce::TextButton& getUpdateKey() noexcept { return updateNow; }
    juce::TextButton& getDownloadKey() noexcept { return downloadOnly; }
    juce::TextButton& getLaterKey() noexcept { return later; }
    juce::TextButton& getCheckAgainKey() noexcept { return checkAgain; }
    juce::TextButton& getCancelKey() noexcept { return cancel; }
    juce::TextButton& getCloseKey() noexcept { return close; }
    juce::TextButton& getOpenFolderKey() noexcept { return openFolder; }

    std::function<void()> onUpdate, onDownloadOnly, onLater, onCheckAgain, onCancel, onClose, onOpenFolder;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void refreshKeys();

    State state = State::idle;
    juce::String title, subtitle, status;
    bool hasAsset = false;
    std::function<double()> progress;
    double shownProgress = 0.0;
    juce::TextEditor notes;
    juce::TextButton updateNow { "UPDATE" }, downloadOnly { "DOWNLOAD ONLY" }, later { "LATER" }, checkAgain { "CHECK AGAIN" },
                     cancel { "CANCEL" }, close { "CLOSE" }, openFolder { "OPEN FOLDER" };
    juce::Rectangle<int> titleArea, subtitleArea, statusArea, barArea;
};

//==============================================================================
// The work behind the key (PR7-S's Hub::checkForUpdates / downloadUpdate / showJustInstalled, for a plug-in). Owned by
// the SETTINGS page; the page places the key, the toggle and the panel. Its jobs end with it (closing the window
// cancels a download, whose part-file is deleted).
//
// Settings (the "Paragon PR7-O" settings file, opened fresh for each change, as Finish does, so neither overwrites
// the other's keys): updateCheckAuto (on), updateCheckLast (ms), updateJustInstalled (the version UPDATE installs),
// updateWaitingPid (the DAW it waits for).
class Updater final
{
public:
    // `inHost`: a real plug-in in a DAW. Off (tests, snapshots): no settings file and never a quiet check.
    explicit Updater (bool inHost);
    ~Updater();

    juce::TextButton& getCheckKey() noexcept { return checkKey; }
    juce::ToggleButton& getAutoToggle() noexcept { return autoToggle; }
    UpdatePanel& getPanel() noexcept { return panel; }

    bool getAutoUpdates() const;
    void setAutoUpdates (bool);

    // When the window opens: a quiet check, once a day at most, when allowed. True when one started.
    bool checkIfDue();
    void check (bool quiet);
    void showAnswer (const paragon::updates::Answer&, bool quiet);   // (the check's answer; tests hand one in)
    void download (bool install);
    // UPDATE's last step, after unpacking (public for tests).
    void install (const juce::File& unpacked, const juce::String& version);
    // When the window opens: "UPDATED TO x" once after an update (or why it didn't happen). True when it shows.
    bool showJustInstalled();

    bool isShowingPanel() const noexcept { return panel.isVisible(); }
    void hidePanel();
    bool isKeyLit() const noexcept { return keyLit; }
    // The version waiting (the key lit), else empty: the SETTINGS tab's dot follows it (0.21.1).
    juce::String getWaitingVersion() const { return keyLit && lastAnswer.has_value() ? lastAnswer->newest : juce::String(); }
    bool isChecking() const noexcept { return checkJob != nullptr; }
    bool isDownloading() const noexcept { return downloadJob != nullptr; }
    juce::String getLastLine() const { return lastLine; }   // under the key: the last check's outcome

    std::function<void()> onChanged;   // the panel shown or hidden, the key or its line changed: the page lays out / repaints

    // Tests: a settings file of their own (with `inHost` off), where the plug-in is, what starting the helper and
    // opening a folder do (nothing real), the version running.
    void setSettingsFileForTests (const juce::File& f) { settingsFile = f; refreshAutoToggle(); }
    juce::File loadedBundleForTests;
    std::function<bool (const paragon::updates::HelperPlan&, const juce::File& folder, juce::String& error)> startHelper;
    std::function<void (const juce::File&)> openFolder;
    juce::String currentVersion;

private:
    struct Downloaded
    {
        juce::File zip, unpacked;
        juce::String error;
    };

    std::unique_ptr<juce::PropertiesFile> openSettings() const;
    paragon::updates::UpdateSource sourceNow() const;
    void downloadFinished (const Downloaded&, bool install, const juce::String& version);
    void showPanel();
    void refreshKey();
    void refreshAutoToggle();
    void changed() { if (onChanged) onChanged(); }

    const bool inHost;
    juce::File settingsFile;
    juce::TextButton checkKey { "CHECK FOR UPDATES" };
    juce::ToggleButton autoToggle { "CHECK ONCE A DAY WHEN THE WINDOW OPENS" };
    UpdatePanel panel;
    bool keyLit = false;
    juce::String lastLine;
    std::optional<paragon::updates::Answer> lastAnswer;
    std::unique_ptr<paragon::updates::Job<paragon::updates::Answer>> checkJob;
    std::unique_ptr<paragon::updates::Job<Downloaded>> downloadJob;
    std::shared_ptr<std::atomic<double>> downloadProgress;
    std::shared_ptr<bool> alive = std::make_shared<bool> (true);   // (for calls queued on the message thread)
};
