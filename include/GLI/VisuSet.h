
#ifndef VISUALSETH
#define VISUALSETH

#include "MTH/MTH3D.h"
#include "ISI/ISI_Ext.h"
#include "GEO/GeoObj.h"

#ifdef __cplusplus
extern "C" {
#endif

  typedef struct GEO_tdstVisualSet_ *GEO_tdxHandleToVisualSet;

GEO_tdxHandleToVisualSet GLI_p_stCreateTMPVisualSet ( int lNbLOD);

GEO_tdstGeometricObject  *GLI_hGetVisualSetGeometricForADistance( GEO_tdxHandleToVisualSet p_stVSE, MTH_tdxReal xThreshold );
extern void   GLI_vGetVisualSetLOD ( GEO_tdxHandleToVisualSet p_stVisualSet, int lNumberOfLodToGet, MTH_tdxReal *p_xThreshold, GEO_tdstGeometricObject **h_stObject );

extern int    GLI_lGetVisualSetNumbertOfLOD ( GEO_tdxHandleToVisualSet p_stVisualSet );

extern void   GLI_lSendVisualSetToViewportBV2( struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, MTH3D_tdstVector *p_xCenter, MTH_tdxReal xRadiusOfSphere, int lDrawModeMask);

extern void   GLI_lSendVisualSetToViewportWithRLI2( struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstVisualSet_ *p_stVisualSet, MTH3D_tdstVector *p_xCenter, int lDrawModeMask, ACP_tdxHandleToRadiosity hISI);

extern ACP_tdxHandleToRadiosity GLI_hGetRLI ( GEO_tdxHandleToVisualSet hVisualSet, unsigned char ucIndex ) ;
extern ACP_tdxHandleToRadiosity GLI_hComputeBlendRLI (GEO_tdxHandleToVisualSet hVisualSet, unsigned char ucIndex1, unsigned char ucIndex2, ACP_tdxIndex xNumISILOD,MTH_tdxReal xPercent) ;

#ifdef __cplusplus
}
#endif
#endif

