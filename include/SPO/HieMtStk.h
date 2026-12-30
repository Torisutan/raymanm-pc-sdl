#ifndef __HIEMTSTK_H__
#define __HIEMTSTK_H__

#ifdef  __cplusplus
extern "C" {
#endif

#include "acp_base.h"
#include "HDL/HDL.h"
#include "GEO.h"
#include "POS.h"

#if defined(U64) || defined(NITRO)
	#define HIE_C_lMaxMatrixInStack	20
#else
	#define HIE_C_lMaxMatrixInStack	50
#endif
#define HIE_C_lStackFull 200
#define HIE_C_lStackEmpty 201

#define OK 1
#define NOK 0

extern GEO_tdxHandleToMatrix HIE_g_a_hMatrixStack[HIE_C_lMaxMatrixInStack];
extern GEO_tdxHandleToMatrix HIE_g_hCurrentMatrix ;
extern long HIE_g_lNbMatrixInStack ;

extern 
void HIE_fn_vCreateMatrixStack(void);

extern void
HIE_fn_vInitMatrixStack(void) ;

extern ACP_tdxBool
HIE_fn_bLoadIdentity(void);

extern ACP_tdxBool
HIE_fn_bPopMatrix(void);

extern GEO_tdxHandleToMatrix
GEO_fn_hCreateMatrix(void);

#define GEO_M_vCopyMatrix(a,b) {POS_fn_vCopyMatrix((a),(b));}

extern ACP_tdxBool
HIE_fn_bStoreMatrix( GEO_tdxHandleToMatrix _hMatrix );

extern ACP_tdxBool
HIE_fn_bInitCameraMatrixStack(GLD_tdxHandleToViewportAttributes _hVpt);

extern ACP_tdxBool
HIE_fn_bPushOnCameraMatrixStack(GEO_tdxHandleToMatrix _hMatrix);

extern ACP_tdxBool
HIE_fn_bPopOnCameraMatrixStack();

#ifdef  __cplusplus
}
#endif

#endif
