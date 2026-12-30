# Names

The decompilation had only an address for much of what it found. What such a name became, and where the new one comes from (PLAN, decision 10):

- **script command(s)**: the program's table of commands holds the name of what the function does. Sure as to the words, not as to the
  spelling of the function's own name.
- **type information**: the name stands in the program.
- **program's texts**: its error texts use the word: client, port, slot, section, slave slot factory.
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

## `NET`: the network script commands

| Old name | New name | Source |
|---|---|---|
| `FUN_005020C0` | `fn_p_stNetNeedDataDescriptionCondition` | script command |
| `FUN_00502100` | `fn_p_stNetWasUpdatedCondition` | script command |
| `FUN_00502160` | `fn_p_stNetWasVarUpdatedCondition` | script command |
| `FUN_00502200` | `fn_p_stNetGetEventCondition` | script command |
| `FUN_00502330` | `fn_p_stNetIsPlayerConnectedCondition` | script command |
| `FUN_00500720` | `fn_p_stNetPersoFunction` | script command |
| `FUN_00500830` | `fn_p_stNetSessionFunction` | script command |
| `FUN_00500AD0` | `fn_p_stNetLanFunction` | inferred |
| `FUN_005005C0` | `fn_p_stSNDGetSoundHandleStateFunction` | inferred |
| `FUN_00500A50` | `fn_p_stACTGetStateNumberFunction` | inferred |
| `FUN_0040FB40` | `fn_lNetGetNothing` | inferred |
| `FUN_004F3C20` | `fn_p_stNetNewVarProcedure` | inferred |
| `FUN_004F3FB0` | `fn_p_stNetVarProcedure` | inferred |
| `FUN_004F40D0` | `fn_p_stNetNewDeadReckoningProcedure` | inferred |
| `FUN_004F4220` | `fn_p_stNetEndDataDescriptionProcedure` | inferred |
| `FUN_004F4250` | `fn_p_stNetOwnershipProcedure` | inferred |
| `FUN_004F42A0` | `fn_p_stACTSetStateNumberProcedure` | inferred |
| `FUN_004F4380` | `fn_p_stNetConnectOnlineProcedure` | inferred |
| `FUN_004F4420` | `fn_p_stNetDisconnectOnlineProcedure` | inferred |
| `FUN_004F4450` | `fn_p_stNetGetOnlineSessionProcedure` | inferred |
| `FUN_004F4520` | `fn_p_stTEXTEmptyProcedure` | inferred |
| `FUN_004F4580` | `fn_p_stNetNothingWithNumberProcedure` | inferred |
| `FUN_004F45E0` | `fn_p_stNetNothingProcedure` | inferred |
| `FUN_004F4610` | `fn_p_stNetPersoProcedure` | inferred |
| `FUN_004F46E0` | `fn_p_stNetLanProcedure` | inferred |
| `eFunc_RM409` | `eFunc_ACT_GetStateNumber` | inferred |
| `eFunc_RM410` | `eFunc_NetGetNumberOfOnlineSessions` | inferred |
| `eFunc_RM411` | `eFunc_NetGetSessionState` | inferred |
| `eFunc_RM412` | `eFunc_NetGetNothing` | inferred |
| `eFunc_RM413` | `eFunc_NetGetAveragePing` | inferred |
| `eFunc_RM414` | `eFunc_NetGetPlayerName` | inferred |
| `eFunc_RM415` | `eFunc_NetGetMaxPlayers` | inferred |
| `eFunc_RM416` | `eFunc_NetGetMode` | inferred |
| `eFunc_RM417` | `eFunc_NetGetNumberOfGames` | inferred |
| `eFunc_RM418` | `eFunc_NetCreateGame` | inferred |
| `eFunc_RM419` | `eFunc_NetJoinGame` | inferred |
| `eFunc_RM420` | `eFunc_NetGetGameParameter` | inferred |
| `eFunc_RM421` | `eFunc_NetStopAnnouncingGame` | inferred |
| `eFunc_RM422` | `eFunc_NetGetReceiveRate` | inferred |
| `eFunc_RM423` | `eFunc_NetGetRepeatedPercent` | inferred |
| `eFunc_RM424` | `eFunc_NetGetSendRate` | inferred |
| `eFunc_RM426` | `eFunc_SND_GetAnimHandleState` | inferred |
| `eFunc_RM427` | `eFunc_SND_GetVoiceHandleState` | inferred |
| `eFunc_RM428` | `eFunc_SND_GetMusicHandleState` | inferred |
| `eFunc_RM429` | `eFunc_SND_GetAmbianceHandleState` | inferred |
| `eFunc_RM430` | `eFunc_SND_GetMenuHandleState` | inferred |
| `eProc_RM731` | `eProc_NetNewVectorVar` | inferred |
| `eProc_RM732` | `eProc_NetNewRealVar` | inferred |
| `eProc_RM733` | `eProc_NetNewIntegerVar` | inferred |
| `eProc_RM734` | `eProc_NetNewRealVarWithSize` | inferred |
| `eProc_RM735` | `eProc_NetNewIntegerVarWithSize` | inferred |
| `eProc_RM736` | `eProc_NetNewVectorVarWithSize` | inferred |
| `eProc_RA751` | `eProc_NetNewUnsignedVarWithSize` | inferred |
| `eCond_RA183` | `eCond_NetIsEveryoneReady` | inferred |
| `eCond_RA184` | `eCond_NetIsTimeKnown` | inferred |
| `eFunc_RA428` | `eFunc_NetGetPlayerValue` | inferred |
| `eFunc_RA430` | `eFunc_NetGetNumberOfPlayers` | inferred |
| `eFunc_RA436` | `eFunc_NetGetGameParameterNumber` | inferred |
| `eFunc_RA442` | `eFunc_NetGetServiceState` | inferred |
| `eFunc_RA443` | `eFunc_NetGetResultsState` | inferred |
| `eProc_RA769` | `eProc_NetAskForChangeOfLevel` | inferred |
| `eProc_RA770` | `eProc_NetAgreeOnTime` | inferred |
| `eProc_RA771` | `eProc_NetReportResults` | inferred |
| `eProc_RA779` | `eProc_NetSetPlayerValue` | inferred |
| `eProc_RA781` | `eProc_NetSetGameParameterNumber` | inferred |
| `eProc_RA783` | `eProc_NetShareNumbers` | inferred |
| `eProc_RM737` | `eProc_NetActivateVar737` | inferred |
| `eProc_RM738` | `eProc_NetActivateVar738` | inferred |
| `eProc_RM739` | `eProc_NetActivateVar739` | inferred |
| `eProc_RM740` | `eProc_NetActivateVar740` | inferred |
| `eProc_RM741` | `eProc_NetNewPersoVar` | inferred |
| `eProc_RM742` | `eProc_NetNewBooleanVar` | inferred |
| `eProc_RM743` | `eProc_NetEndDataDescription` | inferred |
| `eProc_RM744` | `eProc_NetTakeOwnership` | inferred |
| `eProc_RM745` | `eProc_NetGiveUpOwnership` | inferred |
| `eProc_RM746` | `eProc_ACT_SetStateNumber` | inferred |
| `eProc_RM747` | `eProc_NetConnectOnline` | inferred |
| `eProc_RM748` | `eProc_NetDisconnectOnline` | inferred |
| `eProc_RM749` | `eProc_NetGetOnlineSession` | inferred |
| `eProc_RM750` | `eProc_NetNothingWithNumber` | inferred |
| `eProc_RM751` | `eProc_NetNothing` | inferred |
| `eProc_RM752` | `eProc_TEXT_Empty` | inferred |
| `eProc_RM753` | `eProc_NetNewDeadReckoning` | inferred |
| `eProc_RM754` | `eProc_NetPersoNothing` | inferred |
| `eProc_RM755` | `eProc_NetPersoNothingWithNumber` | inferred |
| `eProc_RM756` | `eProc_NetSetDeadReckoningType` | inferred |
| `eProc_RM757` | `eProc_NetSetMode` | inferred |
| `eProc_RM758` | `eProc_NetSearchGames` | inferred |
| `eProc_RM759` | `eProc_NetSetPlayerName` | inferred |
| `eProc_RM760` | `eProc_NetSetGameParameter` | inferred |
| `eProc_RM761` | `eProc_NetCloseSession` | inferred |

## `NET`: what the engine calls

| Old name | New name | Source |
|---|---|---|
| `FUN_0049B370` | `NET_fn_lInit` | inferred |
| `FUN_0049B380` | `NET_fn_vSetMode` | inferred |
| `FUN_0049B3A0` | `NET_fn_vSearchGames` | inferred |
| `FUN_0049B430` | `NET_fn_lGetNumberOfGames` | inferred |
| `FUN_0049B450` | `NET_fn_vSetPlayerName` | inferred |
| `FUN_0049B470` | `NET_fn_lJoinGame` | inferred |
| `FUN_0049B500` | `NET_fn_lCreateGame` | inferred |
| `FUN_0049B590` | `NET_fn_lStopAnnouncingGame` | inferred |
| `FUN_0049B5B0` | `NET_fn_vSetGameParameter` | inferred |
| `FUN_0049B5D0` | `NET_fn_lGetGameParameter` | inferred |
| `FUN_0049B660` | `NET_fn_lGetMode` | inferred |
| `FUN_0049B680` | `NET_fn_lOpenSession` | inferred |
| `FUN_0049B6A0` | `NET_fn_vUpdate` | inferred |
| `FUN_0049B700` | `NET_fn_vCloseSession` | inferred |
| `FUN_0049B7A0` | `NET_fn_vActivateVar` | inferred |
| `FUN_0049B7E0` | `NET_fn_vAddVar` | inferred |
| `FUN_0049B780` | `NET_fn_vEndDataDescription` | inferred |
| `FUN_0049B810` | `NET_fn_p_vNewDeadReckoning` | inferred |
| `FUN_0049B840` | `NET_fn_vSetDeadReckoningType` | inferred |
| `FUN_0049C820` | `NET_fn_vDeleteAlways` | inferred |
| `FUN_0049C8A0` | `NET_fn_vTakeOwnership` | inferred |
| `FUN_0049C8C0` | `NET_fn_vGiveUpOwnership` | inferred |
| `FUN_0049c920` | `NET_fn_vSendChatText` | inferred |
| `FUN_0049c940` | `NET_fn_vInitPerso` | inferred |
| `FUN_0049C970` | `NET_fn_lGetSessionState` | inferred |
| `FUN_0049C980` | `NET_fn_lGetAveragePing` | inferred |
| `FUN_0049C9F0` | `NET_fn_lGetClientOfPlayer` | inferred |
| `FUN_0049CA20` | `NET_fn_szGetPlayerName` | inferred |
| `FUN_0049CAB0` | `NET_fn_lGetMaxPlayers` | inferred |
| `FUN_0049CAD0` | `NET_fn_fGetReceiveRate` | inferred |
| `FUN_0049CAF0` | `NET_fn_cGetRepeatedPercent` | inferred |
| `FUN_0049CB10` | `NET_fn_fGetSendRate` | inferred |
| `FUN_0049CB30` | `NET_fn_p_vMalloc` | inferred |
| `FUN_0049CB70` | `NET_fn_vFree` | inferred |
| `FUN_0049CDA0` | `NET_fn_vInitLauncher` | inferred |
| `FUN_0049CDC0` | `NET_fn_vStartLaunchedGame` | inferred |
| `FUN_0049CDE0` | `NET_fn_vStopLaunchedGame` | inferred |
| `FUN_0049CE00` | `NET_fn_lIsGameLaunched` | inferred |
| `FUN_0049CE10` | `NET_fn_vWaitForLauncher` | inferred |
| `FUN_0049EE80` | `NET_fn_vConnectOnline` | inferred |
| `FUN_0049EEC0` | `NET_fn_vDisconnectOnline` | inferred |
| `FUN_0049EF90` | `NET_fn_lGetNumberOfOnlineSessions` | inferred |
| `FUN_0049EFB0` | `NET_fn_vGetOnlineSession` | inferred |
| `FUN_005426A0` | `NET_fn_ulGetTicks` | inferred |
| `FUN_0049B710` | `NET_fn_lGetClientID` | script command |
| `FUN_0049B730` | `NET_fn_lGetPlayerID` | script command |
| `FUN_0049B750` | `NET_fn_lNeedDataDescription` | script command |
| `FUN_0049C7F0` | `NET_fn_lGetPersoRole` | script command |
| `FUN_0049C840` | `NET_fn_lWasUpdated` | script command |
| `FUN_0049C870` | `NET_fn_lWasVarUpdated` | script command |
| `FUN_0049C8E0` | `NET_fn_lGetCreationTime` | script command |
| `FUN_0049C900` | `NET_fn_lGetCurrentTime` | script command |
| `FUN_0049C9A0` | `NET_fn_cIsPlayerConnected` | script command |
| `FUN_0049EEE0` | `NET_fn_lGetEvent` | script command |
| `FUN_0049B880` | `NET_fn_p_vNewVectorVar` | by analogy |
| `FUN_0049BE10` | `NET_fn_p_vNewVectorVarWithSize` | by analogy |
| `FUN_0049BF80` | `NET_fn_p_vNewRealVar` | by analogy |
| `FUN_0049C270` | `NET_fn_p_vNewRealVarWithSize` | by analogy |
| `FUN_0049C380` | `NET_fn_p_vNewIntegerVar` | by analogy |
| `FUN_0049C670` | `NET_fn_p_vNewIntegerVarWithSize` | by analogy |
| `FUN_0049C770` | `NET_fn_p_vNewPersoVar` | by analogy |
| `FUN_0049C7B0` | `NET_fn_p_vNewBooleanVar` | by analogy |
| `DAT_0062757C` | `NET_g_poSession` | inferred |
| `DAT_00627580` | `NET_g_ulFramesToSkip` | inferred |
| `DAT_006276AC` | `NET_g_poService` | inferred |
| `DAT_006276B0` | `NET_g_poPersoPort` | inferred |
| `DAT_006276B4` | `NET_g_poChatPort` | inferred |
| `DAT_007661E0` | `NET_g_poSlotPort` | inferred |
| `DAT_007661E4` | `NET_g_poClientSession` | inferred |
| `DAT_007661F4` | `NET_g_poControlPort` | inferred |
| `DAT_00766200` | `NET_g_poServerSession` | inferred |
| `DAT_006275C0` | `NET_g_oOptions` | inferred |
| `DAT_00627698` | `NET_g_poOptions` | inferred |
| `DAT_007661E8` | `gs_poClientWay` | inferred |

## `NET`: containers and streams of bits

| Old name | New name | Source |
|---|---|---|
| `NET_M_UnknownNewDelete` | `NET_M_NewDelete` | inferred |
| `CUnknownAllocator` | `CNetAllocator` | inferred |
| `CUnknownVector` | `CNetVector` | inferred |
| `CUnknownMap` | `CNetMap` | inferred |
| `CUnknownQueue` | `CNetQueue` | inferred |
| `CUnknownSet` | `CNetSet` | inferred |
| `CUnknownNetMemory` | `CNetMemory` | inferred |
| `CUnknownInlinedBits` | `CBitNumber` | inferred |
| `CUnknownInlinedNumber` | `CMessageNumber` | inferred |
| `tdstUnknown0049B360` | `tdstClientNumber` | inferred |
| `CUnknown005480F0` | `CNetNumber` | inferred |
| `CUnknown00544800` | `CBitReader` | inferred |
| `CUnknown00544A40` | `CBitWriter` | inferred |
| `CUnknown005451A0` | `CMessageBits` | inferred |
| `FUN_00544830` | `NET_fn_lReadLong` | inferred |
| `FUN_00544870` | `NET_fn_lReadSigned` | inferred |
| `FUN_005448A0` | `NET_fn_ulReadBits` | inferred |
| `FUN_00544920` | `NET_fn_vReadBytes` | inferred |
| `FUN_00544970` | `NET_fn_vReadData` | inferred |
| `FUN_005449C0` | `NET_fn_uiReadText` | inferred |
| `fn_vReadLongText` | `NET_fn_vReadLongText` | inferred |
| `FUN_005449F0` | `NET_fn_vSkipBits` | inferred |
| `FUN_00544B00` | `NET_fn_vWriteLong` | inferred |
| `FUN_00544B30` | `NET_fn_vWriteSigned` | inferred |
| `FUN_00544B60` | `NET_fn_vWriteBits` | inferred |
| `FUN_00544C90` | `NET_fn_vWriteBytes` | inferred |
| `FUN_00544CC0` | `NET_fn_vWriteData` | inferred |
| `fn_vWriteLongText` | `NET_fn_vWriteLongText` | inferred |
| `FUN_00544D20` | `NET_fn_vWriteText` | inferred |
| `FUN_00544D60` | `NET_fn_vAppendBits` | inferred |
| `fn_p_ucUnknown00544A40Data` | `NET_fn_p_ucGetData` | inferred |
| `FUN_00544DA0` | `NET_fn_uiGetNbBits` | inferred |
| `FUN_00544DC0` | `NET_fn_uiGetNbBytes` | inferred |
| `FUN_00544DE0` | `NET_fn_iGetNbBitsLeft` | inferred |
| `FUN_00544DF0` | `NET_fn_vFillLastByte` | inferred |
| `FUN_00544EC0` | `NET_fn_dReadReal` | inferred |
| `FUN_00544F10` | `NET_fn_vWriteReal` | inferred |
| `FUN_00542600` | `fn_ulRead` | inferred |
| `FUN_00542290` | `fn_vWrite` | inferred |
| `FUN_00544F60` | `fn_vReadAt` | inferred |
| `FUN_00545010` | `fn_vWriteFrom` | inferred |
| `fn_vUnknownInlinedByte` | `NET_fn_vWriteByte` | inferred |
| `fn_vUnknownInlinedBit` | `NET_fn_vWriteBit` | inferred |
| `fn_vUnknownInlinedPieces` | `NET_fn_vWritePieces` | inferred |
| `fn_vUnknownInlinedPiecesOf` | `NET_fn_vWriteLongPieces` | inferred |
| `fn_ulUnknownInlinedPiecesOf` | `NET_fn_ulReadPieces` | inferred |
| `fn_ulUnknownInlinedPieces` | `NET_fn_ulReadLongPieces` | inferred |
| `CNetNumber::m_ulFlag` | `m_ulNumber` | inferred |

## `NET`: sessions, ways and ports

| Old name | New name | Source |
|---|---|---|
| `CUnknown00598460` | `CPort` | program's texts |
| `CUnknown005984E0` | `CClient` | program's texts |
| `CUnknown0059574C` | `CSlaveSlotFactory` | program's texts |
| `CUnknown005450F0` | `CSlot` | program's texts |
| `CUnknown005426B0` | `CReliableLink` | inferred |
| `CUnknown00598678` | `CSession` | inferred |
| `CUnknown00598480` | `CClientSession` | inferred |
| `CUnknown005986F0` | `CServerSession` | inferred |
| `CUnknown005985C0` | `CHostSession` | inferred |
| `CUnknown005986D8` | `CServerClient` | inferred |
| `CUnknown0059852C` | `CWay` | inferred |
| `CUnknown005984E8` | `CClientWay` | inferred |
| `CUnknown00598630` | `CServerWay` | inferred |
| `CUnknown00598750` | `CLocalWay` | inferred |
| `tdstUnknown00548100` | `tdstReliableMessage` | inferred |
| `tdstUnknown00548240` | `tdstUnreliableMessage` | inferred |
| `tdoUnknownMessages` | `tdoUnreliableMessages` | inferred |
| `CUnknown0054CEA0` | `CNetGroups` | inferred |
| `CUnknown00547710` | `CClientGroups` | inferred |
| `CUnknown0054AC50` | `CSlotClientGroups` | inferred |
| `CUnknown0054D5D0` | `CControlListener` | inferred |
| `CUnknown00598620` | `CControlPort` | inferred |
| `CUnknown005956C0` | `CServerPort` | inferred |
| `CUnknown0059859C` | `CServerPortOfClients` | inferred |
| `CUnknown005956A0` | `CControlServerPort` | inferred |
| `CUnknown0059855C` | `CTextServerPort` | inferred |
| `CUnknown0059857C` | `CSlotServerPort` | inferred |
| `CUnknown007661E0` | `CSlotPort` | inferred |
| `CUnknown004A1580` | `CPersoPort` | inferred |
| `CUnknown0054D980` | `CTextPort` | inferred |
| `CUnknown006276B4` | `CChatPort` | inferred |
| `FUN_00541D90` | `fn_ulGetTime` | inferred |
| `FUN_00541DA0` | `fn_vReset` | inferred |
| `FUN_00541EA0` | `fn_vSendMessages` | inferred |
| `FUN_00542320` | `fn_vReadPacket` | inferred |
| `FUN_00542630` | `fn_ulGetPing` | inferred |
| `FUN_005426B0` | `fn_dGetReceiveRate` | inferred |
| `FUN_00542730` | `fn_dGetRepeatedPercent` | inferred |
| `FUN_00542780` | `fn_dGetSendRate` | inferred |
| `fn_vUnknownInlinedSent` | `fn_vCountSentBits` | inferred |
| `fn_vUnknownInlinedReceived` | `fn_vRemoveReceived` | inferred |
| `FUN_0054EF70` | `fn_vCopyBits` | inferred |
| `FUN_005422C0` | `fn_vDeleteBits` | inferred |
| `tdstUnknown00543C20` | `tdstComparePriority` | inferred |
| `tdstUnknown00542B50` | `tdstIsTooOld` | inferred |
| `tdstUnknownInlinedCount` | `tdstCountDown` | inferred |
| `tdstUnknownInlinedDelete` | `tdstDeleteUnreliableBits` | inferred |
| `tdstUnknownDeleteBits` | `tdstDeleteBits` | inferred |
| `tdstUnknownDelete` | `tdstDeleteSecond` | inferred |
| `tdstUnknownNewFlags` | `tdstChangeGroups` | inferred |
| `FUN_0054DA70` | `fn_vSetNumbers` | inferred |
| `FUN_0054E150` | `fn_vAddNumberedClient` | inferred |
| `FUN_0054E4A0` | `fn_vReceive` | inferred |
| `FUN_0054E500` | `NET_fn_vThrowError` | inferred |
| `FUN_00548500` | `NET_fn_vThrowErrorNumber` | inferred |
| `FUN_005479E0` | `fn_bIsTimeToUpdate` | inferred |
| `FUN_0054E610` | `fn_bIsTimeToUpdate` | inferred |
| `FUN_00547FE0` | `fn_vSendUnreliable` | inferred |
| `FUN_00548080` | `fn_vSendReliable` | inferred |
| `FUN_0054B610` | `fn_vSendUnreliableTo` | inferred |
| `fn_vUnknownInlinedSendTo` | `fn_vSendReliableTo` | inferred |
| `FUN_00547E40` | `fn_vAddPort` | inferred |
| `FUN_0054CDC0` | `fn_vAddPorts` | inferred |
| `FUN_0054ECC0` | `fn_vAddServerPort` | inferred |
| `FUN_0054F170` | `fn_poGetServerPort` | inferred |
| `FUN_0054EB10` | `fn_lGiveNumber` | inferred |
| `FUN_0054EB40` | `fn_vTakeNumberBack` | inferred |
| `FUN_0054EE10` | `fn_vSendUnreliable` | inferred |
| `FUN_0054F040` | `fn_vSendReliable` | inferred |
| `fn_ulUnknownInlinedServer` | `fn_ulGetAdministrator` | inferred |
| `FUN_0054D8A0` | `fn_vClientJoined` | inferred |
| `FUN_0054D950` | `fn_vClientLeft` | inferred |
| `FUN_0054F570` | `fn_vPutData` | inferred |
| `fn_vUnknownInlinedOther` | `fn_vSetOther` | inferred |
| `FUN_005488A0` | `NET_fn_vClientConnected` | inferred |
| `FUN_005488D0` | `NET_fn_vClientJoined` | inferred |
| `FUN_005488F0` | `NET_fn_vClientLeft` | inferred |
| `FUN_00548910` | `NET_fn_vConnectionLost` | inferred |
| `FUN_00548920` | `NET_fn_vDataReceived` | inferred |
| `FUN_0054CEB0` | `NET_fn_poReadGroups` | inferred |
| `FUN_0054CED0` | `NET_fn_poWriteGroups` | inferred |
| `FUN_0054CF80` | `fn_vSetGroups` | inferred |
| `FUN_0054AC50` | `fn_vSetGroups` | inferred |
| `CReliableLink::fv_vUnknown4` | `fv_vSendPacket` | inferred |
| `CReliableLink::fv_vUnknown8` | `fv_vSendGuaranteedPacket` | inferred |
| `CReliableLink::fv_vUnknownC` | `fv_vReceiveMessage` | inferred |
| `CReliableLink::m_oUnknown8` | `m_oReliable` | inferred |
| `CReliableLink::m_oUnknown14` | `m_oUnreliable` | inferred |
| `CReliableLink::m_oUnknown24` | `m_oNbAcknowledged` | inferred |
| `CReliableLink::m_oUnknown28` | `m_oNbReceived` | inferred |
| `CReliableLink::m_ulUnknown2C` | `m_ulLastTimeReceived` | inferred |
| `CReliableLink::m_ulUnknown30` | `m_ulClockOffset` | inferred |
| `CReliableLink::m_ulUnknown34` | `m_ulRoundTrip` | inferred |
| `CReliableLink::m_ulUnknown3C` | `m_ulSendPeriod` | inferred |
| `CReliableLink::m_ulUnknown40` | `m_ulLastSend` | inferred |
| `CReliableLink::m_ulUnknown44` | `m_ulPingSum` | inferred |
| `CReliableLink::m_ulUnknown48` | `m_ulNbPings` | inferred |
| `CReliableLink::m_ulUnknown4C` | `m_ulPingStart` | inferred |
| `CReliableLink::m_ulNbUnknown50` | `m_ulNbBitsReceived` | inferred |
| `CReliableLink::m_ulNbUnknown54` | `m_ulNbBitsRepeated` | inferred |
| `CReliableLink::m_ulStart` | `m_ulReceiveStart` | inferred |
| `CReliableLink::m_dRate` | `m_dReceiveRate` | inferred |
| `CReliableLink::m_ulLastRead` | `m_ulReceiveLastRead` | inferred |
| `CReliableLink::m_ulNbUnknown70` | `m_ulNbBitsSent` | inferred |
| `CReliableLink::m_ulStart2` | `m_ulSendStart` | inferred |
| `CReliableLink::m_dRate2` | `m_dSendRate` | inferred |
| `CReliableLink::m_ulLastRead2` | `m_ulSendLastRead` | inferred |
| `tdstUnreliableMessage::m_oUnknown8` | `m_oPriority` | inferred |
| `tdstUnreliableMessage::m_oUnknownC` | `m_oLife` | inferred |
| `CClient::m_ulUnknown10` | `m_ulClient` | inferred |
| `CClient::m_ulUnknown14` | `m_ulPlayer` | inferred |
| `CWay::fv_vUnknown4` | `fv_vOpen` | inferred |
| `CWay::fv_vUnknown8` | `fv_vClose` | inferred |
| `CWay::fv_vUnknownC` | `fv_vStartConnection` | inferred |
| `CWay::fv_bUnknown10` | `fv_bConnect` | inferred |
| `CWay::fv_vUnknown14` | `fv_vUpdate` | inferred |
| `CWay::fv_vUnknown18` | `fv_vDisconnect` | inferred |
| `CWay::fv_vUnknown1C` | `fv_vRemoveClient` | inferred |
| `CWay::fv_vUnknown20` | `fv_vSend` | inferred |
| `CWay::fv_vUnknown24` | `fv_vSendGuaranteed` | inferred |
| `CWay::fv_vUnknown28` | `fv_vSendTo` | inferred |
| `CWay::fv_vUnknown2C` | `fv_vSendGuaranteedTo` | inferred |
| `CWay::fn_vUnknownInlinedName` | `fn_vSetName` | inferred |
| `CClientWay::fv_vUnknown30` | `fv_vConnected` | inferred |
| `CClientWay::fv_vUnknown34` | `fv_vClientJoined` | inferred |
| `CClientWay::fv_vUnknown38` | `fv_vClientLeft` | inferred |
| `CClientWay::fv_vUnknown3C` | `fv_vConnectionLost` | inferred |
| `CClientWay::fv_vUnknown40` | `fv_vDataReceived` | inferred |
| `CClientWay::m_ulOwn` | `m_ulAdmin` | inferred |
| `CServerWay::m_oUnknown14` | `m_oGame` | inferred |
| `CServerWay::m_oUnknown20` | `m_oSessionName` | inferred |
| `CServerWay::m_iUnknown2C` | `m_iSession` | inferred |
| `CServerWay::m_oUnknown30` | `m_oAddress` | inferred |
| `CServerWay::m_oUnknown44` | `m_oMaster` | inferred |
| `CServerWay::m_iUnknown50` | `m_iMasterPort` | inferred |
| `CServerWay::m_bUnknown58` | `m_bOnline` | inferred |
| `CSession::fv_lUnknown4` | `fv_lGetRank` | inferred |
| `CSession::fv_poUnknown8` | `fv_poGetClient` | inferred |
| `CSession::fv_bUnknownC` | `fv_bIsConnected` | inferred |
| `CSession::fv_lUnknown10` | `fv_lGetClientID` | inferred |
| `CSession::fv_lUnknown14` | `fv_lGetPlayerID` | inferred |
| `CSession::fv_vUnknown18` | `fv_vSetPlayerID` | inferred |
| `CSession::fv_lUnknown1C` | `fv_lGetPlayerOfClient` | inferred |
| `CSession::fv_lUnknown20` | `fv_lGetClientOfPlayer` | inferred |
| `CSession::fv_bUnknown24` | `fv_bIsMaster` | inferred |
| `CSession::fv_lUnknown28` | `fv_lGetPing` | inferred |
| `CSession::fv_iUnknown2C` | `fv_iConnect` | inferred |
| `CSession::fv_bUnknown30` | `fv_bDisconnect` | inferred |
| `CSession::fv_vUnknown34` | `fv_vUpdate` | inferred |
| `CSession::fv_lUnknown38` | `fv_lGetTime` | inferred |
| `CSession::fv_vUnknown3C` | `fv_vAddClient` | inferred |
| `CSession::fv_poUnknown40` | `fv_poNewClient` | inferred |
| `CSession::fv_vUnknown44` | `fv_vRemoveClient` | inferred |
| `CSession::fv_vUnknown48` | `fv_vConnectionLost` | inferred |
| `CSession::fv_vUnknown4C` | `fv_vReceive` | inferred |
| `CSession::fv_vUnknown50` | `fv_vAddAdministrator` | inferred |
| `CSession::fv_vUnknown54` | `fv_vRemoveAdministrator` | inferred |
| `CSession::fv_vUnknown58` | `fv_vDisconnecting` | inferred |
| `CSession::fv_vUnknown5C` | `fv_vClear` | inferred |
| `CSession::fn_poUnknownInlinedSessionWay` | `fn_poGetWay` | inferred |
| `CSession::m_ulUnknown8` | `m_ulClientID` | inferred |
| `CSession::m_ulUnknownC` | `m_ulPlayerID` | inferred |
| `CSession::m_bUnknown10` | `m_bMaster` | inferred |
| `CSession::m_oPlayers` | `m_oClients` | inferred |
| `CClientSession::m_oMessages` | `m_oPorts` | program's texts |
| `CServerSession::m_oHandlers` | `m_oPorts` | program's texts |
| `CServerSession::m_ulUnknown30` | `m_ulAdministrator` | inferred |
| `CServerSession::m_awPlayers` | `m_awClientOfPlayer` | inferred |
| `CServerSession::fn_vUnknownInlinedClear` | `fn_vClearNumbers` | inferred |
| `CServerClient::m_ulPlayer` | `m_ulNumber` | inferred |
| `CPort::fv_vUnknown0` | `fv_vUpdate` | inferred |
| `CPort::fv_vUnknown4` | `fv_vReceive` | inferred |
| `CPort::fv_vUnknown8` | `fv_vReset` | inferred |
| `CPort::fn_vUnknownInlinedSession` | `fn_vSetSession` | inferred |
| `CPort::fn_vUnknownInlinedType` | `fn_vSetPortID` | inferred |
| `CPort::m_iUnknown4` | `m_iPortID` | inferred |
| `CPort::m_ulUnknownC` | `m_ulLastUpdate` | inferred |
| `CPort::m_ulUnknown10` | `m_ulPeriod` | inferred |
| `CServerPort::fv_vUnknown0` | `fv_vUpdate` | inferred |
| `CServerPort::fv_vUnknown4` | `fv_vReceive` | inferred |
| `CServerPort::fv_vUnknown8` | `fv_vAddClient` | inferred |
| `CServerPort::fv_vUnknownC` | `fv_vRemoveClient` | inferred |
| `CServerPort::fv_vUnknown10` | `fv_vAddAdministrator` | inferred |
| `CServerPort::fv_vUnknown14` | `fv_vRemoveAdministrator` | inferred |
| `CServerPort::fv_vUnknown18` | `fv_vSetGroups` | inferred |
| `CServerPort::fn_vUnknownInlinedType` | `fn_vSetPortID` | inferred |
| `CServerPort::m_ulType` | `m_ulPortID` | inferred |
| `CServerPort::m_ulUnknown8` | `m_ulLastUpdate` | inferred |
| `CServerPort::m_ulUnknownC` | `m_ulPeriod` | inferred |
| `CServerPortOfClients::fn_poUnknownInlinedPlayer` | `fn_poGetClient` | inferred |
| `CServerPortOfClients::m_oPlayers` | `m_oClients` | inferred |
| `CClientGroups::fn_vUnknownInlinedSet` | `fn_vSet` | inferred |
| `CSlotClientGroups::fn_vUnknownInlinedSet` | `fn_vSet` | inferred |
| `CNetGroups::fn_vUnknownInlinedRemoveDefault` | `fn_vRemoveDefault` | inferred |
| `CControlListener::fv_vUnknown0` | `fv_vConnected` | inferred |
| `CControlListener::fv_vUnknown4` | `fv_vStillConnected` | inferred |
| `CControlPort::m_poUnknown18` | `m_poListener` | inferred |
| `CControlPort::m_bUnknown1C` | `m_bConnected` | inferred |
| `CTextPort::fv_vUnknown10` | `fv_vSendText` | inferred |

