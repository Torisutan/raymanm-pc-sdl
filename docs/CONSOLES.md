# The consoles

## Memory

Measured on 2026-12-31 with the 32-bit Linux build, 640 x 480, from outside the program: used space of the engine's own blocks, what it takes from
the C library, textures and buffers it makes. One run for each of the 29 levels of Rayman M and the 8 own ones of Rayman Arena, plus the menu. Not in it: SDL,
FFmpeg, the graphics driver.

### What the game takes, in MB

| | menu | a battle (`4gem`) | the largest (`pirate2`) |
|---|---|---|---|
| level data as structures | 6.8 | 12.7 | 15.9 |
| left from loading: the fixed area, which each level changes, and the rest of the last blocks | 0.9 | 0.5 | 0.5 |
| sounds held in memory | 4.8 | 15.6 | 19.9 |
| recording of the demo | 2.0 | 2.0 | 2.0 |
| other blocks of the engine and the renderer | 4 | 3 | 5 |
| vertex buffers | 3.5 | 3.7 | 3.7 |
| textures, millions of points with their smaller sizes (as 32 bits: times 4) | 7.3 | 5.5 | 7.4 |

The races need the most: 15 to 17 MB of level data in all, the battles 13, the bonus levels and `scrol` 14. **While a level is loaded** its file, the
places of its pointers and the list of its objects are there too: up to 38 MB for `factory3`, 24 to 25 for a battle, before the most of the sounds are
read. They are freed as soon as nothing reads them any more (`MNC_fn_vEndLoad`); until 2026-12-31 they stayed, 36 MB in `pirate2`. Arena's levels stay below the same ones of
Rayman M. The most texture points are in `pirate1` (8.4 million) and Arena's `factory1` (8.6). The program itself has 6.5 MB of code and constants (x86) and 4.2 MB of
static data.

Later the same day: level data comes from the C library, piece by piece, no longer from a block of 60 MB, and the tables beside it are smaller. With `factory3` the game
takes 30 MB from the C library at most, level data included; before, the level data alone took 38. Two blocks of a fixed size are left: 15 MB for the engine (the sounds fill it, the rest of
them goes to the C library) and one for each level, 5 MB in place of the 12 to 30 the level's file asks for. No level, scenario or split screen used more than 3.6 of it.

### What follows

| | Memory | Does it fit? |
|---|---|---|
| today | | about 60 MB and the textures: 75 with textures of 16 bits |
| Wii | 24 + 64 MB, a part of it for the system | in total yes, but the two parts and the system leave little room. With sounds of 4 bits a sample and the console's compressed textures (4 bits a point) about 45 to 50 MB: yes |
| PSP-2000 and later | 64 MB, about 52 for a game | the same 45 to 50 MB are close to the limit: only with smaller textures or sounds from the card |
| PSP-1000 | 32 MB, 24 for a game | no: structures and program alone fill it |

"45 to 50 MB" is an estimate from the table for the largest level, not a measurement; it takes the sounds in memory for 16 bits a sample, as the music files are. The consoles' own sizes are from general knowledge, to be checked with their
development kits.

In this order, each useful on every system:

1. Done: free what loading leaves behind.
2. Done: a lower peak while loading, no large blocks.
3. Sounds compressed in memory, textures in the console's own form: made from the player's own files by a tool, or while loading.

## Wii

It comes first: the memory is enough, the whole game already runs on emulated big-endian PowerPC, and SDL3 exists for it.

- Compiler and system library: devkitPPC (gcc 16.2) and libogc2, both in the public container image `ghcr.io/extremscorner/libogc2`. Only `opt/devkitpro`
  of its layers is needed, in any folder, with `DEVKITPRO` leading there.
- SDL3: the port for the Wii at github.com/dborth/SDL, branch `ogc-port` (zlib licence). It has no SDL_GPU, so the renderer is one of our own, `WII_Render.c`.
- Build: `cmake -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Wii.cmake -DDKP_OGC_PLATFORM_LIBRARY=libogc2`, then
  `ninja`: `RaymanM.dol`. The files of its own are `WII_*` in the modules' `Specif` folders, in place of `LNX_*`, `SDL_Render.c`, `SDL_main.c` and
  `VID_Specif.c`.
- The game's files go into the folder `raymanm` of the SD card. A test run has its variables (`src/app/regress.c`) in `regress.env` there, `NAME=VALUE` in each line.

State, 2027-01-01: the renderer is done, the rest waits (user: first a release for the PC).

In the emulator Dolphin: the scenarios `race`, `battle` (4000 frames each) and `demo` (9000) give the baseline's line in every
frame, a race takes about 20 seconds. Without the harness the title, its demo and the title again run too. That was with 128 MB in place of 64.
With the console's own 24 + 64 MB `race` and all 29 levels do so too, three or four levels one after the other in each run; at the end
22 to 30 MB of the large memory were never taken in the race levels, 34 to 36 in the battles. That was without pictures and textures. Rayman Arena was not run. No real console was tried.

- A test run ends in the middle of a frame (`_exit`); libogc then stops the threads that still run, and in 2 of 12 runs it read bad memory there, after the last line. The game's own end was not tried yet.

- `GLI/Specif/WII_Render.c` draws everything through GX, the textures with 16 bits a point (RGB5A3). With it `menu`, `race`, `battle`, both split screens (4000 frames) and all 29
  levels give the baseline's lines in 24 + 64 MB. Of the large memory 12 to 23 MB were never taken in four race levels one after the other, about 26 in the battles. A picture differs from
  the PC's by 0.65 to 2.7 of 255 in the mean.
- Open there: in the level `bonus` the Wii shows the grid of the side walls at both edges of the picture, which the PC does not; soft shadows have visible steps (3 bits of alpha).
  A frame took 5 to 9 ms in the emulator, which knows nothing of the caches: the console will be slower.
- Videos are left out.
- Sounds take their time; how they sound was not heard. SDL's output has its own program for the sound processor, which Dolphin knows only with exact emulation
  (`DSPHLE = False`): otherwise no sound ever ends.
- Network: compiled, never run. The system does not tell its network mask, so 255.255.255.0 is taken.
- Stacks: the game used 15 of its 128 KB in a race, the sound's thread 3 of 8.

In this order: input; sound by ear; network; the textures in the console's compressed form.
