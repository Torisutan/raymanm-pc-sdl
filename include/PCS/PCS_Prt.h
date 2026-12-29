#ifndef __PCS_PROTO_H__
#define __PCS_PROTO_H__

#include "acp_base.h"
#include "HDL/HDL.h"
#include "PCS/PCS_Hdl.h"

#ifdef  __cplusplus
struct COL_tdstCollideObject_;
extern "C" {
#endif

#include "cpa_expt.h"

extern CPA_EXPORT PCS_tdxHandleToPhysicalCollSet PCS_fn_hCreatePhysicalCollideSet();


extern struct COL_tdstCollideObject_ *PCS_fn_hGetZddGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet);

extern struct COL_tdstCollideObject_ *PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet);

extern struct COL_tdstCollideObject_ *PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet);

extern struct COL_tdstCollideObject_ *PCS_fn_hGetZdmGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet);

extern void PCS_fn_vSetZddGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet,struct COL_tdstCollideObject_ *_hGeoObj);


extern void PCS_fn_vSetZdeGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet,struct COL_tdstCollideObject_ *_hGeoObj);

extern void PCS_fn_vSetZdmGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet,struct COL_tdstCollideObject_ *_hGeoObj);


extern void PCS_fn_vSetZdrGeoObjOfPhysicalCollSet(PCS_tdxHandleToPhysicalCollSet _hPhyCollSet,struct COL_tdstCollideObject_ *_hGeoObj);

#ifdef  __cplusplus
}
#endif

#endif