## `NET`: shared objects

| Old name | New name | Source |
|---|---|---|
| `CUnknown004A2C40` | `CPersoSlot` | program's texts |
| `CUnknown004A2F40` | `CAlwaysSlot` | program's texts |
| `CUnknown004A3320` | `CNamedPersoSlot` | program's texts |
| `CUnknown00595734` | `CAlwaysSlotFactory` | program's texts |
| `CUnknown00546460` | `CSlotType` | program's texts |
| `tdstUnknown00545740` | `tdstSlotDescription` | program's texts |
| `tdstUnknown00545740Element` | `tdstSection` | program's texts |
| `tdstUnknown00548CA0` | `tdstServerSlot` | program's texts |
| `tdstUnknown00548C80` | `tdstServerSlotDescription` | program's texts |
| `tdstUnknown00548C80Element` | `tdstServerSection` | program's texts |
| `CUnknown004A1F30` | `CSharedVarList` | inferred |
| `CUnknown004A2060` | `CSharedVar` | inferred |
| `CUnknown0049BB30` | `CPermanentVar` | inferred |
| `CUnknown0049BC00` | `CChangedVar` | inferred |
| `CUnknown00595640` | `CVarValue` | inferred |
| `CUnknown00595630` | `CVectorValue` | inferred |
| `CUnknown00595680` | `CRealValue` | inferred |
| `CUnknown00595690` | `CIntegerValue` | inferred |
| `CUnknownArena005C19E8` | `CUnsignedValue` | inferred |
| `CUnknown004A20E0` | `CPersoVar` | inferred |
| `CUnknown004A21C0` | `CBooleanVar` | inferred |
| `CUnknown004A2280` | `CMatrixVar` | inferred |
| `CUnknown004A24D0` | `CDeadReckoningVar` | inferred |
| `CUnknown004A36E0` | `CVectorPointer` | inferred |
| `CUnknown004A3520` | `CReckonedVector` | inferred |
| `CUnknown004A3540` | `CReceivedMovement` | inferred |
| `CUnknown004A3660` | `CDeadReckoning` | inferred |
| `tdstUnknown005498C0` | `tdstNewSlotMessage` | inferred |
| `tdstUnknown0054A180` | `tdstSlotAcceptedMessage` | inferred |
| `tdstUnknown0054A220` | `tdstAllSectionsMessage` | inferred |
| `tdstUnknown0054A670` | `tdstDeleteSlotMessage` | inferred |
| `tdstUnknown0054B040` | `tdstOwnerMessage` | inferred |
| `tdstUnknown0054B640` | `tdstSectionMessage` | inferred |
| `gs_a_iUnknown005B50DC` | `gs_a3_iNbBitsOfMatrix` | inferred |
| `FUN_004A16D0` | `fn_poGetPersoSlot` | inferred |
| `FUN_004A1720` | `fn_bStartDescription` | inferred |
| `FUN_004A1A00` | `fn_vAddVar` | inferred |
| `FUN_004A1A70` | `fn_poGetVar` | inferred |
| `FUN_004A1B50` | `fn_vEndDescription` | inferred |
| `FUN_004A1C20` | `fn_vNewSlot` | inferred |
| `FUN_004A1D00` | `fn_vInitPerso` | inferred |
| `FUN_004A1F30` | `fn_ulGetNbBits` | inferred |
| `FUN_004A1F60` | `fn_vWrite` | inferred |
| `FUN_004A1F90` | `fn_vRead` | inferred |
| `FUN_004A1FC0` | `fn_vSendChanged` | inferred |
| `FUN_004A2040` | `fn_vUpdate` | inferred |
| `FUN_004A1DD0` | `fn_vAdd` | inferred |
| `FUN_004A2030` | `fn_ulGetSection` | inferred |
| `FUN_004A2580` | `fn_vSetType` | inferred |
| `FUN_004A2760` | `NET_fn_poWriteVector4` | inferred |
| `FUN_004A27C0` | `NET_fn_poWriteMatrix4` | inferred |
| `FUN_004A2800` | `NET_fn_poReadVector4` | inferred |
| `FUN_004A2850` | `NET_fn_poReadMatrix4` | inferred |
| `FUN_004A2890` | `NET_fn_poWriteMatrix` | inferred |
| `FUN_004A2990` | `NET_fn_poReadMatrix` | inferred |
| `FUN_004A2A70` | `NET_fn_poWritePerso` | inferred |
| `FUN_004A2BB0` | `NET_fn_poReadPerso` | inferred |
| `FUN_004A2D50` | `fn_bWasVarUpdated` | inferred |
| `FUN_004A2E20` | `fn_vReadVars` | inferred |
| `FUN_004A2E90` | `fn_poGetDeadReckoning` | inferred |
| `FUN_004A2F20` | `fn_vRelease` | inferred |
| `FUN_004A30B0` | `fn_p_stGetObject` | inferred |
| `FUN_004A3520` | `fn_vCopy` | inferred |
| `FUN_004A3570` | `fn_iIsNew` | inferred |
| `FUN_004A3580` | `fn_vSetUsed` | inferred |
| `FUN_004A3590` | `fn_vSet` | inferred |
| `FUN_004A3600` | `fn_vAdvance` | inferred |
| `FUN_004A3660` | `fn_vGet` | inferred |
| `FUN_004A36E0` | `fn_vReceive` | inferred |
| `FUN_004A3740` | `fn_vSetType` | inferred |
| `FUN_004A3760` | `fn_vAdvanceReceived` | inferred |
| `FUN_004A3770` | `fn_vUpdate` | inferred |
| `FUN_004A37B0` | `fn_vUpdateAsReceived` | inferred |
| `FUN_004A3810` | `fn_vUpdateLinear` | inferred |
| `fn_vUnknownMode3` | `fn_vUpdateType3` | inferred |
| `fn_oUnknownInlined34` | `fn_oGetPosition` | inferred |
| `fn_oUnknownInlined40` | `fn_oGetDirection` | inferred |
| `FUN_00545160` | `fn_vDelete` | inferred |
| `FUN_005451A0` | `fn_vSendDelete` | inferred |
| `FUN_00545240` | `fn_vCreateNamed` | inferred |
| `FUN_00545340` | `fn_vCreate` | inferred |
| `FUN_00545470` | `fn_vWriteAllSections` | inferred |
| `FUN_005454E0` | `fn_vSendSection` | inferred |
| `FUN_005455D0` | `fn_vTakeOwnership` | inferred |
| `FUN_00545660` | `fn_vGiveUpOwnership` | inferred |
| `FUN_00545700` | `fn_iSetOwner` | inferred |
| `FUN_00545740` | `fn_p_stGetDescription` | inferred |
| `FUN_00545F30` | `fn_vAddSlot` | inferred |
| `FUN_00545F80` | `fn_oAddWaitingSlot` | inferred |
| `FUN_00546010` | `fn_vRemoveSlot` | inferred |
| `FUN_00546200` | `fn_vAddFactory` | inferred |
| `FUN_00546420` | `fn_bIsNewType` | inferred |
| `FUN_00546460` | `fn_vAddType` | inferred |
| `FUN_00546630` | `fn_p_stGetDescriptionOf` | inferred |
| `FUN_00546390` | `fn_iAddSection` | inferred |
| `FUN_00546680` | `fn_vReadNewSlot` | inferred |
| `FUN_00546770` | `fn_vReadSlotAccepted` | inferred |
| `FUN_00546870` | `fn_vReadAllSections` | inferred |
| `FUN_00546900` | `fn_vReadSection` | inferred |
| `FUN_00546970` | `fn_vReadDelete` | inferred |
| `fn_vUnknownMode0` | `fn_vReadType` | inferred |
| `FUN_00546A10` | `fn_vReadOwner` | inferred |
| `FUN_005499B0` | `fn_vReadNewSlot` | inferred |
| `FUN_00549C60` | `fn_vReadNamedSlot` | inferred |
| `FUN_0054A310` | `fn_vReadSection` | inferred |
| `FUN_0054A450` | `fn_vReadDelete` | inferred |
| `FUN_0054AC60` | `fn_vReadType` | inferred |
| `FUN_0054AFB0` | `fn_vReadOwner` | inferred |
| `FUN_00549560` | `fn_vGetClients` | inferred |
| `FUN_00549670` | `fn_vSendNewSlot` | inferred |
| `FUN_0054A6E0` | `fn_vDeleteUnused` | inferred |
| `FUN_0054B040` | `fn_vSetOwner` | inferred |
| `FUN_0054B330` | `fn_vSendSection` | inferred |
| `FUN_0054B6F0` | `fn_ulGetOwner` | inferred |
| `fn_vUnknownInlinedObject` | `fn_vSendSlotTo` | inferred |
| `fn_vUnknownInlinedLocal` | `fn_vSendSlotAccepted` | inferred |
| `fn_vUnknownInlinedVars` | `fn_vSendAllSections` | inferred |
| `fn_bUnknownInlinedIsFree` | `fn_bIsNewType` | inferred |
| `fn_po_UnknownInlinedBits` | `fn_po_NewBits` | inferred |
| `fn_vUnknownInlinedOwner` | `fn_vChangeOwner` | inferred |
| `fn_ulUnknownInlinedNbBytes` | `fn_ulGetNbBytes` | inferred |
| `fn_vUnknownInlinedUnknown4` | `fn_vSetMode` | inferred |
| `fn_oUnknownInlined14` | `fn_oFindSlot` | inferred |
| `fn_oUnknownInlined20` | `fn_oFindFactory` | inferred |
| `fn_oUnknownInlined2C` | `fn_oFindWaitingSlot` | inferred |
| `fn_p_ucUnknownInlinedAlloc` | `fn_p_ucAllocData` | inferred |
| `fn_vUnknownInlinedReadData` | `fn_vReadData` | inferred |
| `fn_vUnknownInlinedReadPieces` | `fn_vReadLongPieces` | inferred |
| `fn_vUnknownInlinedSkip` | `fn_vSkipVars` | inferred |
| `fn_vUnknownInlinedFree` | `fn_vFreeData` | inferred |
| `CSlotType::m_ulNumber` | `m_ulType` | inferred |
| `CVarValue::fv_iUnknown0` | `fv_iGetNbBits` | inferred |
| `CVarValue::fv_bUnknown4` | `fv_bHasChanged` | inferred |
| `CVarValue::fv_vUnknown8` | `fv_vWrite` | inferred |
| `CVarValue::fv_vUnknownC` | `fv_vRead` | inferred |
| `CSharedVar::fv_vUnknown4` | `fv_vWrite` | inferred |
| `CSharedVar::fv_vUnknown8` | `fv_vRead` | inferred |
| `CSharedVar::fv_iUnknown10` | `fv_iGetNbBits` | inferred |
| `CSharedVar::fv_vUnknown14` | `fv_vUpdate` | inferred |
| `CSharedVar::fn_bUnknownInlined` | `fn_bWasUpdated` | inferred |
| `CSharedVar::m_iUnknown4` | `m_iSection` | inferred |
| `CSharedVar::m_iNumber` | `m_iPriority` | inferred |
| `CSharedVar::m_iUnknown1C` | `m_iLastTime` | inferred |
| `CSharedVar::m_bUnknown20` | `m_bUpdated` | inferred |
| `CSharedVar::m_bUnknown21` | `m_bActive` | inferred |
| `CReceivedMovement::m_oUnknown18` | `m_oDirection` | inferred |
| `CReceivedMovement::m_iUnknown2C` | `m_iIsNew` | inferred |
| `CReceivedMovement::m_ulFrom` | `m_ulTimeSent` | inferred |
| `CReceivedMovement::m_ulTo` | `m_ulTimeReceived` | inferred |
| `CDeadReckoning::m_iMode` | `m_iType` | inferred |
| `CDeadReckoning::m_oUnknown4` | `m_oReceived` | inferred |
| `CDeadReckoning::m_oUnknown34` | `m_oPosition` | inferred |
| `CDeadReckoning::m_oUnknown40` | `m_oDirection` | inferred |
| `CDeadReckoningVar::m_oUnknown24` | `m_oReckoning` | inferred |
| `CDeadReckoningVar::m_oUnknown` | `m_oDirection` | inferred |
| `CSharedVarList::fn_vUnknownInlined` | `fn_vSetSectionOf` | inferred |
| `CSharedVarList::fn_poUnknownInlined` | `fn_poGetVar` | inferred |
| `CSharedVarList::m_p_stType` | `m_p_stDescription` | inferred |
| `CSharedVarList::m_oIndices` | `m_oSectionOf` | inferred |
| `CSlot::fv_vUnknown4` | `fv_vCreated` | inferred |
| `CSlot::fv_vUnknown8` | `fv_vReadSection` | inferred |
| `CSlot::fv_bUnknownC` | `fv_bDelete` | inferred |
| `CSlot::fv_vUnknown10` | `fv_vOwnerChanged` | inferred |
| `CSlot::fv_vUnknown14` | `fv_vUpdate` | inferred |
| `CSlot::fv_vUnknown18` | `fv_vWriteSection` | inferred |
| `CSlot::m_lPlayer` | `m_lOwner` | inferred |
| `CSlot::m_bUnknown10` | `m_bDeleteWhenAccepted` | inferred |
| `CSlot::m_p_stType` | `m_p_stDescription` | inferred |
| `tdstSlotDescription::m_ulUnknown0` | `m_ulKind` | inferred |
| `tdstSlotDescription::m_oElements` | `m_oSections` | inferred |
| `tdstSection::m_ulUnknown8` | `m_ulPriority` | inferred |
| `CPersoSlot::fv_vUnknown1C` | `fv_vAttach` | inferred |
| `CPersoSlot::fn_bUnknownInlined` | `fn_bIsDescribed` | inferred |
| `CPersoSlot::m_bUnknown28` | `m_bUpdated` | inferred |
| `CSlaveSlotFactory::fv_poUnknown4` | `fv_poNewSlot` | inferred |
| `CSlaveSlotFactoryException::fv_vUnknown4` | `fv_vReport` | inferred |
| `CSlotPort::m_oObjects` | `m_oSlots` | inferred |
| `CSlotPort::m_oWaiting` | `m_oWaitingSlots` | inferred |
| `CSlotPort::m_oTypes` | `m_oDescriptions` | inferred |
| `CSlotPort::m_oLast` | `m_oLastNumber` | inferred |
| `CPersoPort::m_poNew` | `m_poNewAlways` | inferred |
| `tdstServerSection::m_ulUnknown0` | `m_ulFirstBit` | inferred |
| `tdstServerSection::m_ulUnknown4` | `m_ulFlags` | inferred |
| `tdstServerSection::m_ulUnknown8` | `m_ulPriority` | inferred |
| `tdstServerSlotDescription::m_ulUnknown4` | `m_ulKind` | inferred |
| `tdstServerSlotDescription::m_oElements` | `m_oSections` | inferred |
| `tdstServerSlotDescription::fn_vUnknownInlinedAdd` | `fn_vAddSection` | inferred |
| `tdstServerSlot::fn_vUnknownInlinedClear` | `fn_vClear` | inferred |
| `tdstServerSlot::m_oUnknown4` | `m_oMode` | inferred |
| `tdstServerSlot::m_p_stType` | `m_p_stDescription` | inferred |
| `tdstServerSlot::m_bUnknown28` | `m_bDeleted` | inferred |
| `tdstServerSlot::m_oPlayers` | `m_oClients` | inferred |
| `tdstServerSlot::m_oUnknown38` | `m_oChangedSections` | inferred |
| `tdstServerSlot::m_oId` | `m_oTime` | inferred |
| `tdstSectionMessage::m_p_stElement` | `m_p_stSection` | inferred |
| `CSlotServerPort::m_oObjects` | `m_oSlots` | inferred |
| `CSlotServerPort::m_oTypes` | `m_oDescriptions` | inferred |
| `CSlotServerPort::fn_vUnknownInlinedType` | `fn_vAddType` | inferred |

## `NET`: options, list of LAN games, online service

| Old name | New name | Source |
|---|---|---|
| `CUnknown006275C0` | `CNetOptions` | inferred |
| `FUN_0049CFD0` | `NET_fn_poGetOptions` | inferred |
| `FUN_0049D020` | `fn_iGetFramesToSkip` | inferred |
| `FUN_0049D030` | `fn_vSetAddress` | inferred |
| `FUN_0049D050` | `fn_szGetAddress` | inferred |
| `FUN_0049D060` | `fn_iGetPort` | inferred |
| `FUN_0049D070` | `fn_vSetMaxPlayers` | inferred |
| `FUN_0049D080` | `fn_cGetMaxPlayers` | inferred |
| `FUN_0049D090` | `fn_szGetPlayerName` | inferred |
| `FUN_0049D0A0` | `fn_vSetPlayerName` | inferred |
| `FUN_0049D0C0` | `fn_vSetHost` | inferred |
| `FUN_0049D0D0` | `fn_iGetMode` | inferred |
| `FUN_0049D0E0` | `fn_vSetMode` | inferred |
| `FUN_0049D110` | `fn_vReset` | inferred |
| `FUN_0049D160` | `fn_vCloseMode` | inferred |
| `FUN_0049D180` | `fn_vOpenMode` | inferred |
| `FUN_0049D210` | `fn_bOpenSession` | inferred |
| `FUN_0049D970` | `fn_bWaitForSession` | inferred |
| `FUN_0049DAC0` | `fn_vCloseSession` | inferred |
| `FUN_0049DB10` | `fn_vSetSessionChosen` | inferred |
| `FUN_004A5EA0` | `fn_vSetLoginSession` | program's message names |
| `CUnknown005956FC` | `CNetService` | inferred |
| `CUnknown0049F290` | `CLanService` | inferred |
| `CUnknown0049FD40` | `CLanGame` | inferred |
| `tdstUnknown0049F6F0` | `tdstGameParameter` | inferred |
| `CUnknown0049E590` | `COnlineService` | inferred |
| `tdstUnknown0049DC80` | `tdstOnlineEvent` | inferred |
| `tdstUnknown0049E310` | `tdstOnlineSession` | inferred |
| `FUN_0049F030` | `NET_fn_vLanGameFound` | inferred |
| `FUN_0049F5D0` | `fn_vClear` | inferred |
| `FUN_0049F760` | `fn_iSearchGames` | inferred |
| `FUN_0049F770` | `fn_poFindGame` | inferred |
| `FUN_0049F800` | `fn_iStopAnnouncing` | inferred |
| `FUN_0049F820` | `fn_vAnnounce` | inferred |
| `FUN_0049F930` | `fn_vSetParameter` | inferred |
| `FUN_0049FBA0` | `fn_vSendParameters` | inferred |
| `FUN_0049FCB0` | `fn_p_stFindParameter` | inferred |
| `FUN_0049FD40` | `fn_bGetParameter` | inferred |
| `fn_vAddInlined` | `fn_vAddGame` | inferred |
| `f_szUnknown14` | `fn_szGetAddress` | inferred |
| `FUN_0049DC80` | `NET_fn_p_stNewErrorEvent` | inferred |
| `FUN_0049DD90` | `NET_fn_vOnlineNothing` | inferred |
| `FUN_0049DDA0` | `NET_fn_vOnlineLoggedIn` | inferred |
| `FUN_0049DE70` | `NET_fn_vOnlineConnected` | inferred |
| `FUN_0049DF60` | `NET_fn_vOnlineListsReady` | inferred |
| `FUN_0049E040` | `NET_fn_vOnlineConnectionLost` | inferred |
| `FUN_0049E0E0` | `NET_fn_vOnlineSessionRemoved` | inferred |
| `FUN_0049E230` | `NET_fn_vOnlineLobbyEntered` | inferred |
| `FUN_0049E310` | `NET_fn_vOnlineSessionFound` | inferred |
| `FUN_0049ED10` | `fn_vAddEvent` | inferred |
| `fn_poGetInlined` | `fn_poGet` | inferred |
| `fn_vDeleteInlined` | `fn_vDeleteSession` | inferred |
| `fn_vSetChangedInlined` | `fn_vSetChanged` | inferred |
| `fn_vSetConnectedInlined` | `fn_vSetConnected` | inferred |
| `CNetOptions::m_cUnknown4` | `m_cMaxPlayers` | inferred |
| `CNetOptions::m_szUnknown5` | `m_szAddress` | inferred |
| `CNetOptions::m_iUnknown28` | `m_iPort` | inferred |
| `CNetOptions::m_szUnknown2C` | `m_szPlayerName` | inferred |
| `CNetOptions::m_iUnknownAC` | `m_iFramesToSkip` | inferred |
| `CNetOptions::m_cUnknownB0` | `m_cHost` | inferred |
| `CNetOptions::m_cUnknownB1` | `m_cSessionChosen` | inferred |
| `CNetOptions::m_szUnknownB2` | `m_szOwnAddress` | inferred |
| `CLanGame::m_oUnknown0` | `m_oName` | inferred |
| `CLanGame::m_iUnknownC` | `m_iNbMaxPlayers` | inferred |
| `CLanGame::m_iUnknown10` | `m_iNbPlayers` | inferred |
| `CLanGame::m_oUnknown14` | `m_oAddress` | inferred |
| `CLanGame::m_oUnknown20` | `m_oParameters` | inferred |
| `CLanGame::m_iUnknown2C` | `m_iPort` | inferred |
| `CNetService::fv_vUnknown4` | `fv_vUpdate` | inferred |
| `CNetService::fv_vUnknown8` | `fv_vConnect` | inferred |
| `CNetService::fv_vUnknownC` | `fv_vDisconnect` | inferred |
| `CNetService::fv_vUnknown10` | `fv_vSessionOpening` | inferred |
| `CNetService::fv_vUnknown14` | `fv_vSessionClosed` | inferred |
| `CNetService::fv_bUnknown18` | `fv_bGetEvent` | inferred |
| `CLanService::m_oUnknown4` | `m_oOwnAddress` | inferred |
| `CLanService::m_iUnknown10` | `m_iPort` | inferred |
| `CLanService::m_oUnknown20` | `m_oSessionName` | inferred |
| `CLanService::m_oUnknown2C` | `m_oGameName` | inferred |
| `CLanService::m_oUnknown38` | `m_oParametersText` | inferred |
| `CLanService::m_oSettings` | `m_oParameters` | inferred |
| `CLanService::m_bUnknown50` | `m_bAnnounced` | inferred |
| `COnlineService::m_oUnknown10` | `m_oPassword` | inferred |

