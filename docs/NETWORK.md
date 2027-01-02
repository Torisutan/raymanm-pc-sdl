# The network code

Read from the source, not yet from a running game. Points marked (?) wait for the two-instance runs of Phase 2.
Where the names come from: `docs/NAMES.md`; those of the library (`netgame*`) are still to be replaced. Bugs: `docs/BUGS.md`.

## Layers

| Layer | Files in `src/NET` | Task |
|---|---|---|
| Script and engine calls | `netsession`, `netpersos`, `nettext` | what `AI`, `GAM/Engine.c` and the chat call |
| Options | `netoptions` | kind of game (`m_iMode`), names, address, port; makes and deletes the session (`NET_g_poSession`) |
| Session | `netserver`, `netclient`, `netlocal`, `netplayers`, `netconnection`, `netflags`, `netserverflags`, `nettextserver` | players, clock, reliable messages |
| Shared objects | `netregistry`, `netobject`, `netsharedobj`, `netsharedvar`, `netvars`, `netvarlist`, `netsharedserver`, `netreckon` | persos and always objects with their variables |
| Ways | `netserverway` (host), `netlanway` (client), `netlocalway` (the host's own client, in memory) | carry a session's packets |
| Ubi library, game | `netgameplayers` (client), `netgamehost*` (host), `netgameconnect*`, `netgametcpudp`, `netgametcp`, `netgameudp`, `netgamesocket`, `netgamemsgqueue`, `netgamefifo`, `netgamegsmessage`, `netgamedata` | connections, login, messages |
| Ubi library, LAN list | `netgamelanapi`, `netgamelan`, `netgamelansockets`; the engine's side is `netlanlist` | announce and find games |
| Ubi library, online only | `netonline`, `netgamelogin*`, `netgamesession*`, `netgamelobby*`, `netgamearena`, `netgamedb*`, `netgameping`, ... | Ubi's service; not used on a LAN |

## Life cycle on a LAN

1. Mode 3 (`NetSetMode` -> `fn_vSetMode`): `WSAStartup`, LAN list on UDP port 41000 (0xA028, confirmed as the port). The list has sockets in
   every network of the computer (original: in the first only). The own address is that of the network, with several 0.0.0.0, which is all.
2. `NetSetPlayerName` sets the player's name. `NetSearchGames` empties the list of games and broadcasts a request; only games whose session name
   equals the given one are listed.
3. Host: `NetCreateGame` announces the game, then `fn_bOpenSession(1)` makes the server (way `CServerWay`, "RAYMANMP",
   "Session_RaymanMP"). Client: `NetJoinGame` makes the client session (way `CClientWay`) with the address and port of the
   chosen game.
4. Both wait in `fn_bWaitForSession`, a loop (in the original without a pause) that ends when the session runs, fails, or Escape is pressed. States of
   a session: 0 start, 1 connecting, 2 waiting for the player's number, 3 running.
5. Every frame `NET_fn_vUpdate` (from `fn_vOneTrame`, and from `PC_Vignette.c` while a level loads): LAN list, receive, send.
6. `NetStopAnnouncingGame` stops the announcement, `NetCloseSession` leaves (`fn_vCloseSession`).

Mode 1 was started from the command line (`-GSLaunch`) by Ubi's client, which gave name, address and port through shared memory; the option
is gone with the client (`docs/DEVIATIONS.md` 23). The script nodes in the level files show the LAN commands (`NetGetNumberOfGames` to `NetStopAnnouncingGame`, `NetSetMode` to `NetSetPlayerName`) in
all race levels (`TribeBin`) and none in `MenuBin`. The battle levels (`FishBin`) only have the commands for shared objects.

### The LAN menu cannot be reached in Rayman M

This is about the data of the European Rayman M (November 2001). The PC version of Rayman Arena (USA, July 2002) has the menu:
"The LAN menu of Rayman Arena" below.

In Rayman M the texts of the main menu still hold "??OFFLINE??" (number 70) and "??ONLINE??" (72), on both sides of "OPTIONS" (71): it
looks like an earlier main menu with these three entries. Nothing uses them any more: no script of `MenuBin` names 70 or 72, no text number is
calculated, and the main menu's page (`menu.lvl` 0x18C998) makes its buttons from 73 "NEW GAME", 75 "LOAD GAME", 71 "OPTIONS" and 441.

The Xbox version of Rayman Arena (USA) has no LAN menu either: no such text in its `MENUbin`. Its race and its battle levels both have
the texts of a network game ("there is not enough connected player to play", "some players could not join the Game") and of a
developers' menu with "Multi ( network )", so battles over a network were at least begun there. In Rayman M only the races have them.

The LAN commands belong to an actor in every race level that holds the developers' own menu ("Network mode", "Create Game", "Join
Game"; in `crypt1` the model at 0x29B768, comports 5 and 19 to 28). In the shipped game only its pause menu opens: no script
found leads to comport 5. The shipped front end offers single player and split screen only.

Its texts are in `TribeBin/fix.lvl` (0x9CEC, 0xAE78 to 0xAF5C, 0xCFFC to 0xD3BC), in English only and with spellings nobody corrected:
"Internet / LAN", "Network mode", "Player NAme", "GAme Name", "Create Game", "join Game" ("- no game -"), "Kill Create Game",
"UBI League" ("- no connection -"), "Network parameters", and while playing "Waiting for Connection ...", "Not connected !",
"there is not enough connected player to play", "waiting for other players responses...", "is disconnected !!!", "Connection Lost !!!".

What it does is all there and works. The menu hands a race its settings as named values (`SAV2_..InPipeline`), and
`itribe_gamemode` 6 is the network race with `iplayernumber` players: the manager of the race (model 0xD94B4) then waits for the
others, starts the countdown for all, shows who left, asks whether to go on, and ends the race when the connection is lost.
The race ends for everybody when the first player has finished. The battle levels have no such mode: their manager knows only
`ifish_gamemode`, so a LAN battle does not exist in the shipped data.

A session opened from a level does not survive the change of level (`docs/BUGS.md`), so the menu may never have worked as shipped.

### How the front end of Rayman M is built

Read in the scripts of `MenuBin/menu/menu.lvl`; the numbers are places in that file.

- A page is an actor. It enters itself in a table of the menu's manager (`FRA_Menu_Target_I1`, variable 56) and sleeps while its custom bit 17
  is set; the page before wakes it by clearing the bit. The main menu is page 2.
- A page's script makes its disc with the `ORB_*` commands: button sets, in each a button with number, texts and icon, then
  `ORB_Disc_GenerateSeparators` and `ORB_Page_Update`. The main menu's (0x18C994) has the buttons 5 "NEW GAME", 6 "LOAD GAME", 3 "OPTIONS" and
  1001 (text 441, icon `icona_quit`). A button of type 1 leads to the page its last number names ("OPTIONS": 7), one of type 0 is left to the script.
- The page then waits (0x18D220) for the manager's sign that a button was confirmed (`PAO_MultiControl_I1`, variable 18). The button's number
  is in the manager's variable 30. It plays sound event 53, sets status 2 of the button, wakes the next page's actor and sets the
  manager's variables 42 and 43 to 1; the sign is set back to 0.
- A window needs only `ORB_Menu_AddWindow` and `ORB_Window_SetData` (title, corners in hundredths of the screen): one script (0x18F29C) draws
  frame and title of all of them. The page writes its texts (procedure 653 -> `JFFTXT_vAddText`, in thousandths) and pictures
  (`MP_SetIcon` -> `AGO_vSetIcon`, in hundredths) itself; both stay until the same number is used again.
- The pointer is in the variables 0 and 1 of `FRA_MouseController_I1`, in hundredths.
- In a window sound event 62 is for moving, 54 for confirming, 59 for closing it.
- `XTE_Waitress_I1` starts a level (0x15FA88 ff.): when its variable 171 is set it writes all settings as named values, the player's options
  included, and changes the map. Before, a page fills its variables: 32 game (1 race), 22 people, 23 computer players, 12 `itribe_gamemode`,
  33 one or several players (one: always three laps), 13 laps, 14 bonus mode, 15 kill time, 35 level, and for each player 24 character, 25 costume, 26 device, 27 colour. The first is the
  own player, the others follow by their number in the session.
  The demo after 30 s (0x1993B8) is the shortest example.
- Levels: 21 to 44 are the texts 87 to 110. Characters 0 to 7: Rayman, Henchman 800, Razorbeard, Teensies, Globox, Tily, Razorwife,
  Henchman 1000; 1, 3, 4 and 7 have four costumes.
- The materials are in the level: `windows\angolo` (corner), `tubo_orizontale`, `tubo_verticale` (frame), `sfondo` (ground),
  `illumina_testo` (line chosen), `mouse_pc`; the icons of the discs are `icons\icona_*`. There is none for a network.

### The LAN menu of Rayman M in the port

`GAM/MenuLan.c`. The host announces level and laps as the settings `MapName` and `LapNumber` of the game, as Rayman Arena does. Each
player's character goes to the others as the player's value in channel 4 (`NET/netmatch.cpp`). When all players are there and all
characters known, every machine starts the race by itself through `XTE_Waitress_I1`; the race then waits for the others.

The session ends when the race level is left for the front end, before the level is freed: its slots point to the level's actors.
The named value `imenu_rollingdemo`, which the demo sets too, lets the front end begin with the title and the main menu.

### The LAN menu of Rayman Arena (USA)

Read in its data (`MenuBin/fix.lvl` for the texts, `menu.lvl` for the scripts) and seen running in the port. The main menu has one more entry:

- "NEW GAME", "OPTIONS", "LAN GAME" (icon `icona_lan.tga`). A page with "LAN GAME" and "ONLINE" ("UBI.COM is not installed") exists too.
- "Player Name :".
- "Create or join session": a list with "Session", "Map name", "Mode", "Nb players", and "Create", "Join", "Refresh".
- "Create": "Enter Session Name", then mode, level and settings, then "Launch". The settings go to the others as named values:
  `MapName`, `GameMode`, `ModeOfPlay`, `MatchTime`, `MatchPoints`, `MatchWeapons`, `LapNumber`, `BonusMode`, `KillTime`, `NbPlayer`, `Start`.
  The list takes them only to its own network, so in the port a player who found the game by the relay or by `LanAddresses` asks for them in the session
  (channel 4, `NET_eMatchSettings`), and then gets them there at each change. `NbPlayer`, with which the level starts, is then the number of players in the session.
- "Waiting for other players": four players, each "Loading ...", "Ready to play" or "Not connected !". "ESC = Cancel & Back".

The battle levels have the texts of a network game too ("Waiting for Connection ...", "There are not enough connected players to play",
"Waiting for Server response"), which Rayman M has for races only. Which commands their scripts call was not found out: the data asks
for a newer engine, whose commands have other numbers. Its header names 908 procedures, 517 functions and 186 of a third kind where
Rayman M has 866, 490 and 182. The engine of Rayman M cannot run it as it is.

## Together with the original programs

| Edition | Port with the original in one game |
|---|---|
| Rayman M | works, with either one as the host (`--peer` in `docs/TESTING.md`: the reference build of the original's code). The messages of the original are unchanged. What is repaired in the port works only as far as the original answers: it does not notice that a player has left, waits for ever after "Restart the level" and crashes when a player leaves by the pause menu |
| Rayman Arena | does not work: the original puts messages of its own into the types 1 and 2, the port has them in a type 4 (below) |

Rayman M's original has no way into a LAN game from its menus (above), so this matters only for one that was changed to have it.

## Threads and clocks

A LAN game has no thread of its own: all sockets are non-blocking and are read from the engine's frame. Only the online ping
(`netgameping`) starts one, and the relay (`netrelay`), which the harness never has unless asked for.

| Clock | Used for |
|---|---|
| `clock()` (`NET_fn_ulGetTicks`) | session time, resending, ping. The client adds an offset, so that both sides have the host's time |
| `QueryPerformanceCounter`, ms (`NET_fn_iGetClock`, `NET_fn_iGetTime`) | library: UDP hello, own time in UDP packets |
| `time(NULL)`, seconds | announcement every 10 s, TCP silence |

All three are virtual in the harness.

## Ports

| What | Port |
|---|---|
| LAN list | UDP 41000, in each network bound to the address there with `SO_REUSEADDR`; every message leaves from it, broadcasts too, so that a firewall that lets only answers in lets the answer of the computer asked through (original: a third socket with any port) |
| Game | TCP from 41500 up, the first that can be bound (also with `SO_REUSEADDR`), and UDP on the TCP port + 1 |
| Client | connects to both from any port |

The host drops a player after 90 s without TCP data. The client sends a keep-alive after 30 s of silence.

## LAN list messages

A 3-byte size (big endian), then a list `["address-counter", [type, [values]]]` (the port: `address-host-counter`) in the library's list form: `[` ... `]` list,
`s` text with a final 0, `L` 32 bits in network order, `b` 32-bit size and bytes. Numbers are sent as text.

- 4 and 5: request with address and port for the answer. With port 0, as the original always sends it, the answer is a broadcast,
  and from the port also a message to the address and port the question came from (a firewall lets only that one in); the port asks
  the addresses of `LanAddresses` with port 41000. If the packet comes from another address than the written one, the answer goes to the address and port it came from.
- 6: a game: session name, second text, address, port, settings (`A=B|C=D|`), four numbers (0, 0, most players, 0). In the list stands the address the packet came from.

## Library messages

| Bytes | Content |
|---|---|
| 0-2 | size with the head, big endian |
| 3 | top two bits: 0 library message, 1 game message; bit 0x20: only the latest counts |
| 4 | type |
| 5 | library message: two numbers of 4 bits, data from byte 6 |
| 5-6 | game message: sender, little endian; data from byte 7 |

The data is scrambled by `NET_fn_vCryptData` (order and xor, no key). Over UDP the data of a game message starts with two more
32-bit numbers: the sender's time and the last time it received.

The numbers in game messages have the lowest byte first on every system (`NET_fn_uwGetShort`, `NET_fn_iGetInt` and their `Set`
counterparts), those of lists the highest first; the bit stream does not depend on the system. The server's time is sent as two
32-bit numbers, seconds and milliseconds. The lists of the online service still carry values in the machine's order ("The online service").

Game message types: 1 to the others, 2 to a group, 3 to one player, 4 to the server, 5 to all. The first data byte is the
channel. The game uses channel 1. The library's own channels:

| Channel | Meaning |
|---|---|
| 0xFA | login: name (16 bytes), for an invisible player one byte more |
| 0xF9 | the player's id |
| 0xF3, 0xF2 | player joined, player left |
| 0xF1 | new master |
| 0xF0 | the server's time |
| 0xEF | scores |
| 0xED | UDP hello, every 500 ms until it is answered |
| 0xF4-0xF8 | groups |

The game sends with mode 4: UDP, only the latest packet, no guarantee. Mode 1 (TCP) exists but the session does not use it.

## The online service

Read from the code, the scripts and the two original programs; no server was asked. Names of messages are the library's own, "(inferred)" where it has none.

### What the games used of it

There were two ways, and the shipped games used only the second.

1. **Login inside the game** (`netonline` and the library behind it, below). It is complete up to the list of sessions, but no script of
   either game calls `NetConnectOnline`, `NetGetEvent`, `NetGetOnlineSession` or `NetGetNumberOfOnlineSessions`: all level files of both games
   searched. It holds no server address: that would have come from the script. Everything after the list (create, join, start) has readers
   and callbacks, but the callbacks do nothing and no code sends the requests.
2. **Ubi's own program** did login, lobby and chat, then started the game with `-GSLaunch` and handed the match over in shared memory.
   The port no longer has this (`docs/DEVIATIONS.md`, row 23). In it all players were clients: the host of the match ran at the service.

The handover: memory "GameService ShareMem Block" of 0x10000 bytes, mutex "GameService ShareMem Mutex". It starts with a 16-bit number of messages
and their offsets; a message is receiver (128 bytes), sender (128), window (32 bits), type (8 bits), text (1024).

| Type | From, to | Text |
|---|---|---|
| 1 | each side | empty: "I am here" |
| 2 | "GSClient" to "RAYMANMP" | `name@address@port@address@port@text`: the second address is tried first |
| 3 | "RAYMANMP" to "GSClient" | `0.0.0.0@0@none`: the match is over |

In Rayman M this cannot have opened a match: a session opens only after `NetJoinGame` or `NetCreateGame` has set `m_cSessionChosen`, and nothing on
this way sets it. Rayman Arena has a newer form: its menu ("ONLINE") looks for the service in the registry (`SOFTWARE\Ubi Soft\Game Service`
and `Game Service Games\RAYMANMP`), starts its program with `-f -l +sg "RAYMANMP"`, waits for the mutex "Ubi Soft GameLoft Client" and for the
match. After it the host hands the results to a server whose address stands in `ConnectURL` there, through the proxies in `NetTransfertFile.ini`.

### Form of the messages

Library messages (kind 0, "Library messages" above) over TCP. The data is a list in the form of "LAN list messages".
Numbers are not sent as `L` but as `b` with 4 bytes **in the machine's order**, which on the PC is the lowest byte first; types in an
answer are `b` with 1 byte. A big-endian system has to turn them. Longest texts, with the final 0: player 16, group, game and arena 33, address 129, data 1024.

The head names sender and receiver: 4 is a player, 1 the service, 2 an arena or a host's arena, 9 a host. A request is answered by 38 `GSSUCCESS`
`[type, [values]]` or 39 `GSFAIL` `[type, [error, values]]`. A type 209 `LOBBY_MSG` wraps messages of a newer lobby; the game sorts it by the type inside and has no use for it.
A connection counts as lost after 180 seconds of silence and says something itself after 30.

### Login

| Step | Player sends | Answer, and what the game does |
|---|---|---|
| 1 | connects to the address given; 102 `LOGIN` name, password, version "PC3.0" | success: event (2, 20) |
| 2 | 93 `JOINWAITMODULE`, empty | address, port: the first connection is replaced by one to there; event (2, 40) |
| 3 | 77 `LOGINWAITMODULE` name | success: event (2, 60) |
| 4 | 94 `LOGINSESSION` game (always empty) | success: event (2, 100), connected |

The password goes as text; the scrambling has no key, so everybody on the line can read it. Events for the script (`NetGetEvent`): -1 an error with the text `NETERR_nn`,
1 connection lost, 2 progress in percent, 3 the list has changed. After leaving: 95 `DISCONNECTSESSION`.

### Arenas and sessions

An arena is a server that keeps the sessions (the library's "groups"). It owns the numbers from its own up to its own + count - 1, which is how
the game finds the arena of a session.

| Type | From | Values |
|---|---|---|
| 141 `ARENANEW` | service | arena, count of numbers, name, address. The game measures its ping (ICMP) 3 times, then every 30 seconds |
| 144 `ARENAREMOVED` | service | arena |
| 82 `JOINARENA` | player to service | arena; answer: arena, port. The game connects there |
| 104 `LOGINARENA` | player to arena | name; answer: arena |
| 206 network (inferred) | player to arena | own network mask, own address, 4 bytes each in network order |
| 59 `PING` | arena | arena; the answer has the same type and is empty |
| 143 `NEWBASICGROUP` | service | name, session, parent, four numbers (3 to 6), master, number (8), data, game, more data: the list of sessions |
| 145 `DELETEBASICGROUP` | service | session |
| 182 find a session (inferred) | service, then player to arena | name, session; with session 0 a list of arenas to ask one after the other |

Without any arena for 15 seconds the session part ends; an arena with no session joined is left after 30 seconds. Errors the game makes itself:
40 no connection to the arena, 41 login there not sent, 44 arena lost.

Only read, never asked for (26, 28 and 40 are answers): 26 `CREATESESSION` name, session; 28 `JOINSESSION` session; 27 `SESSIONNEW` and 17 `GROUPINFO` as 143 without the last;
31 `JOINNEW` player, session, flag; 33 `JOINLEAVE` player, session; 34 `SESSIONREMOVE` session; 48 `MASTERCHANGED` session, player; 51 `UPDATESESSIONSTATE` session,
state; 60 `PLAYERKICK` session, text, name; 142 join failed (inferred) session, error; 166 `UPDATEPLAYERPING` player, ping, session; 202 `UPDATEGROUPPING` session, ping;
169 `UPDATEGROUPSIZE` session, size; 40 `BEGINGAME` session; 99 `STARTGAME` session, address, port, other address; 205 `BEGINCLIENTHOSTGAME` session, two texts, address, port.
The last two are the start: a player is told where the host is.

### The host at the service

`clGameModule`, the host of LAN games too, has a second way to start for the service: a settings file (`DATABASE`, `TRACES`, `SYSTEM` with `ArenaConnected`,
`PlayerStartPort` 41500, `ClientTimeout` 90) and an arena to report to. The port keeps it; nothing starts it.

| Type | Direction | Values |
|---|---|---|
| 2 `CONNECTIONREQUEST` | host to arena | name, number of the match, port for the players |
| 3 `PLAYERNEW`, 15 `PLAYERLIST` | arena to host | names of the players to expect |
| 48 `MASTERCHANGED` | arena to host | player |
| 3 `PLAYERNEW`, 4 `DISCONNECTION` | host to arena | player, number of the match |

From there on a match is the same as on a LAN: TCP and UDP to the host, login 0xFA, session packets.

### What this means for playing online today

- A server for the original service cannot help the port as it is: the game never logs in, and the program that did is Ubi's. For the original's way the port would have to get
  `-GSLaunch` back (with the missing `m_cSessionChosen`), Ubi's program and a server for it.
- The match itself needs only an address and a port. What is missing over the internet is a list of games and a way through the routers.
  With the host's public address in `LanAddresses` the port plays over the internet without any server, if the host's router passes on three
  ports: UDP 41000, TCP 41500, UDP 41501 (tested between made routers, `tools/lantest.sh`; `docs/DEVIATIONS.md`, row 34).
- Without open ports a relay is needed, which the port has: next section.

## The relay

With `OnlineServer=NAME`, `NAME:PORT`, `ADDRESS` or `[ADDRESS]:PORT` in `Ubi.ini` games are also played through a server (`tools/server`). Both sides only connect
outwards, so no router has to be changed. The library stays as it is and knows only IPv4: `NET/netrelay.cpp`, a thread of its own, stands between it and the
server. To the host's game it is a player on the same computer, to a player's game a host there (TCP port n, UDP n + 1); the server may be reached by IPv6.
The games of the server stand in the LAN list, with a code of six letters as address and port 0, asked for every 3 s. The thread
lives as long as the network mode 3.

**Encryption** (`NET/netcrypt.c`, Monocypher). Every connection begins with `Noise_NX_25519_ChaChaPoly_BLAKE2b` (noiseprotocol.org), the first 5 bytes `RMON` and the version as
prologue: new keys each time, so that a key stolen later opens nothing recorded before. The server proves that it has its lasting key. The player keeps that key in
`OnlineServer` at the first contact and from then on takes no other. At the first contact alone somebody in between could pass for the server, unless the key was
written there by hand. The server opens and seals again what it passes on: nobody on the way can read or change it, but the server could.

| By TCP | |
|---|---|
| player, first | `RMON\2`, 32 bytes |
| server | `RMON\2`, 96 bytes; another version: only the 5 bytes of its own, then the end |
| then each message | size (2 bytes, high first), sealed data (up to 1400 + 16). The number of the message is the nonce: nothing can be left out, repeated or moved |

A message is a line (names and settings with %XX) until a link begins:

| To the server | Answer |
|---|---|
| `HELLO M` or `A`, the edition | `OK` |
| `LIST` | `GAME code name players max settings` for each game of the edition, `END`; `WAIT` within a second of the last |
| `HOST name players max settings` | `GAME code`; the game is in the list until this connection ends |
| `UPDATE players max settings`, at a change and every 30 s | |
| `JOIN code` | `LINK token`, and the host gets `PLAYER token` with another one; `NONE` |
| `LINK token`, in place of `HELLO`, each side on a new connection | `OK id key key` when both are there; then messages are the bytes of the library's TCP |

By UDP: id (8 bytes), number (8 bytes, low first), sealed data, with the keys of the `OK`. What is not sealed right gets no answer and changes nothing; what comes twice or
more than 64 numbers late is dropped. The server sends to the address of the newest right packet, so a router may change the port. An empty packet every 5 s
keeps the way open. 32 bytes more than the library's packet.

**Delay.** The own player never waits for the server: each game moves its own at once, as in a LAN. What comes through the server is later by the way there and on to
the other, and nothing collects packets on it: TCP is without its bundling, and the thread has a higher priority than the game, for it mostly waits. In a race on one
computer a packet stayed (median) 0.16 ms in the sending player's thread, 0.20 ms in the server and 0.27 ms in the receiving one, opening and sealing included.

## Session packets

`CReliableLink` (`netconnection.cpp`) makes messages reliable by itself. Bits are written from the top bit down (`netbits.cpp`).
"Pieces of n" is a number in groups of n bits, the lowest first, each with a bit that says whether another follows.

| Field | Bits |
|---|---|
| own time; last time received | 32; 32 |
| reliable messages received; number of the first one in this packet | 24; 24 |
| how many reliable messages follow | pieces of 6 |
| each reliable message: size, type, data | pieces of 8; 4; ... |
| other messages until the end: type, data | 4; ... |

Reliable messages are repeated in every packet until the other side has counted them. Both kinds together stay below 0x2000 bits.

### On slow and bad lines

Measured with `tools/linetest.py` in a race of two. "Behind" is how far a player stands from its place on the other computer, in metres, in the middle
and in 95 % of the frames; each computer moves its own player at once, whatever the line.

| Line, each way | Host's player behind | Client's player behind | Packets a second, each | Bytes a second, each |
|---|---|---|---|---|
| cable | 1.2, 2.0 | 1.2, 1.9 | 11 | 1050 |
| 5 to 25 ms, 1 % lost | 1.5, 2.3 | 1.2, 1.9 | 13 | 1150 |
| 25 to 35 ms, 0.5 % lost | 1.6, 2.5 | 1.2, 1.9 | 13 | 1200 |
| 60 to 90 ms, 1 % lost | 2.1, 3.3 | 1.6, 3.3 | 15 | 1350 |
| 120 to 200 ms, 5 % lost | 3.0, 4.5 | 2.4, 4.5 | 17 | 1600 |
| 250 to 400 ms, 10 % lost | 4.2, 7.2 | 3.7, 7.5 | 21 | 1900 to 2200 |

Laps, times and the result reach both sides on all of them. A break goes by without help: after 2.3 seconds without any packet the other
player jumps to the right place (up to 18 m), and a lap made in a break of 6 seconds still arrives. If nothing comes any more, both play on for about 80 seconds, then each is told that the
other is gone: that limit is the original's.

Computers of different speed, on a good line (60, 30 and 20 frames a second, either side the slower one): the other player is shown 0.6 to 1.5 m
behind in the middle and at most 3.3 m in 95 % of the frames (1.2 and 2.0 m with 60 on both), each sends 10 to 13 packets a second, and laps,
times, result and podium reach both sides.

A lap is sent only once the computer owns the shared object for it, and the level's script keeps one lap waiting until then. Two laps of one
player within one break would so reach the others as one: seen in the test, where the laps are 100 frames apart; a real one takes longer.

### Type 1: players and flags (first field 3 bits)

| Kind | Direction | Content |
|---|---|---|
| 0 | both | keep-alive |
| 1 | to server | own flags (32) |
| 2 | to client | welcome |
| 3 | to clients | a player's id (32) and number (32) |
| 4 | to server | for player (32), own id (32), own number (32), length (32), name |
| 4 | to client | id (32), number (32), length (32), name |

Player numbers go from 1 to 4. The host has id 255; the others have the number of their connection. A number above 254 is not given: they start again at 1.

### Type 2: shared objects (first field 3 bits)

| Kind | To the server | To a client |
|---|---|---|
| 0 | description of a type: type 8, count pieces of 5, 8, per variable: bits pieces of 6, flags 8, 2 | nothing |
| 1 | new always object: time 32, local number 8, type 8, flags 8, groups 32, size pieces of 6, data, variables | new object: time 32, slot 16, kind 8, type 8, owner 8, data |
| 2 | new object of the map, the same with a name | the slot for a local number: time 32, slot 16, local 8, owner 8 |
| 3 | variable: slot 16, variable 5, bits | all variables: slot 16, count 5, bits |
| 4 | delete: slot 16 | variable: slot 16, variable 5, bits |
| 5 | take or give up: slot 16, 1 bit | delete: slot 16 |
| 6 | | new owner: slot 16, owner 8 |

State of an object: 0 not confirmed, 1 own, 2 another player's, 3 nobody's, 4 being deleted. Only the owner sends variables.

### Type 3: chat

To the server: text with an 8-bit length. To all: name and text, both with an 8-bit length.

### Type 4: between the races, Rayman Arena only (first field 3 bits)

Arena has these messages in the types 1 and 2, so its original program cannot join the port, nor the other way round. In the port they have
a type of their own (`NET/netmatch.cpp`); the types 1 to 3 are the same for both editions.

| Kind | To the server | To a client |
|---|---|---|
| 0 | own value (32): the character chosen | a client's id (32) and value (32); 0x0FFFFFFF: none yet |
| 1 | ready for the next level | |
| 2 | shared objects forgotten | forget the shared objects |
| 3 | | all have: the next level may load |
| 4 | number the players anew | the clients of the players 1 to 4 (4 x 32), 0 for none |

A player's program answers "forget" at once and takes no message about shared objects until "all have". So nothing of the last race reaches
the next one, which is why Arena can play one race after the other and Rayman M cannot (`docs/BUGS.md`).

On the LAN Arena's games are announced as "RaymanArena", those of Rayman M as "RaymanM": each edition finds its own only.

### How variables are packed

| Variable | Form |
|---|---|
| vector, real | fixed point: 14:6 (positions), 4:10, 8:8 or as the script says |
| matrix | 12:4 and 4:10 |
| integer | size of the variable, or as many bits as the script says |
| perso, boolean | reference, 1 bit |
| dead reckoning (`NetNewDeadReckoning`, `netreckon`) | time 32, position 14:6, speed and one more vector 8:10 |

A variable is sent when it differs by more than its precision or its time (50 ms unless given) is over; a "flag" variable only when it
changes, but reliably.

## Script commands

| Command | Effect |
|---|---|
| `NetGetPersoRole`, `NetGetCreationTime`, `NetGetClientID`, `NetGetPlayerID`, `NetGetCurrentTime` | as named |
| `NetGetSessionState` / `NetGetAveragePing` / `NetGetMode` | state of the session / average ping / kind of game |
| `NetGetPlayerName` / `NetGetMaxPlayers` | name of a player / most players |
| `NetGetNumberOfGames`, `NetGetGameParameter` | number of games found, a value of one of them |
| `NetCreateGame`, `NetJoinGame`, `NetStopAnnouncingGame` | host, join, stop announcing |
| `NetGetReceiveRate`, `NetGetRepeatedPercent`, `NetGetSendRate` | receive rate, percent of repeated bits, send rate |
| `NetNew...Var`, `NetActivateVar...` | describe a shared variable: vector, real, integer, with sizes, on and off, perso, boolean |
| `NetEndDataDescription` | end of the description |
| `NetTakeOwnership`, `NetGiveUpOwnership` | take an object, give it up |
| `NetNewDeadReckoning`, `NetSetDeadReckoningType` | dead reckoning and its kind |
| `NetSetMode`, `NetSearchGames`, `NetSetPlayerName`, `NetSetGameParameter`, `NetCloseSession` | kind of game, look for games, player name, setting of the own game, leave |
| `NetNeedDataDescription`, `NetWas...Updated`, `NetIsPlayerConnected` | conditions, as named |
| Arena: `NetSetPlayerValue`, `NetGetPlayerValue`, `NetGetNumberOfPlayers`, `NetShareNumbers` | kind 0; number of players in the session; kind 4 |
| Arena: `NetAskForChangeOfLevel`, `NetIsEveryoneReady` | kinds 1 to 3 |
| Arena: `NetAgreeOnTime`, `NetIsTimeKnown` | the common time: always there in the port |
| Arena: `NetReportResults`, `NetGetResultsState` | for Ubi's game service, which is gone: always "not accepted" |
| Arena: `NetGetGameParameterNumber`, `NetSetGameParameterNumber` | a setting of a game as a number |

`NetConnectOnline`, `NetDisconnectOnline`, `NetGetOnlineSession`, `NetGetNumberOfOnlineSessions` and `NetGetEvent` belong to the online service; no script uses them.
