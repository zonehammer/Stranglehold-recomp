# Stranglehold Recompiled: handover sheet

For the next agent picking this up. Started 16 Dec 2026 from a copy of the Fracture repo
(zonehammer/fracture-recomp, version 0.0.4), following the user's recomp playbook.

## 1. What this is

A native Windows port of **John Woo Presents Stranglehold** (Xbox 360, Midway Chicago,
Unreal Engine 3, title ID `4D5707D2`), built like the user's other recomps (WET, Conan,
Fight Night Champion, Dark Sector, Fracture):

- XenonRecomp translates the game's PowerPC code to C++ (`generated/ppc`).
- Our runtime supplies the kernel/XAM layer (`runtime/src/kernel`).
- Xenia's GPU and audio code (`thirdparty/xenia`, patched by `patches/`) renders and plays sound.

Naming: JWSH for code and switches (`JWSH_*` environment switches, `GAME_JWSH`, `jwsh::`
namespace, `jwsh_*` helpers), Stranglehold for products and files (`StrangleholdRecomp.exe`,
`StrangleholdLauncher.exe`, `StrangleholdSetup.exe`, `stranglehold.log`, `stranglehold.ini`).
Fracture's own hooks stay in the tree behind `GAME_FR` (now 0) and compile out; files kept
under their old names: `runtime/src/fr_pause.cpp`, `runtime/src/kernel/fr_imports.cpp`
(generic imports, not Fracture-only). The launcher's Character group is `GAME_FR` only.
Generic blocks turned on for JWSH: adaptive_watch forced off and hidden, the console's
startup notifications (xam.cpp).

## 2. User's PC

- Disc image: `H:\Strangehold Recomp\John Woo Presents Stranglehold.iso`
- Repo: `H:\Strangehold Recomp\stranglehold-recomp`
- Extracted disc: `game\extracted` in the repo (963 files, 7.17 GB, game partition at
  0xFD90000). Top level: `default.xex`, `StrangleholdGame\` (CookedXenon packages),
  `Splash\`, `$SystemUpdate\`.
- User's icon / art: `H:\Strangehold Recomp\Artwork` ("Bullet Symphony"; `launcher/game.ico`
  and `docs/banner.jpg` are made from it).
- Fracture template clone for reference: `H:\Strangehold Recomp\_template_fracture`.

## 3. default.xex

- Retail encrypted, basic compression. Decrypted image 0x1470000 bytes, base 0x82000000,
  valid MZ/PE (`python tools\xex_unpack.py game\extracted\default.xex game\default`).
- Execution ID: title 4D5707D2, media 00A5CD57, version 3 / base version 3.
- Sections: .rdata 82000400, .pdata 82342000 (0xA64D0), BINKBSS 823E8600,
  **.text 823F0000 (0xE88E34)**, **BINK 83279000 (0x11AB4, code)**, .data 83290000,
  .XBMOVIE, .tls, BINKDATA, .idata 833F0000, .XBLD, .reloc.
  Two code sections (.text and Bink's), unlike Fracture's ~35.
- Imports: 240 functions (151 xboxkrnl, 89 XAM) and 10 xboxkrnl variables
  (VdHSIOCalibrationLock, KeTimeStampBundle, VdGpuClockInMHz, KeCertMonitorData,
  VdGlobalDevice, XexExecutableModuleHandle, KeDebugMonitorData, ExThreadObjectType,
  ExLoadedCommandLine, XboxKrnlVersion).

## 4. State

Phases 1-3 done (repo, extract and unpack, recompile). Next: phase 4 (stubs, runtime, first boot).

Recompiler config (config/):
- Register helpers (unique pattern matches): savegprlr 0x82CB31B0, restgprlr 0x82CB3200,
  savefpr 0x82CB49E0, restfpr 0x82CB4A2C, savevmx 0x82CB8EA0 / 0x82CB8F34 (64),
  restvmx 0x82CB9138 / 0x82CB91CC (64).
- setjmp 0x82CB6E90 (7 callers), longjmp 0x82CB6A10 (18 callers; restores from r7). Saves
  r1, lr, cr, r13-r31, f14-f31; no vector registers.
- Switch tables: 976 from XenonAnalyse, 0 more from find_jump_tables.py, 2 from
  find_inline_tables.py. 353 functions widened by fix_switch_bounds.py (4 passes).
- Result: 595 generated files, no `// ERROR` lines, no unknown instructions, no traps,
  135 "falls through" tail calls. All files pass a clang syntax check.

XenonRecomp patch changes for Stranglehold (patches/xenonrecomp-jwsh.patch):
- **Hang fix:** the gap walk in Recompiler::Analyse landed at 0x8279D8B8, inside .pdata
  function 0x8279CC58..0x8279DD2C, and Function::Analyze from there never finished (25 min,
  45 GB). Gaps that start inside a .pdata function now skip to its end (159 skipped, logged
  to stderr); a gap analysed as empty skips one instruction. A recompile now takes 30 s.
- vpkuhus / vpkuhus128 (25 uses), as vpkuwus one size down.
`tools/prepare_game.py` and the save paths use title ID 4D5707D2.

## 5. Rules from the user

See the playbook: never commit game data or generated code; ask before pushing, before
speculative tests and before long bug chases (30 minutes); one test build at a time with
numbered checks and `set` switches; fetch the logs yourself and copy them aside; full
Command Prompt commands every rebuild; Windows CI green before asking for a build; full
release notes with every release.

## 6. Credits to keep in the README

XenonRecomp, Xenia / Xenia Canary, FNC Reborn (fixes inherited through Fight Night).
Stranglehold is © its owners; developed by Midway Chicago.
