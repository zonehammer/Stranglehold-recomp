<p align="center"><img src="docs/banner.jpg" alt="Stranglehold Recompiled - native PC port" width="100%"></p>

# Stranglehold Recompiled

A native Windows port of **John Woo Presents Stranglehold** (Xbox 360, 2007,
Midway Chicago / Midway Games) made by **static recompilation**: the game's PowerPC code is
translated to C++ and compiled for x64, then run on a small runtime that plays the part of the
console. Graphics and audio use [Xenia](https://github.com/xenia-project/xenia)'s GPU and audio
emulation; the recompiler is [XenonRecomp](https://github.com/hedge-dev/XenonRecomp).

It is built on the runtime, launcher and tools of
[Fracture Recompiled](https://github.com/zonehammer/fracture-recomp),
[Dark Sector Recompiled](https://github.com/zonehammer/darksector-recomp),
[Fight Night Champion Recompiled](https://github.com/zonehammer/fightnight-recomp),
[Conan Recompiled](https://github.com/zonehammer/conan-recomp) and
[WET Recompiled](https://github.com/zonehammer/wet-recomp).

**This repository contains no game data.** You need your own copy of Stranglehold for
Xbox 360. The build extracts your disc and generates the C++ on your machine; nothing
derived from the game is ever committed.

## Status

**1.0.0: first release, playable.** The game runs natively from the title screen through
the menus into gameplay, with a controller or keyboard and mouse. Please report anything
that goes wrong (the launcher has a bug report button).

### What's new in 1.0.0

- First public release.
- **True 1:1 mouse aim:** the mouse turns the camera directly, like a PC game (raw input, no
  stick dead zone or acceleration). Turn the game's aim assist off when you use it.
- **HD button icons:** the game's blurry button icons are replaced with sharp HD ones, as
  Xbox, PlayStation or keyboard and mouse icons (F1 > Button prompts; Auto picks keyboard and
  mouse with no controller, PlayStation with a PlayStation pad). The keyboard set shows the
  keys and mouse buttons you have bound. The HUD's D-pad is replaced too.

## Installing (Windows 10/11, 64-bit)

You need your own Stranglehold disc image, or the folder of an already extracted disc, and
about 12 GB of free space.

1. Download **StrangleholdSetup.exe** from the
   [latest release](https://github.com/zonehammer/Stranglehold-recomp/releases/latest).
2. Run it, choose your disc image (or extracted folder) and a folder to install to, and press
   **Install**. It downloads the build tools it needs (Git, CMake, Ninja, Clang, Python),
   gets this source code, extracts your disc and builds the game on your PC. The first build
   takes a while (10-30 minutes).
3. Start **Stranglehold Recompiled** from the desktop shortcut: the launcher has the settings,
   then press **Play**. In game, F1 opens the settings overlay.

The launcher's **Check for updates** / **Update now** gets and builds new releases; your
saves and settings stay.

### Mouse aim

With **Native mouse look** on (F1 overlay, on by default) the mouse turns the camera 1:1,
like a PC game: no stick dead zone or acceleration. **Turn the game's aim assist off in its
options when you play with the mouse**, or it will pull your aim away from where you point.
Mouse sensitivity and invert Y are in the F1 overlay.

## Building by hand

1. Install [Python 3](https://www.python.org/downloads/) (tick "Add python.exe to PATH"),
   [Git for Windows](https://git-scm.com), CMake and Ninja (`pip install cmake ninja`) and
   the latest **llvm-mingw** release (`llvm-mingw-<date>-ucrt-x86_64.zip` from
   [github.com/mstorsjo/llvm-mingw/releases](https://github.com/mstorsjo/llvm-mingw/releases)),
   unzipped with its `bin` folder on your `PATH`.
2. Build:

   ```bat
   git clone --recursive https://github.com/zonehammer/Stranglehold-recomp.git
   cd Stranglehold-recomp
   python tools\build.py --iso "D:\path\to\Stranglehold.iso"
   ```

   This extracts the disc into `game\extracted`, recompiles `default.xex` into
   `generated\ppc` and builds everything.
3. Run `build\runtime\StrangleholdLauncher.exe` (settings, then Play) or
   `build\runtime\StrangleholdRecomp.exe`. Problems: include `stranglehold.log` (next to the exe).

## How it works

1. `tools/prepare_game.py` extracts the disc into `game/extracted/`.
2. A patched XenonRecomp translates `default.xex` into C++ files in `generated/ppc/`,
   guided by `config/JWSH_config.toml` and `config/JWSH_switch_tables.toml`
   (`tools/fix_switch_bounds.py` sizes functions whose jump tables run past the
   analyser's estimate).
3. `runtime/` provides what the console did: guest memory, threads and synchronisation,
   files, input, achievements and the kernel/XAM functions.
4. The GPU commands the game submits run through Xenia's command processor and shader
   translator; XMA audio is decoded by Xenia's decoder and played with XAudio2.

## Credits

- Icon and banner art ("Bullet Symphony"): zonehammer.
- [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) (hedge-dev): the recompiler.
- [Xenia Canary](https://github.com/xenia-canary/xenia-canary): the resolve readback /
  downscale and the reference for host occlusion queries.
- [FNC Reborn](https://github.com/whompay/FNCReborn): fixes carried over from Fight Night
  (vector multiply-add rounding, EDRAM ranges).
- [Xenia](https://github.com/xenia-project/xenia): GPU and audio emulation, and the
  reference for the console's behaviour.
- [SDL2](https://www.libsdl.org/), [Dear ImGui](https://github.com/ocornut/imgui),
  [FFmpeg](https://ffmpeg.org/), [NVIDIA Image Scaling](https://github.com/NVIDIAGameWorks/NVIDIAImageScaling).

## Legal

Stranglehold Recompiled's own code is released under the [MIT licence](LICENSE); the third-party
projects keep their own licences. This project contains no game code or assets and is
intended for people who own a legitimate copy of Stranglehold. It is not affiliated
with or endorsed by Midway, Warner Bros. or Tiger Hill Entertainment. Stranglehold is a
trademark of its respective owner.
