#include "ui/UpdatePanel.h"

#include "ui/DockPanels.h"
#include "ui/ParagonLookAndFeel.h"
#include "ui/ProgressBox.h"

namespace updates = paragon::updates;

//==============================================================================
namespace pluginUpdates
{
    updates::UpdateSource source()
    {
        updates::UpdateSource s;
        s.repository = "ARYEZ/Paragon-PR7-O";
        s.product = "Paragon PR7-O";
        s.currentVersion = JucePlugin_VersionString;
        s.windowsAsset = "-Windows-VST3.zip";   // (ParagonPR7-O-v0.20.0-Windows-VST3.zip, as CI names them)
        s.linuxAsset = "-Linux-VST3.zip";
        s.macAsset = {};                        // (no macOS build for now)
        s.userAgent = "Paragon-PR7-O updater";
        s.downloadFolder = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                               .getChildFile ("Paragon").getChildFile ("Paragon PR7-O").getChildFile ("Updates");
        return s;   // (notesEndAt stays "## Installing": CI adds .github/release-install.md under every release's notes)
    }

    juce::File bundleOf (const juce::File& module)
    {
        for (auto folder = module.getParentDirectory(); folder != folder.getParentDirectory(); folder = folder.getParentDirectory())
            if (folder.hasFileExtension ("vst3"))
                return folder;
        return {};
    }

    juce::File loadedBundle()
    {
        return bundleOf (juce::File::getSpecialLocation (juce::File::currentExecutableFile));
    }

    juce::String hostName()
    {
        const juce::String described (juce::PluginHostType().getHostDescription());
        if (described.isNotEmpty() && described != "Unknown")
            return described;
        const auto program = juce::File::getSpecialLocation (juce::File::hostApplicationPath).getFileNameWithoutExtension();
        return program.isNotEmpty() ? program : juce::String ("your DAW");
    }

    updates::HelperPlan installPlan (const juce::File& newBundle, const juce::File& loaded, int pid, const juce::File& downloadFolder)
    {
        updates::HelperPlan plan;
        plan.copies.push_back ({ newBundle, loaded });   // (a folder: its contents into the loaded bundle, file by file)
        plan.waitForPid = pid;
        plan.waitSeconds = helperWaitSeconds;
        plan.log = downloadFolder.getChildFile ("update log.txt");
        return plan;   // (thenStart none: a plug-in can't start its DAW again)
    }
}

//==============================================================================
namespace
{
    juce::String sizeText (juce::int64 bytes)
    {
        return juce::String ((double) bytes / (1024.0 * 1024.0), 1) + " MB";
    }

    void styleKey (juce::TextButton& b, bool primary)
    {
        b.setColour (juce::TextButton::buttonColourId, primary ? ParagonColours::accentDim.withAlpha (0.6f) : juce::Colour (0xff151217));
        b.setColour (juce::TextButton::textColourOffId, primary ? ParagonColours::accent : ParagonColours::text);
        b.setWantsKeyboardFocus (false);
    }
}

UpdatePanel::UpdatePanel()
{
    notes.setMultiLine (true, true);
    notes.setReadOnly (true);
    notes.setScrollbarsShown (true);
    notes.setCaretVisible (false);
    notes.setFont (juce::FontOptions (14.0f));
    notes.setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff0d0a0e));
    notes.setColour (juce::TextEditor::textColourId, ParagonColours::text);
    notes.setColour (juce::TextEditor::outlineColourId, ParagonColours::panelEdge);
    notes.setColour (juce::TextEditor::focusedOutlineColourId, ParagonColours::panelEdge);
    notes.setIndents (12, 10);
    addAndMakeVisible (notes);
    for (auto* b : { &updateNow, &downloadOnly, &later, &checkAgain, &cancel, &close, &openFolder })
    {
        styleKey (*b, b == &updateNow);
        addAndMakeVisible (*b);
    }
    updateNow.getProperties().set (ParagonLookAndFeel::litProperty, true);   // (the main choice, lit as the key that opened it)
    updateNow.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    updateNow.setTooltip ("Downloads the new version and unpacks it; it replaces this one when you close your DAW");
    downloadOnly.setTooltip ("Downloads the zip into Documents/Paragon/Paragon PR7-O/Updates and shows it: you install it yourself");
    later.setTooltip ("Nothing now; the key stays lit until you update");
    cancel.setTooltip ("Stops the download (the part downloaded is deleted)");
    updateNow.onClick = [this] { if (onUpdate) onUpdate(); };
    downloadOnly.onClick = [this] { if (onDownloadOnly) onDownloadOnly(); };
    later.onClick = [this] { if (onLater) onLater(); };
    checkAgain.onClick = [this] { if (onCheckAgain) onCheckAgain(); };
    cancel.onClick = [this] { if (onCancel) onCancel(); };
    close.onClick = [this] { if (onClose) onClose(); };
    openFolder.onClick = [this] { if (onOpenFolder) onOpenFolder(); };
    refreshKeys();
}

