# CRO-U

**Chaos Rings Ω (Omega), running natively on PC, Mac and phones - played from your own copy of the game.**

<a href="https://recomplauncher.com/game/cro-u"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

CRO-U is a from-scratch native port of *Chaos Rings Ω (Omega)* (Square Enix / Media.Vision, 2011) for Windows, Linux,
macOS, Android and iOS. It plays the game from your own copy - the iPad, Android or PlayStation Vita release - with no
emulator, at any resolution and frame rate, with controller, keyboard, mouse and touch. On top of the original it adds
Vulkan rendering with FSR and DLSS upscaling, faster field and battle speeds, HD texture and model replacements, fan
translations, an interface in nine languages, Vita and iOS save import and optional cheats - the complete list is in
[docs/FEATURES.md](docs/FEATURES.md). It runs on the engine of [CR1:U](https://github.com/DuIslingr/CR1-U), the port of
the first game.

> **No game files are included.** There is no art, audio, text, script or code of the game in this repository or in its
> downloads, and nothing generated from them. You need your own legally obtained copy of the game. (The engine's source
> does contain facts read out of the original where it needs them, such as file names, flag numbers, screen positions
> and formula constants.)

> **Made with AI.** CRO-U was made almost entirely with AI - Claude (Anthropic), through Claude Code - directed, tested
> and reviewed by a human.

## Contents

- [Project status](#project-status)
- [What you need](#what-you-need)
- [Getting started](#getting-started)
- [Settings](#settings)
- [Controls](#controls)
- [Gameplay options](#gameplay-options)
- [Languages and fan translations](#languages-and-fan-translations)
- [HD textures and HD models](#hd-textures-and-hd-models)
- [Saves](#saves)
- [Where things are stored](#where-things-are-stored)
- [Reporting a problem](#reporting-a-problem)
- [For developers](#for-developers)
- [Legal](#legal) · [License](#license) · [Credits](#credits)

## Project status

| | Status |
|---|---|
| Linux (x86_64) | Supported, and where most testing happens. Vulkan or OpenGL. |
| Windows (x64) | Supported; tested under Wine. Vulkan or OpenGL. |
| macOS 11+ | Built by CI; not yet played on real hardware. Vulkan needs macOS 12+ (the bundled MoltenVK's minimum); on macOS 11 the game falls back to OpenGL, untested. |
| Android 7+ | Built by CI; not yet played on real hardware. |
| iPhone / iPad (iOS 15+) | Built by CI as an unsigned `.ipa`; little tested. |
| The game | Both scenarios play from the opening to their endings. |
| Releases of the game | iPad 1.0.0 and 3.1.0, Android 1.1.6, PlayStation Vita (PCSG00499, or in the Prequel Trilogy PCSG00457). |
| Downloads | [The latest release](https://github.com/DuIslingr/CRO-U/releases/latest) has builds for every system above, and the game is listed on RecompLauncher. |

Reports from every system are welcome in [Issues](https://github.com/DuIslingr/CRO-U/issues).

## What you need

- **A PC** running Windows 10/11 (64-bit), Linux (x86_64) or macOS 11+, with a GPU that runs Vulkan or OpenGL 3.3 -
  or an **Android 7+** phone or an **iPhone / iPad** on iOS 15+.
- **Your own copy of the game**, from any one of these releases. One is enough; more than one adds to it.

| Release | What to bring | What it gives you |
|---|---|---|
| **iPad, *Chaos Rings Omega HD*** 1.0.0 or 3.1.0 | the `.ipa`, or its unpacked `ChaosRingsOmegaHDeng.app` | The whole game. 3.1.0 adds Japanese voices and eight languages. |
| **Android** 1.1.6 | the APK and its `main.110.com.square_enix.chaosringsomega.googleplay.obb` | The whole game on its own (3.1.0's voiced data, Ogg Vorbis music). Next to an iPad copy it adds sharper textures and art only it has. |
| **PlayStation Vita** (PCSG00499, or in the Prequel Trilogy PCSG00457) | Vita3K's install of it, the game's `PCSG00499` folder, or a NoNpDrm dump (a folder or a `.rar` / `.7z` / `.zip` / `.vpk`) | The whole game on its own, in the Vita's 960 × 544 layout. Next to an iPad copy it adds its voices, music, eight languages and textures. |

With several copies, **the iPad copy is the game and the others add to it**. Each add-on can be switched off under
**Options > Game** (*Vita Assets* / *Android Assets*). Without an iPad copy the Vita copy is the game; without either,
the Android release is.

## Getting started

1. **Download** the file for your system from [the latest release](https://github.com/DuIslingr/CRO-U/releases/latest)
   and unpack it. On Linux the `.tar.gz` is the main, portable download; the AppImage is beside it.
2. **Start** `chaosrings` (`chaosrings.exe`, `chaosrings.app`, or the AppImage).
3. If it doesn't find your copy, it opens a **setup window**: pick your `.ipa`, your Android APK and OBB, or your Vita
   folder or dump. The files it needs are **copied into the game folder**, so the place you picked them from can be
   deleted afterwards. A Vita dump is decrypted as Vita3K's install does it (only this game's parts; the Prequel
   Trilogy's add-on is merged in).
4. **Play.**

First-start notes per system:

- **Windows:** SmartScreen may warn about an unsigned program: choose *More info*, *Run anyway*.
- **macOS:** right-click `chaosrings.app` and choose *Open* (it isn't signed).
- **Linux:** for the AppImage, `chmod +x` it first.
- **iPhone / iPad:** the `.ipa` is unsigned - sideload it with AltStore, Sideloadly or the like, which sign it with your
  Apple ID. The first start asks for your copy with the system's file picker (an `.ipa`, the APK and OBB, a Vita folder
  or a dump's archive). Or copy it into the app's folder in the Files app (*On My iPhone / iPad > Chaos Rings Omega*, or
  Finder's Files tab with the device connected) as `ios/`, `android/` or `vita/` - it is unpacked or decrypted when the
  game starts. The game runs at the display's rate (120 Hz on ProMotion screens), keeps the menus clear of the notch or
  punch hole, and with **Layout: Auto** takes the iPhone layout on a small screen and the iPad layout on a large one -
  on a foldable it changes as you fold or open it.
- **Android:** install the APK. The setup can pick files on the phone (an `.ipa`, the APK and OBB, a Vita dump
  archive); folders have to be copied over USB into `Android/data/local.preservation.chaosringsomega/files/`, in an
  `ios/`, `android/` or `vita/` folder. Since v0.5.0 each release installs over the one before; coming from an older
  build, uninstall it first, one last time (that deletes the copied game files and saves, so keep a copy).

You can also put your copy in place by hand - see [Where things are stored](#where-things-are-stored).

## Settings

Everything is in **Options** (START, or V). Its pages are **Game, Sound, Display, Detail, Cheats** and **Graphics**;
switch pages with **L / R** (PgUp / PgDn). *Original Presentation* on the Display page puts every display and graphics
option back to the original's look.

**Sound** - Master Volume, BGM, Sound Effects and Voice Volume (a voice line plays at the new level), and a Sound Test.

**Display**

| Setting | Choices |
|---|---|
| Display | Window, Fullscreen, Borderless (also F11 or Alt+Enter, for the session) |
| Resolution | from 1024 × 768 up; Desktop when borderless |
| Aspect | 4:3 or Wide |
| Layout | Auto (follows your copy), iPad (4:3), iPhone (3:2), Vita or Android (16:9) |
| Painted Rooms | Original, or Fill - the painted backgrounds zoomed until they cover a wide screen, still following the player and the scripted pans |
| VSync | On / Off |
| Frame Rate | 30, 60, 120, 144 or Unlimited. The game runs at its own 20 frames a second; characters, cameras and menus are drawn moving smoothly between them. |
| Camera Cutout | phones: Avoid (menus clear of the notch), Black Bars, Ignore |

**Graphics** (most need the Vulkan renderer)

| Setting | Choices |
|---|---|
| Render Scale | the frame rendered smaller or larger, then scaled to the window |
| Anti-aliasing | Off, MSAA, or Temporal (jittered frames accumulated) |
| Upscaler | Off, FSR 3.1 (built in), FSR 4, DLSS (own builds only), MetalFX (macOS 13+ / iOS 16+) |
| Upscale Mode | Native AA (DLAA with DLSS), Quality, Balanced, Performance, Ultra Perf. |
| Sharpness | FSR's sharpening strength |
| Text Outline | Original (the game's eight offset copies) or Fixed (one smooth outline) |

**FSR 4** (Linux and Windows, AMD RX 6000 series or later): AMD only ships it as Windows DLLs that can't be bundled here.
Put `amd_fidelityfx_loader_vk.dll` and `amd_fidelityfx_upscaler_vk.dll` from AMD's
[FSR SDK 2.4](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases/tag/v2.4.0) (`Kits/FidelityFX/signedbin/`)
into `fsr4/` in the game folder - its `README.txt` says where each comes from - and on Linux also `libffx_vk_linux.so` from
[ffx-vk-linux](https://github.com/DuIslingr/ffx-vk-linux), which runs AMD's DLLs natively, no Wine. `amdvkffx64.dll` from
AMD's Windows driver package is optional. **DLSS** isn't in the downloads: NVIDIA's library is proprietary and can't ship
with GPL code, but you can build it in for your own use ([docs/DEVELOPMENT.md](docs/DEVELOPMENT.md)).

**Detail**

| Setting | Choices |
|---|---|
| HD Textures / HD Models | your replacements, see [HD textures and HD models](#hd-textures-and-hd-models) |
| Smooth Models | rounder models (4x / 9x triangles), hard edges kept |
| Anisotropic Filtering | Off, 2x, 4x, 8x, 16x - textures stay sharp on floors and walls seen at an angle |
| Texture Filtering | Smooth, or Sharp (the world's textures as square pixels up close; menus stay smooth) |

**Fonts:** the text is drawn with a system font, as the iOS game does - Noto Sans CJK (its Japanese, Chinese or Korean face
for each language), Hiragino on macOS, Yu Gothic on Windows; with the Vita copy as the game, its own fonts. A `.ttf`,
`.otf` or `.ttc` in `font/` in the game folder takes their place (for Japanese, Chinese and Korean the first by file name
with their characters; a font without CJK characters is used only for the Latin languages).

## Controls

A controller plays as the Vita does. The face buttons go by position, so on an Xbox pad ○ is B, × is A, △ is Y and □ is X.
○ confirms and × cancels, as in the Japanese release; **Options > Game > Swap ○ and ×** turns that round.

| Button | On the field | In menus and dialogue | In puzzle rooms |
|---|---|---|---|
| Left stick / D-pad | walk (the stick past half way runs; the D-pad runs, as on the Vita) | move the cursor (held, a list repeats) | walk |
| ○ | examine / talk | confirm, turn the page | examine |
| × | - | cancel, back | - |
| △ | open the Camp (Vita layout: the corner bar - D-pad picks, ○ presses, × shuts) | close the Camp (Vita layout: × does) | open the Camp |
| □ | - | skip a scene's text (until a choice); hold for a fast staff roll | press "Skip" once it shows, else the pair's ability |
| L / R | - | previous / next page; the Camp's categories, member and Status views; the shop's member and count | - |
| START | Options | close Options | restart the puzzle |
| SELECT | the corner bar (field menu) | - | the puzzle's help |
| Right stick / R3 | - | - | a touch pointer: the stick moves it, R3 held is the finger |

**Keyboard**

| Key | What it does |
|---|---|
| W A S D (Shift runs) | walk; in menus, the cursor, as the arrow keys |
| E / Enter / Space | examine, confirm, turn the page |
| Esc / Backspace | cancel, back, answer No (on the field itself and the title, Esc and Android's Back ask "Quit the game?" first) |
| K / R | the Camp / the corner bar |
| X | skip a scene's text (hold) |
| V | Options |
| A | the achievements list (on the title screen) |
| PgUp / PgDn (Q / E in Options) | pages |
| T, F5, F6 | puzzle rooms: the ability straight ahead, retry, help |
| F3 | Control Hints on / off (also **Options > Game**) |
| F11 or Alt+Enter | windowed / fullscreen for this session (desktop only) |

**Mouse and touch**

- The mouse does everything the original takes by touch: plates, buttons, the dialogue, the corner button; drag to push
  a block in puzzle rooms. A controller hides the mouse cursor; moving the mouse brings it back.
- On the field, put a finger (or the mouse) down anywhere and drag: a pad appears where it went down and the leader walks
  the way it points, running when it's pulled further out. With something in reach, the "!" button in the bottom right
  corner examines or talks.

## Gameplay options

Under **Options > Game**:

- **Field Speed** - walking the field 2x to 5x as fast; scenes, talk and menus keep their pace. `--field-speed <n>` for
  one run.
- **Battle Speed** - battles 2x to 5x as fast. `--battle-speed <n>` for one run.
- **Control Hints** - the key help and status overlay.
- **Quit Game** - asks first, then quits (desktop).

**Cheats** (**Options > Cheats**; the port's own, off by default): Infinite HP, Infinite MP, Max Oz, an EXP multiplier,
Always First Strike, No Random Battles (the story's battles still come), One-Hit Kills and a Full Break Gauge.

**Achievements:** the original's 32 achievements are earned as in 3.1.0 and announced with the Android release's banner.
The list opens from the title screen's achievements button (or A).

## Languages and fan translations

**Text Language:** the 3.1.0, Android and Vita copies carry eight languages; the 1.0.0 copy has Japanese and English.

**Menu Language:** the port's own text - its options, the first start's setup and the Vita and iOS save import - in English,
Japanese, French, German, Spanish, Chinese (simplified and traditional), Korean and Russian. Auto, the default, follows the
text language.

**Fan translations:** a translation of the game's text, in `translation/` in the game folder. It doesn't replace anything:
it is a language of its own after the game's eight - for example "Русский" in **Options > Game > Text Language**
("Español (fan translation)" where the game has that language too) - and English stays. The scripts run from the game's own
files; only the text, and any art the translation redrew, are read from it. It can be:

- the translated files themselves, as extracted from the Vita's `cro.psarc` - `sys.evt` and the areas' `.evt` files (plus
  any redrawn `.gxt`) - in a folder named by its language, such as `translation/ru/`;
- a rePatch folder with the whole translated `cro.psarc` (`translation/ru/PCSG00499/CRO/resources/cro.psarc`);
- the `.7z`, `.rar` or `.zip` either comes in, dropped into `translation/`: unpacked into its own folder on the next start.

A message the translation lacks shows in English. `--translation <folder or file>` picks one elsewhere; `--language 8`
starts in it.

## HD textures and HD models

You can make sharper textures and better models from your own copy. They are for personal use: they are made from the
game's art, so keep them out of anything you share.

**HD textures**

1. `chaosrings --export-textures` writes every picture the game draws to `textures/export/` in the game folder as
   `<hash>.png` (`--export-textures <folder>` for somewhere else).
2. `python3 tools/hd_textures.py <game folder>` upscales them into `textures/hd/`, with waifu2x (`waifu2x-ncnn-vulkan`) and
   Real-ESRGAN (`--esrgan <folder>`) for 16-bit pictures; exports written somewhere else go in with `--source <folder>`.
   It needs Python 3 with NumPy and Pillow; `--help` lists its options.
3. Start the game: with `textures/hd/` present, HD Textures switches on by itself.

Any upscaler or image editor works: save the result under the same name in `textures/hd/`, keep its proportions (at least
the original size, up to 8192 a side) and keep it the right way up. It can be a `<hash>.png`, or a `<hash>.dds` from a
texture tool: BC1 / BC2 / BC3 (DXT1 / 3 / 5), BC4, BC5, BC7 or uncompressed 32-bit RGBA / BGRA, its first mip (a cube map
or an array is skipped). A picture that doesn't fit is skipped and the log says why. Exports made with Vita Assets on leave
`.cralias` files, so one upscale serves the game with or without the Vita's art.

**HD models**

1. `chaosrings --export-models` writes every model to `models/export/` as glTF 2.0 (`.glb`, with its skeleton, materials,
   pictures and animations). Blender opens them as they are.
2. Edit it, keeping the armature (bones are named `node_<n>...`) and the material names (`cr_mat_<n>...`). A material can
   take a picture of your own (PNG or JPEG, packed in the `.glb`).
3. Export as glTF 2.0 to `models/hd/<package>.glb` (`j009a.glb` for `j009a.bin`) and switch on **Options > Detail > HD
   Models**.

The game plays its own animations; up to four weights a vertex and 255 joints a mesh are read.

## Saves

Both scenarios share one save, `data.dat`, as in the original; `save1.dat` / `save2.dat` from older versions are folded into
it once. The title screen's "resume from last saved point" uses what the end of a scene or an encounter saved, as the
original does.

**Vita and iOS saves:** on the title screen open **Options > Game > Import Vita/iOS Saves**, choose the folder of your
decrypted Vita saves or your iPhone / iPad saves, and confirm. On Android, which can't pick folders, choose a `.zip`, `.7z` or `.rar` of that folder instead. Existing saves
are backed up first, and no Python is needed. Details and the optional command-line converter:
[docs/VITA_SAVES.md](docs/VITA_SAVES.md).

## Where things are stored

**Your files** - settings (`settings.ini`), saves (`data.dat`) and the log (`chaosrings.log`) - go in a `user/` folder next
to the game (next to the `.AppImage` file for the AppImage), so moving or deleting the game folder takes them along. Where
that folder can't be written to (a system install), and on macOS, iOS and Android, they go to the profile folder instead:

| System | Profile folder |
|---|---|
| Linux | `~/.local/share/preservation/ChaosRingsOmegaHD/` |
| Windows | `%APPDATA%\preservation\ChaosRingsOmegaHD\` |
| macOS | `~/Library/Application Support/preservation/ChaosRingsOmegaHD/` |
| Started from RecompLauncher | `recompdata/` in the game's folder |

The first start with a `user/` folder copies (never moves) the profile folder's saves and settings into it. Under
RecompLauncher, saves made elsewhere aren't moved: copy `data.dat` (and `settings.ini`) into `recompdata/` yourself, or use
the launcher's *Open Saves Folder*.

**The game folder** is the folder holding `chaosrings` (`chaosrings.exe`, `chaosrings.app` - or its `Contents/Resources/` -,
the `.AppImage`); on Android `Android/data/local.preservation.chaosringsomega/files/`, and under RecompLauncher
`recompdata/game/`. To put your copy in by hand, give it one folder per release (the downloads come with these folders made,
each with a `README.txt`):

```
<game folder>/
├── chaosrings                  (or chaosrings.exe, chaosrings.app, the .AppImage)
├── ios/ChaosRingsOmegaHDeng.app/          the iPad .app (1.0.0 or 3.1.0), or Payload/ChaosRingsOmegaHDeng.app/, or the .ipa
├── android/                               the .obb and the 1.1.6 APK (or its classes.dex), or the .xapk / .apks
├── vita/PCSG00499/                        the installed title (CRO/resources/cro.psarc, CRO/sound/*.psarc)
├── fsr4/                                  optional: AMD's FSR 4 files
├── font/                                  optional: your own font
├── translation/                           optional: a fan translation
├── textures/  models/                     optional: your HD textures and models
└── user/                                  your settings, saves and log
```

- A copy may sit one or two folders deeper, as it was unpacked; the folder names below `ios/`, `android/` and `vita/` don't
  matter.
- Files put in as they come are unpacked when the game starts, with a progress window, and that same start goes on with the
  game: an `.ipa` in `ios/`, an `.xapk` or `.apks` in `android/` (an `.apks` needs the OBB put in too), and a NoNpDrm dump in
  `vita/` still encrypted (its `app/`, plus `addcont/` for the Prequel Trilogy, decrypted into `vita/PCSG00499/`) - on a
  phone too. Each needs room for the unpacked copy; what you put in can be deleted afterwards.
- Older places still work: `dataHD/`, `data/`, `ChaosRingsOmegaHDeng.app/` or `Payload/` straight in the game folder.
- If nothing is found, the game tells you where it looked; put the files in and choose *Look again* - no restart needed.

**Command line** (`--help` lists everything): `--windowed`, `--fullscreen`, `--borderless`, `--resolution <W>x<H>` or
`--width` / `--height`, `--layout`, `--renderer vulkan|gl`, `--fps`, `--upscaler` and `--upscale-mode`; `--data <iOS data>`,
`--vita <folder>|none`, `--android <folder>|none` and `--translation <folder>` (a copy somewhere else; also pickable in
**Options > Game**, kept in `settings.ini`); `--portable`, `--per-user` and `--user-dir <folder>` (where your files go);
`--set <key>=<value>` (any `settings.ini` setting for one run, not saved unless you change it in Options); and
`--game <copy>`, which puts a copy in place as the setup does, then starts. For launchers, `--prepare --game=<copy>` does
that alone, without a window, printing `progress <0-1> <text>` lines (exit code 0 = set up or already, 1 = failed,
2 = bad arguments - no copy given and none set up, or the pick isn't a copy - 3 = stopped).

## Reporting a problem

Open an [issue](https://github.com/DuIslingr/CRO-U/issues) and say what you did, what you expected and what happened. Attach
`chaosrings.log` from your [user folder](#where-things-are-stored) (on iOS it is in the app's folder in the Files app; on
Android in the game folder, `Android/data/local.preservation.chaosringsomega/files/`), say where in the game it happened and, if you can, add a
save from just before it (`data.dat`). Mention which copy of the game you use, your system, GPU and driver.

**Never attach game files** or your copy of the game.

## For developers

CRO-U is C++17 on SDL3, with Vulkan and OpenGL renderers; it builds with CMake for all five systems, and every push is built
by CI. How to build it, the tests, the tools and the reverse-engineering setup are in
**[docs/DEVELOPMENT.md](docs/DEVELOPMENT.md)**; the other documents in [docs/](docs/) cover the technical details.

## Legal

CRO-U is a fan preservation project. It is not affiliated with, endorsed or sponsored by Square Enix or Media.Vision. *Chaos
Rings Ω* and all related names, characters and game content are their trademarks and copyrights. This repository contains no
game assets; you supply the game yourself.

## License

CRO-U's own work is under the GNU General Public License, version 2 or (at your option) any later version - see
[LICENSE](LICENSE). The macOS `.app` is GPL-3.0, because the Vulkan loader and MoltenVK it carries are Apache-2.0.
Third-party components keep their own licences - see [THIRD_PARTY.md](THIRD_PARTY.md).

## Credits

CRO-U stands on a lot of other people's work.

**The base**

- **[CR1:U](https://github.com/DuIslingr/CR1-U)**, the port of the first *Chaos Rings* - CRO-U began from its engine, and
  the two still share it.

**Contributors**

- **[metastigma](https://github.com/metastigma)** - fixes, reports, testing and a Russian translation of the options;
  several features came from their fork (the Text Outline option, smoother menu fades, the Camp's face boards on Back,
  the leader's depth flicker, the smooth battle loops).
- **[Xarishark](https://github.com/Xarishark)** - RecompLauncher support: the launcher's setup step, its data folder and
  settings.
- Everyone who reported a problem in [Issues](https://github.com/DuIslingr/CRO-U/issues).

**Code used or ported** (each under its own licence, see [THIRD_PARTY.md](THIRD_PARTY.md))

- **FAAD2** 2.11.1 (Nero AG and contributors) - AAC music; **LibAtrac9** by Alex Barney - the Vita's ATRAC9 voices and
  music; **vgmstream**'s HE-VAG prediction table - the Vita's sound effects.
- **AMD FidelityFX / FSR SDK** - FSR 3.1's GPU passes and FSR 4's API headers; **ffx-vk-linux** - AMD's FSR 4 DLLs on
  Linux.
- **stb** (stb_truetype, stb_vorbis, stb_image, stb_image_write) by Sean Barrett; **cgltf** by Johannes Kuhlmann - the HD
  models; **bcdec** by Sergii Kudlai - `.dds` HD textures.
- **SDL 3** (built from source), **zlib**, **libarchive** - the window, input and sound; Android's and Windows' compression;
  the setup's archives.
- **Vita3K** - the setup's Vita program (SELF) decryption follows its `packages/sce_utils.cpp` (GPL-2.0-or-later). The Vita
  file-system (PFS) decryption is the project's own, written from a description of the format (CR3-U's clean-room
  rewrite).

**Studied** (nothing of theirs is included)

- The iPad 1.0.0 and 3.1.0 programs and the Vita's `eboot.bin`, read from the developers' own copies, and recordings of
  the original being played - what the port is checked against
  ([docs/REFERENCE_VIDEO_CHECKS.md](docs/REFERENCE_VIDEO_CHECKS.md)).

**Tools** - **[Ghidra](https://ghidra-sre.org/)** (reading the original programs), **Blender** (the HD models' round trip),
**waifu2x-ncnn-vulkan** and **Real-ESRGAN** (the HD texture upscaler), **Python** with NumPy and Pillow.

**Made with AI** - CRO-U was made almost entirely with AI - Claude (Anthropic), through Claude Code - directed, tested and
reviewed by a human.