The linker of the original folded equal functions, so that one address stood for several. Renamed by hand: the empty calls of the online
service (`FUN_0049E570`, `FUN_0049E580`, `FUN_0049F740`, `FUN_0054E490`, `FUN_0056FD50`, `FUN_00402EA0`) are `NET_fn_vOnlineNothing`,
`CDeadReckoning::FUN_0056FD50` is `fn_vStay`.

## `NET`: library, sockets, messages and data

| Old name | New name | Source |
|---|---|---|
| `CUnknown005545F0` | `clUDPSocket` | inferred |
| `CUnknown0056DC80` | `clConnectSocket` | inferred |
| `DAT_006276C8` | `NET_g_szLocalAddress` | inferred |
| `DAT_00766250` | `NET_g_llClockStart` | inferred |
| `DAT_005BEC54` | `NET_g_bClockStopped` | inferred |
| `DAT_005BEC58` | `NET_g_iNextConnectId` | inferred |
| `FUN_0056C820` | `NET_fn_bInitClock` | inferred |
| `FUN_0056C850` | `NET_fn_iGetClock` | inferred |
| `FUN_0056FD60` | `NET_fn_vGetTimeOfDay` | inferred |
| `FUN_0056FD90` | `NET_fn_iGetTime` | inferred |
| `FUN_0056FDB0` | `NET_fn_ucGetHeadKind` | inferred |
| `FUN_0056FDC0` | `NET_fn_ucGetHeadPriority` | inferred |
| `FUN_0056FDD0` | `NET_fn_ucGetHeadType` | inferred |
| `FUN_0056FDE0` | `NET_fn_ucGetHeadSender` | inferred |
| `FUN_0056FDF0` | `NET_fn_ucGetHeadReceiver` | inferred |
| `FUN_0056FE00` | `NET_fn_wGetHeadPlayer` | inferred |
| `FUN_0056FE10` | `NET_fn_vXorData` | inferred |
| `FUN_0056FE40` | `NET_fn_vCryptData` | inferred |
| `FUN_0056FF30` | `NET_fn_vDecryptData` | inferred |
| `FUN_00570030` | `NET_fn_vSetHeadSize` | inferred |
| `FUN_00570060` | `NET_fn_vSetHeadKind` | inferred |
| `FUN_00570080` | `NET_fn_vSetHeadPriority` | inferred |
| `FUN_005700A0` | `NET_fn_vSetHeadType` | inferred |
| `FUN_005700B0` | `NET_fn_vSetHeadSender` | inferred |
| `FUN_005700D0` | `NET_fn_vSetHeadReceiver` | inferred |
| `FUN_005700F0` | `NET_fn_vSetHeadPlayer` | inferred |
| `FUN_00570100` | `NET_fn_bIsHeadValid` | inferred |
| `FUN_004B0A70` | `NET_fn_iGetHeadSize` | inferred |
| `FUN_00570440` | `NET_fn_poReadGSMessage` | inferred |
| `FUN_00572360` | `NET_fn_poReadGameMessage` | inferred |
| `FUN_00576520` | `NET_fn_vPrintDebug` | inferred |
| `FUN_005542A0` | `NET_fn_bGetNetwork` | inferred |
| `FUN_00554380` | `NET_fn_bGetNetworkText` | inferred |
| `FUN_00554410` | `NET_fn_bMakeBroadcast` | inferred |
| `FUN_00554580` | `NET_fn_bMakeBroadcastText` | inferred |
| `FUN_00555430` | `fv_bCreate` | inferred |
| `FUN_00555520` | `fv_bBind` | inferred |
| `FUN_005554E0` | `fv_bBindAddress` | inferred |
| `FUN_00555580` | `fv_bListen` | inferred |
| `FUN_00555600` | `fv_bAccept` | inferred |
| `FUN_005557C0` | `fv_bConnect` | inferred |
| `FUN_005558C0` | `fv_iSend` | inferred |
| `FUN_005559D0` | `fv_iSendToAddress` | inferred |
| `FUN_00555B20` | `fv_iReceive` | inferred |
| `FUN_00555C90` | `fv_iReceiveFromAddress` | inferred |
| `FUN_00555FF0` | `fv_bGetPeer` | inferred |
| `FUN_00556140` | `fv_bGetLocal` | inferred |
| `FUN_00556290` | `fv_bGetOption` | inferred |
| `FUN_005562D0` | `fv_bSetOption` | inferred |
| `FUN_00556320` | `fv_bControl` | inferred |
| `FUN_00556360` | `fv_bClose` | inferred |
| `FUN_00556560` | `fv_bShutdown` | inferred |
| `FUN_00555300` | `fv_iGetError` | inferred |
| `FUN_00555480` | `fn_bSetSocket` | inferred |
| `FUN_00556590` | `fn_bWait` | inferred |
| `FUN_00556630` | `fn_bMakeAddress` | inferred |
| `FUN_005566D0` | `fn_bReadAddress` | inferred |
| `FUN_00555370` | `fn_bUpdateClosedSockets` | inferred |
| `FUN_005546B0` | `fn_bOpen` | inferred |
| `FUN_00554970` | `fn_bOpenShared` | inferred |
| `FUN_00554A60` | `fn_bConnect` | inferred |
| `FUN_00554D00` | `fn_bConnectBroadcast` | inferred |
| `FUN_00554F10` | `fn_bClose` | inferred |
| `FUN_00554F20` | `fn_bSend` | inferred |
| `FUN_00555050` | `fn_p_cReceive` | inferred |
| `FUN_00576590` | `fn_bWrite` | inferred |
| `FUN_005765F0` | `fn_bPeek` | inferred |
| `FUN_00576640` | `fn_bRead` | inferred |
| `FUN_005766A0` | `fn_bIsRead` | inferred |
| `FUN_00576720` | `fn_bWrite` | inferred |
| `FUN_005767D0` | `fn_bRead` | inferred |
| `FUN_00576860` | `fn_bPeek` | inferred |
| `FUN_005768C0` | `fn_bEmpty` | inferred |
| `FUN_005759A0` | `fn_bSetTimeout` | inferred |
| `FUN_005759B0` | `fn_bReceive` | inferred |
| `FUN_00575A60` | `fn_bSendWaiting` | inferred |
| `FUN_00575AE0` | `fn_bSend` | inferred |
| `FUN_00575BA0` | `fn_bClose` | inferred |
| `FUN_00575D60` | `fn_bConnect` | inferred |
| `FUN_00575E50` | `fn_bListen` | inferred |
| `FUN_00576130` | `fn_poAccept` | inferred |
| `FUN_00572880` | `fn_bAddMessage` | inferred |
| `FUN_00572AA0` | `fn_poGetMessage` | inferred |
| `FUN_00572BB0` | `fn_bAddMessage` | inferred |
| `FUN_00572DB0` | `fn_p_cGetData` | inferred |
| `FUN_00572EA0` | `fn_bRemoveData` | inferred |
| `FUN_0056E1B0` | `fn_bConnect` | inferred |
| `FUN_0056E2A0` | `fn_iListen` | inferred |
| `FUN_0056E3D0` | `fn_poAccept` | inferred |
| `FUN_0056E3F0` | `fn_bClose` | inferred |
| `FUN_0056E410` | `fn_bSendByTCP` | inferred |
| `FUN_0056E450` | `fn_bSendByUDP` | inferred |
| `FUN_0056E5A0` | `fn_poReceiveByTCP` | inferred |
| `FUN_0056E5C0` | `fn_poReceiveByUDP` | inferred |
| `FUN_0056E690` | `fn_bUpdate` | inferred |
| `FUN_0056E890` | `fn_bReadMessages` | inferred |
| `FUN_0056E930` | `fn_bWriteMessages` | inferred |
| `FUN_0056E9A0` | `fn_bEmptyQueues` | inferred |
| `FUN_0056E9C0` | `fn_bIsAddress` | inferred |
| `FUN_0056E9F0` | `fn_vGetAddress` | inferred |
| `FUN_0056CCA0` | `fn_bConnect` | inferred |
| `FUN_0056CCF0` | `fn_bClose` | inferred |
| `FUN_0056CD00` | `fn_bUpdate` | inferred |
| `FUN_0056CDA0` | `fn_bEmptyQueues` | inferred |
| `FUN_0056CDC0` | `fn_bSendGSMessage` | inferred |
| `FUN_0056CE50` | `fn_bSendMessage` | inferred |
| `FUN_0056CE70` | `fn_bSendGameData` | inferred |
| `FUN_0056CF50` | `fn_bSendGameMessage` | inferred |
| `FUN_0056D0B0` | `fn_poReceiveByTCP` | inferred |
| `FUN_0056D0C0` | `fn_poReceiveByUDP` | inferred |
| `FUN_0056D110` | `fn_poReceive` | inferred |
| `FUN_0056D140` | `fn_vSetPeerTime` | inferred |
| `FUN_0056D410` | `fn_iListen` | inferred |
| `FUN_0056D420` | `fn_iAccept` | inferred |
| `FUN_0056D5F0` | `fn_iUpdate` | inferred |
| `FUN_0056D660` | `fn_bRemove` | inferred |
| `FUN_0056D6C0` | `fn_bGetAddress` | inferred |
| `FUN_0056D740` | `fn_poReceiveByTCP` | inferred |
| `FUN_0056D7A0` | `fn_poReceiveByUDP` | inferred |
| `FUN_0056D880` | `fn_poReceive` | inferred |
| `FUN_0056D8B0` | `fn_bSendGameMessage` | inferred |
| `FUN_0056D8F0` | `fn_poFind` | inferred |
| `FUN_00564D90` | `fn_poGetMessage` | inferred |
| `FUN_00564FD0` | `fn_ucGetFirstType` | inferred |
| `FUN_005651B0` | `fn_vAddMessage` | inferred |
| `FUN_005653C0` | `fn_bConnect` | inferred |
| `FUN_00565490` | `fn_bClose` | inferred |
| `FUN_005654C0` | `fn_bUpdate` | inferred |
| `FUN_005654E0` | `fn_bSend` | inferred |
| `FUN_00565580` | `fn_poReceive` | inferred |
| `FUN_00565840` | `fn_bAdd` | inferred |
| `FUN_00565910` | `fn_bRemove` | inferred |
| `FUN_00565960` | `fn_iUpdate` | inferred |
| `FUN_00565990` | `fn_bSend` | inferred |
| `FUN_005659C0` | `fn_poReceive` | inferred |
| `FUN_00565AC0` | `fn_poFind` | inferred |
| `FUN_00556B00` | `fn_vCopy` | inferred |
| `FUN_00557410` | `fn_vCopy` | inferred |
| `FUN_00557C50` | `fn_vAddText` | inferred |
| `FUN_00557DB0` | `fn_vAddBytes` | inferred |
| `FUN_00557E90` | `fn_vAddList` | inferred |
| `FUN_00557F70` | `fn_vAddNumber` | inferred |
| `FUN_00557FB0` | `fn_bGetDataStr` | inferred |
| `FUN_005580B0` | `fn_bGetDataBin` | inferred |
| `FUN_00558140` | `fn_bGetList` | inferred |
| `FUN_005581C0` | `fn_bGetText` | inferred |
| `FUN_005582D0` | `fn_bGetTextCut` | inferred |
| `FUN_00558410` | `fn_bGetInt` | inferred |
| `FUN_00558520` | `fn_bGetShort` | inferred |
| `FUN_00558630` | `fn_bGetChar` | inferred |
| `FUN_00558740` | `fn_bGetBytes` | inferred |
| `FUN_00558830` | `fn_bGetBytesCut` | inferred |
| `FUN_00558950` | `fn_poGetData` | inferred |
| `FUN_00558990` | `fn_bFindDataStr` | inferred |
| `FUN_005589D0` | `fn_bFindDataBin` | inferred |
| `FUN_00558A10` | `fn_bRead` | inferred |
| `FUN_00558AD0` | `fn_bReadList` | inferred |
| `FUN_00558C70` | `fn_bReadText` | inferred |
| `FUN_00558E20` | `fn_bReadLong` | inferred |
| `FUN_00558ED0` | `fn_bReadBytes` | inferred |
| `FUN_00559020` | `fn_bWrite` | inferred |
| `FUN_00559050` | `fn_bWriteList` | inferred |
| `FUN_00559150` | `fn_bWriteText` | inferred |
| `FUN_00559230` | `fn_bWriteLong` | inferred |
| `FUN_00559370` | `fn_bWriteBytes` | inferred |
| `FUN_00570680` | `fn_vGetLobbyTypeName` | inferred |
| `FUN_00570A70` | `fn_vGetTypeName` | inferred |
| `FUN_005723D0` | `fn_vGetTypeName` | inferred |
| `FUN_00572490` | `fn_vGetEventName` | inferred |
| `clMessage::fv_p_cUnknown1` | `fv_p_cWrite` | inferred |
| `clMessage::fv_vUnknown2` | `fv_vPrintTo` | inferred |
| `clMessage::fv_vUnknown3` | `fv_vPrint` | inferred |
| `clMessage::m_ucUnknown8` | `m_ucKind` | inferred |
| `clMessage::m_ucUnknownA` | `m_ucPriority` | inferred |
| `clGSMessage::m_ucUnknownC` | `m_ucSender` | inferred |
| `clGSMessage::m_ucUnknownD` | `m_ucReceiver` | inferred |
| `clRcvElement::m_ucUnknown4` | `m_ucKind` | inferred |
| `clRcvElement::m_ucUnknown5` | `m_ucPriority` | inferred |
| `clRcvElement::m_wUnknown6` | `m_wSender` | inferred |
| `clSendElement::m_ucUnknown4` | `m_ucKind` | inferred |
| `clSendElement::m_ucUnknown5` | `m_ucPriority` | inferred |
| `clSendElement::m_wUnknown6` | `m_wSender` | inferred |
| `clConnectSocket::m_iUnknown34` | `m_iKeepAliveTime` | inferred |
| `clConnectSocket::m_ucUnknown38` | `m_ucSender` | inferred |
| `clConnectSocket::m_ucUnknown39` | `m_ucReceiver` | inferred |
| `clConnectSocket::m_bUnknown40` | `m_bKeepAlive` | inferred |
| `clConnectList::m_iUnknown18` | `m_iKeepAliveTime` | inferred |
| `clConnectList::m_ucUnknown1C` | `m_ucSender` | inferred |
| `clConnectList::m_ucUnknown1D` | `m_ucReceiver` | inferred |
| `clConnectList::m_iUnknown20` | `m_iTimeout` | inferred |
| `clConnectElem::m_iUnknown4` | `m_iKeepAliveTime` | inferred |
| `clConnectElem::m_ucUnknown8` | `m_ucSender` | inferred |
| `clConnectElem::m_ucUnknown9` | `m_ucReceiver` | inferred |
| `clConnectElem::m_iUnknownC` | `m_iTimeout` | inferred |
| `clConnectElem::m_iUnknown2C` | `m_iPeerTime` | inferred |
| `clConnectElem::m_iUnknown30` | `m_iPeerTimeReceived` | inferred |
| `CConnection::m_poUnknown4` | `m_poElem` | inferred |
| `CConnection::m_iUnknown8` | `m_iId` | inferred |

## `NET`: library, host, players and LAN list

| Old name | New name | Source |
|---|---|---|
| `CUnknown0055A290` | `CGameClient` | inferred |
| `CUnknown0055BC50` | `clGameModule` | program's texts (GAMEMODULE) |
| `CUnknown0056EDA0` | `clTraces` | program's texts (TRACES) |
| `CUnknown004AF1A0` | `clLobbyLan` | program's texts (LobbyLan library) |
| `CUnknown004B0B90` | `clLobbyLanSockets` | inferred |
| `tdfnUnknown004B0680` | `tdfnLanGame` | inferred |
| `DAT_00766210` | `NET_g_poGameClient` | inferred |
| `g_poUnknown00766214` | `NET_g_poGameModule` | inferred |
| `g_poUnknown0076621C` | `NET_g_poTraces` | inferred |
| `g_poUnknown006276EC` | `NET_g_poLobbyLan` | inferred |
| `FUN_0055A020` | `NET_fn_iClientInit` | inferred |
| `FUN_0055A0C0` | `NET_fn_iClientClose` | inferred |
| `FUN_0055A0F0` | `NET_fn_iClientConnect` | inferred |
| `FUN_0055A100` | `NET_fn_iClientDisconnect` | inferred |
| `FUN_0055A110` | `NET_fn_iClientUpdate` | inferred |
| `FUN_0055A120` | `NET_fn_iClientRegister` | inferred |
| `FUN_0055A140` | `NET_fn_iClientSend` | inferred |
| `FUN_0055A200` | `NET_fn_iClientSetConnected` | inferred |
| `FUN_0055A210` | `NET_fn_iClientSetNewPlayer` | inferred |
| `FUN_0055A220` | `NET_fn_iClientSetPlayerLeft` | inferred |
| `FUN_0055A230` | `NET_fn_iClientSetDisconnected` | inferred |
| `FUN_0055A240` | `NET_fn_iClientSetData` | inferred |
| `FUN_0055A260` | `NET_fn_iClientRemoveData` | inferred |
| `FUN_0055A280` | `NET_fn_iClientStopServerTime` | inferred |
| `FUN_0055B960` | `NET_fn_vModuleArenaRefused` | inferred |
| `FUN_0055B980` | `NET_fn_vModuleArenaLost` | inferred |
| `FUN_0055B990` | `NET_fn_vModuleExpectPlayer` | inferred |
| `FUN_0055B9B0` | `NET_fn_vModuleSetMaster` | inferred |
| `FUN_0055B9D0` | `NET_fn_bModuleStartForArena` | inferred |
| `FUN_0055BA30` | `NET_fn_uwModuleStart` | inferred |
| `FUN_0055BAA0` | `NET_fn_bModuleUpdate` | inferred |
| `FUN_0055BAC0` | `NET_fn_bModuleStop` | inferred |
| `FUN_0055BAF0` | `NET_fn_bModuleGetPlayer` | inferred |
| `FUN_0055BB10` | `NET_fn_bModuleRemovePlayer` | inferred |
| `FUN_0055BB40` | `NET_fn_bModuleSendToPlayer` | inferred |
| `FUN_0055BBA0` | `NET_fn_p_ucModuleGetMessage` | inferred |
| `FUN_0055BBC0` | `NET_fn_vModuleFreeMessage` | inferred |
| `FUN_004AEF20` | `NET_fn_iLanInit` | inferred |
| `FUN_004AF030` | `NET_fn_iLanClose` | inferred |
| `FUN_004AF070` | `NET_fn_iLanUpdate` | inferred |
| `FUN_004AF0A0` | `NET_fn_iLanStartAnnouncing` | inferred |
| `FUN_004AF100` | `NET_fn_iLanStopAnnouncing` | inferred |
| `FUN_004AF120` | `NET_fn_iLanSetGame` | inferred |
| `FUN_004AF140` | `NET_fn_iLanAskForGames` | inferred |
| `FUN_004AF160` | `NET_fn_iLanSetGameFound` | inferred |
| `FUN_004AF180` | `NET_fn_iLanSendGame` | inferred |
| `FUN_0055A860` | `fn_iConnect` | inferred |
| `FUN_0055A8F0` | `fn_iDisconnect` | inferred |
| `FUN_0055A930` | `fn_iSendToServer` | inferred |
| `FUN_0055A9C0` | `fn_iReceive` | inferred |
| `FUN_0055AB60` | `fn_iUpdate` | inferred |
| `FUN_0055AC00` | `fn_iOwnIdEvent` | inferred |
| `FUN_0055AC60` | `fn_iNewPlayerEvent` | inferred |
| `FUN_0055ACC0` | `fn_iPlayerLeftEvent` | inferred |
| `FUN_0055AD10` | `fn_iNewMasterEvent` | inferred |
| `FUN_0055AD50` | `fn_iServerTimeEvent` | inferred |
| `FUN_0055ADF0` | `fn_iPlayerInfosEvent` | inferred |
| `FUN_0055AE50` | `fn_iDataEvent` | inferred |
| `FUN_0055AE90` | `fn_iSendHello` | inferred |
| `FUN_0055AEC0` | `fn_iRegister` | inferred |
| `FUN_0055AFA0` | `fn_iAskServerTime` | inferred |
| `FUN_0055AFC0` | `fn_iStopServerTime` | inferred |
| `FUN_0055B020` | `fn_iSetConnected` | inferred |
| `FUN_0055B040` | `fn_iSetNewPlayer` | inferred |
| `FUN_0055B060` | `fn_iSetPlayerLeft` | inferred |
| `FUN_0055B080` | `fn_iSetData` | inferred |
| `FUN_0055B0C0` | `fn_iSetDisconnected` | inferred |
| `FUN_0055B0E0` | `fn_iRemoveData` | inferred |
| `FUN_0055B6A0` | `fn_bAdd` | inferred |
| `FUN_0055B720` | `fn_bRemove` | inferred |
| `FUN_0055B760` | `fn_poFind` | inferred |
| `FUN_0055B880` | `fn_bAdd` | inferred |
| `FUN_0055B8F0` | `fn_bRemove` | inferred |
| `FUN_0055B930` | `fn_pfnFind` | inferred |
| `FUN_0055CFE0` | `fn_bUpdate` | inferred |
| `FUN_0055D030` | `fn_vArenaRefused` | inferred |
| `FUN_0055D0A0` | `fn_vArenaLost` | inferred |
| `FUN_0055D0C0` | `fn_vSetMaster` | inferred |
| `FUN_0055D110` | `fn_vExpectPlayer` | inferred |
| `FUN_0055D1B0` | `fn_bIsExpected` | inferred |
| `FUN_0055D1C0` | `fn_iCheckEnd` | inferred |
| `FUN_0055D240` | `fn_bAddQuery` | inferred |
| `FUN_0055D280` | `fn_bAddResult` | inferred |
| `FUN_0055E520` | `fn_bUpdatePlayers` | inferred |
| `FUN_0055E7F0` | `fn_bReadMessage` | inferred |
| `FUN_0055E9F0` | `fn_p_cGetMessage` | inferred |
| `FUN_0055EA60` | `fn_vFreeMessage` | inferred |
| `FUN_0055EA70` | `fn_vAddMessage` | inferred |
| `FUN_0055EB20` | `fn_bForwardToPlayer` | inferred |
| `FUN_0055EBC0` | `fn_bForwardToGroup` | inferred |
| `FUN_0055EC50` | `fn_bSendToPlayer` | inferred |
| `FUN_0055ECD0` | `fn_bSendToAll` | inferred |
| `FUN_0055ED50` | `fn_bGetPlayer` | inferred |
| `FUN_0055ED60` | `fn_bRemovePlayer` | inferred |
| `FUN_0055EEA0` | `fn_bRegisterPlayer` | inferred |
| `FUN_0055F1D0` | `fn_bReadCreateGroup` | inferred |
| `FUN_0055F200` | `fn_bReadEmptyGroup` | inferred |
| `FUN_0055F230` | `fn_bReadAddToGroup` | inferred |
| `FUN_0055F270` | `fn_bReadRemoveFromGroup` | inferred |
| `FUN_0055F2B0` | `fn_bReadPlayerInfos` | inferred |
| `FUN_0055F2F0` | `fn_bReadEmptyInfos` | inferred |
| `FUN_0055F310` | `fn_bAnswerHello` | inferred |
| `FUN_0055F340` | `fn_bSendOwnId` | inferred |
| `FUN_0055F390` | `fn_bSendPlayer` | inferred |
| `FUN_0055F400` | `fn_bSendServerTime` | inferred |
| `FUN_0055F470` | `fn_bSendMaster` | inferred |
| `FUN_0055F4B0` | `fn_bSendPlayerInfos` | inferred |
| `FUN_0055F540` | `fn_bSendNewPlayer` | inferred |
| `FUN_0055F5B0` | `fn_bSendPlayerLeft` | inferred |
| `FUN_0055F610` | `fn_bSendNewMaster` | inferred |
| `FUN_0055F6D0` | `fn_bUpdateBases` | inferred |
| `FUN_0055F710` | `fn_bUpdateProcQueries` | inferred |
| `FUN_0055F870` | `fn_bUpdateScoreQueries` | inferred |
| `FUN_0055FC60` | `fn_bAdd` | inferred |
| `FUN_0055FCC0` | `fn_bRemove` | inferred |
| `FUN_0055FD00` | `fn_uwGetId` | inferred |
| `FUN_0055FD40` | `fn_bHas` | inferred |
| `FUN_0055FD70` | `fn_vPrint` | inferred |
| `FUN_005615E0` | `fn_bEmpty` | inferred |
| `FUN_0055FF00` | `fn_bCreateGroup` | inferred |
| `FUN_0055FF70` | `fn_bAddToGroup` | inferred |
| `FUN_0055FFA0` | `fn_bRemoveFromGroup` | inferred |
| `FUN_0055FFD0` | `fn_bEmptyGroup` | inferred |
| `FUN_0055FFF0` | `fn_uwGetGroupId` | inferred |
| `FUN_00560020` | `fn_poFindGroup` | inferred |
| `FUN_00560050` | `fn_vPrintGroups` | inferred |
| `FUN_00560080` | `fn_uwListen` | inferred |
| `FUN_005600A0` | `fn_bSendToPlayer` | inferred |
| `FUN_00560130` | `fn_bForwardToPlayer` | inferred |
| `FUN_005601A0` | `fn_bSendToAll` | inferred |
| `FUN_005601F0` | `fn_bForwardToOthers` | inferred |
| `FUN_00560240` | `fn_bSendToGroup` | inferred |
| `FUN_005602B0` | `fn_bAddPlayer` | inferred |
| `FUN_00560320` | `fn_bRemovePlayer` | inferred |
| `FUN_00560370` | `fn_bGetPlayer` | inferred |
| `FUN_005603E0` | `fn_bGetPlayerName` | inferred |
| `FUN_00560430` | `fn_bGetPlayerId` | inferred |
| `FUN_00560460` | `fn_bHasPlayer` | inferred |
| `FUN_00560480` | `fn_bIsInvisible` | inferred |
| `FUN_005604A0` | `fn_uwGetFirstPlayer` | inferred |
| `FUN_005604D0` | `fn_bCreateGroup` | inferred |
| `FUN_00560500` | `fn_bAddToGroup` | inferred |
| `FUN_00560530` | `fn_bRemoveFromGroup` | inferred |
| `FUN_00560560` | `fn_bEmptyGroup` | inferred |
| `FUN_00560590` | `fn_poFindPlayer` | inferred |
| `FUN_005605C0` | `fn_poFindPlayerNamed` | inferred |
| `FUN_00560620` | `fn_vPrintGroups` | inferred |
| `FUN_00560910` | `fn_vPrint` | inferred |
| `FUN_00560930` | `fn_vAdd` | inferred |
| `FUN_005609A0` | `fn_vPrint` | inferred |
| `FUN_00560A50` | `fn_vAddArg` | inferred |
| `FUN_00560A70` | `fn_vPrint` | inferred |
| `FUN_00560A80` | `fn_poAdd` | inferred |
| `FUN_00560AE0` | `fn_vPrint` | inferred |
| `FUN_00560FD0` | `fn_vSet` | inferred |
| `FUN_005611A0` | `fn_bSetScore` | inferred |
| `FUN_00561240` | `fn_bRemoveScore` | inferred |
| `FUN_00561280` | `fn_p_cGetAgreedScore` | inferred |
| `FUN_005614A0` | `fn_bAddPlayer` | inferred |
| `FUN_00561530` | `fn_bPlayerLeft` | inferred |
| `FUN_005615B0` | `fn_bSetScore` | inferred |
| `FUN_00561610` | `fn_p_cGetFinishedPlayer` | inferred |
| `FUN_00561690` | `fn_p_cGetScore` | inferred |
| `FUN_005616C0` | `fn_poFindPlayer` | inferred |
| `FUN_00562BE0` | `fn_bIsExpected` | inferred |
| `FUN_0056EEA0` | `fn_bTraceMessage` | inferred |
| `FUN_0056F230` | `fn_bTraceGSMessage` | inferred |
| `FUN_0056F8F0` | `fn_bTraceText` | inferred |
| `FUN_0056FB60` | `fn_vGetDate` | inferred |
| `FUN_0056FBB0` | `fn_bIsTypeTraced` | inferred |
| `FUN_0056FBF0` | `fn_vOpenFile` | inferred |
| `FUN_0056FC90` | `fn_vCheckAge` | inferred |
| `FUN_004AF570` | `fn_iOpenSockets` | inferred |
| `FUN_004AF5A0` | `fn_bSetNetwork` | inferred |
| `FUN_004AF700` | `fn_iAskForGames` | inferred |
| `FUN_004AF900` | `fn_iSendGame` | inferred |
| `FUN_004AFD50` | `fn_iSendWaiting` | inferred |
| `FUN_004AFF40` | `fn_iReceive` | inferred |
| `FUN_004B0160` | `fn_iReadMessage` | inferred |
| `FUN_004B0350` | `fn_iReadGame` | inferred |
| `FUN_004B04E0` | `fn_iStartAnnouncing` | inferred |
| `FUN_004B0550` | `fn_iStopAnnouncing` | inferred |
| `FUN_004B05F0` | `fn_iSetGame` | inferred |
| `FUN_004B0680` | `fn_iSetGameFound` | inferred |
| `FUN_004B06A0` | `fn_iAnnounce` | inferred |
| `FUN_004B06E0` | `fn_iIsTimeToAnnounce` | inferred |
| `FUN_004B0750` | `fn_vSetPort` | inferred |
| `FUN_004B0760` | `fn_vSetBroadcastPort` | inferred |
| `FUN_004B0770` | `fn_p_cGetAddress` | inferred |
| `FUN_004B0780` | `fn_p_cGetMask` | inferred |
| `FUN_004B0790` | `fn_p_cGetBroadcast` | inferred |
| `FUN_004B07A0` | `fn_uwGetPort` | inferred |
| `FUN_004B07B0` | `fn_uwGetBroadcastPort` | inferred |
| `FUN_004B07C0` | `fn_llMakeId` | inferred |
| `FUN_004B0850` | `fn_p_cWriteList` | inferred |
| `FUN_004B0970` | `fn_bReadList` | inferred |
| `FUN_004B0D00` | `fn_iOpen` | inferred |
| `FUN_004B0D50` | `fn_iOpenPort` | inferred |
| `FUN_004B0DC0` | `fn_p_cReceive` | inferred |
| `FUN_004B0E40` | `fn_iSend` | inferred |
| `FUN_004B0EA0` | `fn_iBroadcast` | inferred |
| `CGameClient::m_iUnknown48` | `m_iTimeReceived` | inferred |
| `CGameClient::m_iUnknown4C` | `m_iTimeAsked` | inferred |
| `CGameClient::m_bUnknown50` | `m_bTimeWanted` | inferred |
| `CGameClient::m_bUnknown51` | `m_bTimeAsked` | inferred |
| `CGameClient::m_bUnknown52` | `m_bTimeKnown` | inferred |
| `CGameClient::m_iUnknown54` | `m_iHelloTime` | inferred |
| `CGameClient::m_iUnknown58` | `m_iDelays` | inferred |
| `CGameClient::m_iUnknown5C` | `m_iNbDelays` | inferred |
| `CGameClient::m_stUnknown60` | `m_stLastTime` | inferred |
| `CGameClient::m_iUnknown68` | `m_iTimePeriod` | inferred |
| `CGameClient::m_pfnUnknown78` | `m_pfnConnected` | inferred |
| `CGameClient::m_pfnUnknown7C` | `m_pfnNewPlayer` | inferred |
| `CGameClient::m_pfnUnknown80` | `m_pfnPlayerLeft` | inferred |
| `CGameClient::m_pfnUnknown84` | `m_pfnDisconnected` | inferred |
| `CGameClient::m_pfnUnknown88` | `m_pfnNewMaster` | inferred |
| `CGameClient::m_pfnUnknown8C` | `m_pfnPlayerInfos` | inferred |
| `clGameModule::m_bUnknownFC` | `m_bKeepMessages` | inferred |
| `clGameModule::m_oUnknown118` | `m_oProcQueries` | inferred |
| `clGameModule::m_iUnknown148` | `m_iIdOffset` | inferred |
| `clGameModule::m_iUnknown14C` | `m_iArenaId` | inferred |
| `clLobbyLan::m_a33_cUnknown40` | `m_a33_cSessionName` | inferred |
| `clLobbyLan::m_a33_cUnknown61` | `m_a33_cGameName` | inferred |
| `clLobbyLan::m_a129_cUnknown82` | `m_a129_cGameAddress` | inferred |
| `clLobbyLan::m_uwUnknown104` | `m_uwGamePort` | inferred |
| `clLobbyLan::m_a1025_cUnknown106` | `m_a1025_cParameters` | inferred |
| `clLobbyLan::m_iUnknown508` | `m_iNbPlayers` | inferred |
| `clLobbyLan::m_iUnknown50C` | `m_iReserved1` | inferred |
| `clLobbyLan::m_iUnknown510` | `m_iNbMaxPlayers` | inferred |
| `clLobbyLan::m_iUnknown514` | `m_iReserved2` | inferred |
| `clLobbyLan::m_pf_vUnknown520` | `m_pfnGameFound` | inferred |

