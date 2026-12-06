# Changelog

## 0.26.0

**STRUM KEYS: move the strum keys out of an instrument's way** (you, after the mock-up: "Build it and release it").

- **Why:** the MDM Acoustic Guitar puts its eight articulation keys on the white keys A0 to A1 (MIDI 21-33), and five of
  them (Harmonics Finger and Pick, Palm Mute Finger and Pick, Sustain Finger) sat exactly on STRUM's keys. With STRUM on
  those keys strummed, so those articulations couldn't be chosen from the keyboard.
- **STRUM KEYS** (on the STRUM tab, under STRUM ON / STRUM MODE) moves all five strum keys together: **Standard** (MIDI
  24-31, as before), **Octave Down** (12-19), **2 Octaves Down** (0-7) or **Top** (96-103, above most instruments). With
  the MDM guitar, Octave Down leaves all eight of its articulations playable while you strum, and MUTED strums still use
  its own palm-mute recordings.
- The STRUM tab's keyboard now shows the instrument's **articulation keys** (in red, bracketed), widens to show the strum
  keys wherever they are, and its warning says what clashes: "THE INSTRUMENT'S ARTICULATION KEYS ARE ON THE STRUM KEYS:
  MOVE THEM WITH STRUM KEYS".
- Saved with presets and projects; everything made before opens on **Standard**, so nothing you have changes.
- Checked on the MDM Acoustic Guitar v1.0 F itself: all 8 articulations and 984 recordings load with nothing missing or
  unread.

## 0.25.3

- **The header shows the PR7-O mark alone**, at the left where the word PARAGON was: PARAGON is off every family app's header (the owner's choice). The plug-in's name (how DAWs find it) and the pedal's badge are unchanged.

## 0.25.2

