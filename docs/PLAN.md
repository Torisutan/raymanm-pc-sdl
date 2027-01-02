# raymanm-pc-sdl: plan

A portable engine for Rayman M / Rayman Arena (PC), hard-forked from the byte-matching decompilation.
Windows and Linux first, then 64-bit, macOS and ARM64. No game data in the repository.

This file holds the decisions, the phases and the state.
Boxes are ticked only when the item's proof has run. Findings and next steps go into **State** at the end.

## Decisions (user, 2026-12-28)

1. **Hard fork.** One import from the working tree of [raymanM-pc-decomp](https://github.com/Torisutan/raymanM-pc-decomp). No upstream remote, no merging.
   A later decomp fix is ported by hand as a normal commit.
2. **Retail network compatibility only where it is useful.** It is a test tool first (port against retail finds
   bugs) and is kept while it costs nothing. If it blocks a fix, a security check or a better protocol, it goes.
   Breaking it needs a protocol version check, so that mismatched games refuse each other cleanly, and a line
   under State.
3. **One renderer** for each system (steps agreed with the user, 2026-12-29: Phases 5, 7 and 9). Written directly in `GLI` on SDL_GPU (confirmed "for now", 2026-12-29; the alternative was OpenGL 3.3). No driver interface, function table, backend switch or
   renderer DLLs as in the Rayman 2 port. Its renderers are not a dependency (they are being rewritten).
4. **LAN first, online later.** Online play is the last phase and does not block the others.
5. **SSE arithmetic is bit-identical to retail**, as in the Rayman 2 port. The builds use SSE2; where VC6 kept a value on
   the x87 stack (53 bits) the code computes in `double` and rounds to float exactly where the retail code stores it.
   A float rounding difference against the reference is a bug, not an accepted deviation.
6. **gcc, clang and MSVC (user, 2026-12-29).** The port builds with all three at their strictest warnings, and runs under
   AddressSanitizer to find bugs.
7. **Oversights of the original are repaired (user, 2026-12-29)**, also where a level then looks different: what the developers
   evidently meant, shown by the code or the data, not new effects. Each repair is a commit of its own with its row in
   `docs/BUGS.md`. A repair that changes the engine state in the scenarios says which lines change and why.
8. **Written as Ubisoft would have, for several systems (user, 2026-12-29).** PSP, Wii and other systems are planned, with LAN games
   between all of them. What depends on a system goes into the module's `Specif` folder, in a file with the system's prefix (`PC_`
   as in the original, `SDL_` for what all SDL systems share), or behind the system's fence, as the original does for `U64` and
   `NITRO`. The module's common code knows no system. Decision 3 then means: one renderer for each system, in `GLI/Specif`,
   chosen when building; still no driver interface. SDL_GPU does not exist on the PSP or the Wii.
9. **Rayman M and Rayman Arena (PC, USA), each true to its original (user, 2026-12-29).** Two editions, never a mixture:
   - The data decide which edition runs. One program, the edition is set once at the start and does not change.
   - Rules that stand in the data (scripts, texts, options) come with the data and are not touched.
   - Each edition has its own table of script commands. Code that is the same is shared; where the two programs differ, both
     behaviours stay, chosen by the edition, and only where the difference has been seen in both programs.
   - Rayman M is measured against its reference as before, Arena against its own program. A change for Arena may not move a
     result of Rayman M.
   - **Loaders (user, 2026-12-29: an elegant way for both, as in the Rayman 2 port).** Each module reads its structures from the file's
     image in its `Specif` folder and builds the engine's own: `fn_h_Load3dData`, `fn_h_LoadGeometricObject` and so on. Only the loaders
     know the editions' layouts and command numbers; the rest of the engine has one set of structures. The same loaders widen the pointers
     for 64-bit and turn the byte order for the Wii.
   - Saves are kept apart. A LAN game is only for players of the same edition; the others are refused with a message.
   - A repair of an oversight (decision 7) is checked in each edition on its own.
10. **No traces of byte matching, no generic names (user, 2026-12-30).** The code looks and behaves as if Ubisoft had written it.
   - What stands there only to make the old compiler produce the same bytes goes: copies of functions made to be inlined, needless
     temporaries, casts and jumps, one name for several unrelated functions. Results stay the same, rounding (decision 5) included.
   - `FUN_`, `DAT_`, `CUnknown`, `Unknown_xx` get names, in this order: CPA's own name, where the program itself shows it (texts, script command
     tables, names kept in the files) or the same function has it in the Rayman 2 port; else a name made mechanically (from the
     command, table or structure that uses it); else one inferred from what the code does, in CPA's form. What nobody understands
     yet is read first, not named at random. No leaked source.
   - The retail address stays in the comment. `docs/NAMES.md` lists old name, new name and where the name comes from, so that an
     inferred one can be told from a known one.
   - A commit that only renames proves itself: the compiled code is the same, byte for byte. Any other clean-up runs the full proof.

