# Rayman M (Europe, PC) and Rayman Arena (USA, PC) compared

`RaymanM.exe` of 20 November 2001 against `R_Arena.exe` of 12 July 2002, with their data. Read from the files; Arena has not been seen running.

## Program

Every function of the VC6 objects of Rayman M was looked up in Arena's exe, first by its bytes without addresses, then by its instructions.
Share of the code's bytes:

| | equal | slightly changed | changed | not found |
|---|---|---|---|---|
| all | 59 % | 14 % | 14 % | 14 % |
| mechanics (`MEC`) | 99 % | 0 | 0 | 0 |
| collision (`COL`) | 88 % | 5 % | 5 % | 0 |
| sound (`SND`) | 82 % | 11 % | 3 % | 2 % |
| script engine (`AI`) | 57 % | 18 % | 16 % | 7 % |
| game (`GAM`) | 56 % | 16 % | 17 % | 9 % |
| renderer (`GLI`) | 48 % | 7 % | 21 % | 22 % |
| network (`NET`) | 39 % | 10 % | 14 % | 36 % |
| menus (`ORB`) | 31 % | 64 % | 3 % | 0 |
| effects (`AGO`) | 24 % | 21 % | 27 % | 27 % |

"Not found" can be removed or rewritten. About 1100 functions (440 KB) are only in Arena, libraries included.

Script commands: 908 procedures in place of 866, 517 functions in place of 490, 186 of a third kind in place of 182. The old ones are still there
in the same order; the new ones stand between them, most at the network, menu, sound and language commands and at the end, so that the
numbers in the data are shifted. That is why neither engine can run the other's data.

## Data

| | Result |
|---|---|
| Levels | the same 16 races, 13 battles and one menu level; none new, none gone |
| Geometry, collision | 96 to 100 % of the positions equal in the 18 levels compared: the same maps |
| Race scripts | about 3 % larger; of those of the same form nearly all the same |
| Battle scripts | about 17 % more scripts, 21 % larger |
| Menu scripts | about 23 % more scripts, 47 % larger |
| Textures | 2270 of 2285 pictures have the same pixels; a few redrawn (birds, fonts, title), 37 new: icons for the network, Polish letters |
| Sounds | the same names, in one `Sound.cnt` for each of the three folders instead of loose files under `World\Sound` (`SND/sndstdio.c`); music and most effects equal, 122 files differ (not looked into) |
| Videos | another `Intro.bik` and `Outro.bik`; `Yamakasi.bik` is missing |
| Texts | the network texts, also in French and Spanish; corrected spelling; "2, 4, 6, 8 seconds" where Rayman M has "5, 10, 15, 20 seconds" |

Values of the actors: what could be paired in two races differs in text numbers and in the order of objects; no changed value of play
was found there. Battles could not be compared this way for certain, their scripts changed too much.

## Network

Arena has the LAN menu (`docs/NETWORK.md`) and network texts for battles. A third of the network code of Rayman M is not found in it, so
that the two may not understand each other's packets.

## Numbers of the script commands

The commands of Rayman M are all there and in the same order, with the same mark for commands of another actor. Arena's new ones, by Arena's
numbers; every other number is the next one of Rayman M:

| | Arena | Rayman M | new in Arena |
|---|---|---|---|
| conditions | 186 | 182 | 142, 183-185 |
| functions | 517 | 490 | 19, 129-133, 231, 232, 367-370, 419, 428, 430, 436, 441-444, 510-516 |
| procedures | 908 | 866 | 109, 153, 221, 237, 548-550, 562-564, 639, 640, 691-693, 751, 769-771, 779, 781, 783, 784, 889-907 |

Found with the handlers of both tables and their branches, then checked with the scripts that have the same form in both releases: 445 different
commands in about 116,000 places, none against the table. Keywords and operators have the same numbers.

Then every command was followed through its handler in both programs, by its number, and what it calls was compared. That decided the neighbours
whose scripts look alike: 142, 436, 779 and 781 are the new ones, not 141, 437 and 782; and procedure 750 is Rayman M's 735 (a network variable
with sign), 751 the new one without sign.

The data use only these of the new ones; the menu's all belong to its network pages, whose code is Arena's own (step 3):

