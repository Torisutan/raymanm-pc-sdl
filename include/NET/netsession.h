/* NET/netsession.h -- C functions of NET/netsession.cpp for other files. */
#ifndef NET_NETSESSION_H
#define NET_NETSESSION_H

#include "MTH/MTH3D.h"

#ifdef __cplusplus
extern "C" {
#endif

struct CUnknown004A2F40;
struct HIE_tdstSuperObject_;
long FUN_0049B370(void);
void FUN_0049B380(long lMode);
void FUN_0049B3A0(char *szText);
long FUN_0049B430(void);
void FUN_0049B450(char *szText);
long FUN_0049B470(long lGame);
long FUN_0049B500(char *szText1, char *szText2, long lNbPlayers);
long FUN_0049B590(void);
void FUN_0049B5B0(char *szText1, char *szText2);
long FUN_0049B5D0(long lGame, char *szName, char *szValue);
long FUN_0049B660(void);
void FUN_0049B6A0(void);
void FUN_0049B700(void);
long NET_fn_bIsEveryoneReady(void);
long FUN_0049B710(void);
long FUN_0049B730(void);
long FUN_0049B750(struct HIE_tdstSuperObject_ *hPerso);
void FUN_0049B780(struct HIE_tdstSuperObject_ *hPerso);
void FUN_0049B7A0(struct HIE_tdstSuperObject_ *hPerso, unsigned char ucVarId, unsigned short uwValue);
void FUN_0049B7E0(struct HIE_tdstSuperObject_ *hPerso, void *p_vVar);
void *FUN_0049B810(unsigned char ucVarId, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stSpeed, MTH3D_tdstVector *p_stUnknown);
void FUN_0049B840(struct HIE_tdstSuperObject_ *hPerso, unsigned char ucVarId, long lValue);
long FUN_0049C7F0(struct HIE_tdstSuperObject_ *hPerso);
void FUN_0049C820(struct CUnknown004A2F40 *po_Shared, unsigned long ulRank);
long FUN_0049C840(struct HIE_tdstSuperObject_ *hPerso);
long FUN_0049C870(struct HIE_tdstSuperObject_ *hPerso, long lVarId);
void FUN_0049C8A0(struct HIE_tdstSuperObject_ *hPerso);
void FUN_0049C8C0(struct HIE_tdstSuperObject_ *hPerso);
long FUN_0049C8E0(struct HIE_tdstSuperObject_ *hPerso);
long FUN_0049C900(void);
void FUN_0049c920(char *szText);
void FUN_0049c940(struct HIE_tdstSuperObject_ *hPerso, long bUnknown);
long FUN_0049C970(void);
long FUN_0049C980(void);
char FUN_0049C9A0(unsigned char ucPlayer);
char *FUN_0049CA20(unsigned char ucPlayer);
long FUN_0049CAB0(void);
float FUN_0049CAD0(void);
char FUN_0049CAF0(void);
float FUN_0049CB10(void);
void *FUN_0049CB30(size_t uiSize);
void FUN_0049CB70(void *p_vMem);

#ifdef __cplusplus
}
#endif

#endif
