# raymanm-pc-sdl

A portable engine for **Rayman M** (*Rayman Arena* in North America), built from the decompiled PC source of
[raymanM-pc-decomp](https://github.com/Torisutan/raymanM-pc-decomp) (the retail `RaymanM.exe`, rebuilt byte for byte). This fork
builds it with current compilers, takes out the copy protection, and replaces DirectX, Bink and the rest of the old Windows
parts with SDL3 and FFmpeg. The original engine structure (modules, names, data structures, coding style) is kept; every
departure is listed in [docs/DEVIATIONS.md](docs/DEVIATIONS.md).

You need your own copy of the game for the PC: neither this repository nor the releases contain game data.

**Download:** [releases](https://github.com/Torisutan/raymanm-pc-sdl/releases), for Windows 10 or later (x64, x86), Linux (x64, x86, arm64, armhf) and macOS 11 or later (Intel).

| | | |
|---|---|---|
| <img src="docs/screenshots/menu.jpg" width="270" alt="Main menu"> | <img src="docs/screenshots/race-ruins.jpg" width="270" alt="Race"> | <img src="docs/screenshots/race-factory.jpg" width="270" alt="Race"> |
| <img src="docs/screenshots/race-beach.jpg" width="270" alt="Race"> | <img src="docs/screenshots/battle-lava.jpg" width="270" alt="Battle on a divided screen"> | <img src="docs/screenshots/battle-ice.jpg" width="270" alt="Battle"> |
| <img src="docs/screenshots/four-characters.jpg" width="270" alt="Four players choose their characters"> | <img src="docs/screenshots/four-race.jpg" width="270" alt="Race of four players"> | <img src="docs/screenshots/four-battle.jpg" width="270" alt="Battle of four players"> |

## Status

v0.1.0 was for Windows; since v0.1.1 there are packages for Linux, 32-bit and 64-bit, x86 and ARM (Raspberry Pi 4), and for macOS (Intel) too.
Both games can be played from the menu to the end of a race or battle, alone, on a divided screen and over a LAN.

**Done:**

- Builds with current MSVC, clang and gcc; CD check and copy protection removed
- Same game to the last bit: engine state compared with the original's code in every frame of the test runs, on all 29 race
  and battle levels
- Window, input, gamepads (also plugged in later), force feedback, files and sound through SDL3
- Linux, macOS and 64-bit: the same game to the last bit there too; Linux not yet tried with a graphics card and sound, macOS not with
  sound and input
- Games over the internet through a server of your own ([tools/server](tools/server/README.md)), encrypted, without changes in the routers; none is set
- LAN play from the main menu of both games, between all these systems (who opens the game must allow it in the firewall of Windows)
- One renderer on SDL_GPU (Direct3D 12, Vulkan or Metal) in place of Direct3D 8
- Widescreen and any resolution; the interface keeps its 4:3 shape
- Less delay: at 60 Hz a picture shows the input of one frame ago or less, not of three
- Smooth motion on screens above 70 Hz (`Interpolation=0` turns it off)
- Videos through FFmpeg, without `binkw32.dll`
- Settings and saves in the user's folder; no setup program needed
- What the games have but never offer, with `UnusedContent=1`: races and battles of three and four players on a divided screen, pages for language, picture shape,
  cheats and music
- Crashes and other bugs of the original fixed on the way: [docs/BUGS.md](docs/BUGS.md)

**Not tested yet:** three and four players with real gamepads, full screen on macOS and by eye on Windows, a real screen above 70 Hz, LAN games of four players on four computers, a race over the real internet.

**Planned:** a modern renderer beside the original look, the Wii (its renderer runs in an emulator: [docs/CONSOLES.md](docs/CONSOLES.md)).

Details and state: [docs/PLAN.md](docs/PLAN.md).

## Installing

1. Open the folder in which the game is installed: the one with `RaymanM.exe` (Rayman M) or `R_Arena.exe` (Rayman Arena).
2. Rayman M: rename the `RaymanM.exe` there, for instance to `RaymanM_original.exe`.
3. Copy the files of the package into that folder and start `RaymanM.exe`. It sees from the data which of the two games it is.

The CD and the setup program are not needed. Settings and saves go to `%APPDATA%\RaymanM` or `%APPDATA%\Rayman Arena`; the first start
takes over those of the original game.

Linux and macOS: `./RaymanM --game-dir=FOLDER` with the folder of the game, or the program copied into it. Linux needs glibc 2.36 (Debian 12, Ubuntu 23.04 or later) and Vulkan;
settings and saves go to `~/.local/share/RaymanM` or `~/Library/Application Support/RaymanM`. On macOS a downloaded program has to be allowed first:
`xattr -d com.apple.quarantine RaymanM`. More in `README-port.txt` of the package.

The game starts in full screen, in the resolution of the desktop. F11 changes to a window and back; the next start remembers it.
The size of the picture is `Gli_Mode` in `Ubi.ini` there: `Gli_Mode=0 - 1280 x 720 x 32` is a window, `Gli_Mode=1 - 1920 x 1080 x 32` full screen.
On a screen above 70 Hz pictures between the game's frames are shown; `Interpolation=0` leaves them out, what is seen is then up to 15 ms newer.

`UnusedContent=1` in `Ubi.ini` shows what the games have but never offer: the pages for the language and the shape of the picture (4:3 or wide) in the options, and "CheatMode" and "Music mode" in the pause menu.
With three or four gamepads it also lets three or four players race and battle on a divided screen: choose the game for several players, the third and fourth join with START. The first player can use the keyboard and the mouse.

The program can also lie in a folder of its own: `RaymanM.exe --game-dir=FOLDER` takes the game from there and only reads it.

**RecompLauncher:** the packages after v0.1.0 bring `recomplauncher.json`. The launcher shows Rayman M and Rayman Arena as two games, asks for the folder in which
each is installed (it is only read and has to stay where it is), and keeps settings and saves in its own folder.

LAN games: "LAN GAME" in the main menu of Rayman M, the game's own LAN menu in Rayman Arena. All players need this version and the same game. Who opens the game
has to allow it in the firewall of Windows (UDP 41000, TCP 41500, UDP 41501).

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

The packages for Linux and macOS come from `tools/release/unix.sh`, without vcpkg and with all libraries inside the program, for ARM too.

Put the program into the folder of the installed game and start it there, as above.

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
[docs/ARENA.md](docs/ARENA.md) what differs in Rayman Arena · [docs/LEVELDATA.md](docs/LEVELDATA.md) level files ·
[docs/CONSOLES.md](docs/CONSOLES.md) consoles · [docs/NAMES.md](docs/NAMES.md) where the names come from · [docs/TESTING.md](docs/TESTING.md) tests

## Credits

- [raymanM-pc-decomp](https://github.com/Torisutan/raymanM-pc-decomp): the decompilation this fork is built on.
- [SDL](https://libsdl.org), [FFmpeg](https://ffmpeg.org), libjpeg-turbo, libpng, STLport:
  [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

## Legal

What was written for this port is under the MIT licence; the code reconstructed from the original game is not: [LICENSE.md](LICENSE.md).

Rayman is a trademark of Ubisoft. The screenshots show the original game's artwork, which belongs to Ubisoft. This project is not
affiliated with or endorsed by Ubisoft. It contains no game data and runs only with your own copy of the game.