## Rules

- Keep the engine's modules, file layout, data structures and naming style (CPA: `fn_v`, `p_st`, `ul`, `/* */`).
- No layers the port does not need: no DLL export machinery, editor branches, branches for systems that are not planned, or build
  option for something that is always on. Removed code is deleted, not fenced; the decomp keeps the original.
- Platform code calls SDL directly in the `Specif` files of the module that owns it (decision 8). No emulation of Win32 APIs, no `#define` of Win32 names.
- Generic names are replaced (decision 10), an inferred name is marked as such in `docs/NAMES.md`. Keep the retail address comments.
- A module that is worked on is cleaned at the same time (decision 10), in commits of its own.
- A departure from retail behaviour gets a row in `docs/DEVIATIONS.md`; every original bug found gets one in `docs/BUGS.md`,
  every error of the decompilation one in `docs/DECOMP_ERRORS.md`, also when it is not fixed yet.
- One concern per commit.

## Measured (2026-12-28)

- 7115 of 7151 functions byte-exact; the other 36 have inexact text with the same behaviour. 15 of them are in the
  decomp's `tools/link/drafts`, placed by their addresses.
- The decomp's VC6 link runs: menus, training, race start, a whole battle, clean exit.
- clang-cl syntax check, samples only: C files 44 of 60 clean with relaxed flags, the rest nearly all conflicting
  declarations. C++ files 0 of 64 clean, largely because of STLport's namespace `_STL`. Implicit declarations were
  only warnings in the relaxed run; on 64-bit each one that returns a pointer is a bug.
- 64-bit: 59 pointer/integer cast warnings in a quarter of the C files.
- Direct3D 8 calls: `GLI`, mostly `GLI/Specif` (about 40 methods, fixed function, one vertex declaration).
  Bink: `VID/Specif/VID_Specif.c`.
  Sockets: `NET/netgamesocket.cpp`, `netgameudp.cpp` and a few small users. ICMP: `NET/netgameping.cpp`.
- Level data: `.lvl` image plus `.ptr` pointer table, read by `MNC/load/loadobj.c`, the loaders in the modules' `Specif` folders and `PLD/pld_call.c`.
- Network: 77 files, about 20,000 lines. Bit-packed messages (`netbits`), shared variables (`netshared*`), dead
  reckoning (`netreckon`), LAN list by UDP (`netlan*`, `netgamelan*`), Ubi.com service (`netgame*`, `netonline`).
  The LAN list is constructed with 0xA028 (41000), which is its UDP port (`docs/NETWORK.md`).

## Phases

### Phase 0: import and reference
- [x] git repository, `.gitignore` (game data, `build/`, `local.json`), `.gitattributes`, a short `CLAUDE.md`
- [x] import `src/`, `include/` with the drafts merged in, as `tools/link/linkexe.py` does it. First commit is the
      untouched import and names the decomp commit
- [x] third-party notices; the licence of every imported or linked part recorded (STLport headers, IJG JPEG)
- [x] frozen reference: the decomp's linked VC6 exe, copied with its map to `build/ref/`, hash recorded
- [x] test harness: scripted input, virtual clock, fixed random seed, one state hash per frame, runs unattended
      without taking focus. Scenarios: menu, training, race, battle
- [x] proof: the reference gives identical hashes in two runs of every scenario

### Phase 1: modern 32-bit build
- [x] CMake with MSVC and clang-cl, Win32, Direct3D 8 still in place
- [x] one declaration per function, in its module's header; implicit declarations and conflicting types are errors
- [x] C++: standard containers in place of STLport `_STL`; the sound library's own containers out of namespace `std`
- [x] third-party libraries from vcpkg (JPEG, PNG); D3DX8 use listed for Phase 4
- [x] CD check, SafeDisc markers and the `maplay` decoder removed
- [x] inline assembly replaced by portable C, each form checked against the assembly's results
- [x] SSE arithmetic bit-identical (decision 5): functions checked against their VC6 build on seeded records, then the first
      differing value of each scenario followed to its site until none is left
- [x] a sweep that loads every level and runs it for a while, for the reference and the port
- [x] proof: all scenarios and the level sweep equal the reference in every field, with MSVC and with clang-cl; only a
      logged deviation (`docs/DEVIATIONS.md`) may differ

