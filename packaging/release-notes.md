# CRO-U v0.8.0

A fix release for [v0.7.5](https://github.com/DuIslingr/CRO-U/releases/tag/v0.7.5). The whole source was
reviewed with CodeRabbit and every finding checked by hand: about 300 bugs are fixed, including ones the
original game has too. It also brings the Android launcher icon, a safer Vita save import, and four ports
that can now share one game folder without touching each other's files. Everything in the v0.7.x notes
still applies.

**The full list of fixes**, in plain language and grouped by area, is in
[docs/FIXES_0.8.0.md](https://github.com/DuIslingr/CRO-U/blob/v0.8.0/docs/FIXES_0.8.0.md). Below are the
ones you're most likely to notice.

## New

- **Android has its own launcher icon** ([#27](https://github.com/DuIslingr/CRO-U/issues/27)) instead of
  the system's robot: an adaptive icon, with the themed (monochrome) layer for Android 13+.
- **Esc and Android's Back ask "Quit the game?" first**, with No selected, on the field and on the title.
  They used to close the game at once, even in the middle of a conversation. The window's close button
  still quits straight away, and a controller's × never quits.
- **Options > Vita Assets / Android Assets** can be turned on and off with Left / Right, and show the
  folder in use instead of "None (next start)".
- **Android writes a log file**, `chaosrings.log`, in the game folder
  (`Android/data/local.preservation.chaosringsomega/files/`), to attach to a report.

## Fixed

**Bugs the original game has too** (checked against the original's code; fixed anyway)
- **Oz an enemy stole came back doubled** when you defeated the thief with an Oz-doubling effect on, so a
  theft could turn a profit. Now only what the battle earned is doubled.
- **A save the device couldn't write went unnoticed**, so "Save and Return to Title" could lose the game
  in play. The game now says so and asks "Save data?" again.
- **After a save whose Progress Tracker point couldn't be removed**, the next start offered that older
  point over the newer save. It no longer does.
- **Reset Data reported success when files couldn't be deleted.** It now names them.
- Two more are in the original's code but don't show in play (a floor height after a wall push, and one
  exact point beside a slanted wall); the full list has them.

**Saves**
- **The Vita save import can't leave a mix of old and imported saves.** It records what it is doing before
  it changes anything; if the game is closed partway, the next start finishes it before any save is read,
  and never puts a save back over a slot saved or deleted since. An import that can only partly be
  finished is shown before the title.
- **Answering No to the Progress Tracker keeps the resume point**, as in the original: the next Start
  offers it again. It used to be deleted.
- A failed save during "Save and Return to Title" goes back to "Save data?" instead of dropping to the
  title. Reset Data and the Vita import say which files couldn't be deleted or replaced.
- The title shows the play time of the current save. A damaged party record makes a save "incomplete"
  instead of loading zeros, and item counts are capped at 99.
- Vita import (Omega): Dante's scenario-0 stats no longer drop between levels 20 and 32.

**Play**
- Opening Options or the manual lets go of whatever was held: a held skip no longer keeps turning the
  scene behind them.
- **A revive works in the story battle where the enemies hold the Break**, as in the original; it did
  nothing there.
- Hiding the leader no longer freezes the field, and a warp shows him where he lands at once.
- Holding T in a puzzle room uses one ESP per action instead of repeating Toughness.
- Field Speed no longer speeds up the map screen.
- Battles: the Infinite HP cheat no longer heals enemies; members knocked out in a round lose their
  statuses; taking back a Defend stands the member up; a blocked revive no longer shows a rise.
- Losing a battle when the Ark can't be loaded returns to the title. Camp Items opens on the first
  category that holds something.
- After the window loses focus, a menu control no longer stays lit, and letting go of a held Yes / No no
  longer answers the question.

**Picture and sound**
- **With Widescreen off in a wider window** (fullscreen on a 16:9 monitor, say), the game sits centred with
  black bars. A painted room used to spill into the bar on one side, so the picture looked pushed aside.
- The "Quit the game?" and Options' questions darken the whole screen, not a 4:3 part of it.
- See-through texture layers (258 room layers and one character) blend as on iOS hardware; outlined text
  has no faint see-through ring.
- Vulkan: running out of memory or losing the window's surface skips or retries the frame instead of
  hanging; DLSS recovers after a resolution change; MSAA never asks for an unsupported sample count.
- FSR 4 is no longer offered where it can't run (Android, ARM, 32-bit).
- A sound fade no longer jumps to full volume when a volume is changed. Changing the frame-rate limit
  keeps the limiter working.

**Setup and shared folders**
- **The four Chaos Rings ports can share one game folder** (an AppImage's folder, `/Applications`): each
  names its own temporary and backup files, and cleans up only its own. Before, one port's setup could
  delete or restore another's install in progress. The shared Vita trilogy folder is locked while a port
  sets it up.
- **A decrypted Prequel Trilogy dump dropped into `vita/` as it comes** (`app/` and `addcont/`) is found
  and set up; it wasn't, because Omega's data is in the add-on.
- A rejected `.ipa` keeps the working copy; a `.zip` holding the OBB is accepted; a failed Vita install is
  tried again on the next start; a half-finished import is never taken for game data.
- An `.apks` / `.xapk`'s APKs are named after the package, so another port's `base.apk` can't replace
  CRO's.

**Command line and tools**
- `--selftest` no longer writes your `settings.ini`; `--prepare`, `--capture` and `--export-models` exit
  with an error when they fail; `--android none` is honoured.
- `tools/import_vita_save.py` never writes over a save in place where hard links aren't available
  (FAT / exFAT); it refuses instead of risking it.
- Builds: the Linux packaging tool is pinned and checked, and the archives carry four more licence files.

### Thanks

[Sigfried999](https://github.com/Sigfried999) reported the Android icon (#27). CodeRabbit reviewed the
source; its findings were checked against the code and the original before anything changed.

## Downloads

| File | Platform |
|---|---|
| `CRO-U-windows-x64.zip` | Windows 10+ x64 |
| `CRO-U-macos-universal.zip` | macOS 11+ (Apple silicon and Intel; Vulkan from macOS 12, OpenGL on 11) |
| `CRO-U-x86_64.AppImage` / `CRO-U-linux-x86_64.tar.gz` | Linux x86-64 |
| `CRO-U-android.apk` | Android 7+ |
| `CRO-U-ios-unsigned.ipa` | iOS / iPadOS 15+ (sideload it) |

## Getting started

1. Download the file for your system and unzip it.
2. Start `chaosrings`. If it can't find your copy of the game, it asks you for one and sets it up -
   or drop your `.ipa`, `.xapk` or Vita dump into the matching folder and start it.
3. Play.

- **Windows:** if SmartScreen warns about an unsigned program, choose *More info*, *Run anyway*.
- **macOS:** right-click `chaosrings.app` and choose *Open* (it isn't signed).
- **Linux:** `chmod +x` the AppImage, then run it.
- **Android:** install the APK. The setup can pick your files on the phone; folders go over USB into
  `Android/data/local.preservation.chaosringsomega/files/`, in an `ios/`, `android/` or `vita/` folder.
- **iPhone / iPad:** sideload the `.ipa` (AltStore, Sideloadly). The first start's picker finds your
  files, or copy them into the app's folder in the Files app.

The README's "What you need" section lists which releases of the game work and what each needs.

## Good to know

- **No game data is included.** You need your own copy; the port reads it at run time.
- **Tested on:** Linux (played), Windows (under Wine); the iOS build's screen handling was checked on
  an iPhone Duo with CR1-U, which shares it. The macOS and Android builds are made by CI. Reports are
  welcome.
- **Android, updating:** releases install over each other since v0.5.0.
- **DLSS** isn't in these builds (NVIDIA's library can't ship with GPL code); you can build it
  yourself (README, Building from source).
- Licence GPL-2.0-or-later (the macOS and iOS apps are GPL-3.0 because of MoltenVK). A fan
  preservation project, not affiliated with Square Enix or Media.Vision.
