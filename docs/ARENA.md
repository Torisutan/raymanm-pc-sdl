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
| Sounds | the same names; music and most effects equal, 122 files differ (not looked into) |
| Videos | another `Intro.bik` and `Outro.bik`; `Yamakasi.bik` is missing |
| Texts | the network texts, also in French and Spanish; corrected spelling; "2, 4, 6, 8 seconds" where Rayman M has "5, 10, 15, 20 seconds" |

Values of the actors: what could be paired in two races differs in text numbers and in the order of objects; no changed value of play
was found there. Battles could not be compared this way for certain, their scripts changed too much.

## Network

Arena has the LAN menu (`docs/NETWORK.md`) and network texts for battles. A third of the network code of Rayman M is not found in it, so
that the two may not understand each other's packets.
