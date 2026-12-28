# What CRO-U adds

Everything CRO-U adds on top of the original game, and where to find it. Every addition is an option; the original's
behaviour is the default unless a line says otherwise. **Options > Display > Original Presentation** puts every display and
graphics option back to the original's look.

## Your copy of the game

- Plays from any one release: the iPad (1.0.0 or 3.1.0), Android (1.1.6) or PlayStation Vita copy - several combine, the
  iPad copy as the game and the others adding to it (**Options > Game > Vita Assets / Android Assets**).
- A first-start setup puts your copy in place: an `.ipa`, the APK and OBB (or `.xapk` / `.apks`), a Vita folder or a
  NoNpDrm dump (decrypted on the spot), on desktops and phones.
- Portable by default: your settings, saves and log in `user/` beside the game.
- Vita and iOS save import (**Options > Game > Import Vita/iOS Saves**, on the title screen).
- RecompLauncher support: one-step setup from the launcher (`--prepare --game=<copy>`), and everything kept in its data
  folder.

## Picture

- Vulkan renderer (OpenGL 3.3 / ES 3.0 as well) at any resolution, windowed, fullscreen or borderless (**Options > Display**).
- Frame rates of 30, 60, 120, 144 or unlimited, with characters, cameras and menus moving smoothly between the game's own 20
  frames a second (**Options > Display > Frame Rate**).
- Layouts of every release: iPad 4:3, iPhone 3:2, Vita and Android 16:9, and a wide aspect (**Options > Display**).
- Painted rooms zoomed to fill a wide screen (**Options > Display > Painted Rooms: Fill**).
- Upscaling: FSR 3.1, FSR 4 (AMD GPUs, with AMD's files), DLSS (own builds), MetalFX (Apple); render scale, MSAA or temporal
  anti-aliasing, sharpness (**Options > Graphics**).
- Anisotropic filtering, sharp or smooth texture filtering, rounder models (**Options > Detail**).
- A smooth, one-pass text outline (**Options > Graphics > Text Outline: Fixed**; the default).
- Phones: the menus kept clear of a camera notch or punch hole, or black bars (**Options > Display > Camera Cutout**);
  the iPhone layout on small screens and the iPad layout on large ones, following a foldable as it folds.
- HD texture replacements, made from your own copy with `--export-textures` and an upscaler (**Options > Detail > HD
  Textures**).
- HD model replacements as glTF 2.0, editable in Blender (**Options > Detail > HD Models**).

## Play

- Field and battle speeds from 2x to 5x (**Options > Game**).
- Controller support as on the Vita, with ○ / × swappable (**Options > Game > Swap ○ and ×**); every connected pad usable,
  the one pressed last in control.
- Keyboard and mouse controls, touch on phones and touch screens; a right-stick pointer for the puzzle rooms.
- Cheats, the port's own (**Options > Cheats**): Infinite HP, Infinite MP, Max Oz, an EXP multiplier, Always First Strike,
  No Random Battles, One-Hit Kills, a Full Break Gauge.
- Control hints on screen (**Options > Game > Control Hints**, or F3).
- Quit Game from the Options and the title screen, asking first (desktop).

## Text and sound

- The port's own text in nine languages: English, Japanese, French, German, Spanish, Chinese (simplified and traditional),
  Korean and Russian (**Options > Game > Menu Language**).
- Fan translations of the game's text as an extra language beside the original eight (`translation/`).
- Your own font (`font/`).
- Master, music, sound effect and voice volumes, with a voice line to set it by, and a sound test (**Options > Sound**).
- The original's 32 achievements, with their list and banners.

## Command line

- `--help` lists every flag. Every display and graphics option has one, and `--set <key>=<value>` sets any `settings.ini`
  setting for one run.
