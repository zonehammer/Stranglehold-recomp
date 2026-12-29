<p align="center"><img src="docs/banner.jpg" alt="Stranglehold Recompiled - native PC port" width="100%"></p>

# Stranglehold Recompiled

<p align="center">
  <a href="https://ko-fi.com/zonehammer"><img src="docs/ko-fi.svg" alt="Brought back a favourite? These ports are free. If you're having fun, buy me a coffee and help fuel the next one: ko-fi.com/zonehammer" width="100%"></a>
</p>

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

**1.0.1: playable.** The game runs natively from the title screen through
the menus into gameplay, with a controller or keyboard and mouse. Please report anything
that goes wrong (the launcher has a bug report button).

### What's new in 1.0.1

- **Cheats:** God mode, One-hit kills, Infinite Tequila Time and Fast Tequila Bombs, in the
  launcher's Cheats section and the F1 menu's Cheats tab. They use the game's own settings
  and take effect when the game starts.
- **Linux / Steam Deck / ROG Ally (Bazzite) installs work again:** 1.0.0's Linux build stopped
  at "set JWSH_HOST_XENONRECOMP".
- The **Button prompts** choice (Automatic / Xbox / PlayStation / keyboard and mouse) is now in
  the launcher and the F1 overlay (1.0.0 only had it in stranglehold.ini).
- The README lists every feature.

### What's new in 1.0.0

- First public release.
- **True 1:1 mouse aim:** the mouse turns the camera directly, like a PC game (raw input, no
  stick dead zone or acceleration). Turn the game's aim assist off when you use it.
- **HD button icons:** the game's blurry button icons are replaced with sharp HD ones, as
  Xbox, PlayStation or keyboard and mouse icons (F1 > Button prompts; Auto picks keyboard and
  mouse with no controller, PlayStation with a PlayStation pad). The keyboard set shows the
  keys and mouse buttons you have bound. The HUD's D-pad is replaced too.

## Features

Everything is set in the launcher before you play, or in game in the **F1** overlay (on a
controller: hold **Back + Start**; D-pad / stick to move, A to pick, B to go back, LB / RB for
tabs).

**Display and graphics**
- Frame rate from 30 (the game's own) up to 360, 40 FPS for handhelds, or match your monitor;
  **F6** cycles it in game. Even frame pacing with V-Sync on (no judder at 40 FPS on 120 Hz
  screens).
- Rendering at 720p (the game's own), 1440p or 4K.
- **Field of view** slider, 50-160 degrees (90 is the game's own; aiming still zooms in from it).
- Anti-aliasing: FXAA, FXAA extreme or SMAA.
- Scaling to the window: bilinear, AMD CAS sharpening, AMD FSR or NVIDIA Image Scaling (with
  a sharpness slider).
- 16x texture filtering (sharper floors and walls at an angle).
- Fullscreen (**F11**), V-Sync, and the display to open on.
- Picture: brightness, contrast, gamma and colour, plus screen filters (Hong Kong Grit,
  Tequila Time, Comic Ink, Old Reel, Arcade, Noir, Vivid) with a strength slider.
- **Handheld preset** (one button): 720p, FSR, FXAA, 40 FPS, V-Sync and shaders built before
  play, for the ROG Ally and similar.

**Controls**
- Any controller (several at once all drive player 1), with vibration.
- Keyboard and mouse: every key and mouse button can be rebound (launcher: **Key / mouse...**,
  or F1 > Controls).
- **True 1:1 mouse aim** (see below), with sensitivity and invert Y.
- **HD button icons**: sharp Xbox, PlayStation or keyboard and mouse icons in place of the
  game's blurry ones, including the HUD's D-pad. **Button prompts** picks the set; Automatic
  uses keyboard and mouse with no controller, PlayStation with a PlayStation pad, else Xbox.
  The keyboard set shows the keys and mouse buttons you have bound. Takes effect at the next
  start.

**Cheats**
- God mode, One-hit kills, Infinite Tequila Time and Fast Tequila Bombs (launcher Cheats
  section, F1 > Cheats). They take effect when the game starts.

**Other**
- Skip the intro movies; game language (English, German, French, Spanish, Italian).
- Achievements with pop-ups.
- Saves in `game\hdd`, backed up at each start (the last 10 kept); export and import saves
  (including from Xenia) in the launcher.
- Shader cache, so effects only stutter the first time; optional building of every cached
  shader before play.
- Screenshots with **F12**; FPS counter.
- The launcher checks for updates, updates in one click (your saves and settings stay),
  frees up disk space and makes a bug report.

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
