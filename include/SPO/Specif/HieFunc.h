#ifndef __HIEFUNC_H__
#define __HIEFUNC_H__

#ifdef  __cplusplus
extern "C" {
#endif

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "SPO/HieHand.h"

extern void SPO_ReinitSuperimposedArray(void) ;
extern GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrixAtT0(HIE_tdxHandleToSuperObject _hSprObj);
extern GLI_tdxHandleToLight HIE_fn_hGetSuperObjectLight(HIE_tdxHandleToSuperObject _hSprObj);
extern void HIE_fn_vSetSuperObjectLight(HIE_tdxHandleToSuperObject _hSprObj, GLI_tdxHandleToLight _hLight);
extern void SPO_ReinitSuperimposedArray(void);
extern MTH3D_tdstVector *HIE_fn_xGetSemiLookAtVector (HIE_tdxHandleToSuperObject _hSprObj) ;
extern void HIE_fn_vGetParallelBoxFromBoundingVolume(MTH3D_tdstVector * _p_stMaxBoxPoint,
																MTH3D_tdstVector * _p_stMinBoxpoint,
																ACP_tdxHandleOfObject _hBoundingVolume);
#ifndef D_THROW_MGT
#endif
extern void HIE_fn_SO_vSetVisible( HIE_tdxHandleToSuperObject _hSO );
extern void HIE_fn_SO_vSetInvisible( HIE_tdxHandleToSuperObject _hSO );
extern ACP_tdxBool HIE_fn_SO_bIsVisible( HIE_tdxHandleToSuperObject _hSO );

#ifdef  __cplusplus
}
#endif

#endif
