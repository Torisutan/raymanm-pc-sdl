#pragma once

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"

struct GLD_tdstViewportAttributes_;

struct MTH3D_tdstVector_;

long GLI_vDrawWorldPlanarSprite(struct MTH3D_tdstVector_ *pPosition,
                               struct GLI_tdstMaterial_ *pVisualMaterial,
                               float fscaleX,
                               float fscaleY,
                               struct GLD_tdstViewportAttributes_ *_p_stViewport,
                               unsigned long AnimTime);
long GLI_vDrawWorldOrthoPlanarSprite(struct MTH3D_tdstVector_ *pPosition,
                                    struct GLI_tdstMaterial_ *pVisualMaterial,
                                    float fscaleX,
                                    float fscaleY,
                                    struct GLD_tdstViewportAttributes_ *_p_stViewport,
                                    unsigned long AnimTime,
                                    struct MTH3D_tdstVector_ *p_stV1,
                                    struct MTH3D_tdstVector_ *p_stV2);

void GLI_vDisplayFrame(struct MTH3D_tdstVector_ *pPosition,
                       struct MTH3D_tdstVector_ *pDirection,
                       float Transparency,
                       struct GLD_tdstViewportAttributes_ *_p_stViewport);

int GLI_vDrawWorldSprite(
    MTH3D_tdstVector                  *pPosition,
    void                              *pVisualMaterial,
    MTH_tdxReal                        fscaleX,
    MTH_tdxReal                        fscaleY,
    GLD_tdstViewportAttributes        *_p_stViewport,
    unsigned long                      AnimTime);

struct GLD_tdstViewportAttributes_;
struct GLI_tdstMaterial_;
struct tdstFogParams_;
long GLI_vDrawWorldSpriteWithUVsOpt(MTH3D_tdstVector *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, float xU0, float xV0, float xU1, float xV1, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority);
void GLI_vSetFogParams(struct tdstFogParams_ *p_stFog);
void GLI_fn_vRefreshFogParams(void);
long GLI_fn_lBeginWrite(void);
