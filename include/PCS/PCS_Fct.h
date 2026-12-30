#ifndef __PCS_FUNCT_H__
#define __PCS_FUNCT_H__

#include "PCS/PCS_Hdl.h"
#include "HDL/HDL.h"

#ifdef __cplusplus
struct COL_tdstCollideObject_;
extern "C" {
#endif

extern struct COL_tdstCollideObject_ *PCS_fn_hGetGeoObjOfPhysicalCollSet(
                                          unsigned char                   ucZoneType,
                                          PCS_tdxHandleToPhysicalCollSet  hPhyCollSet);

#ifdef __cplusplus
};
#endif

#endif
