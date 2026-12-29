#ifndef _COL_COLLGOUT_H_
#define _COL_COLLGOUT_H_

#include "acp_base.h"
#include "HDL/HDL.h"

struct COL_tdstCollideObject_;

ACP_tdxBool __cdecl COL_fn_bGetSurfaceInGeometricObject(struct COL_tdstCollideObject_ *_hGeometricObject);

ACP_tdxBool __cdecl COL_fn_bGetSphereAndPointOnlyInGeometricObject(ACP_tdxHandleOfObject _hGeometricObject);

#endif
