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
void ORB_fn_vMenuAddPage(int lId, int lBackPage);
void ORB_fn_vMenuRemovePage(int lId);
void ORB_fn_vMenuAddWindow(int lId);
void ORB_fn_vMenuRemoveWindow(int lId);
void ORB_fn_vMenuSetCurrentPage(int lId);
void ORB_fn_vMenuSetCurrentWindow(int lId);
void ORB_fn_vMenuSetCurrentOrbit(int lId);
void ORB_fn_vMenuSetCurrentDisc(int lId);
void ORB_fn_vMenuSetCurrentButtonSet(int lId);
void ORB_fn_vMenuSetCurrentButton(int lId);
int ORB_fn_lMenuGetCurrentPage(void);
int ORB_fn_lMenuGetCurrentWindow(void);
int ORB_fn_lMenuGetCurrentOrbit(void);
int ORB_fn_lMenuGetCurrentDisc(void);
int ORB_fn_lMenuGetCurrentButtonSet(void);
int ORB_fn_lMenuGetCurrentButton(void);
int ORB_fn_lMenuGetFirstWindow(void);
int ORB_fn_lMenuGetNextWindow(void);
int ORB_fn_lMenuGetPreviousWindow(void);
int ORB_fn_lMenuGetLastWindow(void);
int ORB_fn_lMenuGetNumberOfWindows(void);
void ORB_fn_vPageAddOrbit(int lId);
void ORB_fn_vMenuRemoveOrbit(int lId);
int ORB_fn_lPageGetOrbit(void);
int ORB_fn_lPageGetBackPage(void);
void ORB_fn_vWindowSetStatusFlag(unsigned char ucFlag);
void ORB_fn_vWindowResetStatusFlag(unsigned char ucFlag);
int ORB_fn_lWindowGetStatus(void);
void ORB_fn_vOrbitAddDisc(int lId);
void ORB_fn_vMenuRemoveDisc(int lId);
int ORB_fn_lOrbitGetFirstDisc(void);
int ORB_fn_lOrbitGetNextDisc(void);
int ORB_fn_lOrbitGetPreviousDisc(void);
int ORB_fn_lOrbitGetLastDisc(void);
int ORB_fn_lOrbitGetCurrentDisc(void);
int ORB_fn_lOrbitGetNumberOfDiscs(void);
void ORB_fn_vDiscAddButtonSet(int lId);
void ORB_fn_vMenuRemoveButtonSet(int lId);
int ORB_fn_lDiscGetFirstButtonSet(void);
int ORB_fn_lDiscGetNextButtonSet(void);
int ORB_fn_lDiscGetPreviousButtonSet(void);
int ORB_fn_lDiscGetLastButtonSet(void);
int ORB_fn_lDiscGetCurrentButtonSet(void);
int ORB_fn_lDiscGetNumberOfButtonSets(void);
bool ORB_fn_bButtonSetAddButton(int lId);
void ORB_fn_vMenuRemoveButton(int lId);
int ORB_fn_lButtonSetGetFirstButton(void);
int ORB_fn_lButtonSetGetNextButton(void);
int ORB_fn_lButtonSetGetPreviousButton(void);
int ORB_fn_lButtonSetGetLastButton(void);
int ORB_fn_lButtonSetGetCurrentButton(void);
int ORB_fn_lButtonSetGetNumberOfButtons(void);
void ORB_fn_vButtonSetStatusFlag(unsigned char ucFlag);
void ORB_fn_vButtonResetStatusFlag(unsigned char ucFlag);
void ORB_fn_vPageSetData(char *szName, void *hCamera, void *hTarget, void *hCenter, void *hSide);
void ORB_fn_vOrbitSetData(int lData, float xData);
void ORB_fn_vDiscSetData(char *szName, HIE_tdxHandleToSuperObject hSkin, float xStartAngle);
bool ORB_fn_bDiscSetCenterButtonData(int lId, char *szName, char *szDescription, int lType, int lData, void *hIcon, void *hInactiveIcon, float xIconSize);
void ORB_fn_vButtonSetData(char *szName, char *szDescription, int lType, float xWeight, int lData);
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
void ORB_fn_vDiscChangePointedButtonStatus(int lX, int lY, unsigned char ucFlags);
void ORB_fn_vMenuSetButtonModifiers(void *hPointed, void *hSelected, void *hSelectedPointed, int lModifier4, int lModifier5);
void ORB_fn_vMenuSetMPButtonModifiers(void *hSelectedPlayer2, void *hSelectedPointedPlayer2, void *hSelectedPlayer3, void *hSelectedPointedPlayer3, void *hSelectedPlayer4, void *hSelectedPointedPlayer4);
void ORB_fn_vButtonSetSetSeparator(HIE_tdxHandleToSuperObject hSeparator);
double ORB_fn_xButtonSetGetStartAngle(void);
int ORB_fn_lButtonGetStatus(void);
int ORB_fn_lButtonGetType(void);
int ORB_fn_lButtonGetFather(void);
int ORB_fn_lButtonGetData(void);
void *ORB_fn_hButtonGetIcon(void);
MTH3D_tdstVector *ORB_fn_p_stButtonGetIconBasePoint(void);
int ORB_fn_lButtonGetStatusFlag(unsigned char ucFlag);
MTH3D_tdstVector *ORB_fn_p_stWindowGetTopLeftCorner(void);
MTH3D_tdstVector *ORB_fn_p_stWindowGetBottomRightCorner(void);

#ifdef __cplusplus
}
#endif

#endif