### Phase 2: LAN baseline
- [x] map of the network code: session life cycle, message types, ports, threads, clocks, script entry points
      (`docs/NETWORK.md`)
- [x] two instances on one machine: host, list, join, race to the end, leave, host quits (a LAN battle does not exist,
      `docs/NETWORK.md`; leaving and restarting fail in the original, `docs/BUGS.md`)
- [x] the port against the reference exe; packets recorded as test data
- [x] encode/decode tests for `netbits` and every message type from the recordings (`tools/nettest.py`)
- [x] proof: an unattended two-instance LAN scenario that later phases run as a gate (the four `lan` scenarios, also with
      `--peer` both ways: `docs/TESTING.md`)

### Phase 3: SDL3 platform
- [x] window, events and main loop; timers and threads; keyboard, mouse, gamepads
- [x] files, paths, settings and saves in a per-user folder; case-insensitive lookup for Linux
- [x] sound output through SDL audio streams (`SND/Specif/SDL_sndoutput.cpp`) in place of `snddsound.cpp`
- [x] videos: Bink through FFmpeg (LGPL parts only, `ports/ffmpeg`, linked statically); a missing or broken one is skipped
- [x] proof: scenarios and LAN gate unchanged; sound level per second equal to the recording before the change

### Phase 4: the renderer
- [x] inventory of the D3D8 states, vertex formats, texture formats and blend modes actually used (`docs/RENDERER.md`)
- [x] SDL_GPU written into `GLI` in place of the D3D8 calls, on a branch until complete; D3DX8 uses replaced
- [x] compared by screenshot with the Phase 3 exe (kept as a binary, never as a run-time switch)
- [x] D3D8 code deleted in the same merge
- [x] proof: scenarios unchanged, screenshots reviewed, frame time no worse than before

### Phase 5: Linux and robust LAN
- [x] Linux 32-bit build with clang and gcc; scenarios against the reference's baseline
  - [x] Windows' types, words and headers only in the files that call Windows; nothing changes in the checks
  - [x] the sources compile for 32-bit Linux with clang and gcc
  - [x] CMake, libraries and link for Linux; the test harness there by the linker
  - [x] scenarios and levels against the baseline
