Rayman M / Rayman Arena, portable engine @VERSION@ (@BITS@-bit, Windows 10 or later)
https://github.com/Torisutan/raymanm-pc-sdl

This is only the program. You need your own copy of the game for the PC.

INSTALL
1. Open the folder in which the game is installed: the one with "RaymanM.exe" (Rayman M) or "R_Arena.exe" (Rayman Arena).
2. Rayman M: rename the RaymanM.exe there, for instance to RaymanM_original.exe.
3. Copy all files of this package into that folder and start RaymanM.exe. In the folder of Rayman Arena it plays Rayman Arena.
Or leave it in a folder of its own and start it with --game-dir=FOLDER, the folder of the game. RecompLauncher does that by itself.
The 32-bit and the 64-bit package play the same game. The CD and the setup program of the game are not needed.
To remove it, delete these files and give the original program its name back.

SETTINGS
Settings and saves are in %APPDATA%\RaymanM or %APPDATA%\Rayman Arena; the first start takes over those of the original game.
The game starts in full screen. F11 changes to a window and back; the next start remembers it. In Ubi.ini there, in the game's section:
  Gli_Mode=0 - 1280 x 720 x 32     window (0) or full screen (1), and the size of the picture
  Interpolation=0                  no pictures between the game's own on a screen above 70 Hz: less smooth, up to 15 ms newer
  UnusedContent=1                  the unused pages for language and picture shape in the options
                                   and for cheats and music in the pause menu; with 3 or 4 gamepads
                                   also 3 or 4 players on a divided screen (START joins)
  Widescreen=0                     a 4:3 picture on a wide screen

LAN GAMES
Rayman M: LAN GAME in the main menu, races only. Rayman Arena: its own LAN menu, races and battles.
All players need this version and the same game: Rayman M and Rayman Arena cannot play together.
Windows asks once whether the program may use the network. Whoever opens the game has to allow it, for the kind of network in use
(private or public), or nobody can join. By hand: UDP 41000, TCP 41500 and UDP 41501.
If a game does not appear in the list, name the address of the computer that opened it in Ubi.ini: LanAddresses=192.0.2.10

GAMES OVER THE INTERNET
They need a server that somebody runs (tools/server in the source); none is set. Everybody writes its name into Ubi.ini: OnlineServer=games.example.org
Then its games are in the list of LAN games, and a LAN game opened on this computer is in its list too. Nothing has to be changed in a router.
The data are encrypted on the way. The game notes the server's key behind its name; if "its key has changed" appears, ask who runs the server.

NOT TESTED YET
Full screen on many kinds of computers, screens above 70 Hz, LAN games with four players on four computers.
Errors: https://github.com/Torisutan/raymanm-pc-sdl/issues

LICENCES
The folder "licenses" has the terms of this program (LICENSE.md) and of the libraries in it. The program contains FFmpeg @FFMPEG@ (LGPL 2.1 or later), linked
statically. FFmpeg's source is offered beside this package; with it and the source of this program (the address above, commit
@COMMIT@) the program can be built again with another FFmpeg: ports/ffmpeg and "Building" in README.md.
You may take the program apart to look for errors in such a change.

Rayman is a trademark of Ubisoft. This project is not affiliated with or endorsed by Ubisoft.
