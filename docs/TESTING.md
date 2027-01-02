# Tests

## Scenarios

    python -I tools/regress.py EXE [SCENARIO ..] [--runs 2] [--against tests/baseline/ref] [--shots 1300,2640]

`menu`, `training`, `race`, `battle` (`tools/scenarios`): scripted input from the title screen on, about 30 s side by side.
`race-split` and `battle-split` are played by two on a divided screen; their baselines are the port's own, the same from four builds.
In `race-pad` the second of the two has a gamepad that is plugged in during the race, out and in again (`FRAME PLUG`, `FRAME UNPLUG`, keys `PAD_..`): a virtual
one of SDL, the real ones of the computer stay out of the runs. Its baseline is the port's own too.
`demo` presses nothing: the demo of the title from start to end, then the title again (9000 frames; baseline from the original program).
Each frame gives one line with digests of the engine state (engine, timer, random numbers, camera, players, and of all
actors their matrices, game values and designer variables). Time is virtual, 1/60 s per frame. Windows stay behind the
others and take neither focus nor mouse. The harness is `src/app/regress.c`; it does nothing without `RM_REGRESS_OUT`.
Runs use a copy of the game data in `build/game` and a folder of their own in `build/run`, without the videos.

Rayman Arena: `--arena` takes the data in `build/arena` and the scenarios of `tools/scenarios/arena`; `levels` visits
its 29 levels. `tests/baseline/arena` holds the lines of the original program, for the LAN scenarios the port's own.

Not covered: sound output (runs are silent but do play; how it was compared: State in `docs/PLAN.md`), the picture (look at `--shots`), saving. Sound plays in real time while the engine runs faster.
The sound library's own random draws are therefore kept apart from the engine's (`tools/ref/hook.c`), and an AI script
that asks whether a sound is still playing could make two runs differ. None of the four scenarios shows that.

`levels` in the place of a scenario's name is the level sweep, a bit over a minute: eight runs go through the menus of `race`
and `battle` and then visit all 16 levels of `TribeBin` and 13 of `FishBin`, 1000 frames each, without going back to the
menu. `level-NAME` is one level alone. Not reached: the game modes other than race and battle, and more than one player.

`lan` is a LAN race of two instances side by side (`lan-0` hosts, `lan-1` joins; "net 2" in the script's first line). Both go
through the menus of `race`. At the change of level the harness does what the developers' menu does (`docs/NETWORK.md`): opens a
game, finds it by broadcast, joins, and starts the level with `itribe_gamemode` 6. From there on the instances take turns, a
frame each, so that a run gives the same lines every time. Each instance has its own loopback address, and each run its own
group of them, so runs side by side do not meet: packets from another group's addresses are dropped.
`build/run/BUILD.lan-N.K/packets.txt` holds every packet sent and received.

| LAN scenario | What happens |
|---|---|
| `lan` | 28 s of a race with both players moving |
| `lan-finish` | three laps by the host, result, podium |
| `lan-client` | the same by the client |
| `lan-lost` | the client's program ends without a word at frame 3000 |
| `lan-nohost` | the same for the host |
| `lan-again` | `lan-finish`, then "Restart the level" on both and the start of the second race |
| `lan-leave` | a race from the LAN menu; the client leaves by the pause menu, the host is told so and goes back to the title |

The lines are the port's own. What the original gives in `lan`, `lan-finish` and `lan-nohost` is kept in
`tests/baseline/original`: only row 98 of `docs/BUGS.md` makes the port differ, and a build without the wait in `CSlot::fn_vOwnerReceived` gives
the original's lines. In the others the original does not notice
that a player has gone, waits for ever after "Restart the level" and crashes when a player leaves by the pause menu (`docs/BUGS.md`). For the laps the script places the players around the finish line (`FRAME =X_Y_Z`); `I:` before a line
is for one instance only, and `FRAME END` ends an instance like a crash.

`lan-menu` goes through the LAN menu the port adds to Rayman M ("net 2 menu" in the first line): a race of one lap with two characters,
back to the title, then a second game. The original has no such menu: the lines are the port's own, and the reference cannot run it.

Rayman Arena has a LAN menu, so its scenarios need no help of the harness ("net 2 menu" in the first line): the menu creates, finds and
joins the session. The instances take turns from the first frame on. While the client waits to join, its frames stand still and the host's go
on: from then on its clock is about 0.65 s ahead of the host's at the same frame. The original program cannot run them (`docs/NETWORK.md`, type 4),
their lines are the port's own.

| LAN scenario of Rayman Arena | What happens |
|---|---|
| `lan-race` | two races of three laps in First Ruins, one after the other: the host wins the first, the client the second; result, podium, back to the list each time |
| `lan-battle` | a battle for five lums in Shadow Plain to its result, back to the list |
| `lan-again` | the same battle, then "Restart the level" by the host and the second battle on both |
| `lan-leave` | the host leaves a battle by the pause menu, the client is told so |

`--peer EXE` runs another build as the client: the port and the reference play together and give the lines of the baseline,
or, with the original as the host, those of the original.

    python -I tools/regress.py build/ref/RaymanM_h.exe lan lan-finish lan-nohost --peer build/clang/RaymanM.exe --against tests/baseline/original
    python -I tools/regress.py build/clang/RaymanM.exe lan lan-finish lan-lost lan-nohost --peer build/ref/RaymanM_h.exe --against tests/baseline/ref

`tools/farlan.py` plays a LAN scenario between two computers, for example Linux and Windows: started on both, the game's packets go over the
real network, with each computer's own address. `turnlink` (`tests/turnlink.c`, built beside the game) passes the turns on by TCP (port
41900), so both sides give the lines of the baseline. Only the host's computer has to let
connections in. Played so with the host on 32-bit ARM Linux and Windows as the client, all three scenarios as the baseline:

    python -I tools/farlan.py build/linux-gcc/RaymanM 0 lan lan-finish lan-client --against tests/baseline/ref
    python -I tools/farlan.py build/clang/RaymanM.exe 1 lan lan-finish lan-client --against tests/baseline/ref --peer ADDRESS_OF_THE_HOST

