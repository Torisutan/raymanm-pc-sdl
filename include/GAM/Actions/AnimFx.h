#ifndef RAYMAN2_GAM_ANIMFX_H
#define RAYMAN2_GAM_ANIMFX_H

#include "MTH/MTH3D.h"

struct tdstAnimEffect_
{
  MTH3D_tdstVector stShiftPhase, stShiftMax;

  MTH3D_tdstVector stShiftPlus;
};

typedef struct tdstAnimEffect_ * MS_tdxHandleToAnimEffect;

#include "GAM/InitEnum.h"
struct tdstEngineObject_;

#endif
