# CRO-U v0.8.2

Saves from the iPhone / iPad game, animations without twitches, and easier-to-read Options. Everything in the
v0.7.x and [v0.8.0](https://github.com/DuIslingr/CRO-U/releases/tag/v0.8.0) notes still applies.

## New

- **Saves from the iPhone / iPad game:** **Options > Game > Import Vita/iOS Saves** now takes the iOS game's own
  save files (`data.dat`, `cont.dat`) as well as the Vita's. Your current saves are backed up first.
  [docs/VITA_SAVES.md](https://github.com/DuIslingr/CRO-U/blob/platforms/docs/VITA_SAVES.md#ios-saves) says which
  files to copy.
- **FSR 4 is included:** the Linux and Windows downloads now come with AMD's FSR 4.1.2 files, so an AMD RX 6000
  or later can use it straight away: **Options > Graphics > Upscaler > FSR 4**. The Windows driver file it used to
  need is now optional. It is tested on Linux with an RX 7900 XTX.
- **FSR 4 on the RX 9000 series, on Linux:** the game now turns on what these cards need and includes the fix for
  their shaders. It hasn't been tried in this game on one of these cards yet; reports are welcome.
- **Options are easier to read:** the highlighted value is light instead of dark on dark, and disabled rows
  no longer fade into the background.

## Fixed

- **Animations:** heads, hands and other joints no longer flick round for a moment between frames. This only showed
  on screens drawing faster than the game's 20 frames a second ([#37](https://github.com/DuIslingr/CRO-U/pull/37)).
- **The Break badge:** when the Break changes sides, its label pops in as "Player" / "Enemy" instead of a piece of
  the item icons ([#37](https://github.com/DuIslingr/CRO-U/pull/37)).
- **The import's result box:** its OK button has its tick and sits by the box.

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
