#ifndef  __GEO_GEOBDVOL_H
#define __GEO_GEOBDVOL_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef GEO_GLOBALS
#define __GEO_EXTERN extern
#else
#define __GEO_EXTERN
#endif

#include "GEO/GeoObj.h"
#include "MTH/MTH3D.h"
#ifdef USE_ALTIMAPS
#endif
extern void GEO_fn_vAddObjectToSphere
							(
								ACP_tdxHandleOfObject	_hGeometricObject,
								MTH3D_tdstVector		*_p_stSphereCenter,
								MTH_tdxReal				*_p_xSphereRadius
							);

static __inline
void GEO_fn_vSetMaxPointOfParallelBox( GEO_tdxHandleToParallelBox _hParallelBox, MTH3D_tdstVector* _p_stPoint)
{
	MTH3D_M_vCopyVector( &(_hParallelBox->stMaxPoint), _p_stPoint);
}

static __inline
void GEO_fn_vSetMinPointOfParallelBox(GEO_tdxHandleToParallelBox _hParallelBox,MTH3D_tdstVector* _p_stPoint)
{
	MTH3D_M_vCopyVector( & (_hParallelBox -> stMinPoint ), _p_stPoint );
}

static __inline
MTH3D_tdstVector * GEO_fn_pGetMaxPointOfParallelBox( GEO_tdxHandleToParallelBox _hParallelBox)
{
	return &(_hParallelBox->stMaxPoint);
}

static __inline
MTH3D_tdstVector * GEO_fn_pGetMinPointOfParallelBox( GEO_tdxHandleToParallelBox _hParallelBox)
{
    return &(_hParallelBox->stMinPoint);
}

static __inline
MTH3D_tdstVector *GEO_fn_pGetCenterPointOfBoundingSphere( GEO_tdxHandleToBoundingSphere _hBoundingSphere)
{
	return &(_hBoundingSphere->stCenterPoint);
}
static __inline
MTH_tdxReal GEO_fn_xGetRadiusOfBoundingSphere(GEO_tdxHandleToBoundingSphere _hBoundingSphere)
{
	return(_hBoundingSphere->xRadius);
}

#ifdef __cplusplus
};

#endif

#endif