## `NET`: library, login, session, arena and lobby of the online service

| Old name | New name | Source |
|---|---|---|
| `CUnknown00595908` | `clOnlineClient` | inferred |
| `CUnknown005958F0` | `clOnlineSession` | inferred |
| `CUnknown00595900` | `clOnlineLogin` | inferred |
| `CUnknown005958F8` | `clOnlineFriends` | inferred |
| `DAT_006276CC` | `NET_g_poOnlineClient` | inferred |
| `CUnknown00567BE0` | `clLobbyServer` | program's texts (LOBBY SERVER) |
| `CUnknown005684D0` | `clArenaConnection` | inferred |
| `g_poUnknown00766240` | `NET_g_poLobbyServer` | inferred |
| `CUnknown004AB8E0` | `clArena` | inferred |
| `CUnknown004AC200` | `clArenaMessage` | inferred |
| `CUnknown00595B80` | `clGroupEnd` | inferred |
| `tdfnUnknown30` | `tdfnArenaRefused` | inferred |
| `tdfnUnknown34` | `tdfnArenaLost` | inferred |
| `tdfnUnknown38` | `tdfnLobbyPlayer` | inferred |
| `gs_tUnknown8` | `gs_tNoArenaTime` | inferred |
| `gs_tUnknownC` | `gs_tPingTime` | inferred |
| `FUN_004A5EB0` | `fn_vSetMasterChanged` | program's message names |
| `FUN_004A5EC0` | `fn_vSetPlayerKick` | program's message names |
| `FUN_004A5ED0` | `fn_vSetNewBasicGroup` | program's message names |
| `FUN_004A5EE0` | `fn_vSetMessage183` | program's message names |
| `FUN_004A5EF0` | `fn_vSetJoinNew` | program's message names |
| `FUN_004A5F00` | `fn_vSetJoinLeave` | program's message names |
| `FUN_004A5F10` | `fn_vSetFindGroup` | program's message names |
| `clSessionCB::FUN_004A5F20` | `fn_vSetSessionNew` | program's message names |
| `FUN_004A5F30` | `fn_vSetUpdateSessionState` | program's message names |
| `FUN_004A5F40` | `fn_vSetSessionRemove` | program's message names |
| `FUN_004A5F50` | `fn_vSetMessage147` | program's message names |
| `FUN_004A5F60` | `fn_vSetStartGame` | program's message names |
| `FUN_004A5F70` | `fn_vSetUpdatePlayerPing` | program's message names |
| `FUN_004A5F80` | `fn_vSetUpdateGroupPing` | program's message names |
| `FUN_004A5F90` | `fn_vSetUpdateGroupSize` | program's message names |
| `FUN_004A5FA0` | `fn_vSetDisconnected` | program's message names |
| `clSessionCB::FUN_004A6360` | `fn_vSetBeginGame` | program's message names |
| `clSessionCB::FUN_004A6380` | `fn_vSetCreateSession` | program's message names |
| `clSessionCB::FUN_004A6390` | `fn_vSetDeleteBasicGroup` | program's message names |
| `clSessionCB::FUN_004A63A0` | `fn_vSetGroupData` | program's message names |
| `clSessionCB::FUN_004A63B0` | `fn_vSetGroupInfo` | program's message names |
| `clSessionCB::FUN_004A63C0` | `fn_vSetJoinFailed` | program's message names |
| `clSessionCB::FUN_004A63D0` | `fn_vSetJoinSession` | program's message names |
| `clSessionCallbacks::fv_vUnknown0` | `fv_vBeginGame` | program's message names |
| `clSessionCB::m_pf_vUnknown0` | `m_pf_vBeginGame` | program's message names |
| `clSessionCallbacks::fv_vUnknown1` | `fv_vBeginClientHostGame` | program's message names |
| `clSessionCB::m_pf_vUnknown1` | `m_pf_vBeginClientHostGame` | program's message names |
| `clSessionCallbacks::fv_vUnknown2` | `fv_vCreateSession` | program's message names |
| `clSessionCB::m_pf_vUnknown2` | `m_pf_vCreateSession` | program's message names |
| `clSessionCallbacks::fv_vUnknown3` | `fv_vDeleteBasicGroup` | program's message names |
| `clSessionCB::m_pf_vUnknown3` | `m_pf_vDeleteBasicGroup` | program's message names |
| `clSessionCallbacks::fv_vUnknown4` | `fv_vGroupData` | program's message names |
| `clSessionCB::m_pf_vUnknown4` | `m_pf_vGroupData` | program's message names |
| `clSessionCallbacks::fv_vUnknown5` | `fv_vGroupInfo` | program's message names |
| `clSessionCB::m_pf_vUnknown5` | `m_pf_vGroupInfo` | program's message names |
| `clSessionCallbacks::fv_vUnknown6` | `fv_vJoinFailed` | program's message names |
| `clSessionCB::m_pf_vUnknown6` | `m_pf_vJoinFailed` | program's message names |
| `clSessionCallbacks::fv_vUnknown7` | `fv_vJoinSession` | program's message names |
| `clSessionCB::m_pf_vUnknown7` | `m_pf_vJoinSession` | program's message names |
| `clSessionCallbacks::fv_vUnknown8` | `fv_vLoginSession` | program's message names |
| `clSessionCB::m_pf_vUnknown8` | `m_pf_vLoginSession` | program's message names |
| `clSessionCallbacks::fv_vUnknown9` | `fv_vMasterChanged` | program's message names |
| `clSessionCB::m_pf_vUnknown9` | `m_pf_vMasterChanged` | program's message names |
| `clSessionCallbacks::fv_vUnknown10` | `fv_vPlayerKick` | program's message names |
| `clSessionCB::m_pf_vUnknown10` | `m_pf_vPlayerKick` | program's message names |
| `clSessionCallbacks::fv_vUnknown11` | `fv_vNewBasicGroup` | program's message names |
| `clSessionCB::m_pf_vUnknown11` | `m_pf_vNewBasicGroup` | program's message names |
| `clSessionCallbacks::fv_vUnknown12` | `fv_vMessage183` | program's message names |
| `clSessionCB::m_pf_vUnknown12` | `m_pf_vMessage183` | program's message names |
| `clSessionCallbacks::fv_vUnknown13` | `fv_vJoinNew` | program's message names |
| `clSessionCB::m_pf_vUnknown13` | `m_pf_vJoinNew` | program's message names |
| `clSessionCallbacks::fv_vUnknown14` | `fv_vJoinLeave` | program's message names |
| `clSessionCB::m_pf_vUnknown14` | `m_pf_vJoinLeave` | program's message names |
| `clSessionCallbacks::fv_vUnknown15` | `fv_vFindGroup` | program's message names |
| `clSessionCB::m_pf_vUnknown15` | `m_pf_vFindGroup` | program's message names |
| `clSessionCallbacks::fv_vUnknown16` | `fv_vSessionNew` | program's message names |
| `clSessionCB::m_pf_vUnknown16` | `m_pf_vSessionNew` | program's message names |
| `clSessionCallbacks::fv_vUnknown17` | `fv_vUpdateSessionState` | program's message names |
| `clSessionCB::m_pf_vUnknown17` | `m_pf_vUpdateSessionState` | program's message names |
| `clSessionCallbacks::fv_vUnknown18` | `fv_vSessionRemove` | program's message names |
| `clSessionCB::m_pf_vUnknown18` | `m_pf_vSessionRemove` | program's message names |
| `clSessionCallbacks::fv_vUnknown19` | `fv_vMessage147` | program's message names |
| `clSessionCB::m_pf_vUnknown19` | `m_pf_vMessage147` | program's message names |
| `clSessionCallbacks::fv_vUnknown20` | `fv_vStartGame` | program's message names |
| `clSessionCB::m_pf_vUnknown20` | `m_pf_vStartGame` | program's message names |
| `clSessionCallbacks::fv_vUnknown21` | `fv_vUpdatePlayerPing` | program's message names |
| `clSessionCB::m_pf_vUnknown21` | `m_pf_vUpdatePlayerPing` | program's message names |
| `clSessionCallbacks::fv_vUnknown22` | `fv_vUpdateGroupPing` | program's message names |
| `clSessionCB::m_pf_vUnknown22` | `m_pf_vUpdateGroupPing` | program's message names |
| `clSessionCallbacks::fv_vUnknown23` | `fv_vUpdateGroupSize` | program's message names |
| `clSessionCB::m_pf_vUnknown23` | `m_pf_vUpdateGroupSize` | program's message names |
| `clSessionCallbacks::fv_vUnknown24` | `fv_vDisconnected` | program's message names |
| `clSessionCB::m_pf_vUnknown24` | `m_pf_vDisconnected` | program's message names |
| `clSessionCallbacks::fv_vUnknown25` | `fv_vSetGroupSzData` | program's message names |
| `clSessionCB::m_pf_vUnknown25` | `m_pf_vSetGroupSzData` | program's message names |
| `clSessionCallbacks::fv_vUnknown26` | `fv_vGroupSzData` | program's message names |
| `clSessionCB::m_pf_vUnknown26` | `m_pf_vGroupSzData` | program's message names |
| `clOnlineSession::FUN_004A9020` | `fn_bSetBeginGame` | program's message names |
| `clOnlineSession::FUN_004A9040` | `fn_bSetCreateSession` | program's message names |
| `clOnlineSession::FUN_004A9060` | `fn_bSetDeleteBasicGroup` | program's message names |
| `FUN_004A9080` | `fn_bSetLoginSession` | program's message names |
| `FUN_004A90A0` | `fn_bSetMasterChanged` | program's message names |
| `FUN_004A90C0` | `fn_bSetPlayerKick` | program's message names |
| `FUN_004A90E0` | `fn_bSetNewBasicGroup` | program's message names |
| `FUN_004A9100` | `fn_bSetMessage183` | program's message names |
| `FUN_004A9120` | `fn_bSetJoinNew` | program's message names |
| `FUN_004A9140` | `fn_bSetJoinLeave` | program's message names |
| `FUN_004A9160` | `fn_bSetFindGroup` | program's message names |
| `FUN_004A9180` | `fn_bSetSessionNew` | program's message names |
| `FUN_004A91A0` | `fn_bSetUpdateSessionState` | program's message names |
| `FUN_004A91C0` | `fn_bSetSessionRemove` | program's message names |
| `FUN_004A91E0` | `fn_bSetMessage147` | program's message names |
| `FUN_004A9200` | `fn_bSetStartGame` | program's message names |
| `FUN_004A9220` | `fn_bSetUpdatePlayerPing` | program's message names |
| `FUN_004A9240` | `fn_bSetUpdateGroupPing` | program's message names |
| `FUN_004A9260` | `fn_bSetUpdateGroupSize` | program's message names |
| `FUN_004A9280` | `fn_bSetDisconnected` | program's message names |
| `FUN_004A92A0` | `fn_bBeginGameEvent` | program's message names |
| `FUN_004A7140` | `fn_bReadBeginGame` | program's message names |
| `FUN_004A92F0` | `fn_bBeginClientHostGameEvent` | program's message names |
| `FUN_004A72D0` | `fn_bReadBeginClientHostGame` | program's message names |
| `FUN_004A9370` | `fn_bCreateSessionEvent` | program's message names |
| `FUN_004A75B0` | `fn_bReadCreateSession` | program's message names |
| `FUN_004A93C0` | `fn_bDeleteBasicGroupEvent` | program's message names |
| `FUN_004A7840` | `fn_bReadDeleteBasicGroup` | program's message names |
| `FUN_004A93F0` | `fn_bGroupDataEvent` | program's message names |
| `FUN_004A78A0` | `fn_bReadGroupData` | program's message names |
| `FUN_004A9460` | `fn_bGroupInfoEvent` | program's message names |
| `FUN_004A7940` | `fn_bReadGroupInfo` | program's message names |
| `FUN_004A9500` | `fn_bJoinFailedEvent` | program's message names |
| `FUN_004A79B0` | `fn_bReadJoinFailed` | program's message names |
| `FUN_004A9540` | `fn_bJoinSessionEvent` | program's message names |
| `FUN_004A7C80` | `fn_bReadJoinSession` | program's message names |
| `FUN_004A9590` | `fn_bLoginSessionEvent` | program's message names |
| `FUN_004A8060` | `fn_bReadLoginSession` | program's message names |
| `FUN_004A95D0` | `fn_bMasterChangedEvent` | program's message names |
| `FUN_004A8090` | `fn_bReadMasterChanged` | program's message names |
| `FUN_004A9610` | `fn_bPlayerKickEvent` | program's message names |
| `FUN_004A8110` | `fn_bReadPlayerKick` | program's message names |
| `FUN_004A9660` | `fn_bNewBasicGroupEvent` | program's message names |
| `FUN_004A81C0` | `fn_bReadNewBasicGroup` | program's message names |
| `FUN_004A9710` | `fn_bMessage183Event` | program's message names |
| `FUN_004A8280` | `fn_bReadMessage183` | program's message names |
| `FUN_004A9750` | `fn_bJoinNewEvent` | program's message names |
| `FUN_004A8430` | `fn_bReadJoinNew` | program's message names |
| `FUN_004A97A0` | `fn_bJoinLeaveEvent` | program's message names |
| `FUN_004A84E0` | `fn_bReadJoinLeave` | program's message names |
| `FUN_004A97E0` | `fn_bFindGroupEvent` | program's message names |
| `FUN_004A8550` | `fn_bReadFindGroup` | program's message names |
| `FUN_004A9820` | `fn_bSessionNewEvent` | program's message names |
| `FUN_004A87E0` | `fn_bReadSessionNew` | program's message names |
| `FUN_004A98D0` | `fn_bUpdateSessionStateEvent` | program's message names |
| `FUN_004A89A0` | `fn_bReadUpdateSessionState` | program's message names |
| `FUN_004A9910` | `fn_bSessionRemoveEvent` | program's message names |
| `FUN_004A8A00` | `fn_bReadSessionRemove` | program's message names |
| `FUN_004A9940` | `fn_bMessage147Event` | program's message names |
| `FUN_004A8A40` | `fn_bReadMessage147` | program's message names |
| `FUN_004A9990` | `fn_bStartGameEvent` | program's message names |
| `FUN_004A8BE0` | `fn_bReadStartGame` | program's message names |
| `FUN_004A99F0` | `fn_bUpdatePlayerPingEvent` | program's message names |
| `FUN_004A8CD0` | `fn_bReadUpdatePlayerPing` | program's message names |
| `FUN_004A9A40` | `fn_bUpdateGroupPingEvent` | program's message names |
| `FUN_004A8D60` | `fn_bReadUpdateGroupPing` | program's message names |
| `FUN_004A9A80` | `fn_bUpdateGroupSizeEvent` | program's message names |
| `FUN_004A8DC0` | `fn_bReadUpdateGroupSize` | program's message names |
| `FUN_004A9AC0` | `fn_bDisconnectedEvent` | program's message names |
| `FUN_004A9AD0` | `fn_bSetGroupSzDataEvent` | program's message names |
| `FUN_004A8E20` | `fn_bReadSetGroupSzData` | program's message names |
| `FUN_004A9B20` | `fn_bGroupSzDataEvent` | program's message names |
| `FUN_004A8FC0` | `fn_bReadGroupSzData` | program's message names |
| `clOnlineSession::FUN_004AA470` | `fn_bSetJoinFailed` | program's message names |
| `clOnlineSession::FUN_004AA490` | `fn_bSetJoinSession` | program's message names |
| `clOnlineSession::FUN_004AA4B0` | `fn_bSetGroupData` | program's message names |
| `clOnlineSession::FUN_004AA4D0` | `fn_bSetGroupInfo` | program's message names |
| `clLoginCB::FUN_004A6370` | `fn_vSetJoinWaitModule` | program's message names |
| `clLoginCB::FUN_004A6380` | `fn_vSetLogin` | program's message names |
| `clLoginCB::FUN_004A6390` | `fn_vSetLoginWaitModule` | program's message names |
| `clLoginCB::FUN_004A63A0` | `fn_vSetSystemPage` | program's message names |
| `clLoginCB::FUN_004A63B0` | `fn_vSetDisconnected` | program's message names |
| `clLoginCB::FUN_004A63C0` | `fn_vSetNewUserRequest` | program's message names |
| `clLoginCB::FUN_004A63D0` | `fn_vSetModifyUser` | program's message names |
| `clLoginCB::FUN_004A6360` | `fn_vSetPlayerInfo` | program's message names |
| `clLoginCallbacks::fv_vUnknown0` | `fv_vPlayerInfo` | program's message names |
| `clLoginCB::m_pf_vUnknown0` | `m_pf_vPlayerInfo` | program's message names |
| `clLoginCallbacks::fv_vUnknown1` | `fv_vJoinWaitModule` | program's message names |
| `clLoginCB::m_pf_vUnknown1` | `m_pf_vJoinWaitModule` | program's message names |
| `clLoginCallbacks::fv_vUnknown2` | `fv_vLogin` | program's message names |
| `clLoginCB::m_pf_vUnknown2` | `m_pf_vLogin` | program's message names |
| `clLoginCallbacks::fv_vUnknown3` | `fv_vLoginWaitModule` | program's message names |
| `clLoginCB::m_pf_vUnknown3` | `m_pf_vLoginWaitModule` | program's message names |
| `clLoginCallbacks::fv_vUnknown4` | `fv_vSystemPage` | program's message names |
| `clLoginCB::m_pf_vUnknown4` | `m_pf_vSystemPage` | program's message names |
| `clLoginCallbacks::fv_vUnknown5` | `fv_vDisconnected` | program's message names |
| `clLoginCB::m_pf_vUnknown5` | `m_pf_vDisconnected` | program's message names |
| `clLoginCallbacks::fv_vUnknown6` | `fv_vNewUserRequest` | program's message names |
| `clLoginCB::m_pf_vUnknown6` | `m_pf_vNewUserRequest` | program's message names |
| `clLoginCallbacks::fv_vUnknown7` | `fv_vModifyUser` | program's message names |
| `clLoginCB::m_pf_vUnknown7` | `m_pf_vModifyUser` | program's message names |
| `FUN_004AA450` | `fn_bSetJoinWaitModule` | program's message names |
| `clOnlineLogin::FUN_004AA470` | `fn_bSetNewUserRequest` | program's message names |
| `clOnlineLogin::FUN_004AA490` | `fn_bSetModifyUser` | program's message names |
| `clOnlineLogin::FUN_004AA4B0` | `fn_bSetSystemPage` | program's message names |
| `clOnlineLogin::FUN_004AA4D0` | `fn_bSetDisconnected` | program's message names |
| `FUN_004AA4F0` | `fn_bPlayerInfoEvent` | program's message names |
| `FUN_004AA750` | `fn_bReadPlayerInfo` | program's message names |
| `FUN_004AA590` | `fn_bJoinWaitModuleEvent` | program's message names |
| `FUN_004AA990` | `fn_bReadJoinWaitModule` | program's message names |
| `FUN_004AA5F0` | `fn_bLoginEvent` | program's message names |
| `FUN_004AABB0` | `fn_bReadLogin` | program's message names |
| `FUN_004AA630` | `fn_bLoginWaitModuleEvent` | program's message names |
| `FUN_004AABE0` | `fn_bReadLoginWaitModule` | program's message names |
| `FUN_004AA670` | `fn_bSystemPageEvent` | program's message names |
| `FUN_004AAC10` | `fn_bReadSystemPage` | program's message names |
| `FUN_004AA6C0` | `fn_bNewUserRequestEvent` | program's message names |
| `FUN_004AAC90` | `fn_bReadNewUserRequest` | program's message names |
| `FUN_004AA700` | `fn_bModifyUserEvent` | program's message names |
| `FUN_004AACC0` | `fn_bReadModifyUser` | program's message names |
| `FUN_004AA740` | `fn_bDisconnectedEvent` | program's message names |
| `clOnlineLogin::FUN_004A9020` | `fn_bSetPlayerInfo` | program's message names |
| `clOnlineLogin::FUN_004A9040` | `fn_bSetLogin` | program's message names |
| `clOnlineLogin::FUN_004A9060` | `fn_bSetLoginWaitModule` | program's message names |
| `FUN_004A4BB0` | `fn_bSetPlayerInfo` | program's message names |
| `FUN_004A4BD0` | `fn_bSetJoinWaitModule` | program's message names |
| `FUN_004A4BF0` | `fn_bSetLogin` | program's message names |
| `FUN_004A4C10` | `fn_bSetLoginWaitModule` | program's message names |
| `FUN_004A4C30` | `fn_bSetSystemPage` | program's message names |
| `FUN_004A4C50` | `fn_bSetDisconnected` | program's message names |
| `FUN_004A4C70` | `fn_bSetNewUserRequest` | program's message names |
| `FUN_004A4C90` | `fn_bSetModifyUser` | program's message names |
| `FUN_004A4FB0` | `fn_bSetBeginGame` | program's message names |
| `FUN_004A4FC0` | `fn_bSetCreateSession` | program's message names |
| `FUN_004A4FD0` | `fn_bSetDeleteBasicGroup` | program's message names |
| `FUN_004A4FE0` | `fn_bSetGroupData` | program's message names |
| `FUN_004A4FF0` | `fn_bSetGroupInfo` | program's message names |
| `FUN_004A5000` | `fn_bSetJoinFailed` | program's message names |
| `FUN_004A5010` | `fn_bSetJoinSession` | program's message names |
| `FUN_004A5020` | `fn_bSetLoginSession` | program's message names |
| `FUN_004A5030` | `fn_bSetMasterChanged` | program's message names |
| `FUN_004A5040` | `fn_bSetPlayerKick` | program's message names |
| `FUN_004A5050` | `fn_bSetNewBasicGroup` | program's message names |
| `FUN_004A5060` | `fn_bSetMessage183` | program's message names |
| `FUN_004A5070` | `fn_bSetJoinNew` | program's message names |
| `FUN_004A5080` | `fn_bSetJoinLeave` | program's message names |
| `FUN_004A5090` | `fn_bSetFindGroup` | program's message names |
| `FUN_004A50A0` | `fn_bSetSessionNew` | program's message names |
| `FUN_004A50B0` | `fn_bSetUpdateSessionState` | program's message names |
| `FUN_004A50C0` | `fn_bSetSessionRemove` | program's message names |
| `FUN_004A50D0` | `fn_bSetMessage147` | program's message names |
| `FUN_004A50E0` | `fn_bSetStartGame` | program's message names |
| `FUN_004A50F0` | `fn_bSetUpdatePlayerPing` | program's message names |
| `FUN_004A5100` | `fn_bSetUpdateGroupPing` | program's message names |
| `FUN_004A5110` | `fn_bSetUpdateGroupSize` | program's message names |
| `FUN_004A5120` | `fn_bSetArenasLost` | program's message names |
| `FUN_004A3F50` | `NET_fn_bOnlineSetPlayerInfo` | program's message names |
| `FUN_004A3F60` | `NET_fn_bOnlineSetJoinWaitModule` | program's message names |
| `FUN_004A3F70` | `NET_fn_bOnlineSetLogin` | program's message names |
| `FUN_004A3F80` | `NET_fn_bOnlineSetLoginWaitModule` | program's message names |
| `FUN_004A3F90` | `NET_fn_bOnlineSetSystemPage` | program's message names |
| `FUN_004A3FA0` | `NET_fn_bOnlineSetDisconnected` | program's message names |
| `FUN_004A3FB0` | `NET_fn_bOnlineSetNewUserRequest` | program's message names |
| `FUN_004A3FC0` | `NET_fn_bOnlineSetModifyUser` | program's message names |
| `FUN_004A4010` | `NET_fn_bOnlineSetBeginGame` | program's message names |
| `FUN_004A4020` | `NET_fn_bOnlineSetCreateSession` | program's message names |
| `FUN_004A4030` | `NET_fn_bOnlineSetDeleteBasicGroup` | program's message names |
| `FUN_004A4040` | `NET_fn_bOnlineSetGroupData` | program's message names |
| `FUN_004A4050` | `NET_fn_bOnlineSetGroupInfo` | program's message names |
| `FUN_004A4060` | `NET_fn_bOnlineSetJoinFailed` | program's message names |
| `FUN_004A4070` | `NET_fn_bOnlineSetJoinSession` | program's message names |
| `FUN_004A4080` | `NET_fn_bOnlineSetLoginSession` | program's message names |
| `FUN_004A4090` | `NET_fn_bOnlineSetMasterChanged` | program's message names |
| `FUN_004A40A0` | `NET_fn_bOnlineSetPlayerKick` | program's message names |
| `FUN_004A40B0` | `NET_fn_bOnlineSetNewBasicGroup` | program's message names |
| `FUN_004A40C0` | `NET_fn_bOnlineSetMessage183` | program's message names |
| `FUN_004A40D0` | `NET_fn_bOnlineSetJoinNew` | program's message names |
| `FUN_004A40E0` | `NET_fn_bOnlineSetJoinLeave` | program's message names |
| `FUN_004A40F0` | `NET_fn_bOnlineSetFindGroup` | program's message names |
| `FUN_004A4100` | `NET_fn_bOnlineSetSessionNew` | program's message names |
| `FUN_004A4110` | `NET_fn_bOnlineSetUpdateSessionState` | program's message names |
| `FUN_004A4120` | `NET_fn_bOnlineSetSessionRemove` | program's message names |
| `FUN_004A4130` | `NET_fn_bOnlineSetMessage147` | program's message names |
| `FUN_004A4140` | `NET_fn_bOnlineSetStartGame` | program's message names |
| `FUN_004A4150` | `NET_fn_bOnlineSetUpdatePlayerPing` | program's message names |
| `FUN_004A4160` | `NET_fn_bOnlineSetUpdateGroupPing` | program's message names |
| `FUN_004A4170` | `NET_fn_bOnlineSetUpdateGroupSize` | program's message names |
| `FUN_004A4180` | `NET_fn_bOnlineSetArenasLost` | program's message names |
| `FUN_004A6770` | `fn_vTakeMessage` | inferred |
| `FUN_004A67B0` | `fn_bReadAnswer` | inferred |
| `FUN_004A6970` | `fn_bReadGroup` | inferred |
| `FUN_004A6AE0` | `fn_bInit` | inferred |
| `FUN_004A6C30` | `fn_bArenaNewEvent` | inferred |
| `FUN_004A6D20` | `fn_bUpdate` | inferred |
| `FUN_004A6D30` | `fn_poReceive` | inferred |
| `FUN_004A6D40` | `fn_bArenaRemovedEvent` | inferred |
| `FUN_004A6D90` | `fn_bSendNetwork` | inferred |
| `FUN_004A6EF0` | `fn_bStart` | inferred |
| `FUN_004A6F00` | `fn_bStop` | inferred |
| `FUN_004A7010` | `fn_bLogin` | inferred |
| `FUN_004A7A10` | `fn_bJoinArenaEvent` | inferred |
| `FUN_004A7E50` | `fn_bLoginArenaEvent` | inferred |
| `FUN_004A82E0` | `fn_bAnswerPing` | inferred |
| `clOnlineSession::FUN_004A9EF0` | `fn_vCopyText` | inferred |
| `clOnlineLogin::FUN_004A9EF0` | `fn_vCopyText` | inferred |
| `FUN_004A9EB0` | `fn_vTakeMessage` | inferred |
| `FUN_004A9F10` | `fn_bReadAnswer` | inferred |
| `FUN_004AA0D0` | `fn_bInit` | inferred |
| `FUN_004AA0F0` | `fn_bConnect` | inferred |
| `FUN_004AA120` | `fn_bDisconnect` | inferred |
| `FUN_004AA140` | `fn_bLogin` | inferred |
| `FUN_004AA260` | `fn_bLoginWaitModule` | inferred |
| `FUN_004AA360` | `fn_bJoinWaitModule` | inferred |
| `FUN_004A4540` | `fn_iReceive` | inferred |
| `FUN_004A47D0` | `fn_iSortMessage` | inferred |
| `FUN_004A4950` | `fn_bUpdateLogin` | inferred |
| `FUN_004A4AC0` | `fn_bConnect` | inferred |
| `FUN_004A4B50` | `fn_bDisconnect` | inferred |
| `FUN_004A4B60` | `fn_bLogin` | inferred |
| `FUN_004A4B70` | `fn_bLoginWaitModule` | inferred |
| `FUN_004A4BA0` | `fn_bJoinWaitModule` | inferred |
| `FUN_004A4CB0` | `fn_bUpdateSession` | inferred |
| `FUN_004A4F60` | `fn_bStartSession` | inferred |
| `FUN_004A4F90` | `fn_bStopSession` | inferred |
| `FUN_004A4FA0` | `fn_bLoginSession` | inferred |
| `FUN_004A3E60` | `NET_fn_bLibraryInit` | inferred |
| `FUN_004A3EB0` | `NET_fn_bLibraryClose` | inferred |
| `FUN_004A3EE0` | `NET_fn_bOnlineUpdateLogin` | inferred |
| `FUN_004A3EF0` | `NET_fn_bOnlineConnect` | inferred |
| `FUN_004A3F10` | `NET_fn_bOnlineDisconnect` | inferred |
| `FUN_004A3F20` | `NET_fn_bOnlineLogin` | inferred |
| `FUN_004A3F30` | `NET_fn_bOnlineLoginWaitModule` | inferred |
| `FUN_004A3F40` | `NET_fn_bOnlineJoinWaitModule` | inferred |
| `FUN_004A3FD0` | `NET_fn_bOnlineUpdateSession` | inferred |
| `FUN_004A3FE0` | `NET_fn_bOnlineStartSession` | inferred |
| `FUN_004A3FF0` | `NET_fn_bOnlineStopSession` | inferred |
| `FUN_004A4000` | `NET_fn_bOnlineLoginSession` | inferred |
| `FUN_004A4190` | `NET_fn_vOnlineCreate` | inferred |
| `FUN_004A41C0` | `NET_fn_bOnlineDelete` | inferred |
| `FUN_004AB580` | `fn_bAddArena` | inferred |
| `FUN_004AB9B0` | `fn_bAddGroup` | inferred |
| `FUN_004ABA90` | `fn_bUpdateArenas` | inferred |
| `FUN_004ABC10` | `fn_vArenaFailed` | inferred |
| `FUN_004ABD80` | `fn_bArenaReady` | inferred |
| `FUN_004ABE50` | `fn_bConnectArena` | inferred |
| `FUN_004AC020` | `fn_bJoinArena` | inferred |
| `FUN_004AC170` | `fn_bCloseArena` | inferred |
| `FUN_004AC1B0` | `fn_vCloseArenas` | inferred |
| `FUN_004AC200` | `fn_vDeleteMessages` | inferred |
| `FUN_004AC250` | `fn_iGetArenaOf` | inferred |
| `FUN_004AC2C0` | `fn_vGroupJoined` | inferred |
| `FUN_004AC350` | `fn_poReceiveMessage` | inferred |
| `FUN_004AC5E0` | `fn_bRemoveArena` | inferred |
| `FUN_004AC850` | `fn_bRemoveGroup` | inferred |
| `FUN_004AC9C0` | `fn_vRemoveEnd` | inferred |
| `FUN_004ACA50` | `fn_vClearArenas` | inferred |
| `FUN_004ACB70` | `fn_bSendToArena` | inferred |
| `FUN_005679E0` | `NET_fn_bLobbyInit` | inferred |
| `FUN_00567A70` | `NET_fn_bLobbyClose` | inferred |
| `FUN_00567AC0` | `NET_fn_bLobbyIsUsed` | inferred |
| `FUN_00567AD0` | `NET_fn_bLobbyConnect` | inferred |
| `FUN_00567AF0` | `NET_fn_bLobbyUpdate` | inferred |
| `FUN_00567B10` | `NET_fn_bLobbySetRefused` | inferred |
| `FUN_00567B30` | `NET_fn_bLobbySetLost` | inferred |
| `FUN_00567B50` | `NET_fn_bLobbySetPlayerNew` | inferred |
| `FUN_00567B70` | `NET_fn_bLobbySetMasterChanged` | inferred |
| `FUN_00567B90` | `NET_fn_bLobbyPlayerNew` | inferred |
| `FUN_00567BB0` | `NET_fn_bLobbyPlayerLeft` | inferred |
| `FUN_00567C90` | `fn_vInit` | inferred |
| `FUN_00567CE0` | `fn_bConnect` | inferred |
| `FUN_00567D20` | `fn_bDisconnect` | inferred |
| `FUN_00567D30` | `fn_bUpdate` | inferred |
| `FUN_00567D40` | `fn_bPlayerNew` | inferred |
| `FUN_00567D60` | `fn_bPlayerLeft` | inferred |
| `FUN_00567D80` | `fn_bReceive` | inferred |
| `FUN_00568070` | `fn_bRefusedEvent` | inferred |
| `FUN_00568090` | `fn_bPlayerNewEvent` | inferred |
| `FUN_005680E0` | `fn_bMasterChangedEvent` | inferred |
| `FUN_00568110` | `fn_bSendConnection` | inferred |
| `FUN_00568230` | `fn_bSendPlayerNew` | inferred |
| `FUN_00568340` | `fn_bSendPlayerLeft` | inferred |
| `FUN_005684D0` | `fn_bConnectTo` | inferred |
| `FUN_00568510` | `fn_bSendData` | inferred |
| `clOnlineClient::m_bUnknown18` | `m_bSession` | inferred |
| `clOnlineClient::m_poUnknown20` | `m_poQueue` | inferred |
| `clOnlineSession::m_bUnknown14` | `m_bOwnCallbacks` | inferred |
| `clOnlineLogin::m_bUnknown14` | `m_bOwnCallbacks` | inferred |
| `clOnlineFriends::m_bUnknown14` | `m_bOwnCallbacks` | inferred |
| `clLobbyServer::m_pfnUnknown30` | `m_pfnRefused` | inferred |
| `clLobbyServer::m_pfnUnknown34` | `m_pfnLost` | inferred |
| `clLobbyServer::m_pfnUnknown38` | `m_pfnPlayerNew` | inferred |
| `clLobbyServer::m_pfnUnknown3C` | `m_pfnMasterChanged` | inferred |
| `CArenaConnectionList::m_oUnknown9C` | `m_oWaiting` | inferred |
| `CArenaConnectionList::m_oUnknownA4` | `m_oEnds` | inferred |
| `CArenaConnectionList::m_oUnknownB4` | `m_oEnded` | inferred |
| `CArenaConnectionList::m_oUnknownBC` | `m_oPings` | inferred |
| `CArenaConnectionList::m_oUnknownDC` | `m_oArenas` | inferred |
| `clArena::m_a33_cUnknown0` | `m_a33_cName` | inferred |
| `clArena::m_a129_cUnknown21` | `m_a129_cAddress` | inferred |
| `clArena::m_wUnknownA2` | `m_wPort` | inferred |
| `clArena::m_iUnknownA4` | `m_iNbIds` | inferred |
| `clArena::m_ucUnknownA8` | `m_ucState` | inferred |
| `clArena::m_oUnknownAC` | `m_oJoined` | inferred |
| `clArena::m_oUnknownB4` | `m_oGroups` | inferred |
| `clArena::m_lUnknownC4` | `m_lEmptyTime` | inferred |
| `clArenaMessage::m_iUnknown0` | `m_iId` | inferred |
| `clArenaMessage::m_ucUnknown4` | `m_ucType` | inferred |
| `clArenaMessage::m_ucUnknown5` | `m_ucReceiver` | inferred |
| `clArenaMessage::m_bUnknownC` | `m_bArenaId` | inferred |
| `clGroupEnd::m_iUnknown4` | `m_iError` | inferred |
| `clGroupEnd::m_bUnknown8` | `m_bDeleted` | inferred |