void UpdatePanel::showChecking()
{
    state = State::checking;
    title = "CHECKING FOR UPDATES...";
    subtitle = "ASKING GITHUB FOR PR7-O'S RELEASES";
    status.clear();
    notes.clear();
    refreshKeys();
}

void UpdatePanel::showAnswer (const updates::Answer& answer, const juce::String& currentVersion, const juce::String& notesEndAt)
{
    if (! answer.reached)
    {
        showFailed (answer.error);
        return;
    }
    status.clear();
    hasAsset = answer.asset.has_value();
    if (! answer.newer)
    {
        state = State::upToDate;
        title = "UP TO DATE: " + currentVersion;
        subtitle = "THE NEWEST RELEASE IS " + answer.newest + ". NOTHING TO DO.";
        notes.clear();
    }
    else
    {
        state = State::ready;
        title = answer.newest + " IS READY";
        subtitle = "YOU HAVE " + currentVersion + ". " + juce::String ((int) answer.since.size())
                 + (answer.since.size() == 1 ? " NEW VERSION" : " NEW VERSIONS") + ", NEWEST FIRST"
                 + (hasAsset ? " (THE ZIP: " + sizeText (answer.asset->size) + ")" : juce::String());
        notes.setText (answer.notesText (notesEndAt), false);
        notes.moveCaretToTop (false);
        if (! hasAsset)
            status = answer.noAsset.toUpperCase();
    }
    refreshKeys();
}

void UpdatePanel::showFailed (const juce::String& why)
{
    state = State::failed;
    title = "COULDN'T CHECK FOR UPDATES";
    subtitle = why.toUpperCase();
    status.clear();
    notes.clear();
    refreshKeys();
}

void UpdatePanel::showDownloading (const juce::String& what, std::function<double()> progressToShow)
{
    state = State::downloading;
    status = what.toUpperCase();
    progress = std::move (progressToShow);
    shownProgress = 0.0;
    refreshKeys();
    startTimerHz (15);
}

void UpdatePanel::showDownloaded (const juce::File& zip)
{
    state = State::downloaded;
    title = "DOWNLOADED";
    subtitle = "UNZIP IT AND COPY THE PARAGON PR7-O.VST3 FOLDER INTO YOUR VST3 FOLDER WITH YOUR DAW CLOSED.";
    status = zip.getFullPathName();
    refreshKeys();
}

void UpdatePanel::showWaiting (const juce::String& version, const juce::String& host)
{
    state = State::waiting;
    title = "THE UPDATE INSTALLS WHEN YOU CLOSE " + host.toUpperCase();
    subtitle = version + " IS DOWNLOADED AND UNPACKED. KEEP PLAYING: WHEN " + host.toUpperCase()
             + " CLOSES, THE NEW PR7-O REPLACES THIS ONE. OPEN IT AGAIN TO PLAY " + version + "."
            #if JUCE_WINDOWS
             + " A SMALL BLACK WINDOW WAITS FOR IT: LEAVE IT OPEN."
            #endif
             ;
    status.clear();
    notes.clear();
    refreshKeys();
}

