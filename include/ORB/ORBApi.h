/* ORB/ORBApi.h -- C functions of ORB/ORBApi.cpp for other files. */
#ifndef ORB_ORBAPI_H
#define ORB_ORBAPI_H

#include "MTH/MTH3D.h"
#include "SPO/HieHand.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void ORB_fn_vMenuInit(void);
void ORB_fn_vMenuDestroy(void);
void ORB_fn_vMenuAddPage(long lId, long lBackPage);
void ORB_fn_vMenuRemovePage(long lId);
void ORB_fn_vMenuAddWindow(long lId);
void ORB_fn_vMenuRemoveWindow(long lId);
void ORB_fn_vMenuSetCurrentPage(long lId);
void ORB_fn_vMenuSetCurrentWindow(long lId);
void ORB_fn_vMenuSetCurrentOrbit(long lId);
void ORB_fn_vMenuSetCurrentDisc(long lId);
void ORB_fn_vMenuSetCurrentButtonSet(long lId);
void ORB_fn_vMenuSetCurrentButton(long lId);
long ORB_fn_lMenuGetCurrentPage(void);
long ORB_fn_lMenuGetCurrentWindow(void);
long ORB_fn_lMenuGetCurrentOrbit(void);
long ORB_fn_lMenuGetCurrentDisc(void);
long ORB_fn_lMenuGetCurrentButtonSet(void);
long ORB_fn_lMenuGetCurrentButton(void);
long ORB_fn_lMenuGetFirstWindow(void);
long ORB_fn_lMenuGetNextWindow(void);
long ORB_fn_lMenuGetPreviousWindow(void);
long ORB_fn_lMenuGetLastWindow(void);
long ORB_fn_lMenuGetNumberOfWindows(void);
void ORB_fn_vPageAddOrbit(long lId);
void ORB_fn_vMenuRemoveOrbit(long lId);
long ORB_fn_lPageGetOrbit(void);
long ORB_fn_lPageGetBackPage(void);
void ORB_fn_vWindowSetStatusFlag(unsigned char ucFlag);
void ORB_fn_vWindowResetStatusFlag(unsigned char ucFlag);
long ORB_fn_lWindowGetStatus(void);
void ORB_fn_vOrbitAddDisc(long lId);
void ORB_fn_vMenuRemoveDisc(long lId);
long ORB_fn_lOrbitGetFirstDisc(void);
long ORB_fn_lOrbitGetNextDisc(void);
long ORB_fn_lOrbitGetPreviousDisc(void);
long ORB_fn_lOrbitGetLastDisc(void);
long ORB_fn_lOrbitGetCurrentDisc(void);
long ORB_fn_lOrbitGetNumberOfDiscs(void);
void ORB_fn_vDiscAddButtonSet(long lId);
void ORB_fn_vMenuRemoveButtonSet(long lId);
long ORB_fn_lDiscGetFirstButtonSet(void);
long ORB_fn_lDiscGetNextButtonSet(void);
long ORB_fn_lDiscGetPreviousButtonSet(void);
long ORB_fn_lDiscGetLastButtonSet(void);
long ORB_fn_lDiscGetCurrentButtonSet(void);
long ORB_fn_lDiscGetNumberOfButtonSets(void);
bool ORB_fn_bButtonSetAddButton(long lId);
void ORB_fn_vMenuRemoveButton(long lId);
long ORB_fn_lButtonSetGetFirstButton(void);
long ORB_fn_lButtonSetGetNextButton(void);
long ORB_fn_lButtonSetGetPreviousButton(void);
long ORB_fn_lButtonSetGetLastButton(void);
long ORB_fn_lButtonSetGetCurrentButton(void);
long ORB_fn_lButtonSetGetNumberOfButtons(void);
void ORB_fn_vButtonSetStatusFlag(unsigned char ucFlag);
void ORB_fn_vButtonResetStatusFlag(unsigned char ucFlag);
void ORB_fn_vPageSetData(char *szName, void *hCamera, void *hTarget, void *hCenter, void *hSide);
void ORB_fn_vOrbitSetData(long lData, float xData);
void ORB_fn_vDiscSetData(char *szName, HIE_tdxHandleToSuperObject hSkin, float xStartAngle);
bool ORB_fn_bDiscSetCenterButtonData(long lId, char *szName, char *szDescription, long lType, long lData, void *hIcon, void *hInactiveIcon, float xIconSize);
void ORB_fn_vButtonSetData(char *szName, char *szDescription, long lType, float xWeight, long lData);
void ORB_fn_vButtonSetIconData(void *hIcon, void *hInactiveIcon, float xIconSize, float xIconPosition);
void ORB_fn_vWindowSetData(char *szName, MTH3D_tdstVector *p_stTopLeft, MTH3D_tdstVector *p_stBottomRight);
char *ORB_fn_szPageGetName(void);
char *ORB_fn_szWindowGetName(void);
char *ORB_fn_szDiscGetName(void);
char *ORB_fn_szButtonGetName(void);
char *ORB_fn_szButtonGetDescription(void);
void *ORB_fn_hPageGetCameraWP(void);
void *ORB_fn_hPageGetTargetWP(void);
void *ORB_fn_hPageGetCenterWP(void);
void *ORB_fn_hPageGetSideWP(void);
HIE_tdxHandleToSuperObject ORB_fn_hMenuGetRemovedObject(void);
HIE_tdxHandleToSuperObject ORB_fn_hDiscGetSkin(void);
HIE_tdxHandleToSuperObject ORB_fn_hButtonSetGetSeparator(void);
void ORB_fn_vPageUpdate(void);
void ORB_fn_vDiscDisplay(MTH3D_tdstVector *p_stCenter, MTH3D_tdstVector *p_stY, MTH3D_tdstVector *p_stX, MTH3D_tdstVector *p_stNormal);
void ORB_fn_vDiscChangePointedButtonStatus(long lX, long lY, unsigned char ucFlags);
void ORB_fn_vMenuSetButtonModifiers(void *hPointed, void *hSelected, void *hSelectedPointed, long lModifier4, long lModifier5);
void ORB_fn_vMenuSetMPButtonModifiers(void *hSelectedPlayer2, void *hSelectedPointedPlayer2, void *hSelectedPlayer3, void *hSelectedPointedPlayer3, void *hSelectedPlayer4, void *hSelectedPointedPlayer4);
void ORB_fn_vButtonSetSetSeparator(HIE_tdxHandleToSuperObject hSeparator);
double ORB_fn_xButtonSetGetStartAngle(void);
long ORB_fn_lButtonGetStatus(void);
long ORB_fn_lButtonGetType(void);
long ORB_fn_lButtonGetFather(void);
long ORB_fn_lButtonGetData(void);
void *ORB_fn_hButtonGetIcon(void);
MTH3D_tdstVector *ORB_fn_p_stButtonGetIconBasePoint(void);
long ORB_fn_lButtonGetStatusFlag(unsigned char ucFlag);
MTH3D_tdstVector *ORB_fn_p_stWindowGetTopLeftCorner(void);
MTH3D_tdstVector *ORB_fn_p_stWindowGetBottomRightCorner(void);

#ifdef __cplusplus
}
#endif

#endif
