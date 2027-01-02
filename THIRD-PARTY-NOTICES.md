# Third-party notices

What is imported into this repository or linked into the game, and under which terms. No game data, no GPL code.

| Part | Where | Terms | Until |
|---|---|---|---|
| SGI STL / STLport 3.12 (modified) | `include/SND/smap.hpp`, `slist.hpp`, `sstring.hpp` | permissive, notice below | stays |
| STLport 4.1b6 | not in the repository; headers and DLL for the VC6 reference build | permissive, the same authors | with the reference build |
| libjpeg-turbo 3.2 | not in the repository; from vcpkg or `tools/release/unix.sh` | IJG licence (sentence below), modified BSD | stays |
| Monocypher 4.0.3 | `src/NET/monocypher`, unchanged | 2-clause BSD or CC0, notice at the head of its files | stays |
| SDL 3 | not in the repository; from vcpkg or `tools/release/unix.sh`, linked statically | zlib licence | stays |
| libpng 1.6, zlib | not in the repository; from vcpkg or `tools/release/unix.sh` | libpng and zlib licences | stays |
| IJG JPEG library 6b | not in the repository; linked by the VC6 reference build only | IJG licence, sentence below | with the reference build |
| D3DX8 with its libpng and zlib 1.1.3 | not in the repository; `d3dx8.lib` of the DirectX 8 SDK, linked by the VC6 reference build only | Microsoft DirectX SDK licence; libpng and zlib licences | with the reference build |
| FFmpeg 9.1: libavformat, libavcodec, libavutil with the Bink reader and decoders | not in the repository; from its own source by `ports/ffmpeg`, linked statically | LGPL 2.1 or later; built without its GPL parts | stays |
| Runtime of Visual C++ (`msvcp140.dll`, `vcruntime140*.dll`) | not in the repository; beside the program in the packages for Windows | Microsoft, redistributable with a program built by Visual Studio | stays |
| Bink | not in the repository; the player's own `binkw32.dll`, loaded by the VC6 reference build only | RAD Game Tools, proprietary, not distributed | with the reference build |

The retail game decodes MPEG audio with maplay 1.2+ (GPL v2 or later). That code is **not** here, and the calls to it are
gone: all 6415 waves of the game are PCM.

This software is based in part on the work of the Independent JPEG Group.

## SGI STL / STLport

```
Copyright (c) 1994
Hewlett-Packard Company

Copyright (c) 1996,1997
Silicon Graphics Computer Systems, Inc.

Copyright (c) 1997
Moscow Center for SPARC Technology

Copyright (c) 1999
Boris Fomitchev

This material is provided "as is", with absolutely no warranty expressed
or implied. Any use is at your own risk.

Permission to use or copy this software for any purpose is hereby granted
without fee, provided the above notices are retained on all copies.
Permission to modify the code and to distribute modified code is granted,
provided the above notices are retained, and a notice that the code was
modified is included with the above copyright notice.

The code was modified: it is reduced to what the game uses and has the names and the shape of the sound library.
```