void UpdatePanel::showNotWritable (const juce::String& version, const juce::File& loaded, const juce::File& unpacked)
{
    state = State::notWritable;
    title = "COPY " + version + " BY HAND";
    subtitle = (loaded == juce::File() ? juce::String ("PR7-O COULDN'T FIND ITS OWN FOLDER")
                                       : "PR7-O CAN'T WRITE TO " + loaded.getParentDirectory().getFullPathName().toUpperCase()
                                             + " (IT NEEDS ADMINISTRATOR RIGHTS)")
             + ". CLOSE YOUR DAW, THEN COPY THE PARAGON PR7-O.VST3 FOLDER FROM THE FOLDER THAT JUST OPENED"
             + (loaded == juce::File() ? juce::String (" INTO YOUR VST3 FOLDER.") : " INTO THAT ONE, REPLACING THE OLD ONE.");
    status = unpacked.getFullPathName();
    notes.clear();
    refreshKeys();
}

void UpdatePanel::showInstalled (const juce::String& version)
{
    state = State::installed;
    title = "UPDATED TO " + version;
    subtitle = "THE NEW VERSION IS PLAYING. YOUR PRESETS AND SETTINGS ARE AS THEY WERE.";
    status.clear();
    notes.clear();
    refreshKeys();
}

void UpdatePanel::showNotInstalled (const juce::String& version, const juce::String& why)
{
    state = State::notInstalled;
    title = "THE UPDATE TO " + version + " DIDN'T FINISH";
    subtitle = why.toUpperCase();
    status.clear();
    notes.clear();
    refreshKeys();
}

void UpdatePanel::backToReady (const juce::String& text)
{
    state = State::ready;
    status = text;
    refreshKeys();
}

void UpdatePanel::setStatus (const juce::String& text)
{
    status = text;
    repaint();
}

void UpdatePanel::timerCallback()
{
    if (state != State::downloading || progress == nullptr)
    {
        stopTimer();
        return;
    }
    shownProgress = progress();
    repaint (barArea.expanded (2));
}

void UpdatePanel::refreshKeys()
{
    if (state != State::downloading)
    {
        stopTimer();
        progress = nullptr;
    }
    const auto ready = state == State::ready;
    updateNow.setVisible (ready);
    downloadOnly.setVisible (ready);
    later.setVisible (ready);
    updateNow.setEnabled (hasAsset);
    downloadOnly.setEnabled (hasAsset);
    cancel.setVisible (state == State::downloading);
    checkAgain.setVisible (state == State::upToDate || state == State::failed || state == State::notInstalled);
    openFolder.setVisible (state == State::downloaded || state == State::notWritable || state == State::notInstalled);
    close.setVisible (! ready && state != State::downloading && state != State::idle);
    notes.setVisible (ready || state == State::downloading);
    resized();
    repaint();
}

void UpdatePanel::paint (juce::Graphics& g)
{
    DockStyle::drawPanel (g, getLocalBounds().toFloat());
    const auto lit = state == State::ready || state == State::downloading || state == State::installed || state == State::waiting;
    juce::Font titleFont (juce::FontOptions (26.0f, juce::Font::bold));
    g.setFont (titleFont);
    ParagonColours::drawText (g, title, titleArea.toFloat(), juce::Justification::centredLeft,
                              lit ? ParagonColours::accent : ParagonColours::text, 1, 0.6f);
    g.setColour (ParagonColours::textDim);
    g.setFont (juce::FontOptions (13.5f, juce::Font::bold));
    g.drawFittedText (subtitle, subtitleArea, juce::Justification::topLeft, 3, 1.0f);
    if (state == State::downloading)
        ProgressBox::paintBar (g, barArea.toFloat(), juce::jmax (0.0, shownProgress));
    if (status.isNotEmpty())
    {
        g.setColour (ParagonColours::text);
        g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
        g.drawFittedText (status, statusArea, juce::Justification::centredLeft, 2, 0.8f);
    }
}