## `NET`: data base, ping, settings and shared memory of the library

| Old name | New name | Source |
|---|---|---|
| `CUnknown005619D0` | `clDBConnection` | inferred |
| `CUnknown00562C40` | `clDBResult` | inferred |
| `CUnknown00562F80` | `clDBQuery` | inferred |
| `CUnknown00563BA0` | `clSetInfoQuery` | inferred |
| `CUnknown00563D40` | `clGetInfoQuery` | inferred |
| `CUnknown00560D60` | `clPlayerFields` | inferred |
| `DAT_005BE62C` | `gs_bConnectAtOnce` | inferred |
| `CUnknown00565ED0` | `clPingThread` | inferred |
| `CUnknown005663E0` | `clPingServer` | inferred |
| `CUnknown00566430` | `clPingList` | inferred |
| `CUnknown004A9D40` | `clArenaPingList` | inferred |
| `CUnknown004AE770` | `clShare` | inferred |
| `CUnknown00000508` | `tdstShareMessage` | inferred |
| `CUnknown006276E4` | `tdstShareMemory` | inferred |
| `g_p_stUnknown006276E4` | `gs_p_stMemory` | inferred |
| `g_poUnknown006276E0` | `gs_poShare` | inferred |
| `DAT_006276D0` | `gs_iNbPlayerResults` | inferred |
| `FUN_00561B10` | `fn_bOpen` | inferred |
| `FUN_00561CD0` | `fn_iSend` | inferred |
| `FUN_00561E40` | `fn_iNewId` | inferred |
| `FUN_00561E80` | `fn_bReceive` | inferred |
| `FUN_00562070` | `fn_bGetAnswer` | inferred |
| `FUN_005620E0` | `fn_vDeleteOldAnswers` | inferred |
| `FUN_005622C0` | `fn_bUpdate` | inferred |
| `FUN_00562420` | `fn_ucGetState` | inferred |
| `FUN_00562430` | `fn_vSetState` | inferred |
| `FUN_00562440` | `fn_bReceive` | inferred |
| `FUN_00562450` | `fn_bAdd` | inferred |
| `FUN_005624C0` | `fn_iSend` | inferred |
| `FUN_005624F0` | `fn_bGetAnswer` | inferred |
| `FUN_00562510` | `fn_poFindFirst` | inferred |
| `FUN_00562590` | `fn_poFindNext` | inferred |
| `FUN_005625B0` | `fn_bCheck` | inferred |
| `FUN_00562620` | `fn_poConnect` | inferred |
| `FUN_00562730` | `fn_bClose` | inferred |
| `FUN_00562820` | `fn_vDeleteOldAnswers` | inferred |
| `FUN_00562D60` | `fn_poGetRow` | inferred |
| `FUN_00562D70` | `fn_iRead` | inferred |
| `FUN_00562FD0` | `fn_iAddText` | inferred |
| `FUN_005631B0` | `fn_poGetData` | inferred |
| `FUN_00563270` | `fn_vTrace` | inferred |
| `FUN_00563F80` | `fn_iUpdate` | inferred |
| `FUN_00564380` | `fn_vSet` | inferred |
| `FUN_005643D0` | `fn_vSetCut` | inferred |
| `FUN_00564560` | `fn_vAdd` | inferred |
| `FUN_005646D0` | `fn_vReadRow` | inferred |
| `FUN_005648D0` | `fn_p_cGetData` | inferred |
| `FUN_00564950` | `fn_bSetData` | inferred |
| `FUN_00564990` | `fn_p_cReadBytes` | inferred |
| `FUN_00560E30` | `fn_vAdd` | inferred |
| `FUN_00560E70` | `fn_poNewSetQuery` | inferred |
| `FUN_00560EF0` | `fn_poNewGetQuery` | inferred |
| `FUN_00565D80` | `fn_iPing` | inferred |
| `FUN_00565F50` | `fn_bStart` | inferred |
| `FUN_00565FB0` | `fn_bRelease` | inferred |
| `FUN_00565FF0` | `fn_bInit` | inferred |
| `FUN_00566050` | `fn_bFindAddress` | inferred |
| `FUN_00566090` | `fn_bEnd` | inferred |
| `FUN_005660D0` | `fn_bStop` | inferred |
| `FUN_00566D20` | `fn_iPingThread` | inferred |
| `FUN_005663E0` | `fn_bPing` | inferred |
| `FUN_00566720` | `fn_bAdd` | inferred |
| `FUN_00566950` | `fn_vDeleteAll` | inferred |
| `FUN_00566A30` | `fn_vPingAll` | inferred |
| `FUN_00566A70` | `fn_vClear` | inferred |
| `FUN_00566A80` | `fn_vRemoveId` | inferred |
| `FUN_00566AE0` | `fn_vRemove` | inferred |
| `FUN_00566BF0` | `fn_bPingId` | inferred |
| `FUN_00566C30` | `fn_bPing` | inferred |
| `FUN_004AE8A0` | `fn_iAddMessage` | inferred |
| `FUN_004AE9B0` | `fn_iGetMessage` | inferred |
| `FUN_004AEB50` | `fn_iOpen` | inferred |
| `FUN_004AEBF0` | `fn_iClose` | inferred |
| `FUN_004AEC30` | `fn_iRead` | inferred |
| `FUN_004AED90` | `fn_iWrite` | inferred |
| `FUN_004AEE30` | `fn_iRemoveMessages` | inferred |
| `FUN_004AE520` | `NET_fn_iShareInit` | inferred |
| `FUN_004AE5B0` | `NET_fn_iShareGetGame` | inferred |
| `FUN_004AE720` | `NET_fn_iShareGameEnded` | inferred |
| `FUN_00572F60` | `fn_vGetText` | inferred |
| `FUN_00573040` | `fn_iGetInt` | inferred |
| `FUN_00573110` | `fn_vSetText` | inferred |
| `FUN_005735E0` | `fn_vGetText` | inferred |
| `FUN_005736E0` | `fn_iGetInt` | inferred |
| `FUN_005737B0` | `fn_vSetText` | inferred |
| `FUN_005739A0` | `fn_bReadSection` | inferred |
| `FUN_00573A60` | `fn_bReadElement` | inferred |
| `clDBInfo::m_a33_cUnknown24` | `m_a33_cUser` | inferred |
| `clDBConnection::m_a33_cUnknown144` | `m_a33_cUser` | inferred |
| `clDBResult::m_iUnknown4` | `m_iValue0` | inferred |
| `clDBResult::m_uiUnknown8` | `m_uiNbRows` | inferred |
| `clDBResult::m_iUnknownC` | `m_iValue2` | inferred |
| `clDBResult::m_iUnknown10` | `m_iValue3` | inferred |
| `clDBResult::m_iUnknown14` | `m_iValue4` | inferred |
| `clDBResult::m_poUnknown18` | `m_poColumns` | inferred |
| `clDBResult::m_poUnknown1C` | `m_poRows` | inferred |
| `clDBQuery::m_iUnknown8` | `m_iValue1` | inferred |
| `clAsyncDBQuery::m_iUnknown10` | `m_iQuery` | inferred |
| `clAsyncDBQuery::m_iUnknown24` | `m_iValue24` | inferred |
| `clPingServer::m_iUnknown20` | `m_iValue20` | inferred |
| `clPingList::m_oUnknown10` | `m_oNames` | inferred |
| `clShare::m_iUnknown98` | `m_iWindow` | inferred |
| `tdstShareMessage::iUnknown100` | `iWindow` | inferred |
| `clPlayerResult::m_iUnknown4` | `m_iId` | inferred |
| `clPlayerResult::m_poUnknown1C` | `m_poData` | inferred |
| `clGameResult::m_iUnknown4` | `m_iId` | inferred |
| `clGameResult::m_poUnknown1C` | `m_poData` | inferred |

## `AI`: shooter camera, link between two actors, the rest

| Old name | New name | Source |
|---|---|---|
| `FUN_004F9760` | `fn_GetPositionOnViewport` | inferred |
| `FUN_004F9A60` | `fn_ForceRefAxis` | inferred |
| `FUN_004F9AD0` | `fn_ResetBooleans` | inferred |
| `FUN_004F9B30` | `fn_ForcePosition` | inferred |
| `FUN_004F9BA0` | `fn_IsInComport` | inferred |
| `FUN_004F9BD0` | `fn_ChangeTarget` | inferred |
| `FUN_004FA4E0` | `fn_BackMode_UpdateTheta` | inferred |
| `FUN_004FA6A0` | `fn_BackMode_UpdateAlpha` | inferred |
| `FUN_004FA760` | `fn_FastAlign` | inferred |
| `FUN_004FA950` | `fn_BackMode_CheckCollision` | inferred |
| `FUN_004FB010` | `fn_LimitDistanceByTheta` | inferred |
| `FUN_004FB0A0` | `fn_BackMode_UpdateViewFinder` | inferred |
| `FUN_004FB390` | `fn_BackMode_UpdateViewFinder_Mouse` | inferred |
| `FUN_004FB9B0` | `fn_BackMode_RaiseShiftPos` | inferred |
| `FUN_004FBA20` | `fn_GetTheoreticalPosition_UsingTarget` | inferred |
| `FUN_004FC040` | `fn_GetTheoreticalPosition_UsingRefAxis` | inferred |
| `FUN_004FC160` | `fn_GetDistanceFromTheta` | inferred |
| `FUN_004FCB50` | `fn_MarioMode_ComputeSpeeds` | inferred |
| `FUN_0051AA50` | `fn_MarioMode_ShiftTarget` | inferred |
| `FUN_004FCE70` | `fn_MarioMode_UpdateTheta` | inferred |
| `FUN_004FCFB0` | `fn_MarioMode_UpdateRefAxis` | inferred |
| `FUN_004FD1A0` | `fn_MarioMode_CheckCollision` | inferred |
| `FUN_004FDD10` | `fn_MarioMode_UpdateAlignment` | inferred |
| `FUN_004FDEF0` | `fn_MarioMode_ComputeCurrentTheta` | inferred |
| `FUN_004FE0B0` | `fn_MarioMode_ApplyParameters` | inferred |
| `FUN_004FE1E0` | `fn_MarioMode_UpdateViewFinder` | inferred |
| `DAT_0065C48C` | `gs_lFastCamera` | inferred |
| `DAT_005EC738` | `gs_xAlignDelay` | inferred |
| `FUN_00516DC0` | `fn_p_SetFastCamera` | inferred |
| `vUnknown1A8` | `vOldCameraSighting` | inferred |
| `lUnknown278` | `lInputState` | inferred |
| `FUN_004F5710` | `fn_ChangeLinkState` | inferred |
| `FUN_004F57B0` | `fn_GetLinkLength` | inferred |
| `FUN_004F5860` | `fn_CheckStraightLink` | inferred |
| `FUN_004F67B0` | `fn_CheckNewCutPoints` | by analogy |
| `FUN_004F67F0` | `fn_CheckDeletedCutPoints` | by analogy |
| `FUN_004F7520` | `fn_SaveCutPointPositions` | inferred |
| `FUN_004F7B60` | `fn_MoveGhostLink` | inferred |
| `FUN_004F8230` | `fn_IsCircularLink` | inferred |
| `FUN_004F8270` | `fn_DisplaySegment` | inferred |
| `FUN_004dc6e0` | `fn_xGetDistanceActMin` | by analogy |
| `FUN_004dc6f0` | `fn_xGetDistanceActMax` | by analogy |
| `FUN_004dd420` | `fn_lIsCharacterMaskedForResearch` | by analogy |
| `FUN_004E0960` | `fn_p_stPS2Function` | by analogy |
| `FUN_004e3a60` | `fn_p_stReturnOne` | inferred |
| `FUN_004d5a70` | `fn_p_stVisualMaterialProcedure` | by analogy |
| `FUN_004d6a10` | `fn_p_stSetCheatCode` | inferred |
| `FUN_004d9a70` | `WPG_fn_hBuildOrderedCircularPath` | program's texts |
| `FUN_004E8510` | `fn_vInitDistanceWaypoint` | inferred |
| `FUN_004EBA60` | `fn_ucSetDsgVarSOLinks` | by analogy |
| `FUN_00504160` | `fn_p_stIsWidescreen` | script commands |
| `DAT_006286B8` | `g_hMagicBoxPerso` | inferred |
| `DAT_006286E0` | `gs_uMenuEvent` | inferred |
| `DAT_006286E4` | `gs_uSavedTheme` | inferred |
| `DAT_006286E8` | `gs_lThemeSaved` | inferred |
| `FUN_00441660` | `SAV2_fn_bReadHeader` | inferred |
| `FUN_00519f40` | `LUM_GetNumberOfActiveLums` | by analogy |
| `FUN_0053F420` | `TXT_PauseIWantToDrawThisStringNumber` | inferred |
| `FUN_00415740` | `GLI_fn_vDoNotLoadMaterialTextures` | script commands |

