#ifndef GLI_VISUASET_H
#define GLI_VISUASET_H

struct GEO_tdstVisualSet_;
struct GLD_tdstViewportAttributes_;
struct MTH3D_tdstVector_;
void GLI_lSendVisualSetToViewportWithRLI2Flag(struct GLD_tdstViewportAttributes_ *_hVpt, struct GEO_tdstVisualSet_ *_hVS, struct MTH3D_tdstVector_ *_p_stCenter, long _lDrawMask, ACP_tdxHandleToRadiosity hISI, unsigned long ulSuperObjectFlag);

struct GEO_tdstVisualSet_;
struct GLD_tdstViewportAttributes_;
struct MTH3D_tdstVector_;
void GLI_fn_vSendVisualSetWithoutCameraMatrix(struct GLD_tdstViewportAttributes_ *_hVpt, struct GEO_tdstVisualSet_ *_hVS, struct MTH3D_tdstVector_ *_p_stCenter, long _lDrawMask);

#endif