void UpdatePanel::resized()
{
    auto area = getLocalBounds().reduced (24, 18);
    titleArea = area.removeFromTop (38);
    subtitleArea = area.removeFromTop (52);
    area.removeFromTop (6);
    statusArea = area.removeFromBottom (34);
    area.removeFromBottom (6);
    auto keys = area.removeFromBottom (34);
    const auto place = [&keys] (juce::Component& c, int width)
    {
        c.setBounds (keys.removeFromLeft (width));
        keys.removeFromLeft (10);
    };
    barArea = {};
    if (state == State::ready)
    {
        place (updateNow, 170);
        place (downloadOnly, 170);
        place (later, 110);
    }
    else if (state == State::downloading)
    {
        barArea = keys.removeFromLeft (juce::jmin (480, keys.getWidth() - 130)).withSizeKeepingCentre (juce::jmin (480, keys.getWidth() - 130), 16);
        keys.removeFromLeft (14);
        place (cancel, 110);
    }
    else
    {
        if (checkAgain.isVisible())
            place (checkAgain, 150);
        if (openFolder.isVisible())
            place (openFolder, 150);
        place (close, 110);
    }
    area.removeFromBottom (12);
    notes.setBounds (area);
}

//==============================================================================
namespace
{
    juce::PropertiesFile::Options settingsOptions()
    {
        juce::PropertiesFile::Options options;   // (Finish.cpp's file: the same name, folder and suffix)
        options.applicationName = "Paragon PR7-O";
        options.folderName = "Paragon";
        options.filenameSuffix = "settings";
        options.osxLibrarySubFolder = "Application Support";
        return options;
    }

    constexpr auto autoKey = "updateCheckAuto", lastKey = "updateCheckLast", installedKey = "updateJustInstalled",
                   pidKey = "updateWaitingPid";
}

Updater::Updater (bool runningInHost)
    : inHost (runningInHost)
{
    startHelper = [] (const updates::HelperPlan& plan, const juce::File& folder, juce::String& error)
                  { return updates::startHelper (plan, folder, error); };
    openFolder = [] (const juce::File& f) { f.startAsProcess(); };
    currentVersion = JucePlugin_VersionString;
    styleKey (checkKey, false);
    checkKey.onClick = [this]
    {
        if (keyLit && lastAnswer.has_value() && lastAnswer->newer)
            showAnswer (*lastAnswer, false);
        else
            check (false);
    };
    autoToggle.setColour (juce::ToggleButton::textColourId, ParagonColours::text);
    autoToggle.setTooltip ("When PR7-O's window opens, ask GitHub (at most once a day) whether a newer version is out. "
                           "It only lights the key; nothing is downloaded without you.");
    autoToggle.onClick = [this] { setAutoUpdates (autoToggle.getToggleState()); };
    refreshAutoToggle();

    panel.setVisible (false);
    panel.onLater = [this] { hidePanel(); };
    panel.onClose = [this] { hidePanel(); };
    panel.onCheckAgain = [this] { check (false); };
    panel.onDownloadOnly = [this] { download (false); };
    panel.onUpdate = [this] { download (true); };
    panel.onCancel = [this]
    {
        if (downloadJob != nullptr)
            downloadJob->cancel();   // (its answer then never comes: finished here)
        downloadFinished ({ {}, {}, "Cancelled" }, false, {});
    };
    refreshKey();
}

Updater::~Updater()
{
    *alive = false;
}

std::unique_ptr<juce::PropertiesFile> Updater::openSettings() const
{
    if (settingsFile != juce::File())
        return std::make_unique<juce::PropertiesFile> (settingsFile, juce::PropertiesFile::Options());
    if (! inHost)
        return nullptr;
    return std::make_unique<juce::PropertiesFile> (settingsOptions());
}

updates::UpdateSource Updater::sourceNow() const
{
    auto s = pluginUpdates::source();
    s.currentVersion = currentVersion;
    return s;
}

bool Updater::getAutoUpdates() const
{
    if (auto settings = openSettings())
        return settings->getBoolValue (autoKey, true);
    return autoToggle.getToggleState();
}

void Updater::setAutoUpdates (bool on)
{
    if (auto settings = openSettings())
    {
        settings->setValue (autoKey, on);
        settings->saveIfNeeded();
    }
    autoToggle.setToggleState (on, juce::dontSendNotification);
}

void Updater::refreshAutoToggle()
{
    auto settings = openSettings();
    autoToggle.setToggleState (settings == nullptr || settings->getBoolValue (autoKey, true), juce::dontSendNotification);
}