`tests/packets` holds what the instances of the reference sent and received (`--packets DIR`; format: `RM_REGRESS_PACKETS` in
`src/app/regress.c`), as data for tests of the decoders. The connections (frame 2291) differ from run to run in time and ports.

    python -I tools/linetest.py EXE [CASE ..] [--scenario lan] [--frames N]

plays a LAN scenario over worse lines (`RM_REGRESS_LINE`: packets come later, in another order or not at all) and measures how far the other
computer shows a player from its place, the longest way made there in one frame and the traffic. `lan-finish` and `lan-client` must say "podium"
for both players in every case. The results are in `docs/NETWORK.md`. The cases `30-60`, `60-30`, `20-60`, `60-20` and `30-20` have a good line, but
computers of different speed: the host and the client make that many frames a second (`RM_REGRESS_STEP`).

    python -I tools/nettest.py [msvc|clang]

runs `tests/nettest.cpp`, under a second: numbers, sections and texts of the bit buffers, the numbers of 300 connections, then every packet of `tests/packets`
taken apart by the game's own code and put together again, which must give the same bytes. Packets built by hand add what a race
does not send: objects made while playing, deletion, chat, dead reckoning, small variables. The order of the bytes in packets is
checked against fixed bytes, so that a build for a big-endian system shows a mistake: run once so for 32-bit PowerPC (gcc, emulated),
with the network code alone and stand-ins for the rest of the game.

    python -I tools/nettest.py linux-asan --fuzz 60 [--seed N]

runs `tests/netfuzz.cpp` for 60 seconds with each recording: damaged packets of the recording, and made ones, go to the host's and to the
players' side of a session, to the library, the list of games and the readers of the online service, and by TCP and UDP to a whole host and
a whole client on 127.0.0.1. The same seed gives the same messages. Without a crash there is nothing to see: what is read or written in a
wrong place shows only in a build with the sanitizers (gcc on Linux, `-fsanitize=address,undefined -fno-sanitize=alignment`,
`ASAN_OPTIONS=detect_leaks=0`). Run over the network code as it was before the checks, it stops within seconds in all parts but
the online service. Objects made while playing are not made there: that needs a level.

    tools/lantest.sh build/linux-gcc/nettest
    RMSERVER=./rmserver tools/lantest.sh build/linux-gcc/nettest      # also through the server (tools/server), which python3 -I tools/servertest.py ./rmserver tests alone

