# Errors of the decompilation found in the port

Places where the imported source was wrong although it compiled to retail's bytes, or was hidden by the VC6 build.
Corrected here; the decompilation itself is not touched. Errors of the original game are in `BUGS.md`.

| # | Where | Imported source | Correct |
|---|---|---|---|
| 1 | Collision (`COL`, `INT`, `GAM/ZdxStuff`): `PCS_` functions and their callers | parameters typed `GEO_tdstGeometricObject` | `COL_tdstCollideObject` |
| 2 | `DAT_0084B690`, `DAT_00611260` | defined in two files with different types | one `GLI_tdstDisplayMode` (`GLI/Specif/PC_DisplayMode.h`) |
| 3 | `NET/netgamelanapi` | header and definitions disagree on `__stdcall` | as defined |
| 4 | `AI/ProcORB.c`, call of `FUN_0054FF20` | third argument `long`, read as an integer script value | `float` (start angle); same bits, so VC6 gave the same code |
| 5 | `AI/ProcORB.c`, `FUN_0054FD70` | declared to return `long` | returns `bool`: only the low byte is set |
| 6 | `GAM/Engine.c`, `FUN_0049CE10` | declared to return `long` | returns nothing |
| 7 | `AI/ProcGS.c`, `PLA_fn_bSetNewState` | last parameter `long` | `float` (the call passes 0) |
| 8 | `AI/CondGS.c`, `FUN_0049EEE0` | third argument the address of an object handle | the address of a text pointer |
| 9 | `ISI/ISI.c`, `ISI_fn_dGetVertexRLILODLightMapU` and field `d_fLightMapU` | `int` / `long` | `float *` |
| 10 | `SHW/ShwFunct.h`, `SHW_fn_vInitShadow` | one parameter | two (`bMustAlloc`) |
| 11 | `GAM/specif/PC/Initeng.c`, `fn_vInitSoundStruct` | array of three `long` | `SND_tdstInitStruct` |
| 12 | `VID/Specif/VID_Specif.c`, `DAT_0080F03C` (place of the video) | `RECT`, so the fields had wrong names | top, bottom, left, right in this order |
| 13 | `NET/netlanlist.cpp`, `FUN_0049F030` | parameters `szAddress` and `szName` | the other way round: the first is the session name, the third the address (corrected in the port) |
| 14 | `NET/netsession.cpp`, `FUN_0049B500` | port of the own game read through a stand-in class, `CUnknown0049B500::m_iUnknown3C`; right only with the string class of VC6 | `CUnknown00598630::m_iPort`; the stand-in is gone. (The port announced no game.) |
| 15 | `AI/StrIntel.h`, `ulNoComportInitDefault` and `ulNoComportInit` | `unsigned long`, cast to a pointer where used | `struct tdstComport_ *`: the level files hold an address there. The name is the engine's own and stays |
| 16 | `GEO/GeoObj.h`, `d_dfVertexTransparency`; `FUN_004205E0` | `int` and `long *`, cast to `float **` where used | `float **`: eight lists, one for each function of a material |
| 17 | `GEO/GeoSprit.h`, `d_hMaterial`; `GAM/Actions/3dData.h`, `p_stShadowMaterial` and its functions | handles of game materials, the second cast where used | `ACP_tdxHandleOfMaterial`: in every level both lead to visual materials |

## Calls with more arguments than the function takes

The call sites pass the extra argument, the definition does not have it. Most likely the original function has a last
parameter it does not use, which leaves no trace in its code. The port drops the argument at the call.

| Function | Parameters | Passed | Call sites |
|---|---|---|---|
| `fn_wBbDeclareVariable2Monitor` | 0 | 4 | `AI/Function.c` |
| `fn_bBbStartMonitoring` | 0 | 1 | `AI/Procedur.c` |
| `MJ_JFFTXT_vAddText3D` | 6 | 7 (an offset vector) | `AI/Procedur.c`, 4 calls |
| `GLI_vDrawWorldOrthoPlanarSprite` | 8 | 9 (`FollowZ`, always 0) | `AGO/AGO.c` |
| `fn_vTreatCharactersInSector` | 1 | 2 (0) | `GAM/specif/PC/Demos.c` |
| `FUN_004243D0` | 3 | 4 (bits per pixel) | `VID/Specif/VID_Specif.c`, 2 calls |
| `FUN_004245A0` | 7 | 8 (1) | `VID/Specif/VID_Specif.c` |

## Open

- 2769 prototypes in the headers have no definition found in `src/` by the inventory (inline functions and class members
  included in that count). Many come from the reference engine's headers and name functions the PC version does not have.