bool Updater::checkIfDue()
{
    // Only in a DAW with the settings file (never in tests or snapshots), when allowed, once a day.
    auto settings = openSettings();
    if (! inHost || settings == nullptr || ! settings->getBoolValue (autoKey, true) || checkJob != nullptr || downloadJob != nullptr)
        return false;
    const auto now = juce::Time::currentTimeMillis();
    const auto last = (juce::int64) settings->getValue (lastKey, "0").getLargeIntValue();
    if (last > 0 && now - last < 24LL * 60 * 60 * 1000 && now >= last)
        return false;
    check (true);
    return true;
}

void Updater::check (bool quiet)
{
    if (downloadJob != nullptr)
        return;
    if (auto settings = openSettings())
    {
        settings->setValue (lastKey, juce::String (juce::Time::currentTimeMillis()));
        settings->saveIfNeeded();
    }
    if (! quiet)
    {
        panel.showChecking();
        showPanel();
    }
    checkJob.reset();
    const auto source = sourceNow();
    checkJob = std::make_unique<updates::Job<updates::Answer>> (
        [source] (const std::atomic<bool>& cancelled) { return updates::checkReleases (source, &cancelled); },
        [this, quiet] (updates::Answer answer)
        {
            // (the job is done: dropped later, not inside its own call)
            juce::MessageManager::callAsync ([this, weak = std::weak_ptr<bool> (alive)] { if (auto a = weak.lock(); a && *a) checkJob.reset(); });
            showAnswer (answer, quiet);
        });
}

void Updater::showAnswer (const updates::Answer& answer, bool quiet)
{
    if (answer.reached)
        lastAnswer = answer;
    keyLit = answer.reached && answer.newer;
    lastLine = ! answer.reached ? juce::String ("COULDN'T REACH GITHUB")
             : answer.newer     ? answer.newest + " IS OUT (YOU HAVE " + currentVersion + ")"
                                : "UP TO DATE (" + currentVersion + ")";
    refreshKey();
    if (quiet)
    {
        if (! answer.reached)
            lastLine.clear();   // (a quiet check that couldn't reach GitHub says nothing)
        changed();
        return;   // (a quiet check only lights the key)
    }
    panel.showAnswer (answer, currentVersion, sourceNow().notesEndAt);
    showPanel();
}

void Updater::showPanel()
{
    panel.setVisible (true);
    panel.toFront (false);
    changed();
}

void Updater::hidePanel()
{
    if (downloadJob != nullptr)
        return;   // (CANCEL first)
    panel.setVisible (false);
    changed();
}

void Updater::refreshKey()
{
    checkKey.setButtonText (keyLit ? "UPDATE READY" : "CHECK FOR UPDATES");
    styleKey (checkKey, false);
    if (keyLit)
        checkKey.getProperties().set (ParagonLookAndFeel::litProperty, true);
    else
        checkKey.getProperties().remove (ParagonLookAndFeel::litProperty);
    checkKey.setColour (juce::TextButton::textColourOffId, keyLit ? juce::Colours::white : ParagonColours::text);
    checkKey.setTooltip (keyLit && lastAnswer.has_value() ? lastAnswer->newest + " is out: click to see what's new and update"
                                                          : "Asks GitHub whether a newer Paragon PR7-O is out, and shows what's new in it");
    checkKey.repaint();
}

void Updater::download (bool install)
{
    if (! lastAnswer.has_value() || ! lastAnswer->asset.has_value() || downloadJob != nullptr)
        return;
    const auto source = sourceNow();
    const auto asset = *lastAnswer->asset;
    const auto version = lastAnswer->newest;
    downloadProgress = std::make_shared<std::atomic<double>> (0.0);
    auto progress = downloadProgress;
    panel.showDownloading ("DOWNLOADING " + asset.name + " (" + sizeText (asset.size) + ")",
                           [progress] { return progress->load(); });
    downloadJob = std::make_unique<updates::Job<Downloaded>> (
        [source, asset, version, install, progress] (const std::atomic<bool>& cancelled)
        {
            Downloaded result;
            result.zip = updates::downloadAsset (asset, source.downloadFolder, source, result.error, &cancelled,
                                                 [progress] (double p) { progress->store (p); });
            if (result.error.isEmpty() && install && ! cancelled)
            {
                const auto into = source.downloadFolder.getChildFile (version);
                if (updates::extractZip (result.zip, into, result.error))
                    result.unpacked = into;
            }
            return result;
        },
        [this, install, version] (Downloaded result) { downloadFinished (result, install, version); });
    changed();
}

