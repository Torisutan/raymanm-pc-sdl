#ifndef __GMTPROTO_H__
#define __GMTPROTO_H__

#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MTH/MTH3D.h"
#include "MEC/hMecMatC.h"

#ifdef  __cplusplus
extern "C" {
#endif

typedef	struct GMT_tdstCollideMaterial_
{
	short			wTypeOfZone;
	GMT_tdxMask		xIdentifier;
	MTH3D_tdstVector	stDirection;
	MTH_tdxReal		xCoeff;
	unsigned short	wTypeForAi;
} GMT_tdstCollideMaterial;

typedef struct GMT_tdstGameMaterial_
{
	SND_tdxHandleToSoundMaterial			hSoundMaterial;
	GMT_tdxHandleToCollideMaterial			hCollideMaterial ;

#ifdef SECTOR_IN_GMT
	HIE_tdxHandleToSuperObject				hSectorMaterial ;
#endif
} GMT_tdstGameMaterial ;

#define GMT_C_InvalidSoundMaterial ((SND_tdxHandleToSoundMaterial)(-1))
#define GMT_C_InvalidCollideMaterial ((GMT_tdxHandleToCollideMaterial)(-1))
#define GMT_C_ulInvalidHandle (GMT_tdxHandleToGameMaterial)(0xcdcdcdcd)

#define	GMT_C_wZDM (short)0
#define GMT_C_wZDR (short)1
#define GMT_C_wZDE (short)2
#define GMT_C_wZDD (short)3

extern void GMT_fn_vInitFor3DOS();

extern void GMT_fn_vInitGameMaterialErrorAndMemory(void);

extern unsigned long GMT_fn_b_ulIsValid(GMT_tdxHandleToGameMaterial _hMaterial);

extern ACP_tdxBool GMT_fn_xTestCollideMaterialTypeOfIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat,
									unsigned short _uwType);

extern ACP_tdxBool GMT_fn_xTestCollideIdentifierTypeOfGameMaterial(GMT_tdxHandleToGameMaterial _hGameMat,
														unsigned short _uwType);

extern ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifier(GMT_tdxHandleToCollideMaterial _hCollideMat,
														GMT_tdxMask _xType);

extern ACP_tdxBool GMT_fn_xMultipleTestCollideIdentifierFromGameMaterial(GMT_tdxHandleToGameMaterial _hGameMat,
																	GMT_tdxMask _xType);

extern void GMT_fn_vResetEntireMask(GMT_tdxMask* _p_xMask);

#if !defined(U64) && !defined(NITRO)
#endif

#ifdef  __cplusplus
}
#endif

#endif
