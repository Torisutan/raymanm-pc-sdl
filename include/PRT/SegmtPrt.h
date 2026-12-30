#ifndef D_THROW_PRT

#ifndef PRT_SEGMTPRT_H
#define PRT_SEGMTPRT_H

#ifdef __cplusplus
extern "C" {
#endif

 #define PRT_EXTERN

#include "PRT/PrtSyst.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtEnv.h"
#include "HDL/GmtHandl.h"
#include "GEO/color.h"

typedef struct PRT_tdstSegmentParticle_
{
  MTH_tdxReal xDeathDate;
  GEO_tdstColor stPointColor;
  GEO_tdstColor stLastPointColor;
}
  PRT_tdstSegmentParticle;

typedef struct PRT_tdstSegmentCommonData_
{
  GMT_tdxHandleToGameMaterial hMaterial;
  GEO_tdstColor stPointColor;
  GEO_tdstColor stLastPointColor;
}
  PRT_tdstSegmentCommonData;

#ifdef __cplusplus
};
#endif

#endif
#endif
