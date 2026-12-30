#ifndef D_THROW_PRT

#ifndef PRT_POINTPRT_H
#define PRT_POINTPRT_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef PRT_GLOBALS
 #define PRT_EXTERN extern
#else
 #define PRT_EXTERN
#endif

#include "PRT/PrtSyst.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtEnv.h"
#include "HDL/GmtHandl.h"

typedef struct PRT_tdstPointParticle_
{
  MTH_tdxReal xBirthDate;
}
  PRT_tdstPointParticle;

typedef struct PRT_tdstPointCommonData_
{
  GMT_tdxHandleToGameMaterial hMaterial;
}
  PRT_tdstPointCommonData;

#ifdef __cplusplus
};
#endif

#endif
#endif