(Linux, half a minute, without root) hosts, finds and joins LAN games between made computers with several networks: two networks in
common behind one where nobody is, the same with a firewall like that of Windows before the player, a router between them, and each player behind a router that hides the address, as on the internet. With the game as a second argument
(`tools/lantest.sh build/linux-gcc/nettest build/linux-gcc/RaymanM`, a minute more) it plays `lan-finish` and `lan-client` through both routers, with the lines of the baseline. `RM_REGRESS_NETWORKS=2` gives each instance of a LAN scenario on Windows two
networks: the host's lines stay the same; the client's differ in the 14 frames around the game's appearance in its list.
The messages of the online service go through its queues: each whole, cut off and with fields of a wrong kind. Not checked there: what the game does
with a message, and messages 2, 3 and 4 about players beyond the recordings.

    python -I tools/package.py v0.2.0 build/clang/RaymanM.exe build/clang64/RaymanM.exe build/unix

makes the packages of a release in `build/release`, the source of FFmpeg that has to lie beside them, checksums. The proof must have
passed with the same programs. `build/unix` holds what `tools/release/unix.sh` has built for Linux (on Debian 12, so that the programs run with glibc 2.36) and on a Mac;
those programs are others than the ones of `tools/build.py` and go through the scenarios themselves: on x86 and ARM with 64 and 32 bits, on the Mac. That found gcc 12 leaving out a
rounding, which made another game (`CMakeLists.txt`). Their SDL is inside, where `nodraw.c` does not reach it: `SDL_VULKAN_LIBRARY` with `tools/ref/nodrawvk.c` leaves the
draw calls out; on the Raspberry Pi the 64-bit one drew on the graphics chip, in a Weston without a screen.

    python -I tools/launchertest.py build/clang/RaymanM.exe

half a minute: the program started as RecompLauncher does it, after `recomplauncher.json`: alone in a folder, the game in another one, settings written before
the first start. Both games give the baseline's lines and write nothing into the game's folder. Not checked: RecompLauncher itself. After a change of the file, hold it against the launcher's schema too (its address is in the file).

    python -I tools/wintest.py build/clang/RaymanM.exe

about 45 seconds: a minimised game stands still and goes on with the same lines (but for the clock in the frame of the pause), a
closed one ends by itself; in full screen F11 leads to a window and back, and the pause gives the same lines too. All on a desktop nobody sees (`tools/desktop.py`). Not checked: the real change of the focus, which would take it from the user.

Other sizes: `--size WxH` of `regress.py`, by eye with `--shots`, looked at in 1280x720, 1920x1080, 3840x2160, 2560x1080 and 1280x1024. Full screen (F11 there and back too) was tried
on Linux, on an invisible X server (Xvfb, 1920 x 1080) with a window manager: 640 x 480 stands in the middle, 1280 x 720 fills it. On Windows `wintest.py` does it. Not checked: full screen by eye on
Windows, on macOS at all, a video on a wide screen.

Pictures between the frames: `--part X` draws every picture at the part X of the way from the frame before. The lines must stay the baseline's;
with `--shots`, part 1 is the frame itself to the last pixel and part 0 the frame before, but for texts and flat icons. The time is real only without
the harness: measured once on Linux with `gamescope --backend headless -r 144`, 65 frames and 141 pictures a second, as many frames as without. Not
checked: a real screen above 70 Hz.

Delay from the key's state to its picture: measured without the harness and without a screen that is seen (an invisible desktop, 60 Hz), with a
clock noted at the read of the events and after the picture has been handed over. Before row 35 of `docs/DEVIATIONS.md`: 50 ms with Direct3D 12 and
with Vulkan, three pictures. Since then: 1 to 2 ms with Direct3D 12, which hands over without waiting, and 16.5 ms with Vulkan, which waits for the
screen in that call. What the system and the screen add is not in these numbers. Frames in flight: on a Raspberry Pi 4, where the graphics chip is
the limit, one is as fast as two. Its speed in a race, counted in finished pictures: 78 a second at 640x480 (53 before the two shorter pixel programs), 24 at 1280x720.

    python -I tools/inputtest.py [msvc|clang]

runs `tests/inputtest.c`, about a second, without a window or a real device: keys, typed text, mouse, gamepads and joysticks
plugged in and out, rumble, on SDL's dummy video driver and virtual joysticks. Not checked: a real gamepad, other keyboard
layouts than the English one. The scenarios do not pass SDL's input: a test run takes it from its script.

    python -I tools/rendertest.py [msvc|clang]