void Updater::downloadFinished (const Downloaded& result, bool install, const juce::String& version)
{
    if (downloadJob != nullptr)
    {
        // (dropped later: this may be inside the job's own call; a cancelled job waits for its thread there)
        auto* job = downloadJob.release();
        juce::MessageManager::callAsync ([job] { delete job; });
    }
    if (result.error.isNotEmpty())
    {
        panel.backToReady (result.error == "Cancelled" ? juce::String ("CANCELLED. NOTHING WAS CHANGED.")
                                                       : "THE DOWNLOAD DIDN'T FINISH: " + result.error.toUpperCase() + ". NOTHING WAS CHANGED.");
        changed();
        return;
    }
    if (! install)
    {
        panel.showDownloaded (result.zip);
        panel.onOpenFolder = [this, zip = result.zip] { openFolder (zip.getParentDirectory()); };
        openFolder (result.zip.getParentDirectory());
        changed();
        return;
    }
    this->install (result.unpacked, version);
}

void Updater::install (const juce::File& unpacked, const juce::String& version)
{
    const auto newBundle = unpacked.getChildFile (pluginUpdates::bundleName);
    if (! newBundle.isDirectory())
    {
        panel.backToReady ("THE ZIP HAS NO " + pluginUpdates::bundleName.toUpperCase() + " FOLDER: NOTHING WAS CHANGED.");
        changed();
        return;
    }
    const auto loaded = loadedBundleForTests != juce::File() ? loadedBundleForTests : pluginUpdates::loadedBundle();
    if (loaded == juce::File() || ! updates::canWriteTo (loaded))
    {
        // (C:\Program Files\Common Files\VST3 without administrator rights: the owner copies it, the folder shown)
        panel.showNotWritable (version, loaded, unpacked);
        panel.onOpenFolder = [this, unpacked] { openFolder (unpacked); };
        openFolder (unpacked);
        changed();
        return;
    }
    const auto source = sourceNow();
    const auto pid = updates::currentProcessId();   // (the DAW's: the plug-in runs inside it)
    juce::String error;
    if (! startHelper (pluginUpdates::installPlan (newBundle, loaded, pid, source.downloadFolder), source.downloadFolder, error))
    {
        panel.showNotWritable (version, loaded, unpacked);
        panel.setStatus ("COULDN'T START THE HELPER: " + error.toUpperCase());
        panel.onOpenFolder = [this, unpacked] { openFolder (unpacked); };
        openFolder (unpacked);
        changed();
        return;
    }
    if (auto settings = openSettings())
    {
        settings->setValue (installedKey, version);
        settings->setValue (pidKey, pid);
        settings->saveIfNeeded();
    }
    keyLit = false;
    lastLine = version + " INSTALLS WHEN YOU CLOSE " + pluginUpdates::hostName().toUpperCase();
    refreshKey();
    panel.showWaiting (version, pluginUpdates::hostName());
    showPanel();
}

bool Updater::showJustInstalled()
{
    auto settings = openSettings();
    if (settings == nullptr)
        return false;
    const auto version = settings->getValue (installedKey);
    if (version.isEmpty())
        return false;
    if (updates::compareVersions (currentVersion, version) >= 0)
    {
        settings->removeValue (installedKey);
        settings->removeValue (pidKey);
        settings->saveIfNeeded();
        panel.showInstalled (currentVersion);
        showPanel();
        return true;
    }
    if (settings->getIntValue (pidKey) == updates::currentProcessId())
        return false;   // (the same DAW is still open: the helper is still waiting for it)
    settings->removeValue (installedKey);
    settings->removeValue (pidKey);
    settings->saveIfNeeded();
    const auto log = sourceNow().downloadFolder.getChildFile ("update log.txt");
    panel.showNotInstalled (version, "This is still " + currentVersion + ". What happened is in " + log.getFullPathName());
    panel.onOpenFolder = [this, log] { openFolder (log.getParentDirectory()); };
    showPanel();
    return true;
}
