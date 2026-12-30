#if !defined(__AIPROTO_H__)
#define __AIPROTO_H__

#include "AI.h"

#if defined(__cplusplus)
extern "C"
{
#endif

#define _WP_D_DEFINE_WAYPOINTS_
#undef _WP_D_DEFINE_WAYPOINTS_

#include "GAM/InitEnum.h"

void fn_vTestUnusedComport();

struct AI_tdstMind_ *fn_pstAllocMind(void);
void fn_vFirstInitAIMemory(void);

void fn_vReinitAI(AI_tdxHandleToMind p_stMind);
void fn_vReinitAIWithFlags(AI_tdxHandleToMind p_stMind,enum tdeObjectTreeInit_ eObjIniType);
ACP_tdxBool fn_bDoIntelligencePerso(HIE_tdxHandleToSuperObject p_SuperObjPerso);
ACP_tdxBool fn_bDoReflexPerso(HIE_tdxHandleToSuperObject p_SuperObjPerso);
void fn_vSecondPassOfMindLoading(AI_tdxHandleToMind p_stMind,ACP_tdxBool _bPersoInFix,enum tdeObjectTreeInit_ _eObjectInit);

void fn_vSimulateMindAllocationFromAnotherMind(AI_tdxHandleToMind p_stMindSrc,AI_tdxHandleToMind p_stMindDst);
unsigned long fn_ulGetSizeOfMindWithoutAIModel(AI_tdxHandleToMind p_stMind);

void AI_fn_vInsertDsgVarInSAI(AI_tdxHandleToMind p_stMind);

void fn_vReinitAIComport(AI_tdxHandleToMind p_stMind);
void fn_vReInitAllDynamicActors(void);

#define AI_C_ActionMalloc  0
#define AI_C_ActionRealloc 1
#define AI_C_ActionFree    2

#undef EXTERN
#undef extern
#define EXTERN extern

EXTERN unsigned char AI_g_ucMemoryBlockUsed;

void AI_fn_vFirstInit(void);

#if defined(__cplusplus)
}
#endif

#endif
