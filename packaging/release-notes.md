# CRO-U v0.7.5

A feature and fix release for [v0.7.4](https://github.com/DuIslingr/CRO-U/releases/tag/v0.7.4): RecompLauncher
support, the r/decomps community's standards for ports (your files beside the program, `--help`, a flag for
every setting), SDL 3.5.0 on every platform, and metastigma's reports #13 - #20 and fork fixes. Everything in
the v0.7.x notes still applies.

## Changed

- **Your files go beside the program.** Saves (`data.dat`), `settings.ini` and the log now go in a `user/`
  folder next to `chaosrings` (next to the `.AppImage` file on Linux), so a copy of the folder is a copy of
  everything. The first start copies, never moves, the saves and settings from the profile folder the
  earlier releases used, so nothing is lost and an older release still finds them there. Where the program's
  folder can't be written, and on macOS, iOS and Android, the profile folder is used as before.
  `--portable`, `--per-user` and `--user-dir <folder>` choose for one run. The README's folder table has the
  details.
- **Linux: the `.tar.gz` is the main download**, the AppImage beside it.
- **SDL 3.5.0 on every platform**, built from source, so every system gets the same controller support
  (Windows has had it since the Flydigi Vader 4 Pro fix, [#4](https://github.com/DuIslingr/CRO-U/issues/4)).
- **Android:** the app's version now follows the release (it said 0.5.0 since v0.5.0, so updaters such as
  Obtainium offered the same update forever).

## New

- **RecompLauncher:** the port can be installed and started from
  [RecompLauncher](https://recomplauncher.com/game/cro-u). Its Easy Setup takes any one copy of the
  game (the iPad `.ipa`, the Android APK or `.xapk`, or a Vita dump: its folder, `.vpk`, `.zip`, `.rar` or `.7z`), and the game, saves and log all
  live in the launcher's own folder. Every download carries the `recomplauncher.json` it reads. Started any
  other way, nothing changes. Thanks to Xarishark, whose pull request this builds on.
- **`--help`** lists every command-line flag. **`--set <key>=<value>`** sets any `settings.ini` setting for
  one run (saved only if you then change it in Options), **`--width` / `--height`** the window's size.
- **Options > Graphics > Text Outline:** Fixed (the default) draws one smooth outline around the text;
  Original keeps the game's eight offset copies, which darken where fades overlap.
- **Quit Game** ([#16](https://github.com/DuIslingr/CRO-U/issues/16)): a row on Options' first page, and
  an Exit plate on the title that asks first (desktop).
- **A gamepad hides the mouse cursor**; moving or clicking the mouse brings it back.

## Fixed

- **Steam Deck:** the window title no longer shows the map and camera status in play, which looked like
  stray text over the screen; it is now just "Chaos Rings Omega".
- **No window flash at start** ([#13](https://github.com/DuIslingr/CRO-U/issues/13)): the window opens in
  its saved mode instead of flashing a small window first.
- **The Status portrait is whole again** ([#14](https://github.com/DuIslingr/CRO-U/issues/14)), and the
  first staff roll's "The End." is drawn.
- **F11 / Alt+Enter** ([#15](https://github.com/DuIslingr/CRO-U/issues/15)) switch fullscreen for the
  session only; Options' choice is what is saved.
- **Options look as the original's** ([#17](https://github.com/DuIslingr/CRO-U/issues/17)): white and
  grey rows under keys or a pad, the light-cyan gauge, the fill easing to the knob.
- **The scene effects scroll with the painting** ([#18](https://github.com/DuIslingr/CRO-U/issues/18)):
  the sea, snow, fireflies, ash, magma and the elevator and shaft walls sit where the original has them.
- **Fan language names** ([#19](https://github.com/DuIslingr/CRO-U/issues/19)) fit their row: "Русский",
  with "(fan translation)" only when the game has that language too.
- **Voice Volume** ([#20](https://github.com/DuIslingr/CRO-U/issues/20)) plays its sample line for a key's
  or pad's step, not only a click. **Scenarios** on the Vita layout: the black bands reach the screen's
  edges, from the title and the Camp, and the TIME and OZ digits are no longer cut.
- **Menu fades** have no hairline seams (a line ran through every Options row).
- **UI art stays smooth with the Sharp texture filter**, which now applies to the world only.
- **Battles:** looping moves blend back to their start instead of snapping each loop (wings, weapons).
  The Camp's windows, the battle menus and the HUD move smoothly between the game's 20 Hz steps.
- **Camp:** Back from Equip or Status leaves the face boards where they are, as the original does.
- **Vieg no longer flickers** where his tabard and belt overlap. The fix for his leg in the bed
  ([#12](https://github.com/DuIslingr/CRO-U/issues/12)) is kept.
- **Setup:** a broken or tiny `.ipa` no longer crashes it, and a cleanup never follows a link out of the
  game's folder.

### Thanks

[metastigma](https://github.com/metastigma) reported #13 - #20, and their fork is where the gradient,
Text Outline, cursor, Scenarios, smoothing and face-board fixes come from. Xarishark wrote the
RecompLauncher support.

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
