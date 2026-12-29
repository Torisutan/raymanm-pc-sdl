#ifndef RAYMAN2_SPO_HIEDRAW_H
#define RAYMAN2_SPO_HIEDRAW_H

#include "acp_base.h"
#include "HDL/HDL.h"
#include "SPO/HieHand.h"

extern void HIE_fn_vSendStaticWorldToViewport(
	GLD_tdxHandleToViewportAttributes _hVpt,
	HIE_tdxHandleToSuperObject   _hSprObj,
	long _DrawMask,
	long _lCullingResult
);

extern void HIE_fn_vSendCharacterToViewport(
	GLD_tdxHandleToViewportAttributes _hVpt,
	HIE_tdxHandleToSuperObject   _hSprObj,
	long _DrawMask,
	long _lCullingResult
);

extern void HIE_fn_hFindAllMirrorsInHierarchy(
	GLD_tdxHandleToViewportAttributes _hVpt ,
	HIE_tdxHandleToSuperObject   _hSprObj,
	HIE_tdxHandleToSuperObject *p_hHandleOfMirror,
	ACP_tdxHandleOfObject	*p_hHandleOfGeometricMirror,
	short *p_shNbOfMirrors,
	short shNbMaxOfMirrors
);

extern ACP_tdxBool HIE_fn_bSendSPOToFixViewport ( struct GLD_tdstViewportAttributes_ *p_stFixViewportAttr, long _lDrawMask ) ;

extern struct GEO_tdstGeometricObject_ *HIE_fn_p_stGetGeometricObjectFromSuperObject( HIE_tdxHandleToSuperObject  h_SuperObject );


POS_tdstCompletePosition *HIE_hRetrieveCurrentMatrix(void);

ACP_tdxHandleToRadiosity ISI_hComputeBlendRLI(ACP_tdxHandleToRadiosity hRLI1, ACP_tdxHandleToRadiosity hRLI2, ACP_tdxIndex xNumISILOD, float xPercent);

#endif
