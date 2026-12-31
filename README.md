# raymanm-pc-sdl

A portable engine for **Rayman M** (*Rayman Arena* in North America), built from the decompiled PC source of
[raymanM-pc-decomp](https://github.com/Torisutan/raymanM-pc-decomp) (the retail `RaymanM.exe`, rebuilt byte for byte). This fork
builds it with current compilers, takes out the copy protection, and replaces DirectX, Bink and the rest of the old Windows
parts with SDL3 and FFmpeg. The original engine structure (modules, names, data structures, coding style) is kept; every
departure is listed in [docs/DEVIATIONS.md](docs/DEVIATIONS.md).

You need your own copy of the game. This repository contains no game data and no executables.

| | | |
|---|---|---|
| <img src="docs/screenshots/menu.jpg" width="270" alt="Main menu"> | <img src="docs/screenshots/race-lagoon.jpg" width="270" alt="Race"> | <img src="docs/screenshots/race-factory.jpg" width="270" alt="Race"> |
| <img src="docs/screenshots/race-lagoon2.jpg" width="270" alt="Race"> | <img src="docs/screenshots/battle-palm.jpg" width="270" alt="Battle"> | <img src="docs/screenshots/battle-ly.jpg" width="270" alt="Battle"> |

## Status

Work in progress: there is no release yet. It runs on Windows and Linux, 32-bit and 64-bit x86, on ARM Linux (Raspberry Pi 4) and on macOS (Intel).

**Done:**

- Builds with current MSVC, clang and gcc; CD check and copy protection removed
- Same game to the last bit: engine state compared with the original's code in every frame of the test runs, on all 29 race
  and battle levels
- Window, input, gamepads (also plugged in later), force feedback, files and sound through SDL3
- Linux, macOS and 64-bit: the same game to the last bit there too; Linux not yet tried with a graphics card and sound, macOS not with
  sound and input
- LAN play from the main menu of both games, between all these systems (who opens the game must allow it in the firewall of Windows)
- One renderer on SDL_GPU (Direct3D 12, Vulkan or Metal) in place of Direct3D 8
- Widescreen and any resolution; the interface keeps its 4:3 shape
- Smooth motion on screens above 70 Hz (off by default)
- Videos through FFmpeg, without `binkw32.dll`
- Settings and saves in the user's folder; no setup program needed
- Crashes and other bugs of the original fixed on the way: [docs/BUGS.md](docs/BUGS.md)

**Next:**

- Online play

Details and state: [docs/PLAN.md](docs/PLAN.md).

## Building

Windows: Visual Studio 2022 or later with the C++ x86 tools, CMake, Ninja and vcpkg from its installer, Python 3, and LLVM for the
clang build. SDL3, FFmpeg, libjpeg-turbo and libpng are built by vcpkg the first time, which takes a while.

```
python -I tools/build.py msvc        # build/msvc/RaymanM.exe
python -I tools/build.py clang       # build/clang/RaymanM.exe
python -I tools/build.py msvc64      # build/msvc64/RaymanM.exe; clang64 likewise
```

Linux: clang or gcc with the 32-bit C and C++ libraries (`gcc-multilib`, `g++-multilib`), SDL3 for 32-bit x86, CMake, Ninja, nasm,
Python 3 and [vcpkg](https://github.com/microsoft/vcpkg), which builds the other libraries.

```
VCPKG_ROOT=/path/to/vcpkg python3 -I tools/build.py gcc        # build/gcc/RaymanM
VCPKG_ROOT=/path/to/vcpkg python3 -I tools/build.py clang      # build/clang/RaymanM
VCPKG_ROOT=/path/to/vcpkg python3 -I tools/build.py gcc64      # build/gcc64/RaymanM; needs no 32-bit libraries
```

macOS: the Command Line Tools of Xcode, CMake, Ninja, nasm, Python 3 and vcpkg.

```
VCPKG_ROOT=/path/to/vcpkg python3 -I tools/build.py            # build/clang64/RaymanM
```

On Windows, back up the `RaymanM.exe` of your installed game and put the new one in its place. Settings and saves go to `%APPDATA%\RaymanM`; the first start
takes over those of the original game.

F11 changes between window and full screen; the next start remembers it. Without settings the game chooses the size of the window after the desktop.
The size of the picture is `Gli_Mode` in `Ubi.ini` there: `Gli_Mode=0 - 1280 x 720 x 32` is a window, `Gli_Mode=1 - 1920 x 1080 x 32` full screen.
`Interpolation=1` shows pictures between the game's frames on a screen above 70 Hz.

## Tests

| Command | Purpose |
|---|---|
| `python -I tools/regress.py EXE --against tests/baseline/ref` | scripted runs: engine state of every frame against the original's |
| `python -I tools/regress.py EXE levels --against tests/baseline/ref` | the same on every level |
| `python -I tools/mathtest.py` | arithmetic, function by function, against the original compiler's code (needs Visual C++ 6.0) |
| `python -I tools/nettest.py` | network messages against recordings |
| `python -I tools/rendertest.py` | the renderer against Direct3D 8 |

They need a copy of the installed game in `build/game`: [docs/TESTING.md](docs/TESTING.md).

## Documentation

[docs/PLAN.md](docs/PLAN.md) plan, decisions, state · [docs/DEVIATIONS.md](docs/DEVIATIONS.md) departures from the original ·
[docs/BUGS.md](docs/BUGS.md) bugs of the original · [docs/DECOMP_ERRORS.md](docs/DECOMP_ERRORS.md) errors of the decompilation ·
[docs/NETWORK.md](docs/NETWORK.md) network code · [docs/RENDERER.md](docs/RENDERER.md) renderer ·
[docs/TESTING.md](docs/TESTING.md) tests

## Credits

- [raymanM-pc-decomp](https://github.com/Torisutan/raymanM-pc-decomp): the decompilation this fork is built on.
- [SDL](https://libsdl.org), [FFmpeg](https://ffmpeg.org), libjpeg-turbo, libpng, STLport:
  [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

## Legal

What was written for this port is under the MIT licence; the code reconstructed from the original game is not: [LICENSE.md](LICENSE.md).

Rayman is a trademark of Ubisoft. The screenshots show the original game's artwork, which belongs to Ubisoft. This project is not
affiliated with or endorsed by Ubisoft. It contains no game data and runs only with your own copy of the game.