## `GLI`: objects, sprites, lights, materials and the lists of what is drawn

| Old name | New name | Source |
|---|---|---|
| `FUN_004106A0` | `GLI_fn_ulGetNumberOfVerticesOfElement` | inferred |
| `FUN_00410840` | `GLI_fn_lOneElementHasOwnColors` | inferred |
| `FUN_00410960` | `GLI_fn_lObjectHasOnlyTriangles` | inferred |
| `FUN_004109A0` | `GLI_fn_lCreateSharedBuffers` | inferred |
| `FUN_00410F50` | `GLI_fn_lFillSharedBuffersOfElement` | inferred |
| `FUN_00411FD0` | `GLI_fn_lFillSharedBuffersOfObject` | inferred |
| `FUN_00412020` | `GLI_fn_lCreateBuffersOfElement` | inferred |
| `FUN_00412AC0` | `GLI_fn_lCreateBuffersOfObject` | inferred |
| `FUN_00412B30` | `GLI_fn_vFreeBuffersOfElement` | inferred |
| `FUN_00412C10` | `GLI_fn_vFreeBuffersOfObject` | inferred |
| `FUN_00412E10` | `GLI_fn_vUpdateBuffersOfElement` | inferred |
| `FUN_00413000` | `GLI_fn_vUpdateBuffersOfObject` | inferred |
| `FUN_00412900` | `GLI_fn_lCreateShadowBuffersOfElement` | inferred |
| `FUN_004128C0` | `GLI_fn_lCreateShadowBuffersOfObject` | inferred |
| `FUN_00414C50` | `GLI_fn_lCreateShadowBuffers` | inferred |
| `FUN_00412850` | `GLI_fn_lFreeShadowBuffersOfElement` | inferred |
| `FUN_00412810` | `GLI_fn_lFreeShadowBuffersOfObject` | inferred |
| `FUN_00414C60` | `GLI_fn_lFreeShadowBuffers` | inferred |
| `FUN_00412C40` | `GLI_fn_vFillShadowBuffersOfElement` | inferred |
| `FUN_00412FD0` | `GLI_fn_vFillShadowBuffersOfObject` | inferred |
| `FUN_00412F50` | `GLI_fn_vResetColorsOfElement` | inferred |
| `FUN_00414C70` | `GLI_fn_vResetCurrentElement` | inferred |
| `FUN_004083F0` | `SHW_fn_vFreeShadowBuffers` | inferred |
| `FUN_00413040` | `GLI_fn_lSetViewMatrix` | inferred |
| `FUN_004131A0` | `GLI_fn_lSetProjectionMatrix` | inferred |
| `FUN_00413240` | `GLI_fn_vSetLightMapUForNextObjectToDraw` | inferred |
| `FUN_00413260` | `GLI_fn_vSendElementToViewport` | inferred |
| `FUN_00413280` | `GLI_fn_vSendElement` | inferred |
| `FUN_00413380` | `GLI_xSendObjectElement` | Rayman 2 |
| `FUN_00413AB0` | `GLI_fn_vDrawIndexedTriangles` | inferred |
| `FUN_00413910` | `GLI_fn_vDrawIndexedSprites` | inferred |
| `FUN_004141A0` | `GLI_xClearViewingList` | Rayman 2 |
| `FUN_00414200` | `GLI_fn_vAddElementToViewingList` | inferred |
| `FUN_00414440` | `GLI_fn_vAddMatrixToViewingList` | inferred |
| `FUN_00414520` | `GLI_fn_vBeginDrawState` | inferred |
| `FUN_00414630` | `GLI_fn_vAddLightToDrawState` | inferred |
| `FUN_00414660` | `GLI_fn_vSetAmbientColorOfDrawState` | inferred |
| `FUN_00414680` | `GLI_fn_vApplyDrawState` | inferred |
| `FUN_00414B70` | `GLI_fn_vKeepDrawState` | inferred |
| `FUN_00414BB0` | `GLI_fn_vResetDrawStates` | inferred |
| `FUN_004170A0` | `GLI_fn_vSelectLightsForObject` | inferred |
| `FUN_00417300` | `GLI_fn_lIsObjectIntersectWithLight` | by analogy |
| `FUN_004173C0` | `GLI_vSendObjectToAmbientLight` | Rayman 2 |
| `FUN_004176E0` | `GLI_fn_vAddIndividualLighting` | inferred |
| `FUN_004159E0` | `GLI_fn_vSetGlobalAlpha` | inferred |
| `FUN_00415A60` | `GLI_fn_xGetGlobalAlpha` | inferred |
| `FUN_00415A70` | `GLI_fn_vDoMaterialSelectionForSorting` | inferred |
| `FUN_00415B20` | `GLI_vDoMaterialSelection` | Rayman 2 |
| `FUN_00416990` | `GLI_fn_vSetDrawWithEdges` | inferred |
| `FUN_004169B0` | `GLI_fn_vComputeEdgesOfObject` | inferred |
| `FUN_00417460` | `GLI_fn_vComputeEdgesOfElement` | inferred |
| `FUN_004175A0` | `GLI_fn_xAddEdge` | inferred |
| `FUN_00417650` | `GLI_fn_vCreateFadeMaterial` | inferred |
| `FUN_00417A50` | `GLI_fn_vReserveSpriteVertices` | inferred |
| `FUN_00417B50` | `GLI_fn_vClearWorldQuads` | inferred |
| `FUN_00417B60` | `GLI_fn_vInitSpriteVertices` | inferred |
| `FUN_00417C70` | `GLI_fn_vDrawWorldQuad` | inferred |
| `FUN_00417D70` | `GLI_vDrawIndexedSprite` | Rayman 2 |
| `FUN_00418240` | `GLI_fn_vDrawWorldTriangle` | inferred |
| `FUN_00418820` | `GLI_fn_vSendWorldSprite` | inferred |
| `FUN_00418C90` | `GLI_fn_vSendPlanarSprite` | inferred |
| `FUN_00419210` | `GLI_fn_vSendOrthoPlanarSprite` | inferred |
| `FUN_00419670` | `GLI_fn_vSendWorldQuad` | inferred |
| `FUN_00419D30` | `GLI_fn_vDrawTwoWorldTriangles` | inferred |
| `FUN_0041AA40` | `GLI_fn_vDrawSegment` | inferred |
| `FUN_0041C280` | `GLI_fn_vDrawColoredRectangle` | inferred |
| `FUN_0041C6B0` | `GLI_fn_vDrawSkyQuad` | inferred |
| `FUN_0041D400` | `GLI_vDoOpaqueTextureSelection` | Rayman 2 |
| `FUN_0041E8E0` | `GLI_vDoTransparentTextureSelection` | Rayman 2 |
| `FUN_0041F900` | `GLI_fn_vDoSpriteTextureSelection` | by analogy |
| `FUN_0041E880` | `GLI_fn_vSetZWriteByDrawMask` | inferred |
| `FUN_004205E0` | `GLI_fn_vChooseLayerMode` | inferred |
| `FUN_004206E0` | `GLI_fn_vSetLayersBlendedByAlpha` | inferred |
| `FUN_00420ED0` | `GLI_fn_vSetLayersAdded` | inferred |
| `FUN_004216C0` | `GLI_fn_vSetLayersModulated` | inferred |
| `FUN_00421EA0` | `GLI_fn_vSetLayerDoubled` | inferred |
| `FUN_004223A0` | `GLI_fn_vDoLayersTextureSelection` | by analogy |
| `FUN_004226A0` | `GLI_fn_vDoLayersMaterialSelection` | by analogy |
| `FUN_00422960` | `GLI_fn_lBeginNextPass` | inferred |
| `FUN_0050F7E0` | `GLI_fn_vAddObjectsOfSuperObject` | inferred |
| `FUN_0050F750` | `GLI_fn_vAddObjectsOfFamily` | inferred |
| `FUN_0050F710` | `GLI_fn_vAddObject` | inferred |
| `FUN_0042BAC0` | `GLI_fn_vCreateBuffersOfSectors` | inferred |
| `FUN_0042B910` | `GLI_fn_vCreateBuffersOfFamilies` | inferred |
| `FUN_0040E460` | `GLI_fn_vCreateBuffersOfGeometricObjects` | inferred |
| `FUN_0040E4A0` | `GLI_fn_vFreeBuffersOfGeometricObjects` | inferred |
| `FUN_0041D0D0` | `GLI_vSetFogParams` | Rayman 2 |
| `FUN_0041D380` | `GLI_fn_vRefreshFogParams` | inferred |
| `FUN_0041D3F0` | `GLI_fn_lBeginWrite` | inferred |
| `FUN_0041D3C0` | `GLI_fn_vEnableZWrite` | inferred |
| `FUN_004158A0` | `GLI_fn_vFindOpaqueElements` | inferred |
| `FUN_004150F0` | `GLI_fn_vSetMaterialFlag2` | mechanical |
| `FUN_00415110` | `GLI_fn_ulGetMaterialFlags` | mechanical |
| `FUN_00415150` | `GLI_xRefreshAnimatedTexture` | Rayman 2 |
| `FUN_00415490` | `GLI_Material_fn_p_stGetTexture` | mechanical |
| `FUN_00415550` | `GLI_Material_fn_ulGetTextureOp` | by analogy |
| `FUN_00415570` | `GLI_fn_vInitTextureSpeeds` | inferred |
| `GLI_fn_vTransformVertexUnknownInlined` | `GLI_fn_vTransformSpriteVertex` | inferred |
| `DAT_008473A0` | `GLI_g_stRenderStates` | inferred |
| `DAT_008473E0` | `GLI_g_stDeviceMaterial` | inferred |
| `DAT_00847440` | `GLI_g_a2_stTextureStage` | inferred |
| `DAT_008473D0` | `GLI_g_p_stCurrentLayer` | inferred |
| `DAT_008475A8` | `GLI_g_a_stSpriteVertex` | inferred |
| `DAT_008475AC` | `GLI_g_ulNbSpriteVertices` | inferred |
| `DAT_00611244` | `GLI_g_ulFirstSpriteVertexToDraw` | inferred |
| `DAT_0061123C` | `GLI_g_hMaterialOfSpriteVertices` | inferred |
| `DAT_00611240` | `GLI_g_p_stTextureOfSpriteVertices` | inferred |
| `DAT_0084B658` | `GLI_g_ucColorsOfVertices` | inferred |
| `DAT_008475A0` | `GLI_g_a_stScreenVertex` | inferred |
| `DAT_008475A4` | `GLI_g_ulNbScreenVertices` | inferred |
| `DAT_0084B5A0` | `GLI_g_stInverseCameraMatrix` | inferred |
| `DAT_005AE798` | `GLI_g_stIdentityMatrix` | inferred |
| `DAT_005AE820` | `GLI_g_stTextureMatrix` | inferred |
| `DAT_0061125C` | `GLI_g_lTextureTransformIsReset` | inferred |
| `DAT_00611266` | `GLI_g_ucDepthTestIsEqual` | inferred |
| `DAT_005C02BC` | `GLI_g_xColorsAdded` | inferred |
| `DAT_008483A4` | `GLI_g_d_stRLIForNextObjectToDraw` | by analogy |
| `DAT_007D1168` | `HIE_g_p_stCurrentIPO` | inferred |
| `DAT_005C0248` | `HIE_g_lCurrentDisplayPriority` | inferred |
| `DAT_00845220` | `GLI_g_p_stCurrentViewport` | inferred |
| `DAT_00847AB4` | `GLI_g_hFadeMaterial` | inferred |
| `DAT_005C02F4` | `GLI_g_ucDrawWithEdges` | inferred |
| `GLI_g_ulUnknown5AE7F0` | `GLI_g_ulEdgesColor` | inferred |
| `GLI_g_xUnknown5AE7F4` | `GLI_g_xEdgesWidth` | inferred |
| `DAT_00602238` | `GLI_g_a_stWorldQuad` | inferred |
| `GLI_g_lUnknown611254` | `GLI_g_lNbWorldQuads` | inferred |
| `DAT_0084B5F4` | `GLI_g_ulSharedVertexFormat` | inferred |
| `DAT_0084B5F8` | `GLI_g_lSharedColorsAreApart` | inferred |
| `DAT_0084B5FC` | `GLI_g_lSharedNbLayers` | inferred |
| `DAT_0084B600` | `GLI_g_lSharedNbUVSets` | inferred |
| `DAT_0084B608` | `GLI_g_a2_ulSharedNbVertices` | inferred |
| `DAT_0084B610` | `GLI_g_ulSharedCurrentVertex` | inferred |
| `DAT_0084B614` | `GLI_g_lSharedCurrentColor` | inferred |
| `DAT_0084B618` | `GLI_g_lSharedCurrentFloat` | inferred |
| `DAT_0084B61C` | `GLI_g_lSharedFloatsPerVertex` | inferred |
| `DAT_0084B620` | `GLI_g_a5_a2_d_ulSharedColors` | inferred |
| `DAT_0084B648` | `GLI_g_a2_d_xSharedVertices` | inferred |
| `DAT_005C02C4` | `GLI_g_cCurrentSharedBuffer` | inferred |
| `DAT_00879BF4` | `GLI_g_ucBuffersOfFamilies` | inferred |
| `DAT_0087AC00` | `GLI_g_a_hObjectsInList` | inferred |
| `DAT_0087A400` | `GLI_g_a_hRadiositiesInList` | inferred |
| `GLI_g_d_vUnknown61529C` | `GLI_g_d_hGeometricObjects` | inferred |
| `GLI_g_d_vUnknown6152A4` | `GLI_g_d_hRadiositiesOfGeometricObjects` | inferred |
| `GLI_g_ulNbUnknown6152A0` | `GLI_g_ulNbGeometricObjects` | inferred |
| `GLI_g_stUnknown00847880` | `GLI_g_stIndividualParallelLight` | inferred |
| `GLI_g_stUnknown008479A0` | `GLI_g_stIndividualAmbientLight` | inferred |
| `GLI_g_ulUnknown611258` | `GLI_g_ulFogColor` | by analogy |
| `GLI_g_bUnknown6152EC` | `GLI_g_bTextGradient` | inferred |
| `GLI_g_a3_ucUnknown80F4B0` | `GLI_g_a3_ucTextGradientColor` | inferred |
| `GLI_g_a512_fUnknown84B720` | `GLI_g_a512_fLightMapTable` | inferred |
| `DAT_005C02E4` | `GLI_g_ulNbTexturesNotToLoad` | inferred |
| `DAT_008483C0` | `GLI_g_a50_a255_szTextureNotToLoad` | inferred |
| `pvUnknown_5A588` | `d_xLightMapU` | inferred |
| `pvUnknown_5A58C` | `p_stLightMapTexture` | inferred |
| `pvUnknown_5A590` | `lLightMapPassIsDone` | inferred |
| `pvUnknown_5A664` | `p_TheZListe` | Rayman 2 |
| `a4_a4_fUnknown_5A668` | `a4_a4_fWorldMatrix` | inferred |
| `wUnknown_5A6D0` | `wCurrentElement` | inferred |
| `ulUnknown2C` | `p_vBuffers` | inferred |
| `ucUnknown31` | `ucIsOpaque` | inferred |
| `xUnknown32` | `xNbOptimizedVertices` | inferred |
| `a2_d_xUnknown34` | `a2_d_xOptimizedVertexIndex` | inferred |
| `a2_d_xUnknown40` | `a2_d_xOptimizedFaceIndex` | inferred |
| `ulUnknown48` | `ulLayerMode` | inferred |
| `ucUnknown3E` | `ucDrawnWithEdges` | inferred |
| `ulUnknown00` | `ulCoefChangeCounter` | by analogy |
| `ulUnknown04` | `ulLightMapUVSet` | inferred |
| `ulUnknown34` | `ulFlags` | inferred |

## `GLI`: device, textures, particles

| Old name | New name | Source |
|---|---|---|
| `FUN_0040D980` | `GLD_fn_vSetViewport` | inferred |
| `FUN_0040DB90` | `GLI_fn_vInitLightMapTable` | inferred |
| `FUN_0040DCC0` | `GLI_fn_vInitDrawing` | inferred |
| `FUN_0040DDB0` | `GLI_fn_vInitDevice` | inferred |
| `FUN_0040E240` | `GLI_fn_vCloseDevice` | inferred |
| `FUN_0040E320` | `GLI_DRV_vClearDevice` | Rayman 2 |
| `FUN_0040E390` | `GLI_DRV_vClearZBufferRegion` | Rayman 2 |
| `FUN_0040E3A0` | `GLI_DRV_vFlipDevice` | Rayman 2 |
| `FUN_0040E540` | `GLI_fn_vParseDisplayModeIni` | by analogy |
| `FUN_0040E6A0` | `GLI_fn_vSetTrilinear` | inferred |
| `FUN_0040E6F0` | `GLI_fn_bGetPictureOfScreen` | inferred |
| `FUN_0040E890` | `GLI_fn_vDisableMipMapping` | inferred |
| `FUN_0040E8B0` | `GLI_fn_vEnableMipMapping` | inferred |
| `FUN_0040EBE0` | `GLI_fn_p_stCreateRenderingTexture` | inferred |
| `FUN_0040EC30` | `GLI_fn_vFreeRenderingTexture` | inferred |
| `FUN_0040EC40` | `GLI_fn_lReadTextureFile` | inferred |
| `FUN_0040EF40` | `GLI_fn_lLoadTextureInBuffer` | inferred |
| `FUN_0040F1F0` | `GLI_fn_vTextureError` | inferred |
| `FUN_0040F250` | `GLI_DRV_vDownLoadTextures` | Rayman 2 |
| `FUN_0040F560` | `GLI_DRV_vUnLoadTextures` | Rayman 2 |
| `FUN_0040F7E0` | `GLI_fn_vInitInstantFadeOut` | by analogy |
| `FUN_0040F800` | `GLI_fn_vDoInstantFadeOut` | by analogy |
| `FUN_0040F930` | `GLI_fn_vDoCompleteFadeIn` | by analogy |
| `FUN_0040FAA0` | `GLI_fn_vDoInstantFadeIn` | by analogy |
| `FUN_004154D0` | `GLI_fn_lIsAnimatedParticleMaterial` | inferred |
| `FUN_00415500` | `GLI_fn_lIsOrientedParticleMaterial` | inferred |
| `FUN_00415530` | `GLI_fn_lIsParticleMaterial` | inferred |
| `FUN_00416870` | `GLI_fn_vSendVisualSetWithoutCameraMatrix` | inferred |
| `FUN_00423F90` | `GLI_fn_ucCreateSurfaceForBlit` | by analogy |
| `FUN_00424080` | `GLI_fn_p_ucLockSurfaceForBlit` | by analogy |
| `FUN_004240B0` | `GLI_fn_vUnlockSurfaceForBlit` | by analogy |
| `FUN_004240D0` | `GLI_fn_vGetPixelFormatOfSurface` | inferred |
| `FUN_00424230` | `GLI_fn_vCreateBlitTexture` | program's texts |
| `FUN_004243A0` | `GLI_fn_vReleaseBlitTexture` | program's texts |
| `FUN_004243D0` | `GLI_fn_vGetBlitTexture` | program's texts |
| `FUN_004245A0` | `GLI_fn_vDrawBlitTexture` | program's texts |
| `FUN_00424670` | `GLI_fn_vBeginRenderingToTexture` | program's texts |
| `FUN_00424860` | `GLI_fn_vEndRenderingToTexture` | program's texts |
| `FUN_004248A0` | `GLI_fn_p_stGetRenderingTexture` | program's texts |
| `FUN_004248B0` | `GLI_fn_vReleaseRenderingTexture` | program's texts |
| `FUN_00424AA0` | `GLI_fn_vConvert24bTo32b` | by analogy |
| `FUN_00424B50` | `GLI_fn_bSnapShotOfViewport` | inferred |
| `FUN_00424CC0` | `TEX_vSetTextureLoadPriority` | inferred |
| `FUN_00424CD0` | `TEX_vSetTextureIsLightMap` | inferred |
| `FUN_00424CE0` | `GLI_fn_szGetTexturesPath` | inferred |
| `FUN_00424DD0` | `GLI_fn_vProjectPoints` | inferred |
| `FUN_00424ED0` | `GLI_fn_vTransformPoints` | inferred |
| `FUN_00425010` | `GLI_fn_vBeginParticleQuads` | inferred |
| `FUN_00425160` | `GLI_fn_vAddParticleQuad` | inferred |
| `FUN_004254B0` | `GLI_fn_vFlushQuads` | inferred |
| `FUN_00425540` | `GLI_fn_vDisplayParticles` | inferred |
| `FUN_004255E0` | `GLI_fn_vSetQuadAxisAlongMatrix` | inferred |
| `FUN_00425730` | `GLI_fn_vSetQuadCamera` | inferred |
| `FUN_00425750` | `GLI_fn_vDisplayAnimatedParticles` | inferred |
| `FUN_00425C30` | `GLI_fn_vDisplayOrientedParticles` | inferred |
| `FUN_00426090` | `GLI_fn_vDisplayAnimatedOrientedParticles` | inferred |
| `FUN_00426620` | `GLI_fn_xGetDistanceToCamera` | inferred |
| `FUN_004266C0` | `GLI_fn_vDrawParticlesOfElement` | inferred |
| `FUN_004276E0` | `GLI_fn_vSetQuadAxisAlongVector` | inferred |
| `FUN_00429680` | `GLI_fn_vResetAGOLights` | by analogy |
| `FUN_00429700` | `GLI_fn_vAddAGOLightsToElement` | by analogy |
| `FUN_00429B90` | `GLI_fn_vInitNoise` | inferred |
| `FUN_00429BE0` | `GLI_fn_lGetNoiseIndex` | inferred |
| `FUN_00429C10` | `GLI_fn_ucIsBetween` | inferred |
| `FUN_00429C70` | `GLI_fn_xAbs` | mechanical |
| `FUN_00429C90` | `GLI_fn_lIsSamePoint` | inferred |
| `FUN_00429D00` | `GLI_fn_vMarkDoubleParticles` | inferred |
| `FUN_00429D60` | `GLI_fn_ulFillTriangleWithParticles` | inferred |
| `FUN_0042A1C0` | `GLI_fn_vCutSegment` | inferred |
| `FUN_0042A2D0` | `GLI_fn_vCutEdge` | inferred |
| `fn_xUnknownInlinedFirst` | `fn_xGetFirstStep` | inferred |
| `fn_xUnknownInlinedLast` | `fn_xGetLastStep` | inferred |
| `DAT_005AE62C` | `GLI_g_lFirstInit` | inferred |
| `DAT_005AE6B8` | `GLI_g_ucFirstFlip` | inferred |
| `DAT_005C02AC` | `GLI_g_ulTimeOfLastFlip` | inferred |
| `DAT_005C02B0` | `GLI_g_ulTimeOfFlip` | inferred |
| `DAT_005C02B4` | `GLI_g_ucHasWaitedForFlip` | inferred |
| `DAT_0084B680` | `GLI_g_stRequestedDisplayMode` | by analogy |
| `DAT_0084B690` | `GLI_g_stDisplayMode` | by analogy |
| `DAT_0084B6A6` | `GLI_g_ucTrilinear` | inferred |
| `GLI_g_xUnknown84B6C0` | `GLI_g_xDisplayModeRatio` | inferred |
| `DAT_00611268` | `GLI_g_p_stBlitTexture` | program's texts |
| `DAT_0061126C` | `GLI_g_hBlitMaterial` | program's texts |
| `DAT_00611270` | `GLI_g_p_stRenderingTexture` | program's texts |
| `DAT_006152D4` | `GLI_g_a500_stQuadVertex` | inferred |
| `DAT_006152DC` | `GLI_g_hQuadMaterial` | inferred |
| `DAT_005AF0EC` | `GLI_g_lMaxNbParticles` | inferred |
| `DAT_006152C8` | `GLI_g_ulNbParticlesToDisplay` | inferred |
| `DAT_006152B8` | `GLI_g_ulNbParticleTextures` | inferred |
| `DAT_006152BC` | `GLI_g_ulCurrentParticleTexture` | inferred |
| `DAT_006152CC` | `GLI_g_lNbParticlesOfElement` | inferred |
| `DAT_006152E0` | `GLI_g_ulTotalNbParticles` | inferred |
| `DAT_006152D0` | `GLI_g_lParticlesAreAnimated` | inferred |
| `DAT_005AF0F0` | `GLI_g_lParticlesAreOriented` | inferred |
| `DAT_008451F0` | `GLI_g_p_stNextQuad` | inferred |
| `DAT_008451F4` | `GLI_g_p_stNextQuadColor` | inferred |
| `DAT_008451F8` | `GLI_g_ulNbQuadVertices` | inferred |
| `DAT_00845200` | `GLI_g_stQuadAxisY` | inferred |
| `DAT_00845210` | `GLI_g_stQuadAxisX` | inferred |
| `DAT_0084521C` | `GLI_g_p_stQuadCamera` | inferred |
| `DAT_006152F0` | `GLI_g_d_xNoise` | inferred |
| `DAT_006152F4` | `GLI_g_xNoiseAmplitude` | inferred |
| `DAT_00845040` | `GLI_g_a12_stAGOLight` | by analogy |
| `DAT_0080F4D0` | `GLI_g_stAGOLightsISI` | by analogy |
| `DAT_0080F4C0` | `GLI_g_stAGOLightsISILOD` | by analogy |
| `DAT_0083B400` | `GLI_g_a5000_stAGOLightsRLI` | by analogy |
| `DAT_00827B80` | `GLI_g_a5000_stAGOLightsSum` | by analogy |
| `DAT_0080F4E0` | `GLI_g_a5000_stAGOLightsColor` | by analogy |
| `DAT_00822D60` | `GLI_g_a5000_xAGOLightsLightMapU` | by analogy |
| `DAT_0080F4A0` | `GLI_g_stCameraAxisX` | inferred |
| `DAT_0080F490` | `GLI_g_stCameraAxisY` | inferred |
| `g_szUnknown00847240` | `GLI_g_szTexturesPath` | inferred |

