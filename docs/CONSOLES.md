# Memory for the consoles

Measured on 2026-12-31 with the 32-bit Linux build, 640 x 480, from outside the program: used space of the engine's own blocks, what it takes from
the C library, textures and buffers it makes. One run for each of the 29 levels of Rayman M and the 8 own ones of Rayman Arena, plus the menu. Not in it: SDL,
FFmpeg, the graphics driver.

## What the game takes, in MB

| | menu | a battle (`4gem`) | the largest (`pirate2`) |
|---|---|---|---|
| level data as structures | 6.8 | 12.9 | 15.9 |
| **left over from loading**: file image, places of the pointers, list of objects | 13.9 | 27.5 | **36.2** |
| sounds held in memory | 4.8 | 15.6 | 19.9 |
| recording of the demo | 2.0 | 2.0 | 2.0 |
| other blocks of the engine and the renderer | 4 | 3 | 5 |
| vertex buffers | 3.5 | 3.7 | 3.7 |
| textures, millions of points with their smaller sizes (as 32 bits: times 4) | 7.3 | 5.5 | 7.4 |

The races need the most: 47 to 53 MB of level data in all, the battles 39 to 41, the bonus levels and `scrol` 40 to 43. Arena's levels stay below the same ones of
Rayman M. The most texture points are in `pirate1` (8.4 million) and Arena's `factory1` (8.6). The program itself has 6.5 MB of code and constants (x86) and 4.2 MB of
static data. The blocks are made with a fixed size: 60 MB for level data, 15 for the engine (the sounds fill it, the rest of them goes to the C library).

## What follows

| | Memory | Does it fit? |
|---|---|---|
| today | | about 95 MB and the textures: 110 with textures of 16 bits |
| Wii | 24 + 64 MB, a part of it for the system | not today. Without the leftovers of loading, with sounds of 4 bits a sample and the console's compressed textures (4 bits a point) about 45 to 50 MB: yes |
| PSP-2000 and later | 64 MB, about 52 for a game | the same 45 to 50 MB are close to the limit: only with smaller textures or sounds from the card |
| PSP-1000 | 32 MB, 24 for a game | no: structures and program alone fill it |

"45 to 50 MB" is an estimate from the table for the largest level, not a measurement; it takes the sounds in memory for 16 bits a sample, as the music files are. The consoles' own sizes are from general knowledge, to be checked with their
development kits.

In this order, each useful on every system:

1. Free what loading leaves behind as soon as nothing reads it any more (36 MB in the largest level). The places that need it later: links between areas
   that are undone when a level goes (`MNC_fn_vCloseImage`), and areas loaded later that lead into the fixed one.
2. Sizes of the blocks for each system instead of 60 and 15 MB.
3. Sounds compressed in memory, textures in the console's own form: made from the player's own files by a tool, or while loading.