- **CHECK FOR UPDATES works when GitHub is asked too often.** GitHub answers its update address only 60 times an hour per internet connection, and every Paragon app and plug-in on the computer (and PR7-U, which asks for all of them at once) counts against the same 60, so the check stopped at "GitHub answered 403 (asked too often)". When GitHub's API says no, the newest release is now read from GitHub's web pages instead (its page, its files list, and every newer version's notes from its CHANGELOG.md), which that limit doesn't cover (`Updates.cpp`, the family's copy).

## 0.25.1

**The guitar picture fixed and renamed** (you: "The neck on the acoustic guitar seems too long. Also it should be named
Acoustic Guitar").

- **A real guitar's proportions:** the neck was drawn nearly as long as the body; on a steel-string acoustic the neck
  up to the body is only about 0.7 of the body's length. The bridge also moved to where a real guitar's string length
  puts it (it sat too near the tail, stretching the strings further).
- **Named ACOUSTIC GUITAR** on the picture and on the screen (it said SOLO GUITAR).
- Because the picture now says acoustic, a file named "electric" shows the KEYS & HARP picture instead.

## 0.25.0

**STRUM, for guitars and anything with strings** (your brief "PR7-O_STRUM_brief.txt", then "Build it, use your
suggestions for 1, 2 and lets make the solo guitar artwork").

- **What it does:** a sampler normally starts every note of a chord on the same instant, like a keyboard. With STRUM on,
  you hold the chord with one hand and hit a strum key with the other: the notes sound one string after another, from
  the lowest up (DOWN) or the highest down (UP), the way a pick crosses the strings.
- **The strum keys** sit under any guitar's range: **DOWN** C1 (MIDI 24), **UP** D1 (26), **MUTED DOWN** E1 (28),
  **MUTED UP** F1 (29), **CHOKE** G1 (31). With PR7-O's default note names (middle C = C3) they show as C0 to G0. They
  never reach the instrument, and the instrument's own keyswitches still work while you strum.
- **The new STRUM tab** on the front panel (next to REGIONS): STRUM ON, STRUM MODE, a keyboard showing the strum keys
  and where the loaded instrument plays (with a warning if the two overlap), and the last strum drawn string by string.
  - **SPEED** (5-40 ms between strings), set by the **knob**, the **strum key's velocity** (harder = quicker: the
    default), or a **controller** (CC 21 by default).
  - **SPREAD** (0-10 ms of random timing, so no two strums are identical), **LAST STRINGS** (the last string up to
    12 dB softer, as a real strum fades across the strings), **STRINGS** (6 or 7).
  - **STRUM MODE** on: the held keys only choose the chord and make no sound until you strum. Off: they play as usual
    and the strum keys add strums on top.
- **Like a real guitar:** a string struck again stops its old note in 8 ms as the new one starts; MUTED strums are short
  (played on the instrument's muted articulation when it has one named mute / palm / dead, otherwise each note dies
  after about 70 ms); CHOKE stops everything within 10 ms; letting go of the chord lets the strings ring out with their
  usual release. Strums land on the exact sample, also across buffer edges. LEGATO is off while STRUM is on.
- **Off by default.** Old projects and presets open exactly as before, with STRUM off.
- **Guitars** in your libraries are now filed under KEYS & HARP (with bass guitar, mandolin, banjo and ukulele), and a
  single guitar shows a new **SOLO GUITAR** picture in the same grid and circuits style: a steel-string lying across,
  its neck rising to the right, a gold pick at the end of a strum.
- **Also in this release:** a test that "OPEN WITH THIS IN EVERY NEW PR7-O" really opens new copies with the preset you
  chose.

## 0.24.0

**Nine more solo instrument pictures** (you: "Aree there any other solo instruments", then "Build it and improve the
bass and cello").

- **SOLO VIOLA, SOLO CELLO, SOLO BASS, SOLO TRUMPET, SOLO HORN, SOLO TROMBONE, SOLO FLUTE, SOLO OBOE and SOLO CLARINET**
  join SOLO VIOLIN, in the same style: one instrument on the neon grid with gold circuits inside, its open strings or
  range in the corner, and the screen saying which it is.
  - **Strings** are crossed by their bow. The cello now has its broader body, and the double bass its sloping shoulders,
    so the three look like different instruments.
  - **Brass** send gold sound waves out of the bell.
  - **Woodwinds** are tilted the way they're played.
- **Which files show them:** a file named as that solo instrument (Sonatina's "Cello Solo ...", VPO's "cello-SOLO-...",
  VSCO's solo violin). And because wind players play one to a part, a single trumpet, horn, trombone, flute, oboe or
  clarinet file shows its solo picture too, such as VSCO's TrumpetSus or FluteSusVib, which used to show BRASS or
  WOODWINDS.
- **Unchanged:** ensembles ("Trumpets Sustain", VPO's "-SEC" files), sections and organ stops keep their group's
  picture, as do the solo instruments without a picture yet (bass trombone, tuba, piccolo, alto flute, English horn,
  bass clarinet, bassoon, contrabassoon).

## 0.23.0

**New artwork for every instrument group, and a solo violin picture** (you: "more cyberpunk or tron inspired", "in the
same style now so they all match", "Build it all"; then "specific artwork for solo instruments like the lewis Pyle
violin").

- **All seven group pictures redrawn in one "Grid + Lasers" style.** Each group's instruments stand on a neon Tron
  floor, reflected in it, with laser beams rising out of them and running into the floor as light trails, and bright
  gold circuits inside each body. Every name is now in the same lettering.
  - **STRINGS:** violin, viola, cello and bass at their real sizes.
  - **BRASS:** trumpet, horn, trombone, tuba.
  - **WOODWINDS:** flute, oboe, clarinet, bassoon.
  - **PERCUSSION:** snare, timpani, gong, bass drum.
  - **KEYS & HARP:** glockenspiel, celesta, grand piano, harp.
  - **CHOIR:** five singers before a gothic arch.
  - **FX & HITS:** a lightning strike between two speakers.
- **SOLO VIOLIN has its own picture.** Load a single solo violin, such as DS01 "Solo Violin" (the Pyle violin), VSCO's
  solo violin or VPO's: the front panel shows one violin with its bow on the grid, its open strings in the corner,
  instead of the whole STRINGS section, and the screen reads SOLO VIOLIN. Sections, violin ensembles and every other
  instrument keep their group's picture.

## 0.22.0

**A solo violin: DS01 "Solo Violin", Decent Samples' Lewis E. Pyle Violin** (you: "add it to the pro-7 as the solo
violin instrument", then "build option 1").

- **New bank DECENT SAMPLES on PRESETS, with DS01 "Solo Violin"**: Lewis E. Pyle's violin (Pennsylvania, about 1895),
  recorded by Decent Samples. LEGATO on so a line joins, AUTO SUSTAIN holds notes past their recordings, and THE STAGE
  seats it in the leader's chair (front left) in a Concert Hall, at LEVEL +4 dB.
- **It plays your own copy.** The violin is free from decentsamples.com, but its licence doesn't allow sharing the
  samples, so PR7-O never downloads it: its GET button, **GET PYLE VIOLIN (ITS PAGE)**, opens the maker's page in your
  browser instead. Once you have it, add the folder that holds `Lewis E Pyle Violin (Lite) [SFZ]` (or that folder
  itself) in LOAD with ADD FOLDER..., or put it in PR7-O's Libraries folder.
- **Library folders are searched one level deeper.** A folder you add in LOAD can now hold a library's own folder, for
  every library's presets (VSCO, Sonatina, VPO too).
- Fixed: adding a folder in LOAD left a GET button showing for a library that folder held.

## 0.21.1

**A dot on the SETTINGS tab when an update is waiting** (you: "Add the dot").

- The daily check (CHECK FOR UPDATES, once a day when PR7-O's window opens) lights its key on the SETTINGS page, which
  you'd only see if you went there. Now a small neon dot also shows on the **SETTINGS tab** at the top of the window,
  on every page, while a newer version is waiting.
- It goes away once you open SETTINGS (the lit UPDATE READY key is then in front of you), and comes back only if a
  later check finds an even newer version. It never downloads anything by itself.

## 0.21.0

**PR7-O opens like PR7-K now** (you: "set the obsidian finish ... as the default for the faceplate ... set hide
keyboard as default and can it open at the exact same default size as the PR7-K").

- **Black faceplate by default.** PR7-O starts in Pearl Black, the finish PR7-K starts in. (No PR7 has a finish
  called "obsidian": PR7-K's black is the one meant.)
- **The keyboard is hidden when the window opens.** SHOW KEYBOARD (under OUTPUT) brings it back.
- **The window opens at PR7-K's size and keeps PR7-K's shape**: up to 1824 x 1026, about 1706 x 959 on a 1080p screen,
  always 16:9. Before, PR7-O opened at the same width but got shorter with the keyboard hidden. Now the window stays
  the same size either way: with the keyboard hidden, the pages and the OUTPUT meter are taller and fill its place;
  SHOW KEYBOARD makes room for it without resizing the window.

## 0.20.0

**CHECK FOR UPDATES** on the SETTINGS page (you asked for it in every PR7 plug-in, as the studio got it in PR7-S
0.296.0-0.299.1). The work is the studio's own code, copied unchanged; only what's PR7-O's differs.

- **CHECK FOR UPDATES** asks GitHub for PR7-O's releases. It says UP TO DATE, or "0.x.y IS READY" with the notes of
  every newer version, newest first, and three choices: **UPDATE**, **DOWNLOAD ONLY**, **LATER**.
- **A quiet check** when PR7-O's window opens, once a day at most (CHECK ONCE A DAY WHEN THE WINDOW OPENS turns it
  off). It only lights the key: UPDATE READY. Nothing is downloaded without you.
- **The download** goes into Documents/Paragon/Paragon PR7-O/Updates, with a progress bar and CANCEL. A failed,
  short or cancelled download is deleted and nothing changes.
- **UPDATE**: a plug-in can't replace itself while your DAW has it loaded (Windows locks the file), so PR7-O unpacks
  the zip and starts a small helper that waits for your DAW to close, then copies the new Paragon PR7-O.vst3 over
  this one. The page says "THE UPDATE INSTALLS WHEN YOU CLOSE <your DAW>". On Windows a small black window waits for
  it: leave it open. Nothing is restarted: open your DAW again and the next time PR7-O's window opens it says
  "UPDATED TO 0.x.y" once (or, if the copy didn't happen, where the helper's log is).
- **If your VST3 folder can't be written** (C:\Program Files\Common Files\VST3 without administrator rights), it
  says so and opens the unpacked folder, so you can copy Paragon PR7-O.vst3 yourself with your DAW closed.
- Linux builds now use libcurl for HTTPS (JUCE's web streams); Windows uses its own (WinINet).

## 0.19.0

**A new INSTRUMENT page: PR7-K's front panel, with artwork for each instrument group** (you: "mimic what we did with
the synthesizer and use artwork for each of the instrument groups", "completely mimic the faceplate of the pr7k",
"Drop the current instrument pictures entirely"; after the mock-ups: "Build it").

- **The front panel**, laid out as PR7-K's: the PR7 badge (the same in every PR7), a screen with the preset's slot,
  the instrument's group, its name and its notes scrolling (click it for PRESETS), PRESET up / down keys, MOD and
  EXPR wheels (controllers 1 and 11), and the knobs you reach for most: LEVEL, PAN; MIC, ROOM, DECAY (the stage);
  RELEASE, GLIDE.
- **Artwork for each group** under it: STRINGS, BRASS, WOODWINDS, PERCUSSION, KEYS & HARP, CHOIR, FX & HITS, each
  in its own neon lettering and scene (our own designs). It shows the group of whatever is loaded; a section shows the
  group most of its parts are in. STAGE and REGIONS are a click away, as before.
- **SHOW RACK** (above SHOW KEYBOARD) brings back the full rack with every control: LOAD, SECTION, articulations,
  routing, the stage and the ensemble. Nothing was taken away.
- The old instrument drawings (violins, brass, woodwinds with their notes lit) are gone.

## 0.18.0

**Decent Sampler instruments load in PR7-O** (you: "can we load decent sampler instruments in our pr7-0?", then "Go
with DS Orchestra Complete").

- **LOAD, drag and drop, NEW SECTION and the library browser take `.dspreset` files** as well as SFZ. Add a Decent
  Sampler library's folder with ADD FOLDER... and its instruments are listed by section like the others (the library's
  own file numbers hidden, its order kept).
- **They play the way they do in Decent Sampler:** samples, keys, velocity layers, round robins, loops and release
  samples; the instrument's own knob settings as it opens; **dynamics on the mod wheel** where the instrument wires
  them that way; the attack set by how hard you play where it does. Everything PR7-O adds works on them too: sections,
  the stage, the mixer, the ensemble, legato.
- **Left out:** Decent Sampler's own screen (PR7-O shows its own pages) and each instrument's built-in reverb, delay and
  chorus (PR7-O's STAGE and FX do that work).
- **Checked on DS Orchestra Complete (Community Edition)**, a free whole orchestra with orchestra hits, brass hits and
  falls, muted brass, pads, saxophone, many choirs and percussion: all 152 of its mod-wheel instruments load with
  nothing missing. Get it from GitHub (Thiago-Morais/DS-Orchestra-Complete-CE: Code, Download ZIP), unzip it, ADD
  FOLDER. It's loud: a full string-section chord peaks over 0 dBFS with the wheel at the top, where it starts, so take
  LEVEL down for big chords. No GET button for it yet: it has no licence file.
- Not checked here: listening; zipped `.dslibrary` packages (unzip them first); other Decent Sampler libraries that work
  differently (articulation buttons on their own screen).

## 0.17.0

**Virtual Playing Orchestra 3: a third free library, with its own GET button and preset bank** (you: "Add virtual
playing Orchestra 3 to the pr7-o").

- **GET VPO 3** (0.7 GB) in the library (LOAD), beside VSCO 2 CE and Sonatina. VPO is Paul Battersby's free orchestra,
  built from Sonatina, VSCO 2 CE, No Budget Orchestra, the Philharmonia Orchestra's and others' samples: free to use
  and share with credit (SETTINGS' THE SOUNDS credits it), the music you make yours to sell. PR7-O downloads version
  3.2.1.1 from a copy on GitHub.
- **The VIRTUAL PLAYING bank** (VP01-VP10) in PRESETS: five-part strings (sustain, tremolo, staccato, pizzicato on
  keyswitches from C7), pizzicato strings, brass, woodwinds, the woodwinds' relatives (contrabassoon, bass clarinet,
  English horn, alto flute, piccolo), **staccato strings** and **brass stabs** (doubled an octave down) for heavy
  riffs, choir, timpani and harp, each on the stage. VPO's files set the level from the mod wheel themselves (it starts
  half way up); play harder for a quicker attack.
- **What VPO's files use that PR7-O didn't read before** (all 454 load now, nothing missing or skipped):
  - an **EQ on each sample** (up to three bands): VPO cuts and lifts its sources by up to 12 dB so they match;
  - **vibrato** fading in after the note starts;
  - each note a **little different** in level and pitch, as real players are;
  - the mod wheel holding the start back a moment (an accent), and the sustain pedal's own threshold.
- **Fixed: a section lost its files' own controller settings** (since 0.4.0). Every controller started at 0, so
  files whose level follows the mod wheel started far too quiet in a section: VPO's by 17 dB. **Sonatina's sections**
  (its keyswitch files start the wheel at 96) now start where Sonatina meant them to.
- Measured: VPO's string section with its EQ uses 1.8% of one core for a 10-note chord (VSCO's: 1.5%). Not checked
  here: listening, and the download itself (this machine can't reach GitHub's archives).

## 0.16.0

**Articulations switched by a controller or by MIDI channel, not only by keyswitch keys** (you: "Do the articulations",
the plan's stage 4), and a little less work when nothing plays.

- **SWITCH BY**, on the rack's ARTICULATIONS page (SWITCHES):
  - **KEYSWITCHES** (as before): the instrument's switch keys.
  - **CONTROLLER:** a controller's value picks the articulation: 0-127 split evenly between them, in order. The CC
    knob beside it chooses which controller (CC 20 by default, one MIDI leaves unassigned, so nothing else answers to
    it). Under each articulation's name: the value that reaches it ("CC 20 = 26"), for a DAW's articulation map.
  - **MIDI CHANNEL:** a note on channel 1 plays the first articulation, channel 2 the second... so you can play
    sustains and staccatos at the same time from two tracks. In this mode PR7-O listens on every channel.
  - The keyswitch keys always switch too, whichever way is chosen. Saved with presets and projects.
- **The mixer's cost, measured** on VSCO's string section (a 10-note chord, 4 players, on the mod wheel): 5.6% of one
  core (0.14.0, before the mixer: 5.3%, the same within the noise), with STAGE 4.7% (5.2%), with both octave
  doublings 9.2% (10.0%); an EQ and a compressor on all five strips adds about 3%. With nothing playing it had gone
  from 0.1% to 0.4% (every part's buffer cleared each block, used or not): now only the parts in use are cleared.
- Not checked here: an articulation map in a DAW (Cubase's expression maps, Reaper's...) sending these values.

## 0.15.0

**THE MIXER: a strip for every part, in the rack's style, on its own tab** (you, on the mock-up: "OMG that Tron style
mixer looks amazing!!! Build it in that style and give it its own mixer tab").

- **A MIXER tab** between INSTRUMENT and FX. Each part of the instrument gets a strip (a section's VIOLINS, VIOLAS,
  CELLOS, BASSES...; a single instrument one strip), then the **SECTION** strip for the whole instrument. Each strip is
  one of the rack's units standing up: pearl black, LED screens, the rack's knobs and neon keys.
- **Each strip, top to bottom:**
  - its name and keys;
  - **EFFECTS:** four slots. Click an empty one for the list (EQ, compressor, gate, transient, drive, lo-fi, mod,
    saturation: PR7-D's mixer effects); click a loaded one to edit it; the key beside it switches it on or off, its
    settings kept. The editor opens over the strips with a knob for each setting, OUTPUT, ON, CHANGE, REMOVE, CLOSE.
  - **SENDS AND PAN:** DELAY and REVERB (copies into the FX page's DELAY and REVERB, after the fader, while that
    effect is on) and PAN;
  - **LEVEL:** the fader (-60 dB, off, to +12 dB; double-click: 0 dB; Shift: finely) beside its meter;
  - **MUTE, SOLO, PHASE** (a soloed part mutes the others; the section strip has no solo);
  - **OUTPUT:** where it goes (the parts into the STAGE when it's on, else straight to the section; the section into
    the FX page, or its insert bus).
- **Where it sits in the sound:** each part through its strip, then the STAGE (so it seats what the strip gives it),
  then the SECTION strip, then the FX page as before. Every move is smoothed over 20 ms, so nothing clicks, and a strip
  left as it starts changes nothing (checked sample for sample).
- **Saved** with your projects and presets, by part name (as the stage's seats), and **undo** takes changes back.
- **Fixed:** moving a part's seat on the STAGE alone made no undo step (since 0.8.0); it does now.
- Not checked here: how the effects sound on real parts by ear.

## 0.14.0

**The articulations move onto the rack, and the stage gets the whole page** (you: "the keyswitch box ... can become a
2nd page in the rack unit since we don't need to see that at all times ... stretch out the tron display of our stage
and use all the space"; after the mock-up: "Build it and show plain section names").

- **ARTICULATIONS, a new rack page:** the rack has a fifth PAGE key, **SWITCHES** (second, after PLAYING). Its page
  has a key for each articulation, its name stamped under it and the chosen one lit: click one to switch, as before.
  For a section, the same page shows the **SPLITS**: each part's keys on a small screen, - / + under it.
- **The picture panel runs the page's width:** the left panel is gone. The **stage was rendered again** for the wider
  shape, from a lower camera a little further back, so it spreads across the panel (stretching the old picture would
  only have cropped its back rows). The INSTRUMENT and REGIONS views use the width too.
- **What the instrument holds** (regions, keys, memory, held notes...) now sits beside the region map in the REGIONS
  view. If an instrument can't load, the rack's screen still says why.
- **Plain section names:** a section's parts show as VIOLINS, VIOLAS, CELLOS, BASSES (Sonatina's as 1ST VIOLINS,
  HORNS...) on the stage, the splits and the rack's screen, not VSCO's file names ("ViolinEns-KS"). Only the names
  shown change: seats you've moved and saved still find their parts.

## 0.13.1

**The expansion presets play straight away** (you: "whenever I load a preset I get no volume whatsoever").

- **What was wrong:** the expansion presets set DYNAMICS to the mod wheel, so the wheel sets how loud each note is.
  The plugin treated the wheel as being at the bottom until your keyboard sent it, and at the bottom it played like
  velocity 1, which is silence. So a preset made no sound until you pushed the wheel up. The single instruments you
  load from the browser play by velocity, which is why they worked.
- **What changed:**
  - Until your keyboard sends a wheel message, the plugin takes the wheel as at 100 (a strong mf): a preset plays as
    soon as it's loaded.
  - The wheel at the bottom now plays the softest layer about 24 dB under full (like velocity 32): soft, but there.
  - Both numbers are our own choice. An SFZ file that sets its own starting wheel value (Sonatina's do) still wins.
- Measured on VSCO's String Section: wheel untouched about 3 dB under full; at the bottom 19-28 dB under full
  (was: no sound at all). Not checked here: how that range feels to play.

## 0.13.0

**GET the two free orchestras from inside the plugin, and ready-made sections in two expansion banks** (you: "do both
libraries with GET buttons"; then, after the preset mock-up: "Build it").

- **GET buttons** in the library browser (LOAD): one click downloads and unpacks **VSCO 2 Community Edition** (about
  2.4 GB) or the **Sonatina Symphonic Orchestra** (about 1.4 GB) into a "Libraries" folder beside your presets, with
  progress and CANCEL. A downloaded library is listed by its name ("VSCO 2 CE", "SONATINA") with your own folders.
  Both libraries are credited on SETTINGS > THE SOUNDS. (The downloads themselves couldn't be tried here: this
  machine's network won't fetch those archives. The tests download and unpack a small stand-in archive the same way.)
- **Presets that work on any computer:** an instrument from a downloaded library is saved by its place in the library,
  not by your disk's path, so a preset or project opened on another computer finds it there too (or in a copy of the
  library you added yourself). If the library isn't there, the INSTRUMENT page says which one to GET.
- **Two expansion banks** on the PRESETS page, after banks A-E (A-E now sit side by side on one row, the expansions
  under their own heading):
  - **VSCO ORCHESTRA** (VO01-VO08): String Section, String Section Wide (three players a part, spread wide),
    Pizzicato Strings, Tremolo Strings, Brass Section, Epic Brass (doubled an octave down), Woodwind Section, Chamber
    Woodwinds (LEGATO on, a Studio's sound).
  - **SONATINA** (SO01-SO06): Sonatina Strings (five parts: 1st and 2nd violins), Sonatina Pizzicato, Sonatina
    Brass, Sonatina Woodwinds, Sonatina Full Woodwinds (all eight, contrabassoon to piccolo, split by register),
    Sonatina Choir.
  - Each is a whole section across the keyboard, every instrument on its own stretch, with dynamics on the mod wheel
    and STAGE on (each part where an orchestra seats it). The panel shows each part's keys (THE LAYOUT), what the bank
    is, and, when its library isn't downloaded yet, says so with a GET button right there.
  - Sonatina's presets carry its name ("Sonatina Strings") because PR7-O finds a factory preset by its name (in your
    projects and THE DEFAULT), so two can't share one.
  - Saving a copy of an expansion preset (SAVE CURRENT SOUND AS NEW) files it in bank A: the expansion banks hold their
    own presets only.
  - The splits are the plugin's own rule worked out on the real files, except Sonatina's eight woodwinds (set by hand:
    the rule put the bass clarinet above the bassoons). Not checked here: how they sound to your ears.

## 0.12.1

**A crash fixed, and the orchestra takes about a third less of your computer** (your PR7-S log; you: "run another round
of optimization").

- **The crash:** the window could crash a few seconds after you opened the library browser (LOAD), on a window tall
  enough for its SECTIONS list to show empty rows under the seven sections. Those empty rows asked for an eighth
  section's name from a list of seven, which read whatever was next in memory and crashed. Found by matching your log's
  crash addresses against the released 0.12.0 Windows build. Every list in the browser now ignores rows past its
  contents. (PR7-S shows PR7-O as "0.2.0": that's the version it remembers from its first scan, not what you have; a
  plugin rescan in PR7-S should update it.)
- **Faster, sounding exactly the same:** measured on VSCO's string section, a dense ten-note chord with four players
  on the mod wheel went from 8.9% to about 5.7% of one CPU core; with STAGE from 10% to about 6.3%; with both octave
  doublings from 21% to about 13%. A long test passage (strings with every feature on, a Sonatina organ with release
  samples, a flute) came out identical to 0.12.0, sample for sample.
  - Each recording's two sides are now read together, straight from memory or the disk stream's buffer, instead of
    one frame at a time through a safety check each.
  - With DYNAMICS on the mod wheel, every velocity layer of a held note plays and the wheel fades between them; the
    layers the wheel has at nothing are no longer read and mixed, only kept moving, so they're in the right place when
    the wheel brings them in.

## 0.12.0

**THE WOODWINDS: pictures, and each note's fingering lit** (you: "Build it, and add the three Sonatina ones too" after
the mock-up). Load a woodwind and the INSTRUMENT page shows it, in the same neon look as the strings and brass: our own
**flute, piccolo, oboe, English horn, clarinet, bass clarinet, bassoon and contrabassoon**, each lying across.
- **The keys a player closes for the note glow** (the highest note held: they play one at a time): the six main
  fingers, the left thumb's key, and the octave key (oboe, English horn), register key (clarinets), whisper key
  (bassoons) or the little finger's E-flat key (flute, piccolo). The clarinets, piccolo, English horn and contrabassoon
  read their written notes, as their players do.
- **A woodwind section** shows flute and piccolo on top, oboe and clarinet under them and the bassoon across the
  bottom, each part glowing while it plays. An English horn, bass clarinet or contrabassoon part lights its family's
  instrument there (the oboe, clarinet, bassoon) unless that one has its own part.
- On the stage, a contrabassoon now sits with the bassoons (it was put with the double basses: "contrabass" is in its
  name).

Worth knowing: the fingering chart is our own simplified one, from the usual published charts: only those eight keys,
so notes that differ only by a side, trill or little-finger key look the same (B-flat and B, for example). Where we
weren't sure, or the note needs keys we don't show, nothing lights: the flute from B-flat6 up, the oboe from C#6, the
clarinet above its C6 (written), and the bassoon between E-flat3 and F#3 and from B-flat3 up (its tenor notes use
half-holing and flicking). Real players also use other fingerings for some notes. The mock-up's clarinet showed the
wrong keys for its note (written D: it's thumb and the first two fingers); the built one follows the chart.

## 0.11.0

**THE LIBRARY, and instruments that stream from disk** (the plan's stage 3; you: "Build it" after the browser
mock-up, then "Release it as 0.11.0").

**The library browser.** LOAD now opens a browser over the INSTRUMENT page instead of a file box. Add the folders your
libraries are in once (ADD FOLDER...: VSCO 2 CE, Sonatina, any plain WAV + SFZ library); PR7-O remembers them for every
project. It sorts every instrument file into a **section** (strings, brass, woodwinds, percussion, keys & harp, choir)
and an **instrument** (Violins, Solo Violin, Horns...) by its name: our own rule, made from the names VSCO and Sonatina
use. Click a file to see its keys and articulations, LOAD it, or ADD TO SECTION to build a section file by file (LOAD
SECTION). A search box looks through every section ("pizz", "horn"). OPEN FILE... is still there for anything else.

**Disk streaming.** Until now every recording was loaded whole into memory: VSCO's string section took 450 MB, all of
VSCO 5.6 GB. Now a long recording keeps only a few short stretches in memory (its first half second, where a legato
join starts it, the start of its tail after its loop) and the rest is read from disk just ahead of where it's playing,
loops included. Measured on VSCO: the string section is 73 MB in memory, all 75 VSCO instruments 811 MB.
- **It sounds the same.** A test passage (a 10-note chord on the string section with four players on the mod wheel and
  a legato line over it: 92 recordings streaming at once) came out identical, sample for sample, to the same passage
  played from memory, both bounced and played live at real speed from a cold disk; the same for Sonatina's violins,
  horn and organ (its release samples too).
- **Bouncing** (offline export) always waits for the disk, so a bounce is always complete.
- **Playing live**, if a disk ever couldn't keep up, the missing moments would be silent rather than stall your DAW.
  It never happened in our tests, but they ran on a fast SSD: a slow hard disk with a very big chord is the case we
  couldn't check here.
- The INSTRUMENT page's info shows the split ("MEMORY 72.8 MB in memory, 376.7 MB streamed from disk as it plays").
- Recordings under 2 s (staccatos, pizzicatos) stay whole in memory: streaming them would save little.

Nothing changes in your projects or presets.

## 0.10.0

**THE ENSEMBLE: a bigger section, and lines doubled in octaves** (the plan's next step; you: "Build it" after the
mock-up, then "Release it as 0.10.0" after the demos). A fourth page on the rack, **ENSEMBLE**:
- **PLAYERS** (x1 to x4): each note played by more players. Each extra one is a little out of tune (**DETUNE**, up to 8
  cents to start), comes in a little later (**TIMING**, up to 12 ms: never earlier, so what you play stays on time),
  starts a moment further into its recording and sits either side of the first. The level holds: a solo violin with
  four players is as loud as with one, just bigger.
- **DOUBLE** (off, octave up, octave down, both) at **DOUBLE LEVEL** (-6 dB to start): every note doubled as
  orchestrators do. In a section, the doubled note is played by whichever part has that key (a violin line doubled an
  octave down comes out of the violas and cellos). The doubled notes end with the key you played, count as the same note
  for POLYPHONY, and follow a LEGATO join.

Both start off (x1, no doubling): your projects and presets sound as before.

Worth knowing: extra players are copies of the same recording made to differ, not new players: pushed hard (big DETUNE
and TIMING) they can sound like a chorus effect; the starting values are small for that reason.

Not checked: listening beyond the demos you heard.

## 0.9.0

**More of the SFZ format: other open libraries now play as their makers wrote them** (you: "Let's implement what's
left on the plan"; this is its first step). VSCO 2 CE used little of SFZ; **Sonatina Symphonic Orchestra**, the plan's
second library (free, Creative Commons Sampling Plus), uses much more, and PR7-O skipped it. Counted over Sonatina's 762
files, PR7-O now reads and plays:
- **Release samples:** sounds that play when you let a key go (Sonatina's organ: the pipes stopping), after the sustain
  pedal too, quieter the longer the key was held; and **first / legato samples**, Sonatina's own legato: a different
  recording for the first note of a phrase and for notes played over a held one.
- **Filters:** the files' own tone shaping (low-pass, high-pass, band-pass, notch), following the key, the velocity and
  the mod wheel. Sonatina's mod wheel brightens as well as swells.
- **The files' own mod wheel crossfades** between soft and loud recordings, and level from controllers. When a file
  does this itself, PR7-O's own MOD WHEEL dynamics leaves it alone.
- **Crossfades on velocity and keys**, velocity curves, level by key, pitch by velocity, the envelope moved by velocity
  and controllers.
- **Groups** (a new note cutting off an old one), a start held back, a random start point, stereo width, a slow level
  wobble, controller starting values (Sonatina's violins start their mod wheel at 96).

Checked on five Sonatina instruments (violins sustain and legato, solo horn legato, trumpets marcato, an organ stop):
all load with no problems, and the files' own controls work (the violins swell 17 dB and brighten on the mod wheel; the
organ's release samples sound as each chord is let go). VSCO 2 CE plays exactly as before.

Not read yet: the newer numbered LFOs and envelopes some files use (Sonatina's strings add vibrato with them on CC 21,
which the files themselves start at 0: at their defaults you hear no difference), equalisers, and custom curves. They're
listed in the instrument's info as before.

Not checked: listening.

## 0.8.0

**THE STAGE** (you: "Let's do the stage", then "Build it" after the mock-up). Each part of what you load now has a
**seat** on our own neon concert stage, and with **STAGE** on it's heard from there, through a pair of mics in front of
the stage, in a room, so parts recorded apart sound like one orchestra in one space.

- **Where it is:** the picture panel's new **STAGE** view (between INSTRUMENT and REGIONS): the stage seen from behind
  the conductor, every part a lit zone at its seat, brighter while it plays. **Drag a part** to move it (point at one to
  see how far left or right and how far back it sits). The orchestra's usual places are drawn faintly as a guide.
- **Usual seats** come from each part's name: violins front left, violas centre right, cellos front right, basses
  behind them, woodwinds in the middle, horns left at the back, trumpets centre, trombones and tuba right, timpani and
  percussion on the top riser, harp and keyboards at the left edge. A single instrument gets its usual seat too.
- **The controls**, on the rack's new third page, **STAGE**: **MIC** (how far in front of the stage the mics stand:
  close, the parts clear and dry; far, more room; 2.5 m to start), **ROOM LEVEL** (the room's reflections and ring; -3 dB
  to start, as open samples carry some room of their own), **DECAY**, **SPREAD** (everyone towards the middle, or wider),
  the **ROOM** (Studio, Scoring Stage, Concert Hall, Cathedral), **STAGE** on / off, **RESET SEATS**.
- **How it sounds** (our own design, nothing measured from a real hall): from its seat a part reaches each mic directly
  (farther: a little later, quieter and duller; on the left: the left mic first and louder), then off the floor,
  ceiling and walls, then one room ring every part shares. A part in the middle of the stage keeps the level it plays
  at, so moving the mics changes how roomy it sounds, not how loud. The delay to the front of the stage is taken off:
  playing stays tight. Moving a seat while it plays glides (no clicks); switching STAGE on or off crossfades.
- **Seats are saved** with your project and in presets, and moving one is one undo step.

STAGE is off by default: your projects and presets sound as before.

Worth knowing: with VSCO's strings at the defaults, each section alone comes out about 4 dB to its side (violins
left, cellos right) plus the mics' timing; the basses barely move sideways (their low notes are mostly room by the time
they reach mics this far off): bring MIC closer for clearer seats. One plugin instance is one room: a section loaded in
one instance shares the room exactly; instances in your DAW set the same will match closely, but are separate rooms.

Not checked: listening (how the rooms and seats sound to you).

## 0.7.0

**LEGATO** (you chose it as the next step; our own design, since the open libraries have no recorded transitions
between notes). A new key on the rack, beside AUTO SUSTAIN. With it on, a note you play while still holding a sustained
one takes over from it instead of starting again:
- the old note fades out as the new one fades in, with no dip in loudness;
- the new note starts **past its attack** (no fresh bow stroke or tongued start), so the line flows. Where the attack is
  over is measured on each recording as it loads: VSCO's violins swell in slowly and skip about 0.75 s, cellos about
  0.15 s, horn and trombone about 0.1 s;
- the join follows how you play: quick notes join in about 30 ms, slow ones in up to 150 ms;
- let go of the new note while still holding the old key and it flows back (trills);
- notes pressed together as a chord (within 40 ms), short articulations (staccato, pizzicato) and notes more than an
  octave apart are never joined.

**GLIDE**, a seventh knob after POLYPHONY: with LEGATO, a joined note slides in pitch from the note before over this
time (0-500 ms), as a string player shifts.

LEGATO is off and GLIDE at 0 by default: your presets and projects play as before.

Worth knowing: holding a chord with one hand while playing a melody with the other, a melody note can take over the
chord note nearest it (within an octave): for pads under a melody, leave LEGATO off. On loud violins the difference is
subtle (they reach full level in about 0.2 s anyway); on soft and slowly swelling notes it's large. The join times and
the chord window are our guesses: tell us how they feel.

## 0.6.0

**The brass in the neon look** (you: "Build it but make the metal a bit more visible", after the mock-up). Load a
trumpet, horn, trombone or tuba (by its file's name: VSCO 2 CE's TrumpetSus, FHornSus, TromboneSus, Tuba-KS...) and the
INSTRUMENT page shows our own model of it, lying across with its bell to the right:
- **trumpet, horn, tuba:** the valves a player presses for the note you play light up (the usual charts: B-flat
  trumpet, F horn on its F side, 4-valve B-flat tuba; sounding pitch, TRANSPOSE included). A brass instrument plays one
  note at a time, so with a chord held it shows the highest;
- **trombone:** the slide's positions 1-7 are marked where the player's hand goes, the note's position lit with the
  slide's run to it (B-flat tenor without the F trigger: the notes it can't reach light nothing).
Trumpet, horn and trombone share one scale (the trombone framed on its bell and slide end); the tuba, 92 cm tall, is
shown whole. **The metal is more visible than in the mock-up:** satin gunmetal with two lights that shine on the
instruments only, so the floor stays black.

**A brass section** (NEW SECTION... with the brass files) shows the four together: the tuba standing at the left, the
trombone across the top, the horn and trumpet under it, each lit while its part plays, with its valves or slide
position. A section mixing strings and brass shows the family with more parts.

**Smarter split points for a section.** 0.4.0 started each part at its own lowest note, which works for the strings
but not the brass (VSCO's horn recordings start under the trombone's: the horn got a key or two). Now the parts are
ordered by the middle of their ranges, and a part starts at its own lowest note only if the part below keeps at least
7 keys; otherwise the two split the notes they share down the middle. VSCO's brass: tuba F0-B1, trombone C2-G#2, horn
A2-G3, trumpet G#3-C5 (MIDI 29-47, 48-56, 57-67, 68-84; middle C = C3, as the page names them). The strings' splits
are as before. You can still move any split with - / +.

Not checked: listening (how the brass section sounds with these splits), and how the pictures look on your screen.

## 0.5.1

**The single instruments bigger, at one common scale** (you: "much closer to the scale that we used for the guitar in
the PR7-I ... We don't need to see the entire body or the entire headstock", then "all four instruments to one common
scale", and of three common scales you chose the halfway one). A violin, viola, cello or double bass now lies across
the picture panel at the same scale as the others, so their sizes compare as in life:
- the **violin and viola** whole, about as big as 0.5.0's violin (0.5.0 fitted each instrument to the panel, so a
  violin looked as big as a double bass);
- the **cello and double bass** much bigger, framed on their nut end where low-position notes are played: the scroll
  at the right, the upper body showing, the bridge end running off the left edge. A note stopped beyond the edge (their
  highest, above about 15-18 semitones up a string) lights at the edge, on its string, so whatever sounds shows.
The scale sits halfway between the violin's strings filling the panel and the bass's (0.654 m across the panel).

**The strings run above the fingerboard to the nut.** Zoomed in, a slip in our model showed: the strings sank into
the fingerboard near the nut and were hidden there (in every picture, the section's too). Fixed and rendered again.
(The lit notes are drawn by the plugin, so they were always right.)

Not checked: how it looks on your screen at your window size, and listening.

## 0.5.0

**THE INSTRUMENT page in the family's "Tron" look, with PR7-I's rack** (you chose both mock-ups, and the rack system
from PR7-I for the knobs and buttons). This release also brings 0.4.0's **sections** (below), which never reached a
release: its build failed (a test that only failed on Windows, then the crash fixed here).

**THE ORCHESTRA VIEW** (our own 3D string family, modelled and rendered in Blender as PR7-D's kit and PR7-I's guitar
are: the same gloss black, neon running pink to orange, grid floor and glow):
- **One instrument:** load a violin, viola, cello or double bass and it lies across the picture panel, scroll to the
  right, its lowest string on top. Each note you play lights up on its string where a player would stop it (low on the
  neck, one note a string, a chord's lower notes moving down a string), the string glowing from there to the bridge.
  TRANSPOSE moves them.
- **A section:** bass, cello, viola and violin standing side by side, low to high, at their real sizes; each one glows
  while its part of the split plays (fading out over a quarter second), its notes on its strings.
- Which instrument a file is comes from its name (VSCO 2 CE's ViolinEns, SViolin, ViolaEns, CelloEns, Contrabass; also
  "violin", "viola", "cello", "double bass"...). Brass, woodwinds and percussion aren't modelled yet: they show the
  region map, as before. **INSTRUMENT / REGIONS** over the panel switches between the picture and the region map.

**THE RACK** across the top of the page, drawn with PR7-I's parts (the pearl black unit, the PARAGON PR7-O badge, the
orange screen, the big knobs with their values on small screens, the small keys with lit stripes):
- the **screen**: the instrument's name, the articulation chosen (and its key), where it's from; LOADING with the
  percentage while it loads;
- **LOAD, SECTION, CLEAR** under it (LOAD... / NEW SECTION... / CLEAR before);
- two **PAGES**: **PLAYING** (LEVEL, PAN, TRANSPOSE, TUNE, RELEASE, POLYPHONY, the DYNAMICS menu, the AUTO SUSTAIN key)
  and **ROUTING** (SEND DELAY, SEND REVERB, the INSERT BUS menu). The window's OUTPUT stays beside the pages.
The articulations, SPLITS and the instrument's details stay in the left panel.

**A crash fixed** (inherited from PR7-D's LIMITER): the plugin asks the LIMITER how much delay it adds (for the DAW)
30 times a second, and that read the LIMITER's oversamplers, which the DAW replaces whenever it restarts the audio, and
which don't exist before the audio has started. With the LIMITER on and OVERSAMPLING set, a DAW starting or restarting
audio at the wrong moment could crash it. pluginval's parameter fuzzing caught it, here about one run in eight. The
delays are now measured once, so asking never touches them; tested from two threads at once.

**From 0.4.0: SECTIONS, several instruments split over one keyboard** (you asked for "the all strings section",
split). **SECTION** on the rack (or several `.sfz` files dropped on the page): VSCO 2 CE's `Contrabass-KS`,
`CelloEns-KS`, `ViolaEns-KS` and `ViolinEns-KS` play as one instrument, basses C0-B0, cellos C1-B1, violas C2-F#2,
violins G2 up (each starting at the bottom of its own range); **SPLITS** in the left panel, **- / +** move a split. One
set of keyswitches over the top note for all of them (C6 Sustain, C#6 Sustain Non-Vibrato, D6 Tremolo, D#6 Spiccato,
E6 Pizzicato), matched by name across the files. Each part loads only the recordings its keys need (450 MB for the
four instead of about 1 GB); moving a split reads only what's new. Kept in presets and projects, undoable. Details in
0.4.0's notes below.

Not checked: how it looks on your screen at your window size (the pictures fill their panel and are cropped at the
edges, never stretched), and listening.

## 0.4.0 (never released: its build failed; in 0.5.0)

**SECTIONS: several instruments split over one keyboard** (our own design; you asked for "the all strings section",
split). **NEW SECTION...** on the INSTRUMENT page (or drop several `.sfz` files on it at once): choose, say, VSCO 2 CE's
`Contrabass-KS`, `CelloEns-KS`, `ViolaEns-KS` and `ViolinEns-KS`, and they play as one instrument, each on its own keys:
basses at the bottom, then cellos, violas, violins.

- **Where the splits go:** PR7-O orders the files low to high and starts each at the bottom of its own range, the one
  under it stopping a key below. For VSCO's strings: basses C0-B0, cellos C1-B1, violas C2-F#2, violins G2 up (PR7-O's
  names, middle C = C3). **SPLITS** on the page lists each part's keys; **- / +** move a split a semitone (each part keeps
  at least one key). The keyboard shades the parts in turn so you can see them.
- **One keyswitch for all of them:** each file's own switch keys sit inside another part's range (the violins' C1-D#1
  are cello notes, the basses' and cellos' C5-E5 are violin notes), so a section has switches of its own, just above its
  top note: for the strings C6 Sustain, C#6 Sustain Non-Vibrato, D6 Tremolo, D#6 Spiccato, E6 Pizzicato, starting on
  Sustain. The articulations are matched by their names across the files (sustain, tremolo, spiccato, pizzicato...);
  where a part has no match it plays its nearest (Sustain Non-Vibrato: the basses' own, the others their sustain), and
  the old switch keys play notes again.
- **Memory:** each part loads only the recordings its keys need: 450 MB for the four string files split (the four whole
  would be about 1 GB). Moving a split reuses what's in memory and reads only what's newly needed: on VSCO's strings it
  took 0.8 s and read nothing new; the whole section loads in about 2.5 s (once the files are in the computer's cache).
- A section is kept in presets and projects like a file, and moving a split is one undo step (several clicks in a row
  count as one: it's applied 0.3 s after the last).

Checked on the real files (in the build machine's scratch space): every switch plays the right recording in each of
the four parts, nothing missing or unread. A demo is rendered. Not checked: listening.

A tip: four sections at VSCO's +20 dB make a big chord peak over 0 dBFS (a ten-note E minor chord reached +2 dBFS);
turn LEVEL down 6 dB or so for full chords.

## 0.3.0

**The rest of VSCO 2 Community Edition plays properly**: woodwinds (flute, piccolo, oboe, clarinet, bassoon), brass
(trumpet, horn, trombone, tuba, the mutes), the organ, timpani and rolls, harp, upright pianos, mallets, bells and the
percussion kit. Built against the real files (Versilian Studios, CC0; read in the build machine's scratch space, never
shipped): all 75 of VSCO's instruments load with no problems and nothing left unread. They needed nothing new from the
SFZ reader; what changed is how PR7-O tells a held note from a short one, and how AUTO SUSTAIN loops it.

**Held or short, judged on the note itself** (our own rule, refitted): 0.2.0's rule was fitted on the strings' long
bowed notes, and called these short: brass and wind notes recorded 3-5 s long (the player's breath runs out after 1-2 s
of steady tone), organ pipes (a "chiff" 16 dB over the note as the pipe speaks, then perfectly steady), accented
sustains and timpani rolls. So they faded out when held past their recording. Now the rule looks at the note's core
(from where it reaches its typical level to where it drops away) instead of a fixed middle part of the file, and
allows an onset up to 18 dB over the note. Checked on all 1914 of VSCO's recordings outside the percussion kit, against
what their file names say (sustain, vibrato, tremolo, roll, organ: held; staccato, spiccato, pizzicato, harp, mallets,
piano: not): it misjudges 7 (0.2.0's: 41). Four of those 7 are trumpet sus-vib notes that really do die away in the
recording; they play to their end. In the kit, the sounds that keep going (snare and tambourine rolls, ratchets, bowed
cymbal, bass drum rubs) count as held; hits don't.

**AUTO SUSTAIN, better loops** (our own design):
- **A burst stays out of the loop.** Some of VSCO's quiet organ notes have a burst of wind or key noise 6-11 dB over the
  note near their end; 0.2.0's loop took it in, so it came round every 4 s. Now the loop is the longest stretch without
  one.
- **The crossfade fits the sound.** A near-pure tone (piccolo, flute) whose pitch moves a few cents over the note
  drifts out of phase across a 1 s crossfade and dips partway through (VSCO's piccolo G5: 5 dB every time round). Now
  PR7-O tries 1, 1/2, 1/4 and 1/8 s and takes the longest whose two sides still match; the loop's start is searched over
  0.1 s (was 25 ms), judged by the whole crossfade rather than a 40 ms snippet.
- **A note still settling is tilted.** A timpani roll gets quieter as it's held (6-12 dB over 16 s); looped, it jumped
  back up each time round. Now the loop is turned up across its length by the difference (up to 6 dB), so it arrives at
  the level it goes back to; past the loop (when you let go) it stays at that, so nothing steps.
- A short note needs 1 s of steady tone to loop (was 1.5 s): VSCO's tuba notes have about that much.

Measured, holding 9-21 notes of each of 19 sustain instruments for 25 s: the level while looping (12-24 s) moves no more
than over the recording's own steady part. Strings 4-6 dB (the bowing, as in 0.2.0); brass 1.5-2.2 dB (trombone vibrato
3 dB, against 7 in its recordings); woodwinds 0.6-2.9 dB; organ 1-3 dB; timpani rolls 3.3 dB (its recording: 4.2);
piccolo 2.9 dB (worst note 4.6; 0.2.0: 7.8). Not checked: whether the joins can be heard (your ears). A roll's texture
repeats every few seconds once looping, which a trained ear may pick out.

Loading takes longer: the wider search for each loop's start makes a big keyswitch file (Flute-KS, 150 MB) take about
1 s instead of 0.4 s, in the background as before.

VSCO's keyswitches as their files set them: clarinet C1-C#1, flute C1-D#1, tuba C5-C#5 (PR7-O's names, middle C = C3).
Percussion, piano, harp and mallets ring on for their release when let go, as their files say.

## 0.2.0

**VSCO 2 Community Edition's strings play properly.** Built against the real files (Versilian Studios' open library,
CC0: its 31 string instruments, violin, viola and cello sections, solo violin, contrabass, read in the build machine's
scratch space, never shipped): all 31 now load with no problems and nothing left unread.

**Keyswitch instruments** (VSCO's `-KS` files, and any SFZ with `sw_lokey` / `sw_hikey` / `sw_last` / `sw_lolast` /
`sw_hilast` / `sw_default` / `sw_label`): the keys in the switching range choose an articulation and don't sound; it
starts on the file's default. Before, a keyswitch file played every articulation at once. The INSTRUMENT page lists the
**articulations** (click one to switch, the chosen one lit), the keyboard marks the switching keys in orange (the chosen
one brighter), and the region map shows the chosen articulation's regions. A label written with its key's name in SFZ's
naming ("C2 Sustain", middle C = C4) shows the plugin's name for that key instead, as the keyboard and NOTE NAMES do
(C1 with Cubase-style names). The articulation chosen is kept with the project.

**Each `<control>` header now holds for the regions after it** (`default_path`, `note_offset`, `octave_offset`).
VSCO's keyswitch files start each articulation with its own `<control>` and folder; 0.1.0 kept only the last, so most
of their samples would have been looked for in the wrong folder.

**AUTO SUSTAIN** (our own design; on by default): VSCO's sustains are 7-17 s recordings with no loop points that end
with the bow coming off, so a note held longer used to fade out. Now a held note crossfades back into the steady part
of its own recording before the bow-off, for as long as you hold it. Where to loop is found as the instrument loads:
the stretch within 3 dB of the note's typical level, the loop up to 4 s long with a crossfade up to 1 s, its start
nudged (by up to 25 ms) to where the sound lines up best, so the two sides don't cancel. Measured on 64 of VSCO's
sustain and tremolo notes held for 25 s: the level over the looped part (12-24 s) moves no more than over the recording's
own steady part (the spread of 0.2 s levels, median 4-6 dB in both: the bowing's natural swell). Not checked: whether the joins can be heard (your
ears).

**Loops in SFZ files** (`loop_mode` loop_continuous / loop_sustain, `loop_start`, `loop_end`, `loop_crossfade`), for
libraries that have them: crossfaded with a curve that keeps the level for how alike the loop's two ends are.

**DYNAMICS: MOD WHEEL** (our own design; VELOCITY is the default, as the file says): a held note (sustain, tremolo)
starts every one of its velocity layers at once and the mod wheel crossfades between them, soft to loud, while you hold
it (equal power between neighbouring layers), and sets the level as velocity would. Shorts (spiccato, pizzicato) still
go by velocity. Which recordings count as held is our own rule from the files' shapes (a held note stays near its level;
a plucked or bounced one peaks at its start and falls): of 431 VSCO string regions it misjudged 3, all contrabass.

**CC 11 (EXPRESSION)** turns the instrument down (the squared curve SFZ uses for velocity: 64 is about 12 dB down).

**POLYPHONY counts notes**, not voices (a note on the mod wheel plays several), and past it a big chord keeps its
lowest and highest notes: the oldest note let go goes first, then the oldest held inner note.

Also read now: `ampeg_dynamic` (it changes nothing here: PR7-O's envelope has no controllers to follow).

Not yet: release samples (`trigger=release`), crossfades written in the file (`xfin` / `xfout`): VSCO's strings use
neither. A tip: VSCO's files raise every sample by 20 dB, so a loud chord can go over 0 dBFS; turn LEVEL down a few dB.

## 0.1.0

The first Paragon PR7-O: the PR7 family's orchestra instrument, made from Paragon PR7-D 0.70.0 with the drums taken
out. It loads an SFZ instrument and plays it. (PR7-D's history stays in its own repository's changelog.)

**THE INSTRUMENT page** (where it opens):
- **LOAD...** an SFZ file (or one audio file, played across the keyboard from middle C), or drop one on the page. It
  loads in the background; a big one shows the progress box (CANCEL stops it). Loading is one undo step; **CLEAR**
  another.
- What it holds: regions, files, the keys it plays, velocity layers and round robins in the middle of its range, the
  memory it takes; anything in the file PR7-O doesn't play yet (loops, crossfades, keyswitches...: listed with how many
  regions use each), and any samples it couldn't find.
- **The region map**: every region as a box over the keys it plays (across) and the velocities (up), coloured soft to
  loud, round robins counted, the keys sounding lit.
- **HOW IT PLAYS**: LEVEL, PAN, TRANSPOSE, TUNE, RELEASE (times the instrument's own release times), POLYPHONY.
- **WHERE IT GOES**: SEND DELAY, SEND REVERB, INSERT BUS (through a bus's DRIVE, GLITCH, MOD and LO-FI).

**The sampler** (our own code): every region whose keys, velocities, MIDI channel, random range and round-robin turn
take a note plays it; pitched from its root key with cubic interpolation (at its root key and the host's rate it plays
the recording sample for sample); its volume, pan and SFZ's velocity curve; its envelope (attack, hold, decay, sustain,
release; a note let go never cuts off quicker than 5 ms); the pitch wheel (two semitones unless the file says), the
sustain pedal, all notes off. Past POLYPHONY the oldest note (a released one first) fades out in 10 ms. A new
instrument fades the old one's notes over 20 ms. Samples are loaded whole into memory for now (disk streaming comes
with the libraries, stage 3).

**The SFZ reader** (PR7-D's text side: comments, `#define`, `#include`, header inheritance): sample, key ranges and
names, root key, velocities, channels, round robins, random choice, tune, transpose, keytrack, volume, amplitude, pan,
amp_veltrack, offset, end, the amplitude envelope, one_shot, bend range; `default_path` (Windows-style paths too),
`note_offset`, `octave_offset`.

**The keyboard**: 88 keys under the pages, the instrument's keys tinted, the notes sounding lit; click to play.
**SHOW / HIDE KEYBOARD** at the foot of OUTPUT (the window shorter without it).

**Kept from PR7-D**: the FX page (the insert buses, DELAY and REVERB on sends, MOD / MOD 2 / LO-FI, the MASTER rack with
ECHELON, DOMINION, CONSTRICTOR and the LIMITER), presets (a preset keeps where its SFZ is and loads it again), undo,
MIDI learn, the default preset, the family's look and colours. PR7-D's mixer effects and disk streaming are kept in the
code, with tests, for the stages that need them.

**Taken out**: the drums, drum sequencer, grooves, song track, kit view, drum machine, the drum mixer, sample pack and
DrumGizmo import, render import. One stereo output (PR7-D's 16 were per drum).

**Settings**: MIDI CHANNEL (any, or one), NOTE NAMES (C3 or C4 for middle C).

**Its own plugin**: named Paragon PR7-O (plugin code Pr7o), its own presets folder ("Paragon PR7-O") and settings
file, its own logo ("-O"), version 0.1.0. Factory presets: Init only (PR7-O ships no samples).

**A fix in PR7-D's disk streaming** (kept for later): reading ahead while bouncing could, rarely, give silence for audio
that had just been read (it checked a stale fill position); now read again after the wait.

Not checked here: listening (the owner's ears), real libraries' SFZ files (VSCO 2, Sonatina, VPO: their quirks are
stage 3), a DAW on Windows.
