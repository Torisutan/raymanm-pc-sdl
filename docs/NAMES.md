# Names

The decompilation had only an address for much of what it found. What such a name became, and where the new one comes from (PLAN, decision 10):

- **script command(s)**: the program's table of commands holds the name of what the function does. Sure as to the words, not as to the
  spelling of the function's own name.
- **type information**: the name stands in the program.
- **Rayman 2**: the same function in the Rayman 2 port.
- **by analogy**: after a named sibling.
- **inferred**: from what the code does.

`tools/rename.py` reads this file: a new row is carried out by it, and it proves that the compiled code stays the same. The address of a
function stays in the comment above it.

## `ORB` and its script commands

| Old name | New name | Source |
|---|---|---|
| `FUN_0054F7D0` | `ORB_fn_vMenuInit` | script command |
| `FUN_0054F800` | `ORB_fn_vMenuDestroy` | script command |
| `FUN_0054F820` | `ORB_fn_vMenuAddPage` | script command |
| `FUN_0054F840` | `ORB_fn_vMenuRemovePage` | script command |
| `FUN_0054F860` | `ORB_fn_vMenuAddWindow` | script command |
| `FUN_0054F880` | `ORB_fn_vMenuRemoveWindow` | script command |
| `FUN_0054F8A0` | `ORB_fn_vMenuSetCurrentPage` | script command |
| `FUN_0054F8C0` | `ORB_fn_vMenuSetCurrentWindow` | script command |
| `FUN_0054F8E0` | `ORB_fn_vMenuSetCurrentOrbit` | script command |
| `FUN_0054F900` | `ORB_fn_vMenuSetCurrentDisc` | script command |
| `FUN_0054F920` | `ORB_fn_vMenuSetCurrentButtonSet` | script command |
| `FUN_0054F940` | `ORB_fn_vMenuSetCurrentButton` | script command |
| `FUN_0054F960` | `ORB_fn_lMenuGetCurrentPage` | by analogy with the script commands SetCurrent.. |
| `FUN_0054F980` | `ORB_fn_lMenuGetCurrentWindow` | by analogy with the script commands SetCurrent.. |
| `FUN_0054F9A0` | `ORB_fn_lMenuGetCurrentOrbit` | by analogy with the script commands SetCurrent.. |
| `FUN_0054F9C0` | `ORB_fn_lMenuGetCurrentDisc` | by analogy with the script commands SetCurrent.. |
| `FUN_0054F9E0` | `ORB_fn_lMenuGetCurrentButtonSet` | by analogy with the script commands SetCurrent.. |
| `FUN_0054FA00` | `ORB_fn_lMenuGetCurrentButton` | by analogy with the script commands SetCurrent.. |
| `FUN_0054FA20` | `ORB_fn_lMenuGetFirstWindow` | script command |
| `FUN_0054FA40` | `ORB_fn_lMenuGetNextWindow` | script command |
| `FUN_0054FA60` | `ORB_fn_lMenuGetPreviousWindow` | script command |
| `FUN_0054FA80` | `ORB_fn_lMenuGetLastWindow` | script command |
| `FUN_0054FAA0` | `ORB_fn_lMenuGetNumberOfWindows` | script command |
| `FUN_0054FAB0` | `ORB_fn_vPageAddOrbit` | script command |
| `FUN_0054FAD0` | `ORB_fn_vMenuRemoveOrbit` | script command |
| `FUN_0054FAF0` | `ORB_fn_lPageGetOrbit` | script command |
| `FUN_0054FB10` | `ORB_fn_lPageGetBackPage` | script command |
| `FUN_0054FB20` | `ORB_fn_vWindowSetStatusFlag` | script command |
| `FUN_0054FB40` | `ORB_fn_vWindowResetStatusFlag` | script command |
| `FUN_0054FB60` | `ORB_fn_lWindowGetStatus` | script command |
| `FUN_0054FB70` | `ORB_fn_vOrbitAddDisc` | script command |
| `FUN_0054FB90` | `ORB_fn_vMenuRemoveDisc` | script command |
| `FUN_0054FBB0` | `ORB_fn_lOrbitGetFirstDisc` | script command |
| `FUN_0054FBD0` | `ORB_fn_lOrbitGetNextDisc` | script command |
| `FUN_0054FBF0` | `ORB_fn_lOrbitGetPreviousDisc` | script command |
| `FUN_0054FC10` | `ORB_fn_lOrbitGetLastDisc` | script command |
| `FUN_0054FC30` | `ORB_fn_lOrbitGetCurrentDisc` | script command |
| `FUN_0054FC50` | `ORB_fn_lOrbitGetNumberOfDiscs` | script command |
| `FUN_0054FC70` | `ORB_fn_vDiscAddButtonSet` | script command |
| `FUN_0054FC90` | `ORB_fn_vMenuRemoveButtonSet` | script command |
| `FUN_0054FCB0` | `ORB_fn_lDiscGetFirstButtonSet` | script command |
| `FUN_0054FCD0` | `ORB_fn_lDiscGetNextButtonSet` | script command |
| `FUN_0054FCF0` | `ORB_fn_lDiscGetPreviousButtonSet` | script command |
| `FUN_0054FD10` | `ORB_fn_lDiscGetLastButtonSet` | script command |
| `FUN_0054FD30` | `ORB_fn_lDiscGetCurrentButtonSet` | script command |
| `FUN_0054FD50` | `ORB_fn_lDiscGetNumberOfButtonSets` | script command |
| `FUN_0054FD70` | `ORB_fn_bButtonSetAddButton` | script command |
| `FUN_0054FD90` | `ORB_fn_vMenuRemoveButton` | script command |
| `FUN_0054FDB0` | `ORB_fn_lButtonSetGetFirstButton` | script command |
| `FUN_0054FDD0` | `ORB_fn_lButtonSetGetNextButton` | script command |
| `FUN_0054FDF0` | `ORB_fn_lButtonSetGetPreviousButton` | script command |
| `FUN_0054FE10` | `ORB_fn_lButtonSetGetLastButton` | script command |
| `FUN_0054FE30` | `ORB_fn_lButtonSetGetCurrentButton` | script command |
| `FUN_0054FE50` | `ORB_fn_lButtonSetGetNumberOfButtons` | script command |
| `FUN_0054FE70` | `ORB_fn_vButtonSetStatusFlag` | script command |
| `FUN_0054FE90` | `ORB_fn_vButtonResetStatusFlag` | script command |
| `FUN_0054FEB0` | `ORB_fn_vPageSetData` | script command |
| `FUN_0054FF00` | `ORB_fn_vOrbitSetData` | script command |
| `FUN_0054FF20` | `ORB_fn_vDiscSetData` | script command |
| `FUN_0054FFA0` | `ORB_fn_bDiscSetCenterButtonData` | script command |
| `FUN_00550050` | `ORB_fn_vButtonSetData` | script command |
| `FUN_005500A0` | `ORB_fn_vButtonSetIconData` | script command |
| `FUN_005500E0` | `ORB_fn_vWindowSetData` | script command |
| `FUN_00550150` | `ORB_fn_szPageGetName` | script command |
| `FUN_00550160` | `ORB_fn_szWindowGetName` | script command |
| `FUN_00550170` | `ORB_fn_szDiscGetName` | script command |
| `FUN_00550180` | `ORB_fn_szButtonGetName` | script command |
| `FUN_00550190` | `ORB_fn_szButtonGetDescription` | script command |
| `FUN_005501A0` | `ORB_fn_hPageGetCameraWP` | script command |
| `FUN_005501B0` | `ORB_fn_hPageGetTargetWP` | script command |
| `FUN_005501C0` | `ORB_fn_hPageGetCenterWP` | script command |
| `FUN_005501D0` | `ORB_fn_hPageGetSideWP` | script command |
| `FUN_005501E0` | `ORB_fn_hMenuGetRemovedObject` | inferred |
| `FUN_005501F0` | `ORB_fn_hDiscGetSkin` | script command |
| `FUN_00550200` | `ORB_fn_hButtonSetGetSeparator` | script command |
| `FUN_00550210` | `ORB_fn_vPageUpdate` | script command |
| `FUN_00550400` | `ORB_fn_vDiscDisplay` | script command |
| `FUN_00550C10` | `ORB_fn_vDiscChangePointedButtonStatus` | script command |
| `FUN_00550D10` | `ORB_fn_vMenuSetButtonModifiers` | script command |
| `FUN_00550D60` | `ORB_fn_vMenuSetMPButtonModifiers` | script command |
| `FUN_00550DC0` | `ORB_fn_vButtonSetSetSeparator` | inferred |
| `FUN_00550DE0` | `ORB_fn_xButtonSetGetStartAngle` | script command |
| `FUN_00550E00` | `ORB_fn_lButtonGetStatus` | script command |
| `FUN_00550E10` | `ORB_fn_lButtonGetType` | script command |
| `FUN_00550E20` | `ORB_fn_lButtonGetFather` | script command |
| `FUN_00550E30` | `ORB_fn_lButtonGetData` | script command |
| `FUN_00550E40` | `ORB_fn_p_stButtonGetIconBasePoint` | script command |
| `FUN_00550E50` | `ORB_fn_lButtonGetStatusFlag` | script command |
| `FUN_00550E70` | `ORB_fn_p_stWindowGetTopLeftCorner` | script command |
| `FUN_00550E80` | `ORB_fn_p_stWindowGetBottomRightCorner` | script command |
| `eFunc_RM437` | `eFunc_ORB_Menu_GetCurrentPage` | by analogy with the script commands SetCurrent.. |
| `eFunc_RM438` | `eFunc_ORB_Menu_GetCurrentWindow` | by analogy with the script commands SetCurrent.. |
| `eFunc_RM439` | `eFunc_ORB_Menu_GetCurrentOrbit` | by analogy with the script commands SetCurrent.. |
| `eFunc_RM440` | `eFunc_ORB_Menu_GetCurrentDisc` | by analogy with the script commands SetCurrent.. |
| `eFunc_RM441` | `eFunc_ORB_Menu_GetCurrentButtonSet` | by analogy with the script commands SetCurrent.. |
| `eFunc_RM442` | `eFunc_ORB_Menu_GetCurrentButton` | by analogy with the script commands SetCurrent.. |
| `g_poUnknown00766208` | `ORB_g_poMenu` | script commands |
| `CUnknown00550E90` | `CORBMenu` | script commands |
| `FUN_00551630` | `fn_bAddPage` | script commands |
| `FUN_00551730` | `fn_bRemovePage` | script commands |
| `FUN_005517C0` | `fn_bAddWindow` | script commands |
| `FUN_005518C0` | `fn_bRemoveWindow` | script commands |
| `FUN_00551940` | `fn_bAddOrbit` | script commands |
| `FUN_00551A10` | `fn_bRemoveOrbit` | script commands |
| `FUN_00551AE0` | `fn_bAddDisc` | script commands |
| `FUN_00551BB0` | `fn_bRemoveDisc` | script commands |
| `FUN_00551CD0` | `fn_bAddButtonSet` | script commands |
| `FUN_00551DA0` | `fn_bRemoveButtonSet` | script commands |
| `FUN_00551EB0` | `fn_bAddButton` | script commands |
| `FUN_00551F80` | `fn_bRemoveButton` | script commands |
| `FUN_00552030` | `fn_bAddCenterButton` | script commands |
| `FUN_00552100` | `fn_bRemoveCenterButton` | script commands |
| `FUN_00552190` | `fn_bSetCurrentPage` | script commands |
| `FUN_005521E0` | `fn_bSetCurrentWindow` | script commands |
| `FUN_00552230` | `fn_bSetCurrentOrbit` | script commands |
| `FUN_00552280` | `fn_bSetCurrentDisc` | script commands |
| `FUN_005522D0` | `fn_bSetCurrentButtonSet` | script commands |
| `FUN_00552320` | `fn_bSetCurrentButton` | script commands |
| `FUN_00552370` | `fn_hGetRemovedObject` | script commands |
| `FUN_005523B0` | `fn_poGetFirstWindow` | script commands |
| `FUN_005523D0` | `fn_poGetNextWindow` | script commands |
| `FUN_00552420` | `fn_poGetPreviousWindow` | script commands |
| `FUN_00552470` | `fn_poGetLastWindow` | script commands |
| `CUnknown00552F40` | `CORBWindow` | script commands |
| `FUN_00552FA0` | `fn_vSetStatusFlag` | script commands |
| `FUN_00552FB0` | `fn_vResetStatusFlag` | script commands |
| `CUnknown00552FD0` | `CORBOrbit` | script commands |
| `FUN_00553140` | `fn_poAddDisc` | script commands |
| `FUN_00553250` | `fn_bRemoveDisc` | script commands |
| `FUN_00553300` | `fn_poGetFirstDisc` | script commands |
| `FUN_00553320` | `fn_poGetNextDisc` | script commands |
| `FUN_00553350` | `fn_poGetPreviousDisc` | script commands |
| `FUN_00553370` | `fn_poGetCurrentDisc` | script commands |
| `FUN_00553390` | `fn_poGetLastDisc` | script commands |
| `FUN_005533B0` | `fn_vUpdate` | script commands |
| `CUnknown005533E0` | `CORBDisc` | script commands |
| `FUN_00553590` | `fn_poAddButtonSet` | script commands |
| `FUN_005536A0` | `fn_bRemoveButtonSet` | script commands |
| `FUN_00553750` | `fn_poGetFirstButtonSet` | script commands |
| `FUN_00553770` | `fn_poGetNextButtonSet` | script commands |
| `FUN_005537A0` | `fn_poGetPreviousButtonSet` | script commands |
| `FUN_005537C0` | `fn_poGetCurrentButtonSet` | script commands |
| `FUN_005537E0` | `fn_poGetLastButtonSet` | script commands |
| `FUN_00553800` | `fn_vUpdate` | script commands |
| `CUnknown00553C10` | `CORBButtonSet` | script commands |
| `FUN_00553D90` | `fn_poAddButton` | script commands |
| `FUN_00553EA0` | `fn_bRemoveButton` | script commands |
| `FUN_00553F50` | `fn_poGetFirstButton` | script commands |
| `FUN_00553F70` | `fn_poGetNextButton` | script commands |
| `FUN_00553FA0` | `fn_poGetPreviousButton` | script commands |
| `FUN_00553FC0` | `fn_poGetCurrentButton` | script commands |
| `FUN_00553FE0` | `fn_poGetLastButton` | script commands |
| `CUnknown00554000` | `CORBButton` | script commands |
| `FUN_005540A0` | `fn_vSetStatusFlag` | script commands |
| `FUN_005540B0` | `fn_vResetStatusFlag` | script commands |
| `FUN_005540D0` | `fn_bGetStatusFlag` | script commands |
| `CUnknown005540F0` | `CORBPage` | script commands |
| `FUN_00554170` | `fn_poAddOrbit` | script commands |
| `FUN_00554200` | `fn_bRemoveOrbit` | script commands |
| `FUN_00554230` | `fn_vUpdate` | script commands |
| `CUnknownOrbId` | `CORBSameId` | inferred |
| `FUN_00550220` | `ORB_fn_hGetButtonMaterial` | inferred |
| `FUN_00550AB0` | `ORB_fn_poFindButton` | inferred |
| `FUN_00550BB0` | `ORB_fn_vResetOtherButtonsStatusFlag` | inferred |
| `FUN_004F21E0` | `fn_p_stORBMenuInitProcedure` | script command |
| `FUN_004F2200` | `fn_p_stORBMenuDestroyProcedure` | script command |
| `FUN_004F2220` | `fn_p_stORBMenuButtonModifiersProcedure` | script commands |
| `FUN_004F2350` | `fn_p_stORBMenuAddPageProcedure` | script command |
| `FUN_004F23E0` | `fn_p_stORBMenuRemovePageProcedure` | script command |
| `FUN_004F2440` | `fn_p_stORBMenuAddWindowProcedure` | script command |
| `FUN_004F24A0` | `fn_p_stORBMenuRemoveWindowProcedure` | script command |
| `FUN_004F2500` | `fn_p_stORBPageAddOrbitProcedure` | script command |
| `FUN_004F2560` | `fn_p_stORBMenuRemoveOrbitProcedure` | script command |
| `FUN_004F25C0` | `fn_p_stORBOrbitAddDiscProcedure` | script command |
| `FUN_004F2620` | `fn_p_stORBMenuRemoveDiscProcedure` | script command |
| `FUN_004F2680` | `fn_p_stORBDiscAddButtonSetProcedure` | script command |
| `FUN_004F26E0` | `fn_p_stORBMenuRemoveButtonSetProcedure` | script command |
| `FUN_004F2740` | `fn_p_stORBButtonSetAddButtonProcedure` | script command |
| `FUN_004F27A0` | `fn_p_stORBMenuRemoveButtonProcedure` | script command |
| `FUN_004F2800` | `fn_p_stORBMenuSetCurrentProcedure` | script commands |
| `FUN_004F28D0` | `fn_p_stORBPageSetDataProcedure` | script command |
| `FUN_004F2970` | `fn_p_stORBWindowSetDataProcedure` | script command |
| `FUN_004F2A10` | `fn_p_stORBOrbitSetDataProcedure` | script command |
| `FUN_004F2AE0` | `fn_p_stORBDiscSetDataProcedure` | script command |
| `FUN_004F2B60` | `fn_p_stORBDiscSetCenterButtonDataProcedure` | script command |
| `FUN_004F2CC0` | `fn_p_stORBButtonSetDataProcedure` | script command |
| `FUN_004F2DA0` | `fn_p_stORBButtonSetAddButtonSetDataProcedure` | script command |
| `FUN_004F2EC0` | `fn_p_stORBButtonSetIconDataProcedure` | script command |
| `FUN_004F3100` | `fn_p_stORBStatusFlagProcedure` | script commands |
| `FUN_004F2F40` | `fn_p_stORBPageUpdateProcedure` | script command |
| `FUN_004F2F60` | `fn_p_stORBDiscDisplayProcedure` | script command |
| `FUN_004F3030` | `fn_p_stORBDiscChangePointedButtonStatusProcedure` | script command |
| `FUN_004F31C0` | `fn_p_stORBDiscGenerateSeparatorsProcedure` | script command |
| `FUN_004FFD10` | `fn_p_stORBMenuGetCurrentFunction` | script commands |
| `FUN_004FFDE0` | `fn_p_stORBMenuWindowFunction` | script commands |
| `FUN_004FFE90` | `fn_p_stORBPageFunction` | script commands |
| `FUN_004FFEF0` | `fn_p_stORBWindowGetStatusFunction` | script commands |
| `FUN_004FFF30` | `fn_p_stORBOrbitFunction` | script commands |
| `FUN_00500000` | `fn_p_stORBDiscFunction` | script commands |
| `FUN_005000D0` | `fn_p_stORBButtonSetFunction` | script commands |
| `FUN_005001A0` | `fn_p_stORBButtonSetGetStartAngleFunction` | script commands |
| `FUN_005001E0` | `fn_p_stORBButtonFunction` | script commands |
| `FUN_005002E0` | `fn_p_stORBNameFunction` | script commands |
| `FUN_00500390` | `fn_p_stORBPageWayPointFunction` | script commands |
| `FUN_005004E0` | `fn_p_stORBVectorFunction` | script commands |
| `FUN_00500270` | `fn_p_stORBButtonGetStatusFlagFunction` | script commands |
| `FUN_00500420` | `fn_p_stORBPersoFunction` | script commands |
| `FUN_004F2A80` | `fn_hORBAllocateAlways` | inferred |
| `FUN_004F21B0` | `fn_vORBKillRemovedObjects` | inferred |
