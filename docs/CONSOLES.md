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
static data. The blocks are made with a fixed size: 60 MB for level data, 15 for the engine (the sounds fill it, the rest of them goes to the C library).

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
2. A lower peak while loading. Sizes of the blocks for each system instead of 60 and 15 MB.
3. Sounds compressed in memory, textures in the console's own form: made from the player's own files by a tool, or while loading.

## Wii

It comes first: the memory is enough, the whole game already runs on emulated big-endian PowerPC, and SDL3 exists for it.

- Compiler and system library: devkitPPC (gcc 16.2) and libogc2, both in the public container image `ghcr.io/extremscorner/libogc2`. Only `opt/devkitpro`
  of its layers is needed, in any folder, with `DEVKITPRO` leading there.
- SDL3: the port for the Wii at github.com/dborth/SDL, branch `ogc-port` (zlib licence). It has no SDL_GPU, so the renderer is one of our own, `WII_Render.c`.
- First try, 2026-12-31: of the 497 source files 492 compile as they are, with 2.5 MB of code and constants and 3.0 MB of static data. The five others:
  `LNX_Socket.cpp` and `netgametcp.cpp` (addresses of the network cards, `SOMAXCONN`), `VID_Specif.c` (FFmpeg), `LNX_hook.c` and
  `LNX_turns.c` (only for the tests). Nothing was linked or started yet.

In this order: a program that links, with nothing drawn, the videos left out; the files from an SD card; a level that runs in an emulator, its lines beside the
baseline; then the renderer, sound, input and network.
