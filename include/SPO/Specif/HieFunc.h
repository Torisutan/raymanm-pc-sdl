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
extern GLI_tdxHandleToLight HIE_fn_hGetSuperObjectLight(HIE_tdxHandleToSuperObject _hSprObj);
extern void SPO_ReinitSuperimposedArray(void);
#ifndef D_THROW_MGT
#endif

#ifdef  __cplusplus
}
#endif

#endif
