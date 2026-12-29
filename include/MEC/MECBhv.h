#ifndef _MEC_MECBHV_H_
#define _MEC_MECBHV_H_

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MEC.h"
#include "MTH/MTH3D.h"
#include "SPO.h"
#include "MTH/MTH_Real.h"
#include "SPO/HieHand.h"

void __cdecl MEC_fn_vBaseObstacleManagement (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj, MTH_tdxReal xDT);
void __cdecl MEC_fn_vGiObstacleManagement (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj, MTH_tdxReal xDT);
void __cdecl MEC_fn_vGroundObstacleManagement (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj, MTH_tdxReal xDT);
void __cdecl MEC_fn_vSpiderObstacleManagement (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj, MTH_tdxReal xDT);
void __cdecl MEC_fn_vClimbObstacleManagement (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj, MTH_tdxReal xDT);
void __cdecl MEC_fn_vGroundGuess (DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT);

struct DNM_stDynamics;
void MEC_fn_vSwimObstacleManagement(struct DNM_stDynamics *p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, MTH_tdxReal xDT);

#endif