runs `tests/rendertest.c`, a few seconds, with hidden windows: 42 made scenes drawn by the renderer and by Direct3D 8 (Windows'
own `d3d8.dll`, so 32-bit only) with the same state, vertices and textures. At most 0.6 % of the pixels may differ by more than 12 of
255 (1.5 % where mip levels change). They have what no level shows: operator 0, "texture alone", chrome, spot lights, CCW, mirrored
objects, drawing into a texture. The pictures are kept in `build/rendertest`, the renderer's on the left.

    python -I tools/shotcmp.py A B [PICTURE]

compares the pictures two builds have left in `build/run` after runs with the same `--shots`, worst first; with PICTURE it writes
the worst six side by side with their difference.

Too many games at once (more than about 12) can end a LAN run with "not everybody came": a limit of 20 s of the harness.

Not covered: packet loss, delay and reordering, a third player.

A crash prints its address and the return addresses on the stack, for the exe's `.map` file.

## Linux

`regress.py`, `nettest.py` and `filetest.py` run there as on Windows, against the same baseline. Without a display and a graphics card,
as in WSL: `SDL_VIDEODRIVER=offscreen` and Mesa's `lavapipe` for 32-bit x86. That draws with the processor and is far too slow for 12
games at once, so `tools/ref/nodraw.c` goes in front of SDL: draw calls get through only in the frames of `--shots`.

    gcc -m32 -shared -fPIC -o build/nodraw.so tools/ref/nodraw.c
    LD_PRELOAD=$PWD/build/nodraw.so SDL_VIDEODRIVER=offscreen python3 -I tools/regress.py build/gcc/RaymanM --against tests/baseline/ref

A 64-bit build needs the same without `-m32` and the `lavapipe` of the system itself. On a Raspberry Pi 4 (ARM64) all scenarios run so.

The harness is at the same calls as on Windows, by the linker's `--wrap` (`src/app/Specif/LNX_hook.c`) in place of the import table.

## Videos

No standing test: runs play none. Compared once, by programs written for it, with `binkw32.dll` (`BinkCopyToBuffer`,
`BinkGetTrackData`, the volume Bink gives DirectSound): pictures, sound, volume, the time of every picture. In the game: missing
and damaged files, ESC, SPACE and E-S-C (posted to the visible window; there can be a second one of class `SDL_app`), a loss of the
focus for 3 s (as SDL events). Not checked: by eye and ear, full screen, a video started by a script.

## Files, settings, first start

    python -I tools/filetest.py [msvc|clang|linux]
    python -I tools/firststart.py build/clang/RaymanM.exe build/ref/RaymanM_h.exe

The first runs `tests/filetest.c`, about a second: names in the wrong case, lists, `Ubi.ini`, the user's folder and what is taken
over from a retail game. `linux` builds it with the gcc and SDL3 of WSL, where case counts. The second starts the game without
settings and with a retail save, in a folder with letters outside ASCII, and compares with the reference (about a minute).
A test run keeps settings and saves in its own folder (`RAYMANM_USER_DIR`), never in the user's.

## Loaders of the level data

    python -I tools/loadtest.py [arena] [msvc|clang|gcc|msvc64|clang64|gcc64] [LEVEL ..]

`tests/loadtest.c` loads the fixed area and a level with the loaders of the modules, without the game, and compares every object with
its place in the file: values equal, every pointer leads to what was loaded from the place it names, nothing loaded twice. It names
bytes that no loader reads and pointers that nobody follows, and compares the sound events with the table of the file. All 30 levels take
about two seconds. In a 64-bit build the structures differ from the file's: there every pointer of the file must be found in the object loaded.

## macOS

    VCPKG_ROOT=.. python3 -I tools/build.py          (the compiler of the Command Line Tools, CMake, Ninja, nasm)
    python3 -I tools/regress.py build/clang64/RaymanM race battle menu training --shots 700,2500 --against tests/baseline/ref

Draws with Metal, in a hidden window and without an icon in the dock; somebody has to be signed in at the screen. `nettest.py`, `filetest.py`
and `loadtest.py` take `clang64`. macOS has no `--wrap`: the harness's functions have the names of the system's and come before them.
The loopback has one address only, so the LAN scenarios run between two computers (`farlan.py`).

Played on an Intel Mac: the four scenarios and all levels of Rayman M and the race, the battle and the levels of Rayman Arena
give the baseline's lines, and so do `lan`, `lan-finish` and `lan-client` with the Mac as the host and 64-bit Windows as the client. Ten pictures of the scenarios against
Windows: mean difference below 0.2 of 255, at most 0.001 % of the pixels more than 24 apart. Not tried: sound, videos, input, a Mac with an ARM processor.

