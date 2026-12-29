#ifndef GLI_SPECIF_PC_DRAWOBJ_H
#define GLI_SPECIF_PC_DRAWOBJ_H
#include "HDL/HDL.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct IPO_tdstInstanciatedPhysicalObject_;
long FUN_004128C0(struct GEO_tdstGeometricObject_ *hObject);
long FUN_00414C50(struct GEO_tdstGeometricObject_ *hObject);
void GLI_vResetVertexColorsForIPO(struct IPO_tdstInstanciatedPhysicalObject_ *hIPO);
void GLI_vSetScissors(struct GLD_tdstViewportAttributes_ *p_stVpt);

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstCamera_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;
void GLI_vEndWorldSprites(void);
void FUN_00415B20(void);
void FUN_0041F900(void);
long FUN_00413040(struct GLI_tdstCamera_ *p_stCam);
void FUN_00413240(void *p_v);
void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, long lDrawModeMask, unsigned long ulSuperObjectFlag);
void FUN_004141A0(void);
void FUN_00413000(ACP_tdxHandleOfObject hObject, char bNormals);
long FUN_00414C60(ACP_tdxHandleOfObject hObject);
void FUN_00414C70(void);
void FUN_004159E0(float xAlpha);
float FUN_00415A60(void);
void FUN_00416990(unsigned char bDrawWithEdges, unsigned long ulColor, float xParam);
void GLI_vSetModifierIntensity(long lParam1, long lParam2);
void FUN_00417A50(long lNumberOfVertices);
long FUN_00412AC0(ACP_tdxHandleOfObject hObject, void *p_v);
void FUN_00412C10(ACP_tdxHandleOfObject hObject);
void FUN_00412FD0(ACP_tdxHandleOfObject hObject);
void FUN_00417650(void);
void FUN_00417B60(void);
void GLI_vDrawWorldQuadOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, struct GLI_tdstMaterial_ *hMaterial);
long GLI_vDrawWorldSpriteOpt(struct MTH3D_tdstVector_ *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority);
void FUN_00418240(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial);
void GLI_vDrawWorldQuadWithUVsOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, float xU0, float xV0, float xU1, float xV1, struct GLI_tdstMaterial_ *hMaterial);
void FUN_00419D30(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, float xU0, float xV0, float xU1, float xV1, struct MTH3D_tdstVector_ *p_stD, struct MTH3D_tdstVector_ *p_stE, struct MTH3D_tdstVector_ *p_stF, float xU2, float xV2, float xU3, float xV3, struct GLI_tdstMaterial_ *hMaterial);
void FUN_0041C6B0(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2]);
void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial);
void FUN_0041C280(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor);
void FUN_0041AA40(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct GLI_tdstMaterial_ *hMaterial, float xSize, struct GLD_tdstViewportAttributes_ *p_stVpt, float xAnimTime, long bFading, float xAlphaA, float xAlphaB);
void GLI_vDraw2DSpriteWithPercentAndUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial);
void FUN_0042BAC0(long lPass);
void FUN_0042B910(void *p_vUnknown);
void GLI_vRemoveScissors(void);

#endif
