#ifndef GLI_SPECIF_PC_DRAWOBJ_H
#define GLI_SPECIF_PC_DRAWOBJ_H
#include "HDL/HDL.h"

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct IPO_tdstInstanciatedPhysicalObject_;
long GLI_fn_lCreateShadowBuffersOfObject(struct GEO_tdstGeometricObject_ *hObject);
long GLI_fn_lCreateShadowBuffers(struct GEO_tdstGeometricObject_ *hObject);
void GLI_vResetVertexColorsForIPO(struct IPO_tdstInstanciatedPhysicalObject_ *hIPO);
void GLI_vSetScissors(struct GLD_tdstViewportAttributes_ *p_stVpt);

struct GEO_tdstGeometricObject_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstCamera_;
struct GLI_tdstMaterial_;
struct MTH3D_tdstVector_;
void GLI_vEndWorldSprites(void);
void GLI_vDoMaterialSelection(void);
void GLI_fn_vDoSpriteTextureSelection(void);
long GLI_fn_lSetViewMatrix(struct GLI_tdstCamera_ *p_stCam);
void GLI_fn_vSetLightMapUForNextObjectToDraw(void *p_v);
void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, long lDrawModeMask, unsigned long ulSuperObjectFlag);
void GLI_xClearViewingList(void);
void GLI_fn_vUpdateBuffersOfObject(ACP_tdxHandleOfObject hObject, char bNormals);
long GLI_fn_lFreeShadowBuffers(ACP_tdxHandleOfObject hObject);
void GLI_fn_vResetCurrentElement(void);
void GLI_fn_vSetGlobalAlpha(float xAlpha);
float GLI_fn_xGetGlobalAlpha(void);
void GLI_fn_vSetDrawWithEdges(unsigned char bDrawWithEdges, unsigned long ulColor, float xParam);
void GLI_vSetModifierIntensity(long lParam1, long lParam2);
void GLI_fn_vReserveSpriteVertices(long lNumberOfVertices);
long GLI_fn_lCreateBuffersOfObject(ACP_tdxHandleOfObject hObject, void *p_v);
void GLI_fn_vFreeBuffersOfObject(ACP_tdxHandleOfObject hObject);
void GLI_fn_vFillShadowBuffersOfObject(ACP_tdxHandleOfObject hObject);
void GLI_fn_vCreateFadeMaterial(void);
void GLI_fn_vInitSpriteVertices(void);
void GLI_vDrawWorldQuadOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, struct GLI_tdstMaterial_ *hMaterial);
long GLI_vDrawWorldSpriteOpt(struct MTH3D_tdstVector_ *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority);
void GLI_fn_vDrawWorldTriangle(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial);
void GLI_vDrawWorldQuadWithUVsOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, struct MTH3D_tdstVector_ *p_stD, float xU0, float xV0, float xU1, float xV1, struct GLI_tdstMaterial_ *hMaterial);
void GLI_fn_vDrawTwoWorldTriangles(struct GLD_tdstViewportAttributes_ *p_stVpt, struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct MTH3D_tdstVector_ *p_stC, float xU0, float xV0, float xU1, float xV1, struct MTH3D_tdstVector_ *p_stD, struct MTH3D_tdstVector_ *p_stE, struct MTH3D_tdstVector_ *p_stF, float xU2, float xV2, float xU3, float xV3, struct GLI_tdstMaterial_ *hMaterial);
void GLI_fn_vDrawSkyQuad(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2]);
void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial);
void GLI_fn_vDrawColoredRectangle(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor);
void GLI_fn_vDrawSegment(struct MTH3D_tdstVector_ *p_stA, struct MTH3D_tdstVector_ *p_stB, struct GLI_tdstMaterial_ *hMaterial, float xSize, struct GLD_tdstViewportAttributes_ *p_stVpt, float xAnimTime, long bFading, float xAlphaA, float xAlphaB);
void GLI_vDraw2DSpriteWithPercentAndUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial);
void GLI_fn_vCreateBuffersOfSectors(long lPass);
void GLI_fn_vCreateBuffersOfFamilies(void *p_vUnknown);
void GLI_vRemoveScissors(void);

#endif