## `FIL`: pictures and files in memory

| Old name | New name | Source |
|---|---|---|
| `FUN_0044AB00` | `FIL_vFillCacheFromFile` | Rayman 2 |
| `FUN_0044AD20` | `FIL_fn_ulGetNumberOfPixels` | inferred |
| `FUN_0044AD70` | `FIL_fn_vFreePicture` | inferred |
| `FUN_0044ADA0` | `FIL_fn_vInvertPicture` | by analogy |
| `FUN_0044AF00` | `FIL_fn_vSwapRedAndBlue` | inferred |
| `FUN_0044AF50` | `FIL_fn_vAddColor` | inferred |
| `FUN_0044AFC0` | `FIL_fn_vDivideColor` | inferred |
| `FUN_0044B080` | `FIL_fn_vHalveWidthOfPicture` | inferred |
| `FUN_0044B370` | `FIL_fn_vHalveHeightOfPicture` | inferred |
| `FUN_0044B720` | `FIL_fn_vHalvePicture` | inferred |
| `FUN_0044B760` | `FIL_fn_vSaveBMP` | by analogy |
| `FUN_0044B880` | `FIL_fn_vLoadBMPWithoutInvertPicture` | by analogy |
| `FUN_0044B8B0` | `FIL_fn_vLoadBMP` | by analogy |
| `FUN_0044BA60` | `FIL_fn_vReadPNGData` | inferred |
| `FUN_0044BA80` | `FIL_fn_vWritePNGData` | inferred |
| `FUN_0044BAB0` | `FIL_fn_vSavePNG` | by analogy |
| `FUN_0044BC10` | `FIL_fn_vLoadPNG` | by analogy |
| `FUN_0044BF20` | `FIL_fn_vSaveJPG` | by analogy |
| `FUN_0044C070` | `FIL_fn_vJPGErrorExit` | inferred |
| `FUN_0044C090` | `FIL_fn_vLoadJPG` | by analogy |
| `FUN_0044C300` | `FIL_fn_vLoadTGAWithoutInvertPicture` | by analogy |
| `FUN_0044C330` | `FIL_fn_vLoadTGA` | by analogy |
| `FUN_0044C8D0` | `FIL_fn_vSaveGF` | by analogy |
| `FUN_0044CD10` | `FIL_fn_vLoadGFWithoutInvertPicture` | by analogy |
| `FUN_0044CD40` | `FIL_fn_vLoadGF` | by analogy |
| `FUN_0044CFD0` | `FIL_fn_vLoadGFFromConcatFile` | by analogy |
| `FUN_0044DAD0` | `FIL_fn_vOpenMemFile` | inferred |
| `FUN_0044DB10` | `FIL_fn_vCloseMemFile` | inferred |
| `FUN_0044DB30` | `FIL_fn_ulReadMemFile` | inferred |
| `FUN_0044DB80` | `FIL_fn_ulWriteMemFile` | inferred |
| `FUN_0044DBD0` | `FIL_fn_vSeekMemFile` | inferred |
| `tdstUnknown0044AF50` | `FIL_tdstPictureColor` | inferred |
| `tdstUnknown0044AF50_` | `FIL_tdstPictureColor_` | inferred |
| `tdstUnknown0044B760` | `FIL_tdstBMP` | inferred |
| `tdstUnknown0044B760_` | `FIL_tdstBMP_` | inferred |
| `tdstUnknown0044BAB0` | `FIL_tdstPNG` | inferred |
| `tdstUnknown0044BAB0_` | `FIL_tdstPNG_` | inferred |
| `tdstUnknown0044BF20` | `FIL_tdstJPG` | inferred |
| `tdstUnknown0044BF20_` | `FIL_tdstJPG_` | inferred |
| `tdstUnknown0044C330` | `FIL_tdstTGAFileHeader` | inferred |
| `tdstUnknown0044C330_` | `FIL_tdstTGAFileHeader_` | inferred |
| `tdstUnknown0044C3B0` | `FIL_tdstTGA` | inferred |
| `tdstUnknown0044C3B0_` | `FIL_tdstTGA_` | inferred |
| `tdstUnknown0044CD40` | `FIL_tdstRMGF` | inferred |
| `tdstUnknown0044CD40_` | `FIL_tdstRMGF_` | inferred |
| `p_ucUnknown14` | `p_ucIdentification` | inferred |
| `ucUnknown4` | `ucNbLevels` | inferred |
| `ucUnknownD` | `ucNbLevels` | inferred |
| `lUnknown10` | `lFormat` | inferred |

## Small modules: `GEO`, `COL`, `SCT`, `ISI`, `MOR`, `HIE`, `RAY`, `PLD`, `TXT`, `AGO`, `VIG`, `VID`

| Old name | New name | Source |
|---|---|---|
| `FUN_0050CD80` | `GEO_lGetIndexedTrianglesNbFaces` | by analogy |
| `FUN_0050F180` | `GEO_hGetGameMaterialOfIndexedElement` | by analogy |
| `FUN_0050F0D0` | `GEO_hAllocTMPGeometricObjectWithEdges` | by analogy |
| `FUN_0050ED10` | `GEO_fn_vInitBoundingVolumeMaterial` | Rayman 2 |
| `FUN_0050EE20` | `GEO_xComputeSpriteRadius` | Rayman 2 |
| `DAT_0078A9F8` | `GEO_g_hBoundingVolumeMaterial` | Rayman 2 |
| `ucUnknown3F` | `ucNotUsed3F` | mechanical |
| `ulUnknown40` | `ulNotUsed40` | mechanical |
| `ulUnknown50` | `ulNotUsed50` | mechanical |
| `FUN_00509940` | `COL_hAllocCollideObject` | by analogy |
| `FUN_005099A0` | `COL_vInitCollideObject` | by analogy |
| `FUN_00509DE0` | `COL_vComputeObjectListOfParallelBox` | by analogy |
| `FUN_0053CB70` | `SCT_fn_vFirstInit` | by analogy |
| `FUN_0053DE90` | `SCT_fn_vShowLights` | inferred |
| `DAT_005BC500` | `SCT_g_lShowLights` | inferred |
| `FUN_00521C00` | `ISI_fn_vColISIToRGBA32Root` | inferred |
| `FUN_00521D30` | `ISI_fn_vColISIToRGBA32Square` | inferred |
| `FUN_00521EC0` | `ISI_fn_vColISIToRGBA32Table` | inferred |
| `FUN_00522480` | `ISI_fn_xGetNbVertexRLI` | by analogy |
| `FUN_0053AD50` | `MOR_fn_vMorphTask` | inferred |
| `FUN_00409000` | `HIE_fn_p_stGetInCamCoordsMatrix` | inferred |
| `FUN_0040A8F0` | `HIE_fn_lIsSuperObjectValid` | inferred |
| `FUN_0040B0B0` | `HIE_fn_vSetRenderOnNearPlane` | inferred |
| `DAT_0073F098` | `RAY_gs_a10000_stColor` | inferred |
| `FUN_0053B630` | `RAY_fn_vComputeLightMapU` | inferred |
| `FUN_0053B750` | `RAY_fn_vFinishAllIPO` | inferred |
| `DAT_006152F8` | `PLD_g_szActorName` | inferred |
| `DAT_005AF33C` | `PLD_g_szActorBankName` | inferred |
| `FUN_0042A430` | `PLD_fn_szGetActorName` | inferred |
| `FUN_0042A460` | `PLD_fn_szGetActorBankName` | inferred |
| `DAT_00879BE0` | `GAM_g_lNbLoadedLevels` | inferred |
| `FUN_0042ACF0` | `PLD_fn_vLoadAnimationsOfActor` | inferred |
| `FUN_0042AD30` | `PLD_fn_vUnloadAnimationsOfActor` | inferred |
| `FUN_0042B580` | `PLD_fn_vUnloadActorsBanks` | inferred |
| `FUN_0042B740` | `PLD_fn_szGetAreaName` | inferred |
| `FUN_0042B7F0` | `PLD_fn_szAddMultiPlayer` | inferred |
| `FUN_005410C0` | `TXT_fn_vInitFont` | inferred |
| `DAT_0079CD00` | `g_a50_stRibbon` | inferred |
| `DAT_0079CBC0` | `g_a8_stCirclingSprites` | inferred |
| `DAT_006288C4` | `g_lNbCirclingSprites` | inferred |
| `DAT_005BBD80` | `g_a16_fCirclingSpriteAngle` | inferred |
| `DAT_005BBDC0` | `g_a16_fCirclingSpriteSize` | inferred |
| `DAT_0062889C` | `g_iAGO2IsInitialized` | inferred |
| `FUN_00510650` | `AGO_fn_vFreeBitmaps` | inferred |
| `DAT_0080F320` | `VIG_g_szBankOfLanguage` | inferred |
| `DAT_0080F420` | `VIG_g_szVignettesPath` | inferred |
| `FUN_005410D0` | `VID_fn_vFirstInit` | by analogy |
| `FUN_005411D0` | `VID_fn_vPlayVideoFile` | inferred |
| `DAT_0080F024` | `gs_hStopVideo` | program's texts |
| `DAT_0080F028` | `gs_p_stVideoTexture` | inferred |
| `DAT_0080F030` | `gs_lVideoSoundVolume` | by analogy |
| `DAT_0080F034` | `gs_ulVideoWidth` | inferred |
| `DAT_0080F038` | `gs_ulVideoHeight` | inferred |
| `DAT_0080F03C` | `gs_stVideoPlace` | inferred |
| `DAT_0080F04C` | `gs_ucVideoIsFinished` | inferred |
| `DAT_005C0258` | `gs_ulNbLettersOfEsc` | inferred |
| `FUN_0040BB20` | `VIDSPE_fn_vPlayLoop` | inferred |
| `FUN_0040BC70` | `VIDSPE_fn_vShowFrame` | inferred |
| `FUN_0040BEF0` | `VIDSPE_fn_vFlip` | inferred |
| `FUN_0040BFA0` | `VIDSPE_fn_vLoseTexture` | inferred |
| `FUN_0040BFD0` | `VIDSPE_fn_vRestoreTexture` | inferred |
| `FUN_0050CB60` | `fn_vSetVideosDataPath` | by analogy |
| `FUN_0050CB80` | `fn_szGetVideosDataPath` | by analogy |
| `FUN_004014A0` | `fn_vPumpWindowEvents` | inferred |
| `FUN_0050A020` | `GEO_xMergeSpheres` | Rayman 2 |
| `FUN_0050ED20` | `GEO_xGrowSphereWithPoint` | Rayman 2 |
| `FUN_00527EB0` | `POS_fn_xGetMaxScale` | Rayman 2 |
| `FUN_00526490` | `MAT_fn_vComputeType` | inferred |

## `GAM`, and what was left in the small modules

| Old name | New name | Source |
|---|---|---|
| `FUN_004013E0` | `GAM_fn_p_vGetWindowHandle` | by analogy |
| `FUN_004013F0` | `GAM_fn_vGiveMouseToGame` | inferred |
| `DAT_005C0044` | `gs_bMouseBelongsToGame` | inferred |
| `FUN_00401400` | `GAM_fn_vCaptureMouse` | inferred |
| `FUN_00401480` | `fn_vReleaseMouse` | inferred |
| `FUN_00403A50` | `IPT_fn_vInitDevices` | inferred |
| `FUN_0042BFD0` | `fn_vInitSoundDirectories` | inferred |
| `FUN_0042C180` | `fn_vInitSound` | inferred |
| `FUN_0042C1C0` | `fn_vInitDataPaths` | inferred |
| `FUN_0042C3D0` | `fn_vInitEngineStructure` | inferred |
| `FUN_0042C470` | `fn_vPlayIntroVideos` | inferred |
| `FUN_0042C580` | `fn_vInitStorageBankOfFix` | inferred |
| `FUN_0042C860` | `fn_vReloadLevel` | inferred |
| `FUN_0042D270` | `fn_vSetGameDataPathToMenu` | inferred |
| `FUN_0042D360` | `fn_vInitFontOfGame` | inferred |
| `FUN_0042DA30` | `GAM_fn_vReadStringInUbiIniFile` | `GAM/Basic.h` |
| `FUN_0042DB40` | `GAM_fn_szGetTexturesFileName` | program's texts |
| `FUN_0042DBE0` | `GAM_fn_szGetVignettesFileName` | program's texts |
| `g_szUnknown00879AA0` | `g_szTexturesFileName` | program's texts |
| `g_szUnknown00879980` | `g_szVignettesFileName` | program's texts |
| `FUN_0042E460` | `fn_lCreateAllViewPorts` | by analogy |
| `FUN_0042EE60` | `fn_vCreateFixCamera` | `GAM/Basic.h` |
| `FUN_0042EFB0` | `fn_vDestroyFixViewPort` | `GAM/Basic.h` |
| `FUN_00432740` | `GAM_fn_p_stGetMorphData` | Rayman 2 port |
| `FUN_00435540` | `fn_ucActorIsDeformed` | inferred |
| `FUN_00435560` | `fn_vInitSwapInfo` | inferred |
| `FUN_004355F0` | `fn_vCopyPointsInSwapInfo` | inferred |
| `FUN_00435640` | `fn_vAllocVectors` | inferred |
| `FUN_00435670` | `fn_p_stAllocSwapInfo` | inferred |
| `FUN_00435690` | `fn_vSwapPhysicalObject` | inferred |
| `FUN_00435730` | `fn_p_vGetDeformationSetInfo` | inferred |
| `FUN_004324a0` | `fn_xGetDistanceBetweenSuperObjects` | inferred |
| `FUN_004357f0` | `fn_vDeformObject` | inferred |
| `DAT_00615698` | `g_a32_stDeformationMatrices` | inferred |
| `DAT_0085AF00` | `g_a10000_stVectorAllocation` | inferred |
| `FUN_00437E60` | `fn_vInitStorageBanks` | by analogy |
| `FUN_00437F60` | `fn_vSetMaxOfStorageBank` | by analogy |
| `FUN_00437F90` | `fn_vLockStorageBanks` | by analogy |
| `FUN_00438A10` | `fn_vInitListOfFamiliesToLoad` | inferred |
| `FUN_00439D50` | `DEMO_fn_vResetUnused` | inferred |
| `FUN_00439E60` | `DEMO_fn_vStopAutoPlay` | inferred |
| `FUN_0043B4F0` | `DEMO_fn_vStopKeybTest` | inferred |
| `FUN_0043B510` | `DEMO_fn_vForgetSOList` | inferred |
| `FUN_0043D440` | `fn_bRetRollOffFactor` | `GAM/Actions/MSSound.h` |
| `FUN_0043E660` | `GAM_fn_vDeactivateSectorAndNeighbours` | inferred |
| `FUN_0043E6A0` | `GAM_fn_vActivateSectorAndNeighbours` | inferred |
| `FUN_0043E6E0` | `GAM_fn_vResolveActivityOfSectors` | inferred |
| `FUN_0043E700` | `fn_vUpdateDynamicHierarchy` | Rayman 2 port |
| `FUN_0043F200` | `fn_hGetGeneratorOfAlways` | inferred |
| `FUN_0043F440` | `fn_vTestCheatOfMirror` | inferred |
| `gs_a256_cUnknown00626368` | `gs_a256_cLastKeys` | inferred |
| `DAT_008528CC` | `gs_bDebugCameraIsOn` | inferred |
| `FUN_00440210` | `CHAT_fn_vInit` | inferred |
| `FUN_00440250` | `CHAT_fn_vActivate` | inferred |
| `FUN_00440280` | `CHAT_fn_ucIsActive` | inferred |
| `FUN_00440290` | `CHAT_fn_szGetText` | inferred |
| `FUN_004402a0` | `CHAT_fn_vClearText` | inferred |
| `FUN_004402b0` | `CHAT_fn_ucAddKey` | inferred |
| `FUN_00440370` | `CHAT_fn_vDeleteLastKey` | inferred |
| `FUN_004403a0` | `CHAT_fn_vReadKey` | inferred |
| `FUN_004403d0` | `CHAT_fn_vAddLine` | inferred |
| `DAT_00626480` | `CHAT_g_bIsActive` | inferred |
| `DAT_00626481` | `CHAT_g_bIgnoreNextKey` | inferred |
| `DAT_00852780` | `CHAT_g_a_stLine` | inferred |
| `DAT_008528A0` | `CHAT_g_a33_cText` | inferred |
| `FUN_00440610` | `SAV2_fn_vFirstInit` | by analogy |
| `FUN_004406e0` | `SAV2_fn_vFree` | by analogy |
| `FUN_004408b0` | `SAV2_fn_vSetDataInformation` | inferred |
| `FUN_004408d0` | `SAV2_fn_ucIsToSave` | inferred |
| `FUN_00440950` | `SAV2_fn_ucIsTypeCompatible` | inferred |
| `FUN_00440970` | `SAV2_fn_p_stCreateElement` | by analogy |
| `FUN_00440ca0` | `SAV2_fn_vDeleteSavedElements` | by analogy |
| `FUN_00441a90` | `SAV2_fn_vCloseSearchOfSaves` | inferred |
| `FUN_00441BA0` | `GAM_fn_vInitLoadingLevelProperties` | inferred |
| `FUN_00441F00` | `fn_vSetAllAlwaysActiveCharacters` | by analogy |
| `FUN_00442500` | `CINE_fn_vChangeComport` | inferred |
| `FUN_00443790` | `fn_vInitTransparentSuperObjects` | inferred |
| `FUN_00443990` | `fn_ulNetSizeOf` | by analogy |
| `FUN_004439a0` | `fn_vNetAlloc` | by analogy |
| `FUN_004439e0` | `fn_h_NetRealAlloc` | by analogy |
| `FUN_004439f0` | `fn_vNetFree` | by analogy |
| `FUN_00443a30` | `fn_vNetInit` | by analogy |
| `FUN_00443ad0` | `fn_vNetDesinit` | by analogy |
| `FUN_00443b00` | `fn_vNetCopyClone` | by analogy |
| `FUN_00443b30` | `fn_lNetDeleteSlot` | inferred |
| `FUN_00443b70` | `fn_vNetInitValueSAI` | by analogy |
| `FUN_00443bd0` | `fn_vNetFreeInitValueSAI` | by analogy |
| `FUN_00443c30` | `fn_vNetReset` | inferred |
| `FUN_00447f00` | `fn_ulStateSizeOf` | by analogy |
| `FUN_004488D0` | `fn_ucGetPriorityOfEvent` | inferred |
| `FUN_004492E0` | `fn_vReinitSOLTranslationOfWaypoint` | by analogy |
| `FUN_00449350` | `fn_vTranslateDynamicsTo` | by analogy |
| `FUN_004493C0` | `fn_vReinitSOLTranslationWithDynamics` | by analogy |
| `FUN_00449420` | `fn_vReinitSOLTranslationWithoutDynamics` | by analogy |
| `FUN_00449460` | `fn_vReinitSOLTranslationOfCharacter` | by analogy |
| `FUN_00449480` | `fn_vReinitSOLRotationOfSPO` | by analogy |
| `FUN_00449500` | `fn_vReinitSOLRotationWithDynamics` | by analogy |
| `FUN_00449550` | `fn_vReinitSOLRotationWithoutDynamics` | by analogy |
| `FUN_00449AF0` | `fn_vRotateSOLWithDynamics` | by analogy |
| `FUN_00449B40` | `fn_vTranslateSOLWithoutDynamics` | by analogy |
| `FUN_00449F40` | `fn_vGetAndSaveSnapShotOfScreen` | by analogy |
| `g_ulUnknown006264F4` | `gs_ulSnapShotNumber` | program's texts |
| `FUN_005072A0` | `INT_fn_vFirstInit` | by analogy |
| `FUN_00524360` | `MAT_fn_vFirstInit` | by analogy |
| `FUN_00524F30` | `MTH4D_vMulScalarVector` | by analogy |
| `FUN_00524f60` | `MTH4D_vInvertMatrix` | by analogy |
| `FUN_00526b10` | `MAT_fn_vSetRotationMatrixAndTranslation` | by analogy |
| `FUN_005280B0` | `MTH4D_vSetVectorElements` | by analogy |
| `FUN_0053BE10` | `SAI_fn_vIsolateCurrentMemoryLevel` | by analogy |
| `FUN_0053ceb0` | `SECT_fn_vSetPositionOfCamera` | inferred |
| `FUN_0050cab0` | `fn_szGetSaveDataPath` | by analogy |
| `FUN_004323c0` | `fn_vCopyLightVector` | inferred |
| `FUN_00510a20` | `AGO_fn_vSetBitmap` | inferred |
| `FUN_00519c00` | `AGO_fn_vInitRibbons` | inferred |
| `FUN_00519c20` | `AGO_fn_vAddPointToRibbon` | inferred |
| `FUN_00519d10` | `AGO_fn_vActualizeRibbons` | inferred |
| `FUN_00519dc0` | `AGO_fn_vDisplayRibbons` | inferred |
| `FUN_00519ff0` | `AGO_fn_vDisplayLums` | inferred |
| `FUN_0051a060` | `AGO_fn_vAddCirclingSprites` | inferred |
| `FUN_0051a0c0` | `AGO_fn_vDisplayCirclingSprites` | inferred |
| `FUN_0051a1e0` | `AGO_fn_vDisplayAllCirclingSprites` | inferred |
| `FUN_0051a230` | `AGO_fn_vResetCirclingSprites` | inferred |
| `FUN_0051a240` | `AGO2_fn_vInitCosTable` | inferred |
| `FUN_0051a270` | `AGO2_fn_vInit` | inferred |
| `FUN_0051ec00` | `AGO2_fn_vRotateVector` | inferred |
| `FUN_0051fe50` | `AGO2_MEM_vCopy` | by analogy |
| `FUN_005202f0` | `IPO_fn_ucCreateRadiosityFromRLI` | inferred |
| `FUN_005219b0` | `ISI_fn_p_xCreateLightMapU` | by analogy |
| `hUnknownD0` | `hNotUsedD0` | mechanical |
| `hUnknownD8` | `hNotUsedD8` | mechanical |
| `h_Unknown_2C` | `h_Net` | inferred |
| `hUnknown14` | `p_vSharedSlot` | inferred |
| `cUnknown04` | `cOwner` | inferred |
| `cUnknown05` | `cSharePosition` | inferred |
| `cUnknown06` | `cNotUsed06` | mechanical |
| `cUnknown07` | `cShareRotation` | inferred |
| `cUnknown08` | `cNotUsed08` | mechanical |
| `xUnknown0C` | `xNotUsed0C` | mechanical |
| `xUnknown10` | `xNotUsed10` | mechanical |
| `lUnknown18` | `lNotUsed18` | mechanical |
| `lUnknown1C` | `lNotUsed1C` | mechanical |
| `a_stUnknown20` | `a3_stNotUsed20` | mechanical |
| `a_lUnknown08` | `a13_lNotUsed08` | mechanical |
| `lUnknownD4` | `lNotUsedD4` | mechanical |
| `a_lUnknownD8` | `a6_lNotUsedD8` | mechanical |
| `tdstMSUnk2CElement` | `tdstMSNetElement` | inferred |
| `tdstMSUnk2CElement_` | `tdstMSNetElement_` | inferred |
| `tdstMSUnk2C` | `tdstMSNet` | inferred |
| `tdstMSUnk2C_` | `tdstMSNet_` | inferred |
| `MS_tdxHandleToMSUnk2C` | `MS_tdxHandleToMSNet` | inferred |
| `C_MSUnk2C_SAIInitFlags` | `C_MSNet_SAIInitFlags` | inferred |
| `hMSUnk2C` | `hMSNet` | inferred |
| `p_stMSUnk2C` | `p_stMSNet` | inferred |
| `FUN_00514b80` | `CreateType4AGO` | mechanical |
| `FUN_00514ee0` | `CreateType14AGO` | mechanical |
| `FUN_00513d40` | `CreateType2021AGO` | mechanical |
| `DAT_007737D0` | `gs_bErmInited` | mechanical |
| `DAT_00773832` | `gs_bMmgInited` | mechanical |
| `FUN_004C2E70` | `fn_p_vAlloc` | mechanical |
| `FUN_004C2ED0` | `fn_vFree` | mechanical |
| `DAT_005BB9E4` | `gs_ucErmModuleId` | mechanical |
| `DAT_007C7130` | `IPT_g_hAnalysedEntryElement` | inferred |
| `DAT_007C7140` | `gs_szCommandLineAction` | by analogy |
| `DAT_007C718E` | `gs_szCommandLineAllParameters` | by analogy |
| `DAT_007C71DC` | `gs_a_szCommandLineParameter` | by analogy |
| `DAT_007C74E8` | `gs_ucNumberOfParameters` | by analogy |
| `DAT_005ADFB8` | `gs_szNoCommand` | inferred |
| `DAT_005AD300` | `IPT_g_p_szValidKeyForChat` | by analogy |
| `FUN_00403980` | `fn_hCreatePad` | inferred |
| `FUN_00403B90` | `fn_vResetPadReadingOutput` | inferred |
| `FUN_005288E0` | `fn_vApplyPreviousFallSpeed` | inferred |
| `FUN_005251A0` | `MTH4D_fn_vTransposeRotationMatrix` | inferred |
| `FUN_004E6390` | `MTH4D_fn_vMulMatrixVectorNoAlias` | inferred |
| `EM_ModeUnknown_0A` | `EM_ModeNotUsed10` | mechanical |
| `EM_ModeUnknown_0B` | `EM_ModeNotUsed11` | mechanical |
| `eSOL_UnknownPersistence` | `eSOL_NoPersistence` | inferred |
| `a5_lUnknown_14` | `a5_lNotUsed14` | mechanical |

## `SND`