## Byte order of the files

    RAYMANM_USER_DIR=build/run/order build/clang/ordertest [-v] FILE..

`tests/ordertest.cpp` writes a save and reads it back, reads a picture, every 8th picture of each archive (`.cnt`) given, and loads each sound
bank (`.hxd`) given and writes it again. It prints a hash of every result: the lines must be the same on every system. They are, for the
9 archives and 117 banks of Rayman M, in the 32-bit and 64-bit builds of Windows, on 64-bit Linux, on macOS and on emulated 32-bit big-endian PowerPC. `-v`
gives a line for each object of a bank, to find the first that differs.

The whole game runs so too (gcc for `powerpc-linux-gnu`, qemu's `qemu-ppc-static`, a static SDL without video and sound drivers): linked
with functions of SDL_GPU that do nothing and an `avformat_open_input` that opens nothing, started by `regress.py` with the emulator in
front of the program. The state hash takes numbers by their value, so the baseline is the same. A scenario takes half a minute to a minute and a half.

## Reference

`build/ref/RaymanM.exe` and `.map`: the decompilation's VC6 test link at `57c9495`, frozen.

    7d9937423a06247805b93798c546b82bd433c968d78c14a897af5ada4b135154  RaymanM.exe
    0027d2999f33ff60a0f6dafd7d04e835369fac5b416936e1fa1841226aa36c45  RaymanM.map

It has no harness, so `python -I tools/ref/link.py` links `build/ref/RaymanM_h.exe`: the import commit compiled with VC6
(464 objects, kept in `build/ref/obj`; that commit is older than the public history) plus the harness at the game's Win32 imports. Without the harness the same objects
give an exe of the same size with the same 13503 symbols as the frozen one; only the place of functions differs, because
two objects hold their sections in another order. `tests/baseline/ref` are its lines, but for the scenarios named above.
What the original leaves to chance is defined in it (`DEFINED` in `link.py`, `docs/BUGS.md` rows 6 and 41). The harness is the one of commit `9601166`:
later it uses SDL, which VC6 cannot read.
`build/ref/lib` (import libraries, object order, export list) was copied from the decompilation's `build/link`.

For Rayman Arena the reference is its original program, `build/arena/R_Arena.exe`, unchanged: `python -I tools/ref/arena.py` makes the
harness a `dinput8.dll`, a library the program loads by itself, which `regress.py` puts beside it. The harness reads the engine at the
addresses in `tools/ref/arena.h`; no LAN games. `tests/baseline/arena` are its lines, those of `lan-*` excepted.

    python -I tools/regress.py build/arena/R_Arena.exe --arena race battle levels --against tests/baseline/arena

The reference can crash in the sound library, rarely (`docs/BUGS.md`): run the scenario again.

## Arithmetic

VC6 computed on the FPU stack with 53 bits and rounded to float only where it stored a value. The port does the same with
`double` in the source (decision 5), without a compiler option:

- an operation whose result is used further before retail stores it is calculated in `double`: `(double)a * b + c`. One that is
  stored at once needs nothing, the result is the same;
- a variable that retail never stores, or stores only now and then, is `double`; `(float)x` stands where retail reads the
  stored copy, and plain `x` where it goes on with the unrounded value;
- a function that returns an unrounded value returns `double`;
- division by a constant is a multiplication by the rounded inverse: `x * (float)(1.0f / 140.0f)`;
- the grouping of a sum is retail's, which can differ from one line to the next. Do not "tidy" such expressions.

    python -I tools/mathtest.py [msvc|clang|msvc64|clang64 ..] [FUNCTION]

compares 65 functions and the three tables of `MTH` with the code of the original's compiler, about 2 s: `tests/mathtest.c` calls each with the
same 20000 made records, once linked with the VC6 objects of the reference and once with the port's. Every bit counts; what is
left out stands at the top of that file. With FUNCTION: the first record that differs, before and after the call.

To find a difference: the first line that differs names the part of the state; `RM_REGRESS_DUMP=N` adds the matrix and the
script variables of every actor in frame N. Then link the port with some of its files compiled by VC6 (`/O2 /Gy /MD`): halving the set of files, and
then of functions, gives the function. Its VC6 listing (`/FAs`) shows which values are stored (`fst`, `fstp`).
Builds for processors with fused multiply-add need `-ffp-contract=off`.
