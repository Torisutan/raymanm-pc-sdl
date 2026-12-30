#ifndef __SHW_FUNCT_H__
#define __SHW_FUNCT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "SPO/HieHand.h"
#include "GLD/GLD_Pub.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"

extern void SHW_fn_vDrawShadow( struct GLD_tdstViewportAttributes_ *p_stVpt,
            HIE_tdxHandleToSuperObject hHandleOfCharacter,
            HIE_tdxHandleToSuperObject _hSprObjSector,
            long SectorDrawmask
            );

extern void SHW_fn_vInitShadow(GLD_tdhDevice _hGLDDevice, int bMustAlloc);

extern void SHW_fn_vInitShadowCounter(void);

#ifdef __cplusplus
};
#endif

#endif