| Old name | New name | Source |
|---|---|---|
| `sUnknown0047DA30` | `tdstSampleFormat` | inferred |
| `sUnknown0047D810` | `tdstSampleBlock` | inferred |
| `CUnknown0058476C` | `CSampleSource` | inferred |
| `CUnknown00584760` | `CSampleDest` | inferred |
| `CUnknown00584770` | `CDeletableSampleSource` | inferred |
| `CUnknown0047D990` | `CFlowSampleSource` | inferred |
| `CUnknown0048E5A0` | `CRingBuffer` | inferred |
| `CUnknown0048E7B0` | `CSampleAhead` | inferred |
| `CUnknown0048E4E0` | `CSampleDump` | inferred |
| `CUnknown00486080` | `CSampleMarkers` | inferred |
| `CUnknown00584818` | `CSample` | inferred |
| `CUnknown0046FD30` | `CSample2D` | inferred |
| `CUnknown0047DC80` | `CSampleBuffers` | inferred |
| `CUnknown0047DFF0` | `CPCSound` | inferred |
| `CUnknown0047DEA0` | `CPCStaticSound` | inferred |
| `CUnknown0047DA30` | `CPCStaticSample` | inferred |
| `CUnknown0048EE80` | `CPCStreamSound` | inferred |
| `CUnknown0048EB10` | `CPCStreamSample` | inferred |
| `CUnknown00486020` | `CPCWavResObj` | by analogy |
| `CUnknown00487240` | `CEndNotifier` | inferred |
| `CUnknown0047D610` | `CPCEmptyWavResObj` | inferred |
| `CUnknown0047D480` | `CPCStaticWavResObj` | by analogy |
| `CUnknown00486E80` | `CPCStreamAheadSample` | inferred |
| `CUnknown00463840` | `tdstSoundOutputInit` | inferred |
| `CUnknown00460530` | `CNamedStdFile` | inferred |
| `CUnknown0046BC90` | `CTextStdFile` | inferred |
| `CUnknown00462A20` | `CDirectoryName` | inferred |
| `CUnknown0046DB60` | `CDataDirectories` | by analogy |
| `CUnknown00477EA0` | `CLogFile` | inferred |
| `CUnknown00478390` | `CLogFileMap` | inferred |
| `CUnknown0047A030` | `CIdObjRefs` | inferred |
| `CUnknown00479B70` | `CIdObjInfo` | inferred |
| `CUnknown00468100` | `CIdObjSource` | inferred |
| `CUnknown0046BF00` | `CIdObjBank` | inferred |
| `CUnknown0046A600` | `CIdObjBankMgr` | inferred |
| `CUnknown00464330` | `CClassRegistration` | inferred |
| `CUnknown0047E990` | `CStringHolder` | inferred |
| `CUnknown0047E660` | `CMemSrcFlow` | by analogy |
| `CUnknown00476020` | `CEventVarNotifTarget` | inferred |
| `CUnknown00626EE0` | `CActorNotifTarget` | by analogy |
| `CUnknown006271E4` | `CResDataNotifTarget` | by analogy |
| `CUnknownPtr` | `CValuePtr` | by analogy |
| `CUnknown004609B0` | `CIdIsLess` | inferred |
| `DAT_00583B40` | `g_c_lNbSynchroDelays` | inferred |
| `DAT_00583F90` | `gs_a_fAttenuationOfVolume` | inferred |
| `DAT_00584190` | `gs_a_fAttenuationOfPan` | inferred |
| `DAT_005B1778` | `gs_szNone` | mechanical |
| `DAT_00626500` | `gs_oIdsToLoad` | inferred |
| `DAT_00626A70` | `gs_oDataDirectories` | by analogy |
| `DAT_00626CB0` | `gs_stStopOutput` | inferred |
| `DAT_00626CB4` | `gs_poSoundsToStart` | inferred |
| `DAT_00626CB8` | `gs_poSoundsToStop` | inferred |
| `DAT_00626CBC` | `gs_poSoundsToPause` | inferred |
| `DAT_00626CC0` | `gs_poSoundsToUpdate` | inferred |
| `DAT_00626B7C` | `gs_roIdObjPtrMgrInst` | mechanical |
| `DAT_00626CFC` | `gs_roMicroManagerInst` | mechanical |
| `DAT_00626D08` | `gs_roFlowContextManagerInst` | mechanical |
| `DAT_00626D48` | `gs_a_poEndedStates` | inferred |
| `DAT_00626EF8` | `gs_roActorResTypeInst` | mechanical |
| `DAT_00626F98` | `gs_roClassFactoryInst` | mechanical |
| `DAT_006271AC` | `gs_roLanguageMngInst` | mechanical |
| `DAT_006271E4` | `g_poResDataNotifTarget` | by analogy |
| `DAT_00627208` | `gs_roEventResTypeInst` | mechanical |
| `DAT_00627290` | `gs_roProgramResTypeInst` | mechanical |
| `DAT_006272F8` | `gs_roWavResTypeInst` | mechanical |
| `DAT_00627310` | `gs_szCueText` | inferred |
| `FUN_00460560` | `fn_uiHexaToInt` | inferred |
| `FUN_00460B20` | `SND_fn_czGetProjectDirectory` | by analogy |
| `FUN_00461690` | `fn_lSetGetLastHandle` | inferred |
| `FUN_004620B0` | `fn_bMakeRelativePath` | inferred |
| `FUN_00462110` | `fn_bMakeAbsolutePath` | inferred |
| `FUN_004622D0` | `f_bAddDirectory` | inferred |
| `FUN_004623F0` | `f_bRemoveDirectory` | inferred |
| `FUN_00462510` | `f_bResolveFileName` | by analogy |
| `FUN_004626A0` | `f_bIsFileIn` | inferred |
| `FUN_004628C0` | `f_bIsDirectoryKnown` | inferred |
| `FUN_00463870` | `fn_vInitSoundOutput` | inferred |
| `FUN_004638F0` | `fn_vDesInitSoundOutput` | inferred |
| `FUN_00464340` | `fs_roGetInst` | by analogy |
| `FUN_00464390` | `f_bRegisterClasses` | inferred |
| `FUN_0046E4A0` | `fn_fGetVolumeFactor` | inferred |
| `FUN_0046E4C0` | `fn_fGetPanFactor` | inferred |
| `FUN_0046E4E0` | `fn_bOpenDevice` | inferred |
| `FUN_0046E590` | `fn_vCloseDevice` | inferred |
| `FUN_0046E630` | `fn_p_stCreateBuffer` | inferred |
| `FUN_0046E720` | `fn_bWriteBuffer` | inferred |
| `FUN_0046E7E0` | `fn_iOutputThread` | inferred |
| `FUN_0046E8D0` | `fn_vStartOutputThread` | inferred |
| `FUN_0046E920` | `fn_vStopOutputThread` | inferred |
| `FUN_0046E950` | `fn_vOutputLoop` | inferred |
| `FUN_0046ED90` | `fn_fIntTodB` | inferred |
| `FUN_0046EDA0` | `fn_idBToInt` | inferred |
| `FUN_00467FA0` | `SND_fn_vWriteErrorInLog` | inferred |
| `FUN_004694A0` | `f_vClearObjs` | inferred |
| `FUN_004695B0` | `f_vClearInfos` | inferred |
| `FUN_0046A6C0` | `f_poGetBank` | inferred |
| `FUN_0046A800` | `f_bDeleteBank` | inferred |
| `FUN_0046A900` | `f_bDeleteAllBanks` | inferred |
| `FUN_0046AD50` | `f_poGetFreeElement` | inferred |
| `FUN_0046AD90` | `f_bIsEmpty` | inferred |
| `FUN_0046ADA0` | `f_bIsFull` | inferred |
| `FUN_0046ADC0` | `f_vFreeElement` | inferred |
| `FUN_0046B2B0` | `f_vGetMissingIds` | inferred |
| `FUN_0046BD50` | `f_bFillBlock` | inferred |
| `FUN_0046BD80` | `f_p_cFindLineEnd` | inferred |
| `FUN_0046BDE0` | `f_bReadLine` | inferred |
| `FUN_0046BF00` | `f_poLoadIdObj` | inferred |
| `FUN_0046DCE0` | `f_bForEachDirectory` | inferred |
| `FUN_0046DD30` | `f_bAdd` | inferred |
| `FUN_0046E000` | `f_vClear` | inferred |
| `FUN_0046E060` | `f_bRemove` | inferred |
| `FUN_0046FD20` | `f_vResObjDestroyed` | inferred |
| `FUN_0046FD30` | `f_vLoadSample` | inferred |
| `FUN_0046FF90` | `f_vFreeSample` | inferred |
| `FUN_00470950` | `f_fGetDopplerPitch` | inferred |
| `FUN_00471740` | `f_vRemoveReference` | by analogy |
| `FUN_00472110` | `f_vAddProgram` | inferred |
| `FUN_00472250` | `f_vAddVar` | inferred |
| `FUN_004723D0` | `f_vClearVars` | inferred |
| `FUN_00473D30` | `f_uiGetDataSize` | inferred |
| `FUN_00473D50` | `f_bAllocData` | inferred |
| `FUN_00473DB0` | `f_vAddReferencedRes` | inferred |
| `FUN_00474B40` | `f_poAddState` | inferred |
| `FUN_00474BF0` | `f_poFindState` | inferred |
| `FUN_00477EA0` | `f_bWrite` | inferred |
| `FUN_00477FE0` | `fs_oMakeFileName` | inferred |
| `FUN_004781A0` | `fs_oMakeDirectoryName` | inferred |
| `FUN_00478530` | `f_poCreateLogFile` | inferred |
| `FUN_004786F0` | `f_poFindLogFile` | inferred |
| `FUN_00478FD0` | `f_poFindClass` | inferred |
| `FUN_00479050` | `f_poDeclareClass` | inferred |
| `FUN_00479E60` | `f_vReadInfoFromFlow` | by analogy |
| `FUN_0047A0A0` | `f_vReadRefsFromFlow` | by analogy |
| `FUN_0047B500` | `fn_uiTimerCallback` | inferred |
| `FUN_0047B520` | `fn_uiCreateTimer` | inferred |
| `FUN_0047B570` | `fn_vDeleteTimer` | inferred |
| `FUN_0047C920` | `f_vTakeOverStream` | inferred |
| `FUN_0047D050` | `f_vSetMarkerTarget` | inferred |
| `FUN_0047DD40` | `f_bChangeState` | inferred |
| `FUN_0047E610` | `f_vSetLoop` | inferred |
| `FUN_004804C0` | `f_uiGetHandlerId` | inferred |
| `FUN_00480F60` | `f_vRemoveTimers` | inferred |
| `FUN_004810E0` | `f_vAddTimer` | inferred |
| `FUN_00481370` | `f_vStartConstr` | by analogy |
| `FUN_004813A0` | `f_vCallHandler` | inferred |
| `FUN_00481890` | `f_vRunMain` | inferred |
| `FUN_00481B70` | `f_bInterpretWithoutStack` | inferred |
| `FUN_00481C70` | `f_vInterpret` | inferred |
| `FUN_00481CA0` | `f_roGetGlobals` | inferred |
| `FUN_00482290` | `f_bIsPlaying` | inferred |
| `FUN_004828E0` | `f_vInsertCommand` | inferred |
| `FUN_00482A00` | `f_vGetPublicCommands` | inferred |
| `FUN_00482A80` | `f_vGetPrivateCommands` | inferred |
| `FUN_00482B00` | `f_poFindInterface` | inferred |
| `FUN_00484280` | `f_vAddInterface` | inferred |
| `FUN_00485450` | `SND_fn_bOpenStdFile` | inferred |
| `FUN_00485460` | `SND_fn_iCloseStdFile` | inferred |
| `FUN_00485470` | `SND_fn_iSeekStdFile` | inferred |
| `FUN_00485490` | `SND_fn_iTellStdFile` | inferred |
| `FUN_004854A0` | `SND_fn_uiReadStdFile` | inferred |
| `FUN_004854B0` | `SND_fn_uiWriteStdFile` | inferred |
| `FUN_004854C0` | `SND_fn_iIsEndOfStdFile` | inferred |
| `FUN_004864D0` | `f_stGetPart` | inferred |
| `FUN_00486590` | `f_vAddMarker` | inferred |
| `FUN_00486720` | `f_vSetEndTarget` | inferred |
| `FUN_00486740` | `f_vSetMarkers` | inferred |
| `FUN_00486880` | `f_vClearMarkers` | inferred |
| `FUN_004A6360` | `f_vSetMarkerPos` | inferred |
| `FUN_00486DB0` | `f_vSetVolume` | inferred |
| `FUN_00486E10` | `f_fGetVolume` | inferred |
| `FUN_00487230` | `fs_pfn_vGetProc` | inferred |
| `FUN_00487240` | `fs_vNotifyEnd` | inferred |
| `FUN_00509FC0` | `fs_pvGetUser` | inferred |
| `FUN_00489720` | `fn_bPrepareCall` | inferred |
| `FUN_0048D510` | `fs_vPushHdlrPtr` | inferred |
| `FUN_0048D6F0` | `fs_vPushReference` | inferred |
| `FUN_0048DA10` | `fs_vPushTwoValues` | inferred |
| `FUN_0048E060` | `f_vSetProgramContext` | inferred |
| `FUN_0048E090` | `f_vCopyProgram` | inferred |
| `FUN_0048E0B0` | `f_bSetWithoutStack` | inferred |
| `FUN_0048E630` | `f_uiGetWritePlace` | inferred |
| `FUN_0048E680` | `f_vDataWritten` | inferred |
| `FUN_0048E6D0` | `f_uiGetReadPlace` | inferred |
| `FUN_0048E740` | `f_vDataRead` | inferred |
| `FUN_0048E790` | `f_bIsBufferFull` | inferred |
| `FUN_0048EA10` | `f_vStartAhead` | inferred |
| `FUN_0048EA50` | `f_vFillAhead` | inferred |
| `FUN_0048EAD0` | `f_bIsReady` | inferred |
| `FUN_0048EAF0` | `f_vStopAhead` | inferred |
| `FUN_0048EBD0` | `f_uiReadSamples` | inferred |
| `FUN_0048F2E0` | `f_bFillHalf` | inferred |
| `FUN_004A5F20` | `f_vDeclareVars` | inferred |
| `FUN_00476260` | `f_ucAddEvent` | inferred |
| `FUN_004763A0` | `f_poFindEventActor` | inferred |
| `FUN_00476180` | `fn_roGetEventActorMap` | inferred |
| `FUN_00476130` | `fn_roGetEventVarNotifTarget` | inferred |
| `FUN_00476870` | `f_vRemoveNotifTarget` | inferred |
| `f_uiUnknownGetNbSamples` | `f_uiGetNbSamples` | mechanical |
| `f_roUnknownGetName` | `f_roGetVarName` | mechanical |
| `fn_bUnknownInlinedIsKnown` | `f_bIsKnown` | mechanical |
| `fn_uiUnknownInlinedGetHighWord` | `f_uiGetHighWord` | mechanical |
| `fn_uiUnknownInlinedGetLowWord` | `f_uiGetLowWord` | mechanical |
| `fn_ucUnknownHexDigit` | `fn_ucHexaDigit` | mechanical |
| `fn_uwUnknownInlinedGetOperand` | `fn_uwGetOperandType` | mechanical |
| `fn_vUnknownInlinedNextOperand` | `f_vNextOperand` | mechanical |
| `fn_vUnknownInlinedRead` | `fn_vReadValue` | mechanical |
| `fn_vUnknownInlinedWrite` | `fn_vWriteValue` | mechanical |
| `fs_bUnknown0046DA30` | `fs_bIsSameDirectory` | inferred |
| `fs_bUnknown0046DA60` | `fs_bIsFileInDirectory` | inferred |
| `gs_a12_fUnknown005B2EEC` | `gs_a12_fNotes` | inferred |
| `gs_a_fUnknown005B1E00` | `gs_a_fdBOfInt` | inferred |
| `gs_bUnknown006264F8` | `gs_bSoundInitialised` | inferred |
| `gs_szUnknown00626510` | `gs_szProjectDirectory` | by analogy |
| `gs_szUnknown00626910` | `gs_szProjectTitle` | by analogy |
| `ms_iUnknown00583F74` | `ms_c_iPCM` | inferred |
| `ms_iUnknown0058439C` | `ms_c_iStartAsked` | inferred |
| `ms_iUnknown005843A0` | `ms_c_iPlaying` | inferred |
| `ms_iUnknown005843A4` | `ms_c_iPauseAsked` | inferred |
| `ms_iUnknown005843A8` | `ms_c_iPaused` | inferred |
| `ms_iUnknown005843AC` | `ms_c_iStopAsked` | inferred |
| `ms_iUnknown005843B0` | `ms_c_iStopped` | inferred |
| `ms_oUnknown00626CA0` | `ms_oSounds` | inferred |
| `ms_oUnknown00626CA8` | `ms_oSoundsCritSect` | inferred |
| `ms_oUnknown00627450` | `ms_oDefInterf` | inferred |
| `fv_pvUnknown8` | `fv_pvCreateHandle` | inferred |
| `fv_vUnknownC` | `fv_vDeleteHandle` | inferred |
| `fv_bUnknown10` | `fv_bSetEndProc` | inferred |
| `fv_bUnknown14` | `fv_bPlay` | inferred |
| `fv_vUnknown18` | `fv_vStop` | inferred |
| `fv_vUnknown1C` | `fv_vPause` | inferred |
| `fv_vUnknown20` | `fv_vResume` | inferred |
| `fv_bUnknown24` | `fv_bIsHandlePlaying` | inferred |
| `fv_vUnknown28` | `fv_vSetVolume` | inferred |
| `fv_fUnknown2C` | `fv_fGetVolume` | inferred |
| `fv_vUnknown30` | `fv_vSetPitch` | inferred |
| `fv_fUnknown34` | `fv_fGetPitch` | inferred |
| `fv_vUnknown38` | `fv_vSetPan` | inferred |
| `fv_fUnknown3C` | `fv_fGetPan` | inferred |
| `fv_vUnknown40` | `fv_vSetSpace` | inferred |
| `fv_fUnknown44` | `fv_fGetSpace` | inferred |
| `fv_bUnknown48` | `fv_bLoadSamples` | inferred |
| `fv_bUnknown8` | `fv_bUpdate` | inferred |
| `fv_bUnknownC` | `fv_bLoadData` | inferred |
| `fv_vUnknown10` | `fv_vFreeData` | inferred |
| `fv_poUnknown0` | `fv_poLoadIdObj` | inferred |
| `m_bUnknown00` | `m_bRegistered` | inferred |
| `m_bUnknown10` | `m_bPrivate` | inferred |
| `f_bGetUnknown10` | `f_bIsPrivate` | mechanical |
| `m_bUnknown15` | `m_bStreamed` | inferred |
| `m_bUnknown16` | `m_b3D` | inferred |
| `m_bUnknown20` | `m_bToDelete` | inferred |
| `m_bUnknown24` | `m_bLoadWithFile` | inferred |
| `m_bUnknown38` | `m_bMultiLanguage` | inferred |
| `m_bUnknown48` | `m_bStopWhenAsked` | inferred |
| `m_bUnknown49` | `m_bPositionable` | inferred |
| `m_bUnknown55` | `m_bDataRead` | inferred |
| `m_bUnknownF0` | `m_bDataAllocated` | inferred |
| `m_fUnknown20` | `m_fVolume` | inferred |
| `m_fUnknown24` | `m_fPitch` | inferred |
| `m_fUnknown28` | `m_fPan` | inferred |
| `m_fUnknownC` | `m_fSpace` | inferred |
| `m_iUnknown50` | `m_iNbResObjs` | inferred |
| `m_iUnknown0` | `m_iFormat` | mechanical |
| `m_oUnknownEC` | `m_oReferencedRes` | inferred |
| `m_p_ucUnknown44` | `m_p_ucStackBase` | inferred |
| `m_poUnknown28` | `m_poEndTarget` | inferred |
| `m_poUnknown40` | `m_poPCSample` | inferred |
| `m_poUnknown54` | `m_poSample` | inferred |
| `m_roUnknownC` | `m_roSource` | inferred |
| `m_uiUnknown00` | `m_uiHdrSize` | inferred |
| `m_uiUnknown04` | `m_uiHandlerHdrSize` | inferred |
| `m_uiUnknown18` | `m_uiPosInFile` | inferred |
| `m_uiUnknown1C` | `m_uiSizeInFile` | inferred |
| `m_uiUnknown3C` | `m_uiFileVersion` | inferred |
| `m_uiUnknown58` | `m_uiWithoutStackPos` | inferred |
| `m_uiUnknown5C` | `m_uiWithoutStackSize` | inferred |
| `m_uiUnknownC` | `m_uiSourceOutput` | inferred |
| `FUN_00464070` | `mfn_bExecuteListOfActorTypes` | by analogy |
| `FUN_004640C0` | `mfn_bSynchroniseTypes` | by analogy |
| `FUN_004648C0` | `f_vExecCmdOnAll` | inferred |
| `FUN_00464970` | `f_vSetActorVolume` | inferred |
| `FUN_004649B0` | `f_fGetActorVolume` | inferred |
| `FUN_004649C0` | `f_roGetProgramContext` | inferred |
| `FUN_00464A50` | `f_roGet2DParams` | inferred |
| `FUN_00464D80` | `f_vSetInfo` | inferred |
| `FUN_00464E60` | `f_vKillRunningObjs` | inferred |
| `FUN_00465F70` | `mfn_bDeleteActorInstance` | by analogy |
| `FUN_00466480` | `mfn_bDeleteListOfActorInstances` | by analogy |
| `FUN_004664D0` | `mfn_bSynchroniseTypeActorInstances` | by analogy |
| `FUN_00466730` | `mfn_bExecuteListOfActors` | by analogy |
| `FUN_004675F0` | `fn_oConvertRollOff` | inferred |
| `FUN_00467CB0` | `fn_bCanBePlayed` | inferred |
| `FUN_0046C6F0` | `mfn_bRemoveHandle` | inferred |
| `FUN_0046CC30` | `mfn_bExecuteListOfChannels` | by analogy |
| `FUN_0046CD60` | `fn_vIntToText` | inferred |
| `FUN_0046CF80` | `fn_bDeleteGlobalVar` | inferred |
| `FUN_0046D0B0` | `fn_bMakeVarName` | inferred |
| `FUN_0046D310` | `fn_bMakeVolumeVarName` | inferred |
| `FUN_0046D910` | `mfn_poAddCallback` | inferred |
| `FUN_0046E190` | `fn_ro_uiMin` | inferred |
| `FUN_0046F430` | `f_bDeleteVar` | inferred |
| `eOperandUnknown8` | `eOperandProgGlobalHdlr` | inferred |
| `eOperandUnknown14` | `eOperandLocalHdlr` | inferred |
| `gs_lUnknown005B1860` | `gs_lNearestMicro` | by analogy |
| `m_uiUnknown48` | `m_uiUnusedPos1` | inferred |
| `m_uiUnknown4C` | `m_uiUnusedSize1` | inferred |
| `m_uiUnknown54` | `m_uiUnusedSize2` | inferred |
| `usnd::CProgramHdr::m_uiUnknown50` | `m_uiUnusedPos2` | inferred |
| `usnd::CSampleAhead::m_uiUnknown50` | `m_uiSourceOutput` | inferred |
| `usnd::CPCStaticSample::m_uiUnknown14` | `m_uiSourceOutput` | inferred |
| `usnd::CPCStreamSample::m_uiUnknown14` | `m_uiSourceOutput` | inferred |
| `usnd::CSampleDump::m_uiUnknown24` | `m_uiSourceOutput` | inferred |
| `usnd::CFlowContext::m_uiUnknown14` | `m_uiPosInFile` | inferred |
| `usnd::CFlowContext::m_bUnknownC` | `m_bInEditor` | by analogy |
| `usnd::CWaveFileIdObj::m_bUnknown14` | `m_bExternFile` | inferred |
| `usnd::CWavResData::m_bUnknown2C` | `m_bLoop` | inferred |
| `usnd::CPCSound::m_bUnknown2C` | `m_bLoop` | inferred |
| `usnd::CPCStaticSample::m_bUnknown1C` | `m_bLoop` | inferred |
| `usnd::CResObjState::m_bUnknown18` | `m_bSet2DTogether` | inferred |
| `usnd::CIdObjPtrMgr::m_bUnknown18` | `m_bActive` | inferred |
| `usnd::CWaveFileIdObj::m_fUnknown10` | `m_fVolume` | inferred |
| `usnd::CWaveFileIdObj::m_oUnknown20` | `m_oPath` | inferred |
| `usnd::CWaveFileIdObj::m_oUnknown2C` | `m_oRelativePath` | inferred |
| `usnd::CIdObjInfo::m_oUnknown2C` | `m_oRefs` | inferred |
| `usnd::CIdObjRefs::m_oUnknown0` | `m_oRefsByKey` | inferred |
| `usnd::CIdObjRefs::m_oUnknownC` | `m_oIds` | inferred |
| `usnd::CIdObjBankMgr::m_oUnknownC` | `m_oSource` | inferred |
| `usnd::CIdObjSource::m_oUnknown4` | `m_oInfos` | inferred |
| `usnd::CIdObjSource::m_oUnknown10` | `m_oObjs` | inferred |
| `usnd::CDataDirectories::m_oUnknown4` | `m_oNoDirectory` | inferred |
| `usnd::CResData::m_oUnknown14` | `m_oComment` | inferred |
| `usnd::CIdObjSource::fv_bUnknown4` | `fv_bOpenBankFile` | inferred |
| `usnd::CIdObjSource::fv_vUnknown8` | `fv_vLoadIdObjs` | inferred |
| `usnd::CPCSound::fv_bUnknown4` | `fv_bStart` | inferred |
| `usnd::CSampleDest::fv_vUnknown0` | `fv_vSetSource` | inferred |
| `usnd::CMicrophoneNotifTarget::fv_vUnknown0` | `fv_vPosChanged` | inferred |
| `usnd::CMicrophoneNotifTarget::fv_vUnknown4` | `fv_vSpeedChanged` | inferred |
| `usnd::CMicrophoneNotifTarget::fv_vUnknown8` | `fv_vOrientationChanged` | inferred |
| `usnd::CMicroFactoryNotifTarget::fv_vUnknown0` | `fv_vMicrophoneCreated` | inferred |
| `usnd::CMicroFactoryNotifTarget::fv_vUnknown4` | `fv_vMicrophoneDestroyed` | inferred |
| `usnd::CResDataNotifTarget::fv_vUnknown0` | `fv_vResObjCreated` | inferred |
| `usnd::CActorNotifTarget::fv_vUnknown0` | `fv_vRunningObjAdded` | inferred |
| `usnd::CActorNotifTarget::fv_vUnknown1` | `fv_vRunningObjRemoved` | inferred |
| `usnd::CActorNotifTarget::fv_vUnknown2` | `fv_vVarCreated` | inferred |
| `usnd::CActorNotifTarget::fv_vUnknown4` | `fv_vActorCreated` | inferred |
| `usnd::CActorNotifTarget::fv_vUnknown5` | `fv_vActorDestroyed` | inferred |
| `fv_vUnknown6` | `fv_vActorInfoChanged` | inferred |
| `usnd::CNotifTarget::fv_vUnknown1` | `fv_vNotCalled` | inferred |
| `usnd::CProgramContext::fv_vUnknown2` | `fv_vGetRunningObjsByName` | inferred |
| `FUN_00468070` | `usnd_memcpy` | by analogy |
