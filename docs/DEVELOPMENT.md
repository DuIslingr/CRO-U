# Developing CRO-U

How to build CRO-U, test it, and find your way around the project. For playing it, see the [README](../README.md).

## Building

The build is CR1:U's: C++17, SDL3 (built from source at the commit `engine/CMakeLists.txt` names), Vulkan or OpenGL.

```sh
cd engine
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build
build/chaosrings
```

Put your copy of the game in `engine/build/` (or the folder you start it from), as the README's
[Where things are stored](../README.md#where-things-are-stored) describes.

| Platform | How to build | Renderers and upscalers |
|---|---|---|
| Linux | as above | Vulkan, OpenGL 3.3; FSR 3.1, FSR 4, DLSS (with the SDK) |
| Windows 10+ (x64) | MSVC and Ninja from a Developer prompt, plus the [Vulkan SDK](https://vulkan.lunarg.com/) for Vulkan; or from Linux with [llvm-mingw](https://github.com/mstorsjo/llvm-mingw): `-DCMAKE_TOOLCHAIN_FILE=cmake/llvm-mingw-x86_64.cmake` (a relative toolchain path is taken from the build folder, then from `engine/`). CMake builds SDL3 and zlib | Vulkan, OpenGL 3.3; FSR 3.1, FSR 4, DLSS (MSVC, with the SDK) |
| macOS 11+ (Apple silicon and Intel) | Xcode's command-line tools, Ninja and the [Vulkan SDK](https://vulkan.lunarg.com/) (MoltenVK is copied into the `.app`); add `"-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64"` for both | Vulkan (MoltenVK: macOS 12+, its minimum), OpenGL 3.3; FSR 3.1, MetalFX (macOS 13+) |
| Android 7+ (arm64, x86-64) | the Android SDK and NDK: SDL at the commit `engine/CMakeLists.txt` fetches in `android/SDL` (`git init android/SDL && cd android/SDL && git fetch --depth 1 https://github.com/libsdl-org/SDL.git 59ccf612c1ee00e3845947503ead7da3f46f6615 && git checkout FETCH_HEAD`), then `gradle assembleRelease` in `android/` | OpenGL ES 3.0 |
| iOS 15+ (iPhone, iPad; arm64) | macOS with Xcode and the [Vulkan SDK](https://vulkan.lunarg.com/) (for glslc), plus a [MoltenVK release](https://github.com/KhronosGroup/MoltenVK/releases)'s `MoltenVK-ios.tar`: `cmake -S engine -B build-ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0 -DCR_MOLTENVK=<its MoltenVK folder>`, then build `chaosrings` (unsigned: `CODE_SIGNING_ALLOWED=NO`). The CI's `.ipa` is unsigned - sideload it with AltStore, Sideloadly or the like, which sign it with your Apple ID | Vulkan (MoltenVK, linked in), OpenGL ES 3.0; FSR 3.1, MetalFX (iOS 16+) |

- `-DCR_GLES=ON` builds the desktop game on OpenGL ES 3.0, as Android runs it (Mesa has it), to test that path without a
  device.
- **DLSS:** NVIDIA's [DLSS SDK](https://github.com/NVIDIA/DLSS) via `-DCR_DLSS_SDK=<its checkout>` (or in
  `engine/third_party/dlss/`), its runtime copied next to the game. CI builds it on Linux and Windows to prove it works but
  never uploads those builds: a DLSS build is for your own use.
- Every push is built for all five systems by `.github/workflows/build.yml`; a `v*` tag publishes a release. The Linux
  release is a `.tar.gz` (the main, portable download) with an AppImage beside it; Windows a ZIP; macOS a universal `.app`.

## Testing

- `ctest --test-dir engine/build` runs the unit tests (the Vita save and PFS readers, fonts, the atomic file writer, the
  interface text and its catalogs, HD textures, pose blending and battle animation, the text outline, ...).
- `chaosrings --selftest` checks the game logic against your own copy (iPad 1.0.0 and 3.1.0, iPad + Vita, Vita alone);
  `--explore n [scenario]` plays a scenario by itself to its ending. Both keep to the per-user folder (set
  `XDG_DATA_HOME` to isolate a run) unless `--user-dir` says otherwise.
- `--capture <map> <out.bmp>` draws one frame headless (`SDL_VIDEODRIVER=offscreen`), with many `--...-view` and `CR_CAPTURE_*`
  aids for menus, battles and scenes; `CR_CAPTURE_SIZE=<W>x<H>` sets its size.
- `crtool gltfcheck` checks an HD model's glTF round trip.
- When a string the interface translates (`tr("...")`) moves or is added, run `python3 tools/ui_strings.py` in `engine/`:
  the catalogs in `engine/lang/` record the files each string is in, and ctest checks them.

## Environment variables

For tests and unusual setups (the command-line flags cover the rest):

| Variable | What it does |
|---|---|
| `CR_DATA`, `CR_VITA`, `CR_ANDROID`, `CR_TRANSLATION` | a copy, the Vita copy, the Android copy or a fan translation somewhere else (as `--data`, `--vita`, `--android`, `--translation`) |
| `CR_FSR4_DIR` | AMD's FSR 4 files somewhere other than `fsr4/` |
| `CR_FONT` | a font file, ahead of `font/` and the system's |
| `CR_HD_TEXTURES`, `CR_HD_MODELS` | HD textures / models from another folder |
| `CR_SAVE_DIR` | saves and settings in another folder (tests) |
| `RECOMPLAUNCHER_DATA` | set by RecompLauncher: its data folder holds everything the port writes, and its `game/` is the only game folder |

All four ports (CR1:U, CRO-U, CR2-U, CR3-U) find their copies the same way.

## The project

| Path | What's in it |
|---|---|
| [`docs/FEATURES.md`](FEATURES.md) | what the port adds to the original |
| [`docs/STATUS.md`](STATUS.md) | each part of the port and the original's functions it follows |
| [`docs/ENGINE.md`](ENGINE.md) | the engine shared with CR1:U: building, tools, the viewer, systems such as achievements |
| [`docs/FORMATS.md`](FORMATS.md) | the game's file formats |
| [`docs/ANDROID.md`](ANDROID.md) | the Android release: what its APK holds, its screen layout |
| [`docs/VITA_SAVES.md`](VITA_SAVES.md) | importing Vita and iOS saves |
| [`docs/REFERENCE_VIDEO_CHECKS.md`](REFERENCE_VIDEO_CHECKS.md) | what was checked against recordings of the original |
| `engine/` | the C++17 / SDL3 engine and `crtool` |
| `tools/` | analysis and extraction tools; they work on your own copy |
| `recomplauncher.json` | how RecompLauncher sets the game up and starts it |

## Reverse-engineering setup

Three builds are the reference, all from your own copies (nothing of them is committed): the iPad 1.0.0 binary (with its own
symbols), the voiced iPad 3.1.0 binary and the Vita's `eboot.bin`. `tools/re_setup.sh <1.0.0 .app> <3.1.0 .app> <PCSG00499>`
builds a Ghidra project for each into `re/` (git-ignored), carrying function names between builds. Newer behaviour is
checked against 3.1.0. Never commit or share `re/` or `extracted/`.

## Contributing

Issues and pull requests are welcome. Keep game data out of everything you send: no files from the game, no screenshots
of its art beyond what a report needs, nothing generated from your copy.
