#ifndef __HIDCARD_H__
#define __HIDCARD_H__

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MEC/dnmmecid.h"

#ifdef __cplusplus
extern "C" {
#endif

  DNM_tdeMechanicsID DNM_fn_eIdentityCardGetType(DNM_tdxHandleToMecIdentityCard _hCurrent);

#ifdef __cplusplus
}
#endif

#endif