- [x] strictest warnings of gcc, clang and MSVC: each kind looked through for bugs, fixed, then an error in the build
- [x] scenarios, level sweep and LAN under AddressSanitizer and UBSan without findings; original bugs found go into `docs/BUGS.md`
- [x] Rayman Arena, step 1: the edition recognised from the data, its table of commands, its data loaded until the menu appears.
  Then stop and show the user before step 2
  - [x] the numbers of its script commands paired with those of Rayman M (`docs/ARENA.md`)
  - [x] the edition recognised at the start; numbers read from the scripts go through the edition's table; Rayman M unchanged
  - [x] what the files hold: a walk from the engine's roots along the typed pointers reaches every pointer of all levels, both
    editions; the structures by module and what their declarations do not say (`docs/LEVELDATA.md`)
  - [x] loaders for each module (decision 9; the item of Phase 6 done early): Rayman M first, on 32-bit, beside the relocated image
    until every pointer of the `.ptr` tables is reached
    - [x] the core (`MNC/load/loadobj.c`) and the scene: `HIE`, `PO`, `PCS`, `IPO`, `ISI`, `GEO`, `GLI`, `GMT`, `COL`; `tests/loadtest.c` compares
      what is loaded with the file, byte for byte
    - [x] sectors, graphs, actors, families, mechanics (`SCT`, `WP`, `GAM`, `MEC`)
    - [x] scripts (`AI`)
    - [x] what is left: saved values, demo, input, texts, videos, random numbers, sound events, banks of the animations; the test follows every
      pointer of the levels and the fixed areas (the manager of the cutscenes is in Arena's files only)
    - [x] the heads of the files read through the core (`PLD`); the links behind the `.ptr` table on the loaded objects of the fixed area
  - [x] Rayman M runs on the loaded structures alone: all scenarios and levels against the baseline; the old way deleted
  - [x] Arena's layouts and command numbers in the loaders; the numbers' table is no longer asked while the scripts run
  - [x] its key frames calculated its own way, its pictures with a one-bit alpha; the menu is drawn completely
  - [x] its sounds, which stand in `Sound.cnt` instead of loose files
  - [x] the menu appears and leads through its pages (new game, network, characters); the new commands it uses are all of its network pages: step 3
- [x] Rayman Arena, step 2: the new and changed commands and engine parts; races and battles run, compared with the original program
  - [x] a race starts from the menu: the animation files of the families, whose areas have other numbers; the loader test reads them too
  - [x] every level loads and runs for a while, without a crash and under the sanitizers; scenarios for Arena in `tools/scenarios/arena`
  - [x] the new commands the levels use, without a session: conditions 183, 184, function 443, procedures 639, 751, 769-771
  - [x] the original program under the test harness as the reference, the same frames compared: ten runs of races, battles and levels, all equal
  - [x] the commands both have, but which do something else in Arena; differences found by comparing the programs
    (the network's are step 3; `fn_p_SetMechanicOption` is the same; a new record in demo files is not read, there are none: `docs/ARENA.md`)
  - [x] passing from one animation to the next with up to four poses; the new byte of the geometric object; the forced frame (four poses and the byte: asked for by no level, `docs/ARENA.md`)
  - [x] settings and saves of each edition apart
- [x] names and traces of byte matching (decision 10), module by module. At the start: 1754 `FUN_`, 180 `DAT_`, 218 other globals named by address,
      503 `Unknown_xx`, 138 `CUnknown`, 26 files named by address, 30 `..Inlined` copies, 26 `goto`
  - [x] a tool that renames from a list and compares the compiled code before and after (`tools/rename.py`, `docs/NAMES.md`)
  - [x] what can be named mechanically: script commands, tables of functions, names the program itself holds, the same functions in the Rayman 2 port
  - [x] `NET` (965 functions; before step 3, which works on it):
    - [x] names: the engine's side and the script commands
    - [x] clean-up of the engine's side: copies of inlined functions, members nobody reads
    - [x] names and clean-up: the library (`netgame*`):
      - [x] names: sockets, connections, messages, data
      - [x] clean-up of these
      - [x] names: host, players, LAN list
      - [x] clean-up of these
      - [x] names: online login, session, arena, lobby
      - [x] clean-up of these
      - [x] names and clean-up: data base, share, ping, settings
  - [x] names: `AI`, `GLI`, `FIL`, the small ones, `GAM`, `SND`; declarations nothing defines
  - [x] clean-up of `GAM` and `SND`: values nothing reads, functions without content, members nobody uses
  - [x] branches of compile switches nothing sets (debug memory, editor, N64, DS and other systems)
- [x] Rayman Arena, step 3: its network code and LAN menu; protocol check keeps the editions apart
  - [x] the commands of its LAN menu: each player's value (the characters chosen), number of players, the game's parameters as numbers, numbers shared out anew
  - [x] the change of level: every machine clears its shared objects before the next level loads (procedure 769, condition 183); the common time
  - [x] the results of a match (procedure 771, function 443): the answer of Ubi's service, which is gone, is always "not accepted"
  - [x] a session of the other edition is not listed and not joined
  - [x] LAN scenarios for Arena: a race and a battle from the menu to the end, a second race; the same in all builds and between them
- [x] calls of SDL and of the system (its texts and numbers, `SDL_stdinc.h`, count as C library and may stay) moved out of the modules' common code into `Specif` (33 files of `src/` outside it name SDL)
- [x] renderer, step 1: no SDL types in the 16 functions of `GLI/Specif/Render.h` (textures, pictures), so that another system's
      renderer can stand behind them: `PSP_Render.c`, `WII_Render.c`, one chosen when building
- [x] renderer, step 3 (early, before Phase 6): SDL_GPU runs on the Raspberry Pi 4 (V3D, Vulkan) with SDL 3.4, once the program says that it
      does without depth clamping; no OpenGL renderer. The renderer alone: 24 lit elements with 49152 triangles 13 ms a frame at 640x480,
      25 at 1280x720, 48 at 1920x1080. To do with the game itself there (Phase 6): its speed, and a test run without a display, which queues
      frames without end and runs out of memory
- [x] sockets portable (Winsock / BSD, in `NET/Specif`), threads and shared-memory objects of the network code portable
- [x] LAN packets the same on every system: byte order, sizes and layout fixed, for big-endian systems (Wii) too
- [x] adapter choice in place of the first host address; broadcast on every usable adapter; join by IP address: every network is used and
      the system chooses the way, so the player has nothing to choose; addresses come from `LanAddresses` in `Ubi.ini`
- [x] LAN entry in the main menu, in the front end's own style (see State); a place there for the address of a game to ask
  - [x] a button "LAN GAME" on the disc of the main menu, made with the calls the page's script uses (`docs/NETWORK.md`)
  - [x] a window behind it, with the front end's frame and texts: player name, IP address, create a game, the games found, waiting for the players
  - [x] in it the character, the level and the sounds of the front end
  - [x] the race starts from there with `itribe_gamemode` 6 and comes back to the front end; LAN scenarios go through the menu
- [x] ping without `ICMP.dll`: the system's own calls, tested on Windows and Linux with and without an answer
- [x] every length, count, index and string from the network checked; decoders fuzzed under ASan/UBSan
- [x] the original's network bugs still open in `docs/BUGS.md` repaired: the host never hears that a player has left, leaving by the pause menu
      ends no session, "Restart the level" waits for ever (Rayman M's race, Rayman Arena's battle)
- [x] behaviour under delay, loss and disconnects measured (`tools/linetest.py`, `docs/NETWORK.md`)
- [x] proof: Windows against Linux LAN game (two computers, `tools/farlan.py`); fuzz run without findings; retail compatibility stated either way
      (`docs/NETWORK.md`: Rayman M plays with the original, Rayman Arena does not)

### Phase 6: 64-bit
- [x] nothing is read at an address the processor may refuse: the programs of the sounds keep their values without gaps (`SND/sndvalue.hpp`);
      32-bit ARM gives the baseline's lines in every frame
- [x] numbers of 32 bits are `int` everywhere: `long`, which has 64 bits on Linux and macOS, is gone (the prefixes `l` and `ul` stay)
- [x] pointer-in-integer sites fixed; warnings for them are errors
  - [x] casts between pointers and numbers that gcc names with `-m64` (330 at the start): fields and parameters have the pointer's type;
        the ids of sounding objects, which are addresses, are `SND_tdxObjectId`. 64-bit builds take these warnings as errors
  - [x] checks of structure sizes from the time of byte matching: gone, the loaders read each field by itself
  - [x] values of the scripts (`tdstGetSetParam`): a constant, which may stand for "no object" (0 or -1), fills the pointer too; no other
        kind of number is ever read as a pointer in the scripts of the game
  - [x] the programs of the sounds: the 4-byte places of their stack, parameters and variables hold the address in 32-bit builds, in 64-bit
        ones the number of the pointer in a table (`SND/sndvalue.cpp`)
- [x] the module loaders of Phase 5 (decision 9) build structures with 64-bit pointers
- [x] Windows x64, Linux x86_64, then ARM64 and macOS
  - [x] Windows x64 (clang, MSVC), Linux x86_64 (gcc), ARM64 Linux (clang, on the Raspberry Pi)
  - [x] macOS (clang, on an Intel Mac, drawn with Metal; `docs/TESTING.md`)
- [x] proof: all levels load; scenarios against the 32-bit baseline; 32-bit against 64-bit LAN game
- [x] the loader and the save files also convert the byte order (Wii); the colours in the renderer come with the renderer of the system (Phase 9)

### Phase 7: player features
- [x] renderer, step 2 (before the consoles): the elements' vertices stay on the graphics card in place of a copy every frame; same pictures
- [x] the original's bugs still open in `docs/BUGS.md` repaired (those of the network code in Phase 5); six stay as they are, each with its reason there
- [x] widescreen with 4:3 interface, high resolutions
- [x] rendering above 60 fps by interpolation; game logic and network clock untouched
- [x] gamepad hotplug
- [x] port settings: the first start is in full screen (user, 2027-01-01), F11 for a window, the rest in `Ubi.ini` (README)
- [x] proof: scenarios unchanged with every feature off; LAN gate with mixed frame rates (`linetest.py`, 60, 30 and 20 frames a second)
- [x] release v0.1.0 for Windows: packages of 32 and 64 bit, proven on every system
- [x] RecompLauncher (user, 2027-01-01): `recomplauncher.json` in the packages, both games in one; `tools/launchertest.py`
- [x] `Interpolation` is on without the setting (user, 2027-01-01)
- [x] unused content of the games (user, 2027-01-01), with `UnusedContent=1`, off by default; baselines unchanged without it
  - [x] buttons for the pages of language and video in the options, both editions
  - [x] the cheat menu behind the pause menu of a race
  - [x] the music menu in the same place
  - [x] races of 3 and 4 players on a divided screen, a test with a start of its own: both editions have the views, the places, the map
    (3 players), a result for each player, the podium and the next race. The scripts give a race the keyboard and two pads; for a third
    and a fourth the actions are there (`Action_Pad2_*`, `Action_Pad3_*`), but nothing connects them
  - [x] a way in for them, races and battles: with a third pad the page where up to four choose their characters comes in place of the one for
    two, and the pads 3 and 4 drive their players (`GAM/FourPlayers.c`; scenarios `race-four`, `battle-four`)
- [ ] renderer, step 4 (last): a modern renderer as a module of its own beside the original look, never mixed into it

### Phase 8: online
- [x] map of the Ubi.com login, lobby and arena protocol (`docs/NETWORK.md`, "The online service")
- [x] decision with the user: a small server of our own with a list and a relay (2027-01-02), all traffic encrypted
- [x] games over the internet by address, without a server: request and answer of the list go by the address a packet came from, not by the private one written in it
      (`docs/DEVIATIONS.md`, row 34); two whole races between made networks, each behind its router, give the lines of the baseline (`tools/lantest.sh`)
- [x] configurable server address (`OnlineServer` in `Ubi.ini`); empty in every release (user, 2027-01-02)
- [x] server (`tools/server`), encryption (`NET/netcrypt.c`) and the game's side (`NET/netrelay.cpp`): whole races between made networks whose routers let nothing in give the lines of
      the baseline, over IPv4 and IPv6 (`RMSERVER=.. tools/lantest.sh`)
- [ ] proof: a race between two networks

### Phase 9: consoles
- [x] memory the game needs, measured in every level (`docs/CONSOLES.md`): too much for the PSP, close for the Wii
- [x] free what loading leaves behind (`MNC_fn_vEndLoad`): 36 MB less in the largest level; the same pictures and states with all freed memory overwritten
- [x] toolchain of the Wii, which comes first (`docs/CONSOLES.md`): 492 of 497 source files compile as they are
- [x] Wii: a program that links and runs a level in an emulator, nothing drawn: `race`, `battle` and `demo` give the baseline's lines, with 128 MB in place of 64
- [x] Wii: fits into the memory of the console, 24 + 64 MB: all 29 levels of Rayman M in the emulator, nothing drawn
- [x] Wii: renderer (`WII_Render.c`), all 29 levels and the split screens drawn in the emulator within the console's memory
- [ ] Wii: sound, input, files, network, each in `Specif`
- [ ] PSP and others: the same
- [ ] proof: scenarios against the baseline as far as the system's arithmetic allows; a LAN race between a console and a PC

## State

- **64-bit:** Windows x64 and Linux x86_64 give the baseline's lines in every scenario and level of both games, the Raspberry Pi in the
  scenarios of Rayman M; so do LAN games between a 32-bit and a 64-bit build, either as the host. In memory the structures have true pointers,
  the files keep theirs of 4 bytes, and the loaders stand between. A save has the same bytes in both.
- **Byte order:** files are little-endian and are turned where they are read or written (`FIL/Specif/PC_ByteOrder.h`): archives, pictures,
  saves, demos, sound banks; the level loaders read by the byte anyway. The scripts write a value as 4 bytes and read it as 1 or 2, so
  the narrow members of `tduGetSetParam` lie over the low bytes (`FIL_M_LowPart`). The whole game built for 32-bit big-endian PowerPC,
  emulated and with an SDL_GPU that draws nothing, gives the baseline's lines in every scenario (LAN too) and every level of both games. What is drawn there has not been seen: the order
  of the colours in textures and vertices belongs to the system's renderer.
- **Question to the user, step 4 of the renderer:** what is the modern renderer to show (sharper only: smoothed edges, better texture filtering, light per
  pixel; or new effects such as real shadows), and is it chosen in `Ubi.ini` beside the original look? The latter changes decision 3 (one renderer
  for each system). It waits for the answer.
- **Online (user, 2027-01-02):** a server of our own, its name in `Ubi.ini`, IPv6 and IPv4, everything encrypted. Server, encryption and the game's side are built and tested between made
  networks on one computer and on Windows, Linux, macOS (built, network test) and the Raspberry Pi (the server). On slow lines (50 ms and up to 10 more each way, 2 % lost) races and battles through it reach their ends.
  Not tried: the real internet. The server can read what it
  passes on; only the way to it is closed to others. The published program names no server (user): `OnlineServer` is empty until a player writes one.
- **Release v0.2.0 (user, 2027-01-02: "when its all done, release"):** the same systems as v0.1.1, with the unused content and new pictures in the README.
- **Release v0.1.1 (user, 2027-01-01: "everything that builds and runs"):** Windows x64 and x86, Linux x64, x86, arm64 and armhf, macOS x64 (`tools/release/unix.sh`, `tools/package.py`). Not in it:
  the Wii (no sound, input and files yet) and macOS for Apple's processors (no such computer to run it on).
- **Release v0.1.0 (user, 2027-01-01):** for Windows, 32 and 64 bit, built by `tools/package.py` (`docs/TESTING.md`), published on GitHub with the source of FFmpeg beside it.
- **Next:** reports about the release; then what the user chooses: the modern renderer (question above), a race over the internet (a server has to run first) or the Wii, paused with its renderer done (`docs/CONSOLES.md`).
  RecompLauncher reads `recomplauncher.json` only from a release. Its catalog lists a game after the owner has submitted it there.
- **Done, and what was not tried:** the delay between input and picture is down from three pictures to one or less (`docs/DEVIATIONS.md`, row 35). A race over the real internet was not tried. LAN games between computers of 60, 30 and 20 frames a second end on the podium on both sides. The size of the picture and `Interpolation` are set in `Ubi.ini` only, as the setup program did before: the front end has no page for them. A gamepad plugged in during a level works at once (scenario `race-pad`; before, only from the next level on). Widescreen and pictures between the frames are done (`docs/DEVIATIONS.md`, rows 31 to 33): no line of the baselines moved. Not looked at: full screen on Windows and macOS, a video on a wide screen, the pictures between frames on a real fast screen (measured on an invisible one of 144 Hz). The vertices stay on the card and the original's known bugs are repaired (rows 104 to 109), none of which moved a line of the baselines. Phase 6 is done, macOS on Intel included; sound, videos and input on Linux and macOS have only been compiled and run silently, not tried by hand. Phase 5 is done: a host on 32-bit ARM Linux and a client on Windows, on two computers, give the baseline's lines in
  `lan`, `lan-finish` and `lan-client`. On slow lines (up to 400 ms, 10 % lost) a race of two
  keeps its laps, times and result (`tools/linetest.py`). The original's known network bugs are repaired (`docs/BUGS.md`, rows 90 to 98): whoever is
  left is told so, and "Restart the level" works in both editions. Everything received is checked, and 60 seconds of damaged packets with each of the 6
  recordings give no finding under the sanitizers (`tests/netfuzz.cpp`). LAN games of Rayman M are played from the main menu (`GAM/MenuLan.c`), tested with two and three instances on one computer. Between two real computers (macOS the host, Windows behind its firewall the player) the menus of both games find,
  join and play: races in both, a battle in Arena; a level starts up to two frames apart from the baseline there. LAN packets have the same bytes on every
  system: the network test has no error on emulated 32-bit big-endian PowerPC either (the network code alone). Rayman Arena is done: all 29 levels run, ten runs equal the original program's in every frame, and its LAN menu
  plays a race, a second one and a battle and comes back to its list. Rayman M runs on the loaded structures alone. Linux and the warnings (every one an error, the kinds left out stand in `CMakeLists.txt`) are done: `tools/build.py` there, tests in `docs/TESTING.md`. Phase 4 is done: `GLI/Specif/SDL_Render.c` draws everything through SDL_GPU, Direct3D is gone
  (`docs/RENDERER.md`). Phase 3 is done: clock, locks, window, events, message boxes,
  input, files, settings, sound and videos go through SDL3, FFmpeg or the C library, the engine runs in the main thread. Phase 2 is done: the scenarios
  `lan`, `lan-finish`, `lan-lost` and `lan-nohost` gave the same lines in both builds and between them.
- **SSE bit-identical:** the precision stands in the source (`double` where the original kept a value on the FPU stack, a rounding where
  it stored one), so no compiler option is needed. MSVC and clang give the reference's line in every frame of the 12 scenario runs
  and the sweep of all 29 levels, and `tools/mathtest.py` compares 68 functions and tables with the original compiler's code, 20000 records
  each: all equal. How to find a difference: `docs/TESTING.md`. On another system or C library, look at the last digits of `sin`,
  `cos` and `acos` first.
- The game data has no JPG or PNG file; both readers were tested with made ones against another decoder.
- **Test machine (user, 2026-12-29):** a Raspberry Pi 4 (64-bit, runs 32-bit ARM too) for LAN games between two machines and for ARM64.
- **Linux (32-bit, clang and gcc):** all 12 scenario runs, both sides of the LAN games too, and the sweep of the 29 levels give the
  reference's line in every frame; the 68 functions give the bits of the original compiler's code, `sin`, `cos` and `acos` of glibc
  included. Run in WSL without a graphics card.
  20 pictures of four scenarios, drawn by Mesa on the processor, against Windows: mean difference below 0.9 of 255, no pixel more than 24
  apart. Not tried: a real graphics card, a window, sound, videos and input there.
- **Sanitizers (gcc, 32-bit Linux):** in the 12 scenarios with LAN, 8 level runs and the network test over all recordings, with each loaded list in an
  allocation of its own: no findings.
  The crash of the sound thread seen on Linux was never caught again: two faults were found where it happened and repaired (`docs/BUGS.md`),
  and 36 of 36 runs passed after that. If it comes back, it had another cause.
  A crash of `battle-split` in WSL on 2027-01-01 (once, at the same address as with full memory) very likely came from the test run itself: it did not wait for the card, and with a slow driver the unfinished
  pictures filled the 2.7 GB a 32-bit program gets there. Now it waits every 30 pictures; the game without the harness always waited.
- **Long runs and speed (2027-01-01):** 300 level changes in one program on Windows (Vulkan): no crash, the memory grows to some 500 MB over the first 210
  and then stays; on Linux it stays from the 15th on, and what the program itself has allocated does not grow. All levels of both games twice in one
  program with the sanitizers: no findings. In a race and a battle on a quiet PC no frame takes longer than 1/60 s but at the start and while the level
  loads (some 1.5 s). Left out: a depth buffer that is not stored and no copy of the shown picture (1.5 ms of 12 on a Raspberry Pi 4), because
  the pictures while loading are drawn over the one before.
- Tests are slow next to other programs, but right: a run counts as hung after a minute of its own processor time without a new line, or after ten minutes.
- **LAN menu (user, 2026-12-29): as stock as possible, the way Ubisoft would have done it.** Rayman M shows no way to its LAN mode;
  the PC version of Rayman Arena had a LAN menu, its pages are described in `docs/NETWORK.md`. The Xbox version
  of Arena has none. An earlier main menu of Rayman M had "OFFLINE", "OPTIONS" and "ONLINE" (`docs/NETWORK.md`): the entry goes there. So: the front end's own pages, fonts, sounds and flow, reached from the main menu; the functions of the developers'
  menu and its texts with the spelling corrected; the race itself through `itribe_gamemode` 6 as the original's scripts expect it.
- **Public repository (user, 2026-12-29):** github.com/Torisutan/raymanm-pc-sdl. Its history begins with a cleaned state; comments name no
  private paths or reference sources, and that stays a rule for every commit.
- **Blocked:** nothing.
- **Findings:**
  - SDL_GPU against Direct3D 8 (the Phase 3 exe): all levels at five moments each and the scenarios, at most 0.15 % of the pixels of
    a picture more than 24 of 255 apart; 42 made scenes (`tests/rendertest.c`). Fog is limited to 0..1 per pixel and counts the distance
    behind the camera too, as Direct3D does today: seen in `bonus`. A frame of play takes 2.6 ms instead of 4.3 (race) and
    2.0 instead of 4.4 (battle), one game at a time at 640 x 480. Not seen by a test: full screen. Vulkan
    (`SDL_GPU_DRIVER=vulkan`) gives the same pictures to 0.01 of 255; without the variable SDL takes Direct3D 12 on Windows.
  - Sound level before and after SDL (peak meter of the program, a value per frame at 60 frames a second, four scenarios, 223 s):
    means within 0.06 dB, seconds 0.3 dB apart in the median and 1 dB at most, about as far as two runs of one build. That is against DirectSound
    with one event for each half; as it was, it lost its place in the music in most runs (`docs/BUGS.md` 11), up to 2.3 dB in a second.
    At the end of Phase 3 against the same recording: means within 0.11 dB, seconds 0.25 to 0.4 dB apart in the median and 1.4 dB
    at most; two runs of the old build are 0.13 to 0.6 dB apart in the median and up to 3.2 dB. Equal within that, not exactly.
  - Videos against retail's `binkw32.dll`: all 7666 pictures of the four files, 0.5 of 255 apart in the mean, 99.99 % within 4; the sound
    equal to 16-bit rounding (a few overdriven peaks of the intro apart); a picture every 40 ms as with Bink; its volume is linear too.
  - FFmpeg is linked statically, so the LGPL asks for the means to link the game again with another FFmpeg and for the licence text next to the game: every
    release names its commit and has the source of FFmpeg and the licences with it (`tools/package.py`).
  - How to test: `docs/TESTING.md`. The four scenarios are identical in repeated runs of the reference, under load too.
  - The sound library's programs call `rand()` in the engine thread at times that depend on real playback, so they move the
    engine's random numbers (effects only). Its draws need a stream of their own in the port as well.
  - AI scripts can ask whether a sound is playing (`src/AI/AiFuncSound.c`): real time can reach the game state there.
  - The frame limiter `GLI_DRV_vFlipDevice` sleeps until the next frame is due; it is also the place of the present.
