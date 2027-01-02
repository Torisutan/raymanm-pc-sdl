Rayman M / Rayman Arena, portable engine @VERSION@ (@SYSTEM@)
https://github.com/Torisutan/raymanm-pc-sdl

This is only the program. You need your own copy of the game for the PC, installed or copied from a Windows computer.

START
./RaymanM --game-dir=FOLDER      FOLDER is the one of the game, with "MenuBin" in it; it is only read
Or copy the program into that folder and start it there. It sees from the data which of the two games it is. RecompLauncher does it by itself.
Linux needs glibc 2.36 or later (Debian 12, Ubuntu 23.04 or later) and a graphics card with Vulkan. The package for 64 bits (x64, arm64) is the right
one on nearly every computer; armhf and x86 are for systems of 32 bits.
macOS needs version 11 or later. The program is not signed by a developer Apple knows, and macOS refuses it after a download until you allow it:
  xattr -d com.apple.quarantine RaymanM

SETTINGS
Settings and saves are in RaymanM or "Rayman Arena" in ~/.local/share (Linux) or "~/Library/Application Support" (macOS); the first start takes over the saves in
the folder of the game.
The game starts in full screen. F11 changes to a window and back; the next start remembers it. In Ubi.ini there, in the game's section:
  Gli_Mode=0 - 1280 x 720 x 32     window (0) or full screen (1), and the size of the picture
  Interpolation=0                  no pictures between the game's own on a screen above 70 Hz: less smooth, up to 15 ms newer
  UnusedContent=1                  the unused pages for language and picture shape in the options
                                   and for cheats and music in the pause menu; with 3 or 4 gamepads
                                   also 3 or 4 players on a divided screen (START joins)
  Widescreen=0                     a 4:3 picture on a wide screen

LAN GAMES
Rayman M: LAN GAME in the main menu, races only. Rayman Arena: its own LAN menu, races and battles.
All players need this version, on any system, and the same game: Rayman M and Rayman Arena cannot play together.
Whoever opens the game has to let UDP 41000, TCP 41500 and UDP 41501 through a firewall.
If a game does not appear in the list, name the address of the computer that opened it in Ubi.ini: LanAddresses=192.0.2.10

GAMES OVER THE INTERNET
They need a server that somebody runs (tools/server in the source); none is set. Everybody writes its name into Ubi.ini: OnlineServer=games.example.org
Then its games are in the list of LAN games, and a LAN game opened on this computer is in its list too. Nothing has to be changed in a router.
The data are encrypted on the way. The game notes the server's key behind its name; if "its key has changed" appears, ask who runs the server.

NOT TESTED YET
The engine gives the same game as on Windows in every test run. Nobody has yet played it by hand on these systems: sound, gamepads and full screen on real
computers are new. macOS was tried on one Intel Mac, not on Apple's own processors.
Errors: https://github.com/Torisutan/raymanm-pc-sdl/issues

LICENCES
The folder "licenses" has the terms of this program (LICENSE.md) and of the libraries in it. The program contains FFmpeg @FFMPEG@ (LGPL 2.1 or later), linked
statically. FFmpeg's source is offered beside this package; with it and the source of this program (the address above, commit
@COMMIT@) the program can be built again with another FFmpeg: tools/release/unix.sh.
You may take the program apart to look for errors in such a change.

Rayman is a trademark of Ubisoft. This project is not affiliated with or endorsed by Ubisoft.