| | used in | what it does |
|---|---|---|
| condition 185 | menu | is a game of the Ubi.com game service installed (registry); decides whether the button for it is active. Always "no" here |
| function 428 | menu | a player's value (the character chosen), from the place in the game |
| function 430 | menu | a number of the session, plus 1; 0 without a session |
| function 436 | menu | an option of a game as a number (435, Rayman M's 420, gives it as text); game -1 is the own one |
| function 441 | menu | an option by its name (`GameType`, `Map1` to `Map4`, `EndCondition1`, `NbPlayers`, `NbSeries`, `Weapon` ..) |
| function 442, procedure 784 | menu | result of, and request for, the start by the game service |
| procedure 779 | menu | sets the own value and tells the others |
| procedure 781 | menu | sets an option of the own game to a number (780, Rayman M's 760, to a text) |
| procedure 783 | menu | the host numbers the players anew, 1 to 4 without gaps, and tells everyone (0x00568010) |
| condition 183, procedure 769 | 29 levels | 769 says "ready" to the session, 183 is true when all are (0x004B4460, 0x004B4410); without a session always |
| condition 184, procedure 770 | 29 levels | 770 begins to agree on a common time, 184 is true when it is known (0x004B44E0, 0x004B4490); from then on it is what `NetGetCurrentTime` gives. In the port the time of a session is always common |
| function 443, procedure 771 | 29 levels | 771 reports four results of a match (0x004B4550), 443 is the answer (0x004B4580): 0 none yet, 1 not accepted. The host compares the reports and hands them to Ubi's service (0x0056E820, 0x0056FFF0) |
| procedure 639 | 13 levels | the skin of a main actor of the camera, by its place in the list: a shot that hits the skin counts for the actor |
| procedure 751 | 13 levels | a network variable without sign |

Of the session's commands only what they do without a session is written.

**Aiming** (0x005189C0, 0x00518CD0, 0x0051BE60): the actor aimed at is the main actor whose skin the line hits; in the first and the
third function it is none if the line hits no actor, where Rayman M keeps the last one.

## Engine

What the ten recorded runs of the original program (two tournaments, eight levels, `tests/baseline/arena`) showed to be different, with
all matrices and script variables compared frame by frame. The port matches them in every value.

| where | Rayman M | Arena |
|---|---|---|
| `CAM_fn_p_stUpdatePosition` (0x0051D240) | the target's position is renewed only when the camera got another target | with every call |
| start of a level (0x00441F00) | tests whether an always active character is marked as such, nothing sets the mark | marks all of them |
| time at the start of a pause (0x00439780) | with the time since the last frame | without it |
| values handed from level to level (0x00443AC0, 0x004F68CF) | gone once read | stay |
| size of a text (0x00565405) | with the font the text before ended with | with font 0, as it is drawn |
| smooth passage to another animation (0x004399B0) | one at a time in the whole game: the search looks at the first of 32 places only | up to 32 |
| proportional transition (0x00436000) | goes on at a whole frame | keeps the part of a frame |
| sub-animation (0x00449B00, 0x00449FC0) | a bone turns around the pivot it has in the sub-animation | around the one it has in the main animation; a bone the main animation has not is left alone |
| level started again (0x0042D580) | its music goes on | the music is requested again |
| lights of a character (0x00409710) | off if it excludes the others, also with a light of its own | turned on again before it is drawn, unless its own light is the only one |
| character written into a text (procedures `StringAddChar`, `StringReplaceChar`, 0x004E66CF) | inside the text only | at its end too |
| viewport 0 of `MP_SetViewportSizeAndPos` (0x004F59B4) | the first one | the fifth, the one of the whole screen |
| two spheres with the same centre (0x00599790) | divides by a length of 0 | no collision |

**Up to four poses for a bone** (0x00448260 to 0x0044A980): Arena's program can mix a sub-animation into the main one over the first or the last
four frames, start one at a later frame, and end a passage at a later frame of the next animation. Only procedures 548 to 550 and 907 ask
for it, and no level uses them: the port has none of it. The proportional transition is in one state of 13 levels, a different pivot in 422 of
875,091 pairs of a sub-animation's bone and an animation.

**Effects** (`AGO`): the scripts of the levels ask for 45 effects, the same ones in both editions (Rayman M one more, 151), and their code
does the same; so do the 18 kinds of `AGO2`. Only in Arena, asked for by no level: the effects 32, 4607 and 4608, one more kind of `AGO2`, and
from number 10000 on a system of its own with up to 2048 objects (0x00543B40). The port has none of these.

The port takes the last row of the table for both editions (`BUGS.md`). The texts of Arena's program know three more codes, `\h`, `\w` and `\s`
(height, width, spacing); no text of either edition has one, so the port does not.

**Settings and saves:** the section of `Ubi.ini` is "Rayman Arena", in Rayman M "RaymanM"; the same keys, and `UDPPort` and `ModemQuality` for the
network. The files of the saves have the same form (0x00443B40, 0x00443FC0). The port keeps those of each edition in a folder of its own.

**Recorded demos:** Arena reads one more record (0x0043C4C8), a sub-animation that starts at a later frame. Neither edition has a demo file, and no
level uses such sub-animations: the port does not read it.

**Camera** (`AI/CAM_Shooter.c`): Arena's new command, procedure 640, sets a kind of its own (`gs_lFastCamera`). With it the camera goes behind
the actor after 0.5 s in place of 2 s, no longer turns with the actor's side steps, is faster when it follows a target (60), and aims with
lines of kind 1. For all of Arena:

| function | difference |
|---|---|
| 0x005180E0 fast alignment | behind the actor at once, all three speeds 180 |
| 0x00519300 | moved up only in front of a surface that points upwards |
| 0x00519E40 race | the angular speed stays as it is during the fast alignment; the actor counts as "coming towards" from 112.5 degrees on, in Rayman M from 90 |
| 0x0051A400 | the speed proposed to the collision is the turn of the view, not the way of the camera |
| 0x0051AA50, new | the target moves to the side, the more the actor turns away from the view |
| 0x0051ACA0 collision | the two lines start at the moved target, 36.87 degrees to each side in place of 45, higher with two players; the distance is measured along the view |

**The FPU's precision:** Direct3D sets the thread that creates the device to 24 bits. In Rayman M this is not the engine's thread, in Arena it
is, so the finished Arena calculates everything with 24 bits. The port calculates both editions with 53, and the harness keeps the original at 53
for the comparison (`tools/ref/arena.c`): what is compared is the code.

## Structures in the level files

The loaders read Arena's structures into the engine's own (`GAM_g_eEdition`). The field
offsets of 757 functions that both programs have, but not with the same bytes, show these shifts (Rayman M > Arena):

| structure | shift | seen in |
|---|---|---|
| 3D data of an actor (`GAM/Actions/3dData.h`) | 0x8E > 0x90, from 0x90 on 4 bytes more: the forced frame at 0x8C is a `float`, in Rayman M an `unsigned short` | 24 functions at 0x90 alone |
| geometric object (`GEO/GeoObj.h`) | from 0x0C on 4 bytes more: a new byte at 0x0C: not 0 = the vertex transparency is not used for drawing. 0 in all 30 files and in every new object, so the loader leaves it out; 0x58 bytes in all, in Rayman M 0x54 | 11 functions at 0x0C, 16 at 0x20 |
| camera (`AI/CAM_Shooter.c`) | 0x10 more from 0x2C or 0x84 on, 0x1C more from 0x1A0 on (the view of the frame before, 12 bytes at 0x1A8), 0x20 more from 0x1D8 on | 12 functions at 0x1A0 |

The camera's structure is not in the files: the engine has four of them in its own memory (`a_stCamShooter`).

Both programs hold a table with the size of each of the 241 types of structures in the files (Rayman M: `DAT_005AF158` in `PLD/pld_call.c`). It has the
same length in Arena, and four sizes differ:

| type | Rayman M | Arena | |
|---|---|---|---|
| 0x08 | 0x158 | 0x15C | 3D data of an actor |
| 0x29 | 0x54 | 0x58 | geometric object |
| 0x95 | 0x4C | 0x48 | element of triangles (`GEO_tdstElementIndexedTriangles`): the last word is missing, how Rayman M draws its light map |
| 0xBE | 0x24 | 0x0E | key frame of an animation: `tdstFileKeyFrame`. What can be calculated is missing (position, distance, angles); the position is the vector itself, in Rayman M a direction of length 1 and a distance. The 866 keys of Lagoon 1 are otherwise the same. `fn_v_InterpolBetweenKeys` is another function there (below) |

Each level of Arena also has a manager of the cutscenes (`CINE_Manager`, 0x64 bytes) at 0xAC of the head.

`tools/loadtest.py arena` checks all of this: 30 of 30 levels, 1,155,630 of 1,155,630 pointers.

**Animation files** (`Anim/aniN`, one for each family): their pointers name the area 0x66 + storage bank (0x0042C470), in Rayman M the bank itself.
`tools/loadtest.py` reads them with every level.

**Between two key frames** (`fn_v_InterpolBetweenFileKeys`, 0x00448260 and 0x00449FC0) Arena interpolates the two quaternions with sines and
arc cosines instead of a table, and position and scale in a straight line; it leaves the scale out as soon as one of its three values is 1 (within
0.005). It can weigh up to four such poses, which is how it passes from one animation to the next. The port calculates one pose and still
passes over with Rayman M's intermediate animations (step 2).

**Pictures:** those with an alpha of only on or off have a format of their own, 1888 (0x760): 32 bits, always one size. 686 of the 1000 pictures
with alpha are such. After loading, Arena switches the materials of one such picture from blending (operator 3) to the alpha test (operator 8),
also for 1555.

Open: what the bits of the new byte mean, and types of the same size without pointers whose fields differ (those with pointers are the same: `LEVELDATA.md`). Other
shifts belong to objects of the network and the sound library, which are not in the files.
