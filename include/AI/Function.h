#ifndef AI_FUNCTION_H
#define AI_FUNCTION_H
#include "HDL/GmtHandl.h"
#include "acp_base.h"

tdstNodeInterpret *__cdecl fn_p_stComputeNot(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue);

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct HIE_tdstSuperObject_ *fn_hGetNearestActorInSectorWithAnyCustombit(struct HIE_tdstSuperObject_ *_hMe, struct HIE_tdstSuperObject_ *_hSector, unsigned long _ulFilterCustomBits, long _lFuncId);
void fn_vInternGetZDxCenter(struct HIE_tdstSuperObject_ *_hCharacter, GMT_tdxMask _xMask, unsigned char _ucZoneType, ACP_tdxBool _bInGlobalCoordinates, struct MTH3D_tdstVector_ *_p_stReturnVector);
void fn_vComputeCollideResult(struct HIE_tdstSuperObject_ *hSender);

#endif
