/* COL/IntersEd.h -- functions of COL/IntersEd.c for other files. */
#ifndef COL_INTERSED_H
#define COL_INTERSED_H
#include "MTH/MTH_Real.h"
#include "acp_base.h"

struct MTH3D_tdstVector_;
ACP_tdxBool INT_fn_bIntersectSemiAxeWithSphere(struct MTH3D_tdstVector_ *p_stVertex1, struct MTH3D_tdstVector_ *p_stVect12, struct MTH3D_tdstVector_ *p_stSphereCenter, MTH_tdxReal xSphereRadius, ACP_tdxBool *p_bBack, MTH_tdxReal *p_xT, struct MTH3D_tdstVector_ *p_stHit, struct MTH3D_tdstVector_ *p_stNormal);

#endif
