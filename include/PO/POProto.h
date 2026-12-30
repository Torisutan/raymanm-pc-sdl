#ifndef __POPROTO_H__
#define __POPROTO_H__

#include "PO/POHandl.h"
#include "GLI/VisuSet.h"
#include "PCS/PCS_Hdl.h"
#include "GEO/GeoObj.h"
#include "SPO/HieHand.h"
#include "MTH/MTH_flt.h"

#ifdef  __cplusplus
extern "C" {
#endif

#ifndef D_THROW_VISUAL_SET
extern GEO_tdxHandleToVisualSet PO_fn_hGetVisualSet(PO_tdxHandleToPhysicalObject _hPhysicalObject);
#else
#ifndef PO_fn_hGetGeometricObject
extern ACP_tdxHandleOfObject PO_fn_hGetGeometricObject(PO_tdxHandleToPhysicalObject _hPhysicalObject);
#endif
#endif

extern PCS_tdxHandleToPhysicalCollSet PO_fn_hGetCollideSet(PO_tdxHandleToPhysicalObject _hPhysicalObject);

extern GEO_tdxHandleToBoundingSphere PO_fn_hGetBoundingVolume(PO_tdxHandleToPhysicalObject _hPhysicalObject);

#ifdef  __cplusplus
}
#endif

#endif
