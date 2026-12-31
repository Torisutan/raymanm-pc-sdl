#ifndef _MEC_MECCOL_H_
#define _MEC_MECCOL_H_

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MEC.h"
#include "MTH/MTH3D.h"

#include "SPO.h"
#include "POS.h"

extern DNM_tdstMecObstacle *g_a_stObstacle;

ACP_tdxBool MEC_fn_bCollision (int *p_lObstacle, DNM_tdstMecObstacle *p_stObstacle, DNM_tdstDynamics *p_stDynamic,
                                       HIE_tdstSuperObject *p_stSupObj, POS_tdstCompletePosition *p_stStartPosition,
                                       POS_tdstCompletePosition *p_stEndPosition, ACP_tdxBool bBackFace);
ACP_tdxBool MEC_fn_vComputeAdjustVector (MTH3D_tdstVector *p_stAdjustVector, DNM_tdstDynamics *p_stDynamic,
                                                 int lObstacle, DNM_tdstMecObstacle *p_stObstacle, int lObstacleMin);
void MEC_fn_vReportCollideActor (HIE_tdstSuperObject *hCollideSupObj, DNM_tdstMecObstacle *p_stCollideObstacle);
void MEC_fn_vReportCollision (DNM_tdstDynamics *p_stDynamic, HIE_tdstSuperObject *hSupObj,
                                      int lNbObstacle, DNM_tdstMecObstacle *a_stObstacle, int lObstacle);

void MEC_fn_vFillCollisionReport (DNM_tdstDynamics *p_stDynamic);
void MEC_fn_vEdgeAnalysis (DNM_tdstDynamics *p_stDynamic, int lObstacle,
                                   DNM_tdstMecObstacle *p_stObstacle, DNM_tdstMecObstacle *p_stGround);
void MEC_fn_vCrashAnalysis (DNM_tdstDynamics *p_stDynamic, int lObstacle, DNM_tdstMecObstacle *p_stObstacle);

#endif
