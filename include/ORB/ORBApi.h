/* ORB/ORBApi.h -- C functions of ORB/ORBApi.cpp for other files. */
#ifndef ORB_ORBAPI_H
#define ORB_ORBAPI_H

#include "MTH/MTH3D.h"
#include "SPO/HieHand.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void FUN_0054F7D0(void);
void FUN_0054F800(void);
void FUN_0054F820(long lId, long lBackPage);
void FUN_0054F840(long lId);
void FUN_0054F860(long lId);
void FUN_0054F880(long lId);
void FUN_0054F8A0(long lId);
void FUN_0054F8C0(long lId);
void FUN_0054F8E0(long lId);
void FUN_0054F900(long lId);
void FUN_0054F920(long lId);
void FUN_0054F940(long lId);
long FUN_0054F960(void);
long FUN_0054F980(void);
long FUN_0054F9A0(void);
long FUN_0054F9C0(void);
long FUN_0054F9E0(void);
long FUN_0054FA00(void);
long FUN_0054FA20(void);
long FUN_0054FA40(void);
long FUN_0054FA60(void);
long FUN_0054FA80(void);
long FUN_0054FAA0(void);
void FUN_0054FAB0(long lId);
void FUN_0054FAD0(long lId);
long FUN_0054FAF0(void);
long FUN_0054FB10(void);
void FUN_0054FB20(unsigned char ucFlag);
void FUN_0054FB40(unsigned char ucFlag);
long FUN_0054FB60(void);
void FUN_0054FB70(long lId);
void FUN_0054FB90(long lId);
long FUN_0054FBB0(void);
long FUN_0054FBD0(void);
long FUN_0054FBF0(void);
long FUN_0054FC10(void);
long FUN_0054FC30(void);
long FUN_0054FC50(void);
void FUN_0054FC70(long lId);
void FUN_0054FC90(long lId);
long FUN_0054FCB0(void);
long FUN_0054FCD0(void);
long FUN_0054FCF0(void);
long FUN_0054FD10(void);
long FUN_0054FD30(void);
long FUN_0054FD50(void);
bool FUN_0054FD70(long lId);
void FUN_0054FD90(long lId);
long FUN_0054FDB0(void);
long FUN_0054FDD0(void);
long FUN_0054FDF0(void);
long FUN_0054FE10(void);
long FUN_0054FE30(void);
long FUN_0054FE50(void);
void FUN_0054FE70(unsigned char ucFlag);
void FUN_0054FE90(unsigned char ucFlag);
void FUN_0054FEB0(char *szName, void *hCamera, void *hTarget, void *hCenter, void *hSide);
void FUN_0054FF00(long lUnknownC, float xUnknown10);
void FUN_0054FF20(char *szName, HIE_tdxHandleToSuperObject hSkin, float xStartAngle);
bool FUN_0054FFA0(long lId, char *szName, char *szDescription, long lType, long lData, void *hUnknown48, void *hUnknown4C, float xUnknown1C);
void FUN_00550050(char *szName, char *szDescription, long lType, float xUnknown10, long lData);
void FUN_005500A0(void *hUnknown48, void *hUnknown4C, float xUnknown1C, float xUnknown20);
void FUN_005500E0(char *szName, MTH3D_tdstVector *p_stTopLeft, MTH3D_tdstVector *p_stBottomRight);
char *FUN_00550150(void);
char *FUN_00550160(void);
char *FUN_00550170(void);
char *FUN_00550180(void);
char *FUN_00550190(void);
void *FUN_005501A0(void);
void *FUN_005501B0(void);
void *FUN_005501C0(void);
void *FUN_005501D0(void);
HIE_tdxHandleToSuperObject FUN_005501E0(void);
HIE_tdxHandleToSuperObject FUN_005501F0(void);
HIE_tdxHandleToSuperObject FUN_00550200(void);
void FUN_00550210(void);
void FUN_00550400(MTH3D_tdstVector *p_stCenter, MTH3D_tdstVector *p_stY, MTH3D_tdstVector *p_stX, MTH3D_tdstVector *p_stNormal);
void FUN_00550C10(long lX, long lY, unsigned char ucFlags);
void FUN_00550D10(void *hUnknown68, void *hUnknown6C, void *hUnknown70, long lUnknown8C, long lUnknown90);
void FUN_00550D60(void *hUnknown74, void *hUnknown78, void *hUnknown7C, void *hUnknown80, void *hUnknown84, void *hUnknown88);
void FUN_00550DC0(HIE_tdxHandleToSuperObject hSeparator);
double FUN_00550DE0(void);
long FUN_00550E00(void);
long FUN_00550E10(void);
long FUN_00550E20(void);
long FUN_00550E30(void);
MTH3D_tdstVector *FUN_00550E40(void);
long FUN_00550E50(unsigned char ucFlag);
MTH3D_tdstVector *FUN_00550E70(void);
MTH3D_tdstVector *FUN_00550E80(void);

#ifdef __cplusplus
}
#endif

#endif
