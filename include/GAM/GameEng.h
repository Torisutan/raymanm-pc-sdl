#if !defined(__GAMEENG_H__)
#define __GAMEENG_H__

#if _MSC_VER >= 1000
#pragma once
#endif

#include "GAM/Header.h"
#include "SPO/HieHand.h"
#include "acp_base.h"
#include "MTH/MTH_flt.h"

#if defined(__cplusplus)
extern "C"
{
#endif

EXTERN HIE_tdxHandleToSuperObject gp_stActualWorld;

EXTERN HIE_tdxHandleToSuperObject gp_stDynamicWorld;
EXTERN HIE_tdxHandleToSuperObject SECT_hFatherSector;
EXTERN HIE_tdxHandleToSuperObject gp_stInactiveDynamicWorld;

EXTERN unsigned char g_ucIsEdInGhostMode;
EXTERN struct GLI_tdstLight_ *gp_stLight;

EXTERN HIE_tdxHandleToSuperObject g_a_hSOCurrentMainSector[4];
EXTERN HIE_tdxHandleToSuperObject g_hSOPreviousMainSector;

void fn_vDisplayAll(unsigned char _ucViewPortIndex);
void fn_vEngine(void);

extern void fn_vReputCharacterSuperObjectAtTheWorld(HIE_tdxHandleToSuperObject h_SupObject);
extern void fn_vDestructAllFatherSonLinks(void);

extern void fn_vTreatCameraHierarchy(HIE_tdxHandleToSuperObject hSuperObj,ACP_tdxBool bForcedActivity);

extern long GAM_fn_lGetNbPersoActive();
extern unsigned char GAM_fn_bIsCharacterActive(HIE_tdxHandleToSuperObject hSuperObj);

#if defined(USE_PROFILER)
#endif

#if defined(ACTIVE_EDITOR)
#endif

struct HIE_tdstSuperObject_;
void fn_vTreatCharactersInSector(struct HIE_tdstSuperObject_ *hCharacter);
void fn_vSendBackGroundColor(struct HIE_tdstSuperObject_ *_hSprObjSector);

#if defined(__cplusplus)
}
#endif

#endif
