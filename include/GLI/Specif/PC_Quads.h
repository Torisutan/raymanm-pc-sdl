/* GLI/Specif/PC_Quads.h -- functions of GLI/Specif/PC_Quads.c for other files. */
#ifndef GLI_SPECIF_PC_QUADS_H
#define GLI_SPECIF_PC_QUADS_H

struct AGO2_BeeParticle_;
struct AGO2_LeavesParticle_;
struct AGO2_RainParticle_;
struct GEO_tdstElementIndexedTriangles_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstAligned3DVector_;
struct GLI_tdstCamera_;
struct GLI_tdstMaterial_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
void GLI_fn_vProjectPoints(struct GLI_tdstCamera_ *p_stCam, long lNbPoints, struct GLI_tdstAligned3DVector_ *p_stSource, struct GLI_tdstAligned3DVector_ *p_stDest);
void GLI_fn_vTransformPoints(long lNbPoints, struct MTH3D_tdstVector_* a_stSource, struct GLI_tdstAligned3DVector_* a_stDest, struct MAT_tdstTransformation_* p_stMatrix);
void GLI_v_StartDrawingRain(struct GLD_tdstViewportAttributes_ *_p_stViewport);
long GLI_xRefreshAnimatedTextureIfNeeded(struct GLI_tdstMaterial_ *hMaterial);
void GLI_fn_vSetQuadAxisAlongVector(struct MAT_tdstTransformation_ *p_stTransform, struct MTH3D_tdstVector_ *p_stAxis, float xSizeX, float xSizeY);
void GLI_fn_vDrawParticlesOfElement(struct GEO_tdstElementIndexedTriangles_ *p_stElement);
void GLI_vDisplaySerialParticleRain(struct GLD_tdstViewportAttributes_ *p_stViewportAttributes, struct AGO2_RainParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy);
void GLI_vDisplaySerialFlow(struct GLD_tdstViewportAttributes_ *p_stViewportAttributes, struct AGO2_RainParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy);
void GLI_v_DisplayLightning(struct GLD_tdstViewportAttributes_ *p_stViewport, struct MTH3D_tdstVector_ *p_stEnd, struct MTH3D_tdstVector_ *p_stStart, struct GLI_tdstMaterial_ *hMaterial, float xSize);
void GLI_vDisplaySerialLeaves(struct GLD_tdstViewportAttributes_ *p_stViewportAttributes, struct AGO2_LeavesParticle_ *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy);
void GLI_vDisplaySerialBees(struct GLD_tdstViewportAttributes_ *p_stViewportAttributes, struct AGO2_BeeParticle_ *_pParticleArray_, int NumberOfParticles, void *pMaterial, void *pMaterial2, float sx, float sy);
void GLI_v_StopDrawingRain(struct GLD_tdstViewportAttributes_ *_p_stViewport);

#endif
