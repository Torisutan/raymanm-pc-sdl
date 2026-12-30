#ifndef __PCS_PROTO_H__
#define __PCS_PROTO_H__

#include "acp_base.h"
#include "HDL/HDL.h"
#include "PCS/PCS_Hdl.h"

#ifdef  __cplusplus
struct COL_tdstCollideObject_;
extern "C" {
#endif

extern struct COL_tdstCollideObject_ *PCS_fn_hGetZddGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet);

extern struct COL_tdstCollideObject_ *PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet);

extern struct COL_tdstCollideObject_ *PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet);

extern struct COL_tdstCollideObject_ *PCS_fn_hGetZdmGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet);

#ifdef  __cplusplus
}
#endif

#endif
