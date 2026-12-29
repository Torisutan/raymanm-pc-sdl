#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/SDL_Render.h"
#include "GLI/Material.h"
#include "GLI/mater_st.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "GLI/Specif/PC_DrawList.h"
#include "AGO/AGO2.h"
#include <stdlib.h>
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Particle.h"
#include "GLI/Specif/PC_Quads.h"
#include "GLI/Specif/PC_Surface.h"
#include "IPO/IPOFunct.h"
#include "ISI/ISI.h"

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */

GLI_tdstSpriteVertex      DAT_006152D4[500];             /* 0x006152D4 */
struct GLI_tdstMaterial_ *DAT_006152DC = NULL;           /* 0x006152DC */
long DAT_005AF0EC = 10000;
unsigned long DAT_006152C8 = 0;
GLI_tdstSpriteVertex     *DAT_008451F0 = DAT_006152D4;   /* 0x008451F0, the next quad: all but the colours */
GLI_tdstSpriteVertex     *DAT_008451F4 = DAT_006152D4;   /* 0x008451F4, the same: the colours */
unsigned long             DAT_008451F8;        /* 0x008451F8 */
MTH3D_tdstVector          DAT_00845200;             /* 0x00845200 */
MTH3D_tdstVector          DAT_00845210;             /* 0x00845210 */
struct GLI_tdstCamera_   *DAT_0084521C;          /* 0x0084521C */

typedef struct GLI_tdstQuadGenerator_
{
    long  lUnknown00;
    float xSizeX;
    float xSizeY;
} GLI_tdstQuadGenerator;

typedef struct GLI_tdstQuadParticle_
{
    MTH3D_tdstVector stPosition;
    long             lUnknown0C;
    GEO_tdstColor    stColor;
    unsigned char    ucState;
    unsigned char    bNewStrip;
    unsigned char    a18_ucUnknown22[18];
} GLI_tdstQuadParticle;

struct GLD_tdstViewportAttributes_ *DAT_00845220; /* 0x00845220 */
#define GLI_M_xRand(x, y) MTH_M_xRandom(x, y)

unsigned long DAT_006152B8 = 0;
extern float g_ffFrameTime;

void FUN_004254B0(void);
void FUN_00425010(void *p_vUnused, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, long lParam);
void FUN_00425730(MAT_tdstTransformation *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt);
void FUN_004255E0(MAT_tdstTransformation *p_stTransform, MAT_tdstTransformation *p_stObject, float xSizeX, float xSizeY);

/* 0x00424DD0 */
void FUN_00424DD0(struct GLI_tdstCamera_ *p_stCam, long lNbPoints, GLI_tdstAligned3DVector *p_stSource, GLI_tdstAligned3DVector *p_stDest)
{
    GLI_tdstAligned3DVector *p_stEnd;
    double xScale, xX, xY;
    long i;

    p_stEnd = p_stDest + lNbPoints;
    switch (p_stCam->lCameraMode)
    {
    case 102:
    case 103:
        for (; p_stDest < p_stEnd; p_stDest++, p_stSource++)
        {
            p_stDest->xZ = MTH_fn_fInverseOpt(p_stSource->xZ);
            xScale = (double)p_stDest->xZ * p_stCam->xScreen;
            p_stDest->xZ *= 1.0 / 4.0f;
            xX = xScale * p_stSource->xX;
            p_stDest->xX = xX * p_stCam->stScale.xX + p_stCam->stTrans.xX;
            xY = xScale * p_stSource->xY;
            p_stDest->xY = xY * p_stCam->stScale.xY + p_stCam->stTrans.xY;
        }
        break;
    case 100:
    case 101:
        for (i = 0; i < lNbPoints; i++)
        {
            p_stDest[i].xZ = 1.0f;
            xX = p_stSource[i].xX;
            p_stDest[i].xX = xX * p_stCam->stScale.xX + p_stCam->stTrans.xX;
            xY = p_stSource[i].xY;
            p_stDest[i].xY = xY * p_stCam->stScale.xY + p_stCam->stTrans.xY;
        }
        break;
    }
}

/* 0x00424ED0 */
void FUN_00424ED0(long lNbPoints, MTH3D_tdstVector* a_stSource, GLI_tdstAligned3DVector* a_stDest, MAT_tdstTransformation* p_stMatrix)
{
    GLI_tdstAligned3DVector* p_stEnd;

    p_stEnd = a_stDest + lNbPoints;
    while (a_stDest < p_stEnd)
    {
        MTH4D_M_vMulMatrixVertex((MTH3D_tdstVector*)a_stDest, &p_stMatrix->stTransformMatrix, a_stSource);
        a_stDest++;
        a_stSource++;
    }
}

/* 0x004254B0, inlined in retail in most places: draws the quads and starts again */
void FUN_004254B0(void)
{
    if (DAT_008451F8 > 0)
        GLI_fn_vDrawSprites(DAT_006152D4, DAT_008451F8, 1);
    DAT_008451F0 = DAT_008451F4 = DAT_006152D4;
    DAT_008451F8 = 0;
}

/* 0x00425730 */
void FUN_00425730(MAT_tdstTransformation *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    DAT_0084521C = *(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD;
    MAT_fn_vInvert(p_stInverse, &DAT_0084521C->stMatrix);
}

/* 0x00426620 */
double FUN_00426620(MTH3D_tdstVector *p_stVertex)
{
    MTH3D_tdstVector stCamera;
    MTH3D_tdstVector stVertex;
    MAT_tdstTransformation stInverted;
    double xX, xY, xZ;     /* retail never rounds the difference */

    MAT_fn_vInvert(&stInverted, GLI_BIG_GLOBALS->gs_st_CameraMatrix);
    POS_fn_vGetTranslationVector(&stInverted, &stCamera);
    MAT_fn_vApplyOnVertex(&stVertex, GLI_BIG_GLOBALS->gs_st_CurrentMatrix, p_stVertex);
    xX = (double)stVertex.xX - stCamera.xX;
    xY = (double)stVertex.xY - stCamera.xY;
    xZ = (double)stVertex.xZ - stCamera.xZ;
    DAT_005AF0EC = 10000;
    DAT_006152C8 = 0;
    return MTH_M_xSqrt(xY * xY + xX * xX + xZ * xZ);
}

/* 0x00427580 */
void GLI_v_StartDrawingRain(GLD_tdstViewportAttributes *_p_stViewport)
{
    GLI_tdstDrawMatrix stMatrix;

    stMatrix.a4_a4_f[0][1] = stMatrix.a4_a4_f[0][2] = stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][2] = stMatrix.a4_a4_f[1][3] = 0.0f;
    stMatrix.a4_a4_f[2][0] = stMatrix.a4_a4_f[2][1] = stMatrix.a4_a4_f[2][3] = stMatrix.a4_a4_f[3][0] = stMatrix.a4_a4_f[3][1] = stMatrix.a4_a4_f[3][2] = 0.0f;
    stMatrix.a4_a4_f[0][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[2][2] = stMatrix.a4_a4_f[3][3] = 1.0f;
    DAT_008473A0.stWorld = stMatrix;
    if (DAT_006152DC == NULL)
        GLI_xCreateMaterial(&DAT_006152DC);
}

/* 0x004276B0 */
long GLI_xRefreshAnimatedTextureIfNeeded(struct GLI_tdstMaterial_ *hMaterial)
{
    if (hMaterial != NULL && hMaterial->uwNumberOfDisplayNode > 1)
    {
        GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
        FUN_00415150(hMaterial);
    }
    return 0;
}

/* 0x00425010 */
void FUN_00425010(void *p_vUnused, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, long lParam)
{
    MAT_tdstTransformation stInverse;

    if (DAT_006152DC == NULL)
        GLI_xCreateMaterial(&DAT_006152DC);
    *DAT_006152DC = *GLI_BIG_GLOBALS->hCurrentMaterial;
    DAT_006152DC->a_stMultiMaterial[0].a2_fDynamicTrans[0] = 0.0f;
    DAT_006152DC->a_stMultiMaterial[0].a2_fDynamicTrans[1] = 0.0f;
    GLI_BIG_GLOBALS->hCurrentMaterial = DAT_006152DC;
    GLI_BIG_GLOBALS->pvUnknown_5A588 = NULL;
    FUN_0041F900();
    DAT_0084521C = *(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD;
    MAT_fn_vInvert(&stInverse, &DAT_0084521C->stMatrix);
    DAT_00845210.xX = stInverse.stTransformMatrix.stCol_0.xX * xSizeX;
    DAT_00845210.xY = stInverse.stTransformMatrix.stCol_0.xY * xSizeX;
    DAT_00845210.xZ = stInverse.stTransformMatrix.stCol_0.xZ * xSizeX;
    DAT_00845200.xX = stInverse.stTransformMatrix.stCol_1.xX * xSizeY;
    DAT_00845200.xY = stInverse.stTransformMatrix.stCol_1.xY * xSizeY;
    DAT_00845200.xZ = stInverse.stTransformMatrix.stCol_1.xZ * xSizeY;
}

/* 0x00425160 */
void FUN_00425160(MTH3D_tdstVector *p_stCenter, GEO_tdstColor *p_stColor)
{
    MTH3D_tdstVector stCenter, stInCamera;
    double xAlpha;
    float xDistance;
    unsigned long ulColor;

    MTH3D_M_vCopyVector(&stCenter, p_stCenter);
    MAT_fn_vApplyOnVertex(&stInCamera, &DAT_0084521C->stMatrix, &stCenter);
    xDistance = stInCamera.xZ * stInCamera.xZ;
    xAlpha = p_stColor->xA;
    if (xDistance <= 9.0f)
        xAlpha = 0.0f;
    else if (xDistance < 25.0f)
        xAlpha = xAlpha * ((double)xDistance - 9.0f) * 0.0625f;
    ulColor = ((((((long)(xAlpha * 255.0f) << 8) | (long)((double)p_stColor->xR * 255.0f)) << 8) | (long)((double)p_stColor->xG * 255.0f)) << 8) | (long)((double)p_stColor->xB * 255.0f);
    DAT_008451F0[0].stPosition.xX = (double)p_stCenter->xX - DAT_00845210.xX - DAT_00845200.xX;
    DAT_008451F0[0].stPosition.xY = (double)p_stCenter->xY - DAT_00845210.xY - DAT_00845200.xY;
    DAT_008451F0[0].stPosition.xZ = (double)p_stCenter->xZ - DAT_00845210.xZ - DAT_00845200.xZ;
    DAT_008451F4[0].ulColor = ulColor;
    DAT_008451F0[0].xU = 0.0f;
    DAT_008451F0[0].xV = 0.0f;
    DAT_008451F0[1].stPosition.xX = (double)DAT_00845210.xX + p_stCenter->xX - DAT_00845200.xX;
    DAT_008451F0[1].stPosition.xY = (double)DAT_00845210.xY + p_stCenter->xY - DAT_00845200.xY;
    DAT_008451F0[1].stPosition.xZ = (double)DAT_00845210.xZ + p_stCenter->xZ - DAT_00845200.xZ;
    DAT_008451F4[1].ulColor = ulColor;
    DAT_008451F0[1].xU = 1.0f;
    DAT_008451F0[1].xV = 0.0f;
    DAT_008451F0[2].stPosition.xX = (double)DAT_00845200.xX + p_stCenter->xX + DAT_00845210.xX;
    DAT_008451F0[2].stPosition.xY = (double)DAT_00845200.xY + p_stCenter->xY + DAT_00845210.xY;
    DAT_008451F0[2].stPosition.xZ = (double)DAT_00845200.xZ + p_stCenter->xZ + DAT_00845210.xZ;
    DAT_008451F4[2].ulColor = ulColor;
    DAT_008451F0[2].xU = 1.0f;
    DAT_008451F0[2].xV = 1.0f;
    DAT_008451F0[3].stPosition.xX = (double)p_stCenter->xX - DAT_00845210.xX + DAT_00845200.xX;
    DAT_008451F0[3].stPosition.xY = (double)p_stCenter->xY - DAT_00845210.xY + DAT_00845200.xY;
    DAT_008451F0[3].stPosition.xZ = (double)p_stCenter->xZ - DAT_00845210.xZ + DAT_00845200.xZ;
    DAT_008451F4[3].ulColor = ulColor;
    DAT_008451F0[3].xU = 0.0f;
    DAT_008451F0[3].xV = 1.0f;
    DAT_008451F0 += 4;
    DAT_008451F4 += 4;
    DAT_008451F8 += 4;
    if (DAT_008451F8 >= 496)
        FUN_004254B0();
}


/* 0x004255E0 */
void FUN_004255E0(MAT_tdstTransformation *p_stTransform, MAT_tdstTransformation *p_stObject, float xSizeX, float xSizeY)
{
    MTH3D_tdstVector stCross, stFront, stDirection;


    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stTransform, &stFront);
    DAT_00845200.xX = p_stObject->stTransformMatrix.stCol_2.xX;
    DAT_00845200.xY = p_stObject->stTransformMatrix.stCol_2.xY;
    DAT_00845200.xZ = p_stObject->stTransformMatrix.stCol_2.xZ;
    MTH3D_M_vCrossProductVector(&stCross, &DAT_00845200, &stDirection);
    MTH3D_M_vNormalizeVector(&DAT_00845210, &stCross);
    DAT_00845210.xX *= xSizeX;
    DAT_00845210.xY *= xSizeX;
    DAT_00845210.xZ *= xSizeX;
    DAT_00845200.xX *= xSizeY;
    DAT_00845200.xY *= xSizeY;
    DAT_00845200.xZ *= xSizeY;
}

/* 0x004276E0 */
void FUN_004276E0(MAT_tdstTransformation *p_stTransform, MTH3D_tdstVector *p_stAxis, float xSizeX, float xSizeY)
{
    MTH3D_tdstVector stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stTransform, &stFront);
    DAT_00845200.xX = p_stAxis->xX;
    DAT_00845200.xY = p_stAxis->xY;
    DAT_00845200.xZ = p_stAxis->xZ;
    MTH3D_M_vNormalizeVector(&DAT_00845200, &DAT_00845200);
    MTH3D_M_vCrossProductVector(&stCross, &DAT_00845200, &stDirection);
    MTH3D_M_vNormalizeVector(&DAT_00845210, &stCross);
    DAT_00845210.xX = DAT_00845210.xX * xSizeX;
    DAT_00845210.xY = DAT_00845210.xY * xSizeX;
    DAT_00845210.xZ = DAT_00845210.xZ * xSizeX;
    DAT_00845200.xX = DAT_00845200.xX * xSizeY;
    DAT_00845200.xY = DAT_00845200.xY * xSizeY;
    DAT_00845200.xZ = DAT_00845200.xZ * xSizeY;
}

/* 0x00425540 */
void FUN_00425540(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
{
    float xSizeX, xSizeY;
    unsigned long i;

    xSizeX = p_stGenerator->xSizeX * 10.0f;
    xSizeY = p_stGenerator->xSizeY * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_00425010(p_stGenerator, xSizeX, xSizeY, DAT_00845220, 1);
    for (i = 0; i < ulNbParticles; i++)
        FUN_00425160(&d_stParticle[i].stPosition, &d_stParticle[i].stColor);
    FUN_004254B0();
}

/* 0x00425750 */
void FUN_00425750(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
{
    MAT_tdstTransformation stInverse;
    GEO_tdstColor stDiffuse;
    double xPositionX, xPositionY, xPositionZ;
    float xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xSizeX, xSizeY;
    float xStepU, xStepV, xU, xV;
    unsigned long ulPacked, ulNbColumns, ulNbRows, ulNbFrames, ulFrame;
    long lRow;
    unsigned long ulColor, ulNbLayers, i;

    GLI_xGetMaterialDiffuseCoef((struct GLI_tdstMaterial_ *)p_stGenerator, &stDiffuse);
    ulPacked = (unsigned long)stDiffuse.xB;
    ulNbColumns = ulPacked & 0xFF;
    ulNbRows = (ulPacked >> 8) & 0xFF;
    ulNbFrames = (ulPacked >> 16) & 0xFF;
    if (ulNbColumns == 0)
        ulNbColumns = 1;
    if (ulNbRows == 0)
        ulNbRows = 1;
    if (ulNbFrames == 0)
        ulNbFrames = 1;
    xStepU = 1.0f / (double)ulNbColumns;
    xStepV = 1.0f / (double)ulNbRows;
    if (ulNbParticles == 0)
        return;
    ulFrame = (unsigned long)((double)g_ffFrameTime * 20.0f) % ulNbFrames;
    xSizeX = p_stGenerator->xSizeX * 10.0f;
    xSizeY = p_stGenerator->xSizeY * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_00425730(&stInverse, DAT_00845220);
    FUN_00425010(p_stGenerator, xSizeX, xSizeY, DAT_00845220, 1);
    xStepU = -xStepU;
    xStepV = -xStepV;
    ulNbLayers = DAT_006152B8;
    xSumX = DAT_00845210.xX + DAT_00845200.xX;
    xSumY = DAT_00845210.xY + DAT_00845200.xY;
    xSumZ = DAT_00845210.xZ + DAT_00845200.xZ;
    xDiffX = DAT_00845210.xX - DAT_00845200.xX;
    xDiffY = DAT_00845210.xY - DAT_00845200.xY;
    xDiffZ = DAT_00845210.xZ - DAT_00845200.xZ;
    for (i = 0; i < ulNbParticles; i += ulNbLayers)
    {
        if (d_stParticle[i].ucState != 2)
        {
            xPositionX = d_stParticle[i].stPosition.xX;
            xPositionY = d_stParticle[i].stPosition.xY;
            xPositionZ = d_stParticle[i].stPosition.xZ;
            lRow = ulFrame / ulNbColumns;
            xU = -((double)(ulFrame - lRow * ulNbColumns) * xStepU);
            xV = (double)lRow * xStepV + 1.0f;
            ulFrame++;
            if (ulFrame == ulNbFrames)
                ulFrame = 0;
            ulColor = ((((((long)((double)d_stParticle[i].stColor.xA * 255.0f) << 8) | (long)((double)d_stParticle[i].stColor.xR * 255.0f)) << 8) | (long)((double)d_stParticle[i].stColor.xG * 255.0f)) << 8) | (long)((double)d_stParticle[i].stColor.xB * 255.0f);
            DAT_008451F0[0].stPosition.xX = xPositionX - xSumX;
            DAT_008451F0[0].stPosition.xY = xPositionY - xSumY;
            DAT_008451F0[0].stPosition.xZ = xPositionZ - xSumZ;
            DAT_008451F4[0].ulColor = ulColor;
            DAT_008451F0[0].xU = xU;
            DAT_008451F0[0].xV = xV + xStepV;
            DAT_008451F0[1].stPosition.xX = xPositionX + xDiffX;
            DAT_008451F0[1].stPosition.xY = xPositionY + xDiffY;
            DAT_008451F0[1].stPosition.xZ = xPositionZ + xDiffZ;
            DAT_008451F4[1].ulColor = ulColor;
            DAT_008451F0[1].xU = xU - xStepU;
            DAT_008451F0[1].xV = xV + xStepV;
            DAT_008451F0[2].stPosition.xX = xPositionX + xSumX;
            DAT_008451F0[2].stPosition.xY = xPositionY + xSumY;
            DAT_008451F0[2].stPosition.xZ = xPositionZ + xSumZ;
            DAT_008451F4[2].ulColor = ulColor;
            DAT_008451F0[2].xU = xU - xStepU;
            DAT_008451F0[2].xV = xV;
            DAT_008451F0[3].stPosition.xX = xPositionX - xDiffX;
            DAT_008451F0[3].stPosition.xY = xPositionY - xDiffY;
            DAT_008451F0[3].stPosition.xZ = xPositionZ - xDiffZ;
            DAT_008451F4[3].ulColor = ulColor;
            DAT_008451F0[3].xU = xU;
            DAT_008451F0[3].xV = xV;
            DAT_008451F0 += 4;
            DAT_008451F4 += 4;
            DAT_008451F8 += 4;
            if (DAT_008451F8 >= 496)
                FUN_004254B0();
        }
    }
    FUN_004254B0();
}

/* 0x00425C30 */
void FUN_00425C30(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
{
    MAT_tdstTransformation stInverse;
    double xPositionX, xPositionY, xPositionZ;
    float xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xSizeX, xSizeY;
    unsigned long ulColor, ulNbLayers, i;
    unsigned long j;
    long bNewStrip;

    if (ulNbParticles == 0)
        return;
    xSizeX = p_stGenerator->xSizeX * 10.0f;
    xSizeY = p_stGenerator->xSizeY * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_00425730(&stInverse, DAT_00845220);
    FUN_00425010(p_stGenerator, xSizeX, xSizeY, DAT_00845220, 1);
    ulNbLayers = DAT_006152B8;
    xSumX = 0.0f;
    xSumY = 0.0f;
    xSumZ = 0.0f;
    xDiffX = 0.0f;
    xDiffY = 0.0f;
    xDiffZ = 0.0f;
    bNewStrip = 1;
for (i = 0; i < ulNbParticles; i += ulNbLayers)
{
    if (bNewStrip)
    {
        bNewStrip = 0;
        FUN_004255E0(&stInverse, (MAT_tdstTransformation *)&d_stParticle[i], xSizeX, xSizeY);
        xSumX = DAT_00845210.xX + DAT_00845200.xX;
        xSumY = DAT_00845210.xY + DAT_00845200.xY;
        xSumZ = DAT_00845210.xZ + DAT_00845200.xZ;
        xDiffX = DAT_00845210.xX - DAT_00845200.xX;
        xDiffY = DAT_00845210.xY - DAT_00845200.xY;
        xDiffZ = DAT_00845210.xZ - DAT_00845200.xZ;
    }
    if (d_stParticle[i].ucState != 2)
    {
        xPositionX = d_stParticle[i].stPosition.xX;
        xPositionY = d_stParticle[i].stPosition.xY;
        xPositionZ = d_stParticle[i].stPosition.xZ;
        ulColor = ((((((long)((double)d_stParticle[i].stColor.xA * 255.0f) << 8) | (long)((double)d_stParticle[i].stColor.xR * 255.0f)) << 8) | (long)((double)d_stParticle[i].stColor.xG * 255.0f)) << 8) | (long)((double)d_stParticle[i].stColor.xB * 255.0f);
        DAT_008451F0[0].stPosition.xX = xPositionX - xSumX;
        DAT_008451F0[0].stPosition.xY = xPositionY - xSumY;
        DAT_008451F0[0].stPosition.xZ = xPositionZ - xSumZ;
        DAT_008451F4[0].ulColor = ulColor;
        DAT_008451F0[0].xU = 0.0f;
        DAT_008451F0[0].xV = 0.0f;
        DAT_008451F0[1].stPosition.xX = xPositionX + xSumX;
        DAT_008451F0[1].stPosition.xY = xPositionY + xSumY;
        DAT_008451F0[1].stPosition.xZ = xPositionZ + xSumZ;
        DAT_008451F4[1].ulColor = ulColor;
        DAT_008451F0[1].xU = 1.0f;
        DAT_008451F0[1].xV = 0.0f;
        DAT_008451F0[2].stPosition.xX = xPositionX + xDiffX;
        DAT_008451F0[2].stPosition.xY = xPositionY + xDiffY;
        DAT_008451F0[2].stPosition.xZ = xPositionZ + xDiffZ;
        DAT_008451F4[2].ulColor = ulColor;
        DAT_008451F0[2].xU = 1.0f;
        DAT_008451F0[2].xV = 1.0f;
        DAT_008451F0[3].stPosition.xX = xPositionX - xDiffX;
        DAT_008451F0[3].stPosition.xY = xPositionY - xDiffY;
        DAT_008451F0[3].stPosition.xZ = xPositionZ - xDiffZ;
        DAT_008451F4[3].ulColor = ulColor;
        DAT_008451F0[3].xU = 0.0f;
        DAT_008451F0[3].xV = 1.0f;
        DAT_008451F0 += 4;
        DAT_008451F4 += 4;
        DAT_008451F8 += 4;
        if (DAT_008451F8 >= 496)
            FUN_004254B0();
    }
    for (j = i + 1; j <= i + ulNbLayers; j++)
    {
        if (d_stParticle[j].bNewStrip)
            bNewStrip = 1;
    }
    }
    FUN_004254B0();
}

/* 0x00426090 */
void FUN_00426090(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
{
    MAT_tdstTransformation stInverse;
    GEO_tdstColor stDiffuse;
    double xPositionX, xPositionY, xPositionZ;
    float xSumX, xSumY, xSumZ, xDiffX, xDiffY, xDiffZ;
    float xSizeX, xSizeY;
    float xStepU, xStepV, xU, xV;
    unsigned long ulPacked, ulNbColumns, ulNbRows, ulNbFrames, ulFrame;
    long lRow;
    unsigned long ulColor, ulNbLayers, i;
    unsigned long j;
    long bNewStrip;

    GLI_xGetMaterialDiffuseCoef((struct GLI_tdstMaterial_ *)p_stGenerator, &stDiffuse);
    ulPacked = (unsigned long)stDiffuse.xB;
    ulNbColumns = ulPacked & 0xFF;
    ulNbRows = (ulPacked >> 8) & 0xFF;
    ulNbFrames = (ulPacked >> 16) & 0xFF;
    if (ulNbColumns == 0)
        ulNbColumns = 1;
    if (ulNbRows == 0)
        ulNbRows = 1;
    if (ulNbFrames == 0)
        ulNbFrames = 1;
    xStepU = 1.0f / (double)ulNbColumns;
    xStepV = 1.0f / (double)ulNbRows;
    if (ulNbParticles == 0)
        return;
    ulFrame = (unsigned long)((double)g_ffFrameTime * 20.0f) % ulNbFrames;
    xSizeX = p_stGenerator->xSizeX * 10.0f;
    xSizeY = p_stGenerator->xSizeY * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    FUN_00425730(&stInverse, DAT_00845220);
    FUN_00425010(p_stGenerator, xSizeX, xSizeY, DAT_00845220, 1);
    ulNbLayers = DAT_006152B8;
    xStepU = -xStepU;
    xStepV = -xStepV;
    xSumX = 0.0f;
    xSumY = 0.0f;
    xSumZ = 0.0f;
    xDiffX = 0.0f;
    xDiffY = 0.0f;
    xDiffZ = 0.0f;
    bNewStrip = 1;
    for (i = 0; i < ulNbParticles; i += ulNbLayers)
    {
        if (bNewStrip)
        {
            bNewStrip = 0;
            FUN_004255E0(&stInverse, (MAT_tdstTransformation *)&d_stParticle[i], xSizeX, xSizeY);
            xSumX = DAT_00845210.xX + DAT_00845200.xX;
            xSumY = DAT_00845210.xY + DAT_00845200.xY;
            xSumZ = DAT_00845210.xZ + DAT_00845200.xZ;
            xDiffX = DAT_00845210.xX - DAT_00845200.xX;
            xDiffY = DAT_00845210.xY - DAT_00845200.xY;
            xDiffZ = DAT_00845210.xZ - DAT_00845200.xZ;
        }
        if (d_stParticle[i].ucState != 2)
        {
            xPositionX = d_stParticle[i].stPosition.xX;
            xPositionY = d_stParticle[i].stPosition.xY;
            xPositionZ = d_stParticle[i].stPosition.xZ;
            lRow = ulFrame / ulNbColumns;
            xU = -((double)(ulFrame - lRow * ulNbColumns) * xStepU);
            xV = (double)lRow * xStepV + 1.0f;
            ulFrame++;
            if (ulFrame == ulNbFrames)
                ulFrame = 0;
            ulColor = ((((((long)((double)d_stParticle[i].stColor.xA * 255.0f) << 8) | (long)((double)d_stParticle[i].stColor.xR * 255.0f)) << 8) | (long)((double)d_stParticle[i].stColor.xG * 255.0f)) << 8) | (long)((double)d_stParticle[i].stColor.xB * 255.0f);
            DAT_008451F0[0].stPosition.xX = xPositionX - xSumX;
            DAT_008451F0[0].stPosition.xY = xPositionY - xSumY;
            DAT_008451F0[0].stPosition.xZ = xPositionZ - xSumZ;
            DAT_008451F4[0].ulColor = ulColor;
            DAT_008451F0[0].xU = xU;
            DAT_008451F0[0].xV = xV + xStepV;
            DAT_008451F0[1].stPosition.xX = xPositionX + xDiffX;
            DAT_008451F0[1].stPosition.xY = xPositionY + xDiffY;
            DAT_008451F0[1].stPosition.xZ = xPositionZ + xDiffZ;
            DAT_008451F4[1].ulColor = ulColor;
            DAT_008451F0[1].xU = xU - xStepU;
            DAT_008451F0[1].xV = xV + xStepV;
            DAT_008451F0[2].stPosition.xX = xPositionX + xSumX;
            DAT_008451F0[2].stPosition.xY = xPositionY + xSumY;
            DAT_008451F0[2].stPosition.xZ = xPositionZ + xSumZ;
            DAT_008451F4[2].ulColor = ulColor;
            DAT_008451F0[2].xU = xU - xStepU;
            DAT_008451F0[2].xV = xV;
            DAT_008451F0[3].stPosition.xX = xPositionX - xDiffX;
            DAT_008451F0[3].stPosition.xY = xPositionY - xDiffY;
            DAT_008451F0[3].stPosition.xZ = xPositionZ - xDiffZ;
            DAT_008451F4[3].ulColor = ulColor;
            DAT_008451F0[3].xU = xU;
            DAT_008451F0[3].xV = xV;
            DAT_008451F0 += 4;
            DAT_008451F4 += 4;
            DAT_008451F8 += 4;
            if (DAT_008451F8 >= 496)
                FUN_004254B0();
        }
        for (j = i + 1; j <= i + ulNbLayers; j++)
        {
            if (d_stParticle[j].bNewStrip)
                bNewStrip = 1;
        }
    }
    FUN_004254B0();
}

typedef struct GLI_tdstQuadTriangle_
{
    float a3_a4_xPoint[3][4];
    GEO_tdstColor a3_stColor[3];
    MTH2D_tdstVector a3_stUV[3];
} GLI_tdstQuadTriangle;

typedef struct GLI_tdstQuadBuffer_
{
    unsigned long ulNbParticles;
    unsigned long a3_ulUnknown04[3];
    GLI_tdstQuadParticle a_stParticle[0x2000];
} GLI_tdstQuadBuffer;

extern struct IPO_tdstInstanciatedPhysicalObject_ *DAT_007D1168; /* 0x007D1168 */
extern float GLI_g_a512_fUnknown84B720[];                /* 0x0084B720 */
extern unsigned char DAT_0084B658;              /* 0x0084B658 */
long DAT_006152D0 = 0;
long DAT_006152CC = 0;
long DAT_005AF0F0 = 1;
unsigned long DAT_006152E0 = 0;
unsigned long DAT_006152BC = 0;
void FUN_00425540(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles);
void FUN_00425750(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles);
void FUN_00425C30(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles);

#define GLI_M_vRLIToColor(p_stDest, p_stSource, p_fTable) \
{ \
    p_stRLI = (p_stSource); \
    xR = p_stRLI->xRed * (float)(1.0f / 255.0f); \
    xG = p_stRLI->xGreen * (float)(1.0f / 255.0f); \
    xB = (double)p_stRLI->xBlue * (float)(1.0f / 255.0f); \
    if (*(long *)&xR & 0x80000000) \
        xR = 0.0f; \
    if (*(long *)&xG & 0x80000000) \
        xG = 0.0f; \
    if (xB < 0.0f) \
        xB = 0.0f; \
    xCoef = (MTH_M_xMax(xR, MTH_M_xMax(xG, xB)) + MTH_M_xMin(xR, MTH_M_xMin(xG, xB))) * 0.25f; \
    if (xCoef <= 0.5f) \
        xCoef = (p_fTable)[-(long)(xCoef * -255.0f)]; \
    else \
        xCoef = 1.0f; \
    (p_stDest)->xR = xR * xCoef * xR; \
    (p_stDest)->xG = xG * xCoef * xG; \
    (p_stDest)->xB = xB * xCoef * xB; \
    (p_stDest)->xA = (double)p_stRLI->xAlpha * (float)(1.0f / 255.0f) + 1.0f; \
    if ((p_stDest)->xR < 0.0f) \
        (p_stDest)->xR = 0.0f; \
    else if ((p_stDest)->xR > 1.0f) \
        (p_stDest)->xR = 1.0f; \
    if ((p_stDest)->xG < 0.0f) \
        (p_stDest)->xG = 0.0f; \
    else if ((p_stDest)->xG > 1.0f) \
        (p_stDest)->xG = 1.0f; \
    if ((p_stDest)->xB < 0.0f) \
        (p_stDest)->xB = 0.0f; \
    else if ((p_stDest)->xB > 1.0f) \
        (p_stDest)->xB = 1.0f; \
    if ((p_stDest)->xA < 0.0f) \
        (p_stDest)->xA = 0.0f; \
    else if ((p_stDest)->xA > 1.0f) \
        (p_stDest)->xA = 1.0f; \
}

/* 0x004266C0 */
void FUN_004266C0(GEO_tdstElementIndexedTriangles *p_stElement)
{
    GLI_tdstQuadParticle a_stParticle[0x2000];
    GLI_tdstQuadTriangle stTriangle;
    GLI_tdstQuadParticle *d_stParticle;
    GLI_tdstQuadBuffer *p_stBuffer;
    GLI_tdstQuadBuffer *p_stNewBuffer = NULL;
    MTH3D_tdstVector *d_stPoint;
    GEO_tdstTripledIndex *p_stIndex, *p_stIndexUV;
    ACP_tdst2DUVValues *d_stUV;
    void *hRLI;
    double xStepU, xNoise;
    double xDist;
    float xStepV, xScrollU, xScrollV;
    unsigned long ulNbParticles = 0;
    unsigned long ulFace;
    long bStatic = 0;
    long lA, lB, lC;
    double xCoef, xB;     /* retail never rounds the blue */
    float xR, xG;
    ISI_tdstColor *p_stRLI;

    d_stPoint = GLI_BIG_GLOBALS->p_stObj->d_stListOfPoints;
    p_stBuffer = (GLI_tdstQuadBuffer *)p_stElement->ulUnknown2C;
    if (DAT_007D1168)
        hRLI = IPO_fn_hGetRadiosity(DAT_007D1168);
    else
        hRLI = NULL;
    xDist = FUN_00426620(d_stPoint);
    DAT_006152CC = 0;
    DAT_006152B8 = 0;
    if (xDist > 5000.0f)
        return;
    DAT_006152D0 = 0;
    if (FUN_004154D0(p_stElement->hVisualMaterial))
        DAT_006152D0 = 1;
    DAT_005AF0F0 = 0;
    if (FUN_00415500(p_stElement->hVisualMaterial))
        DAT_005AF0F0 = 1;
    if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] == 0.0f && p_stElement->hVisualMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] == 0.0f)
        bStatic = 1;
    if (p_stBuffer != NULL && bStatic)
    {
        ulNbParticles = p_stBuffer->ulNbParticles;
        d_stParticle = p_stBuffer->a_stParticle;
    }
    else
    {
        if (p_stBuffer == NULL && bStatic)
        {
            p_stBuffer = (GLI_tdstQuadBuffer *)HMU_fn_p_vMalloc(sizeof(GLI_tdstQuadBuffer), 1);
            d_stParticle = p_stBuffer->a_stParticle;
            p_stNewBuffer = p_stBuffer;
            p_stElement->ulUnknown2C = (unsigned long)p_stBuffer;
        }
        else
            d_stParticle = a_stParticle;
        xStepU = p_stElement->hVisualMaterial->stDiffuse.xR;
        xStepV = p_stElement->hVisualMaterial->stDiffuse.xG;
        xNoise = p_stElement->hVisualMaterial->stAmbient.xB;
        if (xStepU <= 0.1f)
            xStepU = 0.1f;
        if (xStepV <= 0.1f)
            xStepV = 0.1f;
        p_stIndex = p_stElement->d_stListOfFacesTripled;
        p_stIndexUV = p_stElement->d_stListOfFacesTripledIndexUV;
        d_stUV = p_stElement->d_stListOfElementUV;
        xScrollU = (double)g_ffFrameTime * p_stElement->hVisualMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] * 1000.0f;
        xScrollV = (double)g_ffFrameTime * p_stElement->hVisualMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] * 1000.0f;
        for (ulFace = 0; ulFace < p_stElement->xNbFaces; ulFace++)
        {
            lA = p_stIndex->a3_xIndex[0];
            lB = p_stIndex->a3_xIndex[1];
            lC = p_stIndex->a3_xIndex[2];
            MTH3D_M_vCopyVector((MTH3D_tdstVector *)stTriangle.a3_a4_xPoint[0], &d_stPoint[lA]);
            MTH3D_M_vCopyVector((MTH3D_tdstVector *)stTriangle.a3_a4_xPoint[1], &d_stPoint[lB]);
            MTH3D_M_vCopyVector((MTH3D_tdstVector *)stTriangle.a3_a4_xPoint[2], &d_stPoint[lC]);
            if (hRLI == NULL)
            {
                stTriangle.a3_stColor[0].xR = 1.0f;
                stTriangle.a3_stColor[0].xG = 1.0f;
                stTriangle.a3_stColor[0].xB = 1.0f;
                stTriangle.a3_stColor[0].xA = 0.1f;
                stTriangle.a3_stColor[1].xR = 1.0f;
                stTriangle.a3_stColor[1].xG = 1.0f;
                stTriangle.a3_stColor[1].xB = 1.0f;
                stTriangle.a3_stColor[1].xA = 0.1f;
                stTriangle.a3_stColor[2].xR = 1.0f;
                stTriangle.a3_stColor[2].xG = 1.0f;
                stTriangle.a3_stColor[2].xB = 1.0f;
                stTriangle.a3_stColor[2].xA = 0.1f;
            }
            else
            {
                GLI_M_vRLIToColor(&stTriangle.a3_stColor[0], &ISI_fn_dGetVertexRLI(hRLI)[lA], GLI_g_a512_fUnknown84B720);
                GLI_M_vRLIToColor(&stTriangle.a3_stColor[1], &ISI_fn_dGetVertexRLI(hRLI)[lB], GLI_g_a512_fUnknown84B720);
                GLI_M_vRLIToColor(&stTriangle.a3_stColor[2], &ISI_fn_dGetVertexRLI(hRLI)[lC], GLI_g_a512_fUnknown84B720);
            }
            stTriangle.a3_stUV[0].xX = d_stUV[p_stIndexUV->a3_xIndex[0]].xU + xScrollU;
            stTriangle.a3_stUV[0].xY = d_stUV[p_stIndexUV->a3_xIndex[0]].xV + xScrollV;
            stTriangle.a3_stUV[1].xX = d_stUV[p_stIndexUV->a3_xIndex[1]].xU + xScrollU;
            stTriangle.a3_stUV[1].xY = d_stUV[p_stIndexUV->a3_xIndex[1]].xV + xScrollV;
            stTriangle.a3_stUV[2].xX = d_stUV[p_stIndexUV->a3_xIndex[2]].xU + xScrollU;
            stTriangle.a3_stUV[2].xY = d_stUV[p_stIndexUV->a3_xIndex[2]].xV + xScrollV;
            ulNbParticles += FUN_00429D60((GLI_tdstNoiseVertex *)&d_stParticle[ulNbParticles], 0x1FFF - ulNbParticles, (GLI_tdstClipTriangle *)&stTriangle, xStepU, xStepV, xNoise);
            p_stIndex++;
            p_stIndexUV++;
        }
        FUN_00429D00((GLI_tdstParticle *)d_stParticle, ulNbParticles);
        if (bStatic)
        {
            d_stParticle = p_stBuffer->a_stParticle;
            p_stNewBuffer->ulNbParticles = ulNbParticles;
        }
    }
    DAT_006152E0 += ulNbParticles;
    if ((float)xDist <= 40.0f)
        DAT_006152C8 = ulNbParticles;
    else
        DAT_006152C8 = (unsigned long)((1.0f - ((double)(float)xDist - 40.0f) * (float)(1.0f / 4960.0f)) * ulNbParticles);
    DAT_006152B8 = p_stElement->hVisualMaterial->uwNumberOfDisplayNode ? p_stElement->hVisualMaterial->uwNumberOfDisplayNode : 1;
    DAT_0084B658 = 1;
    for (DAT_006152BC = 0; DAT_006152BC < DAT_006152B8; DAT_006152BC++)
    {
        if (DAT_005AF0F0)
        {
            if (DAT_006152D0)
            {
                GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
                if (DAT_006152C8 && DAT_006152C8 > DAT_006152BC)
                    FUN_00426090((GLI_tdstQuadGenerator *)p_stElement->hVisualMaterial, &d_stParticle[DAT_006152BC], DAT_006152C8 - DAT_006152BC);
            }
            else if (DAT_006152C8 && DAT_006152C8 > DAT_006152BC)
                FUN_00425C30((GLI_tdstQuadGenerator *)p_stElement->hVisualMaterial, &d_stParticle[DAT_006152BC], DAT_006152C8 - DAT_006152BC);
        }
        else
        {
            if (DAT_006152D0)
            {
                GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
                if (DAT_006152C8 && DAT_006152C8 > DAT_006152BC)
                    FUN_00425750((GLI_tdstQuadGenerator *)p_stElement->hVisualMaterial, &d_stParticle[DAT_006152BC], DAT_006152C8 - DAT_006152BC);
            }
            else if (DAT_006152C8 && DAT_006152C8 > DAT_006152BC)
                FUN_00425540((GLI_tdstQuadGenerator *)p_stElement->hVisualMaterial, &d_stParticle[DAT_006152BC], DAT_006152C8 - DAT_006152BC);
        }
    }
    DAT_0084B658 = 0;
}

/* 0x00427870 */
void GLI_vDisplaySerialParticleRain(GLD_tdstViewportAttributes *p_stViewportAttributes, AGO2_RainParticle *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    MAT_tdstTransformation stInverse;
    double xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ, xX, xY, xZ;
    unsigned long ulColor;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    FUN_0041F900();
    if (DAT_006152DC == NULL)
        GLI_xCreateMaterial(&DAT_006152DC);
    FUN_00425730(&stInverse, p_stViewportAttributes);
    FUN_004276E0(&stInverse, (MTH3D_tdstVector *)&pParticleArray->Direction, sx, sy);
    xAxisXX = DAT_00845210.xX;
    xAxisXY = DAT_00845210.xY;
    xAxisXZ = DAT_00845210.xZ;
    xAxisZX = DAT_00845200.xX;
    xAxisZY = DAT_00845200.xY;
    xAxisZZ = DAT_00845200.xZ;
    for (i = NumberOfParticles; i != 0; i--)
    {
        if (pParticleArray->Flags == 0)
        {
            ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)pParticleArray->xTransparency, 255, 255, 255);
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            DAT_008451F0[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            DAT_008451F0[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            DAT_008451F0[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            DAT_008451F4[0].ulColor = ulColor;
            DAT_008451F0[0].xU = 1.0f;
            DAT_008451F0[0].xV = 1.0f;
            DAT_008451F0[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            DAT_008451F0[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            DAT_008451F0[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            DAT_008451F4[1].ulColor = ulColor;
            DAT_008451F0[1].xU = 0.0f;
            DAT_008451F0[1].xV = 1.0f;
            DAT_008451F0[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            DAT_008451F0[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            DAT_008451F0[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            DAT_008451F4[2].ulColor = ulColor;
            DAT_008451F0[2].xU = 0.0f;
            DAT_008451F0[2].xV = 0.0f;
            DAT_008451F0[3].stPosition.xX = (float)(xX - xAxisXX) + xAxisZX;
            DAT_008451F0[3].stPosition.xY = (float)(xY - xAxisXY) + xAxisZY;
            DAT_008451F0[3].stPosition.xZ = (float)(xZ - xAxisXZ) + xAxisZZ;
            DAT_008451F4[3].ulColor = ulColor;
            DAT_008451F0[3].xU = 1.0f;
            DAT_008451F0[3].xV = 0.0f;
            DAT_008451F0 += 4;
            DAT_008451F4 += 4;
            DAT_008451F8 += 4;
        }
        if (DAT_008451F8 >= 496)
            FUN_004254B0();
        pParticleArray++;
    }
    FUN_004254B0();
}

/* 0x00427CA0 */
void GLI_vDisplaySerialFlow(GLD_tdstViewportAttributes *p_stViewportAttributes, AGO2_RainParticle *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    MAT_tdstTransformation stInverse;
    double xX, xY, xZ;
    float xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ;
    unsigned long ulColor;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    FUN_0041F900();
    FUN_00425730(&stInverse, p_stViewportAttributes);
    xAxisXX = stInverse.stTransformMatrix.stCol_0.xX * sx;
    xAxisXY = stInverse.stTransformMatrix.stCol_0.xY * sx;
    xAxisXZ = stInverse.stTransformMatrix.stCol_0.xZ * sx;
    xAxisZX = stInverse.stTransformMatrix.stCol_1.xX * sy;
    xAxisZY = stInverse.stTransformMatrix.stCol_1.xY * sy;
    xAxisZZ = stInverse.stTransformMatrix.stCol_1.xZ * sy;
    for (i = NumberOfParticles; i != 0; i--)
    {
        if (pParticleArray->Flags == 0)
        {
            ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)pParticleArray->xTransparency, 255, 255, 255);
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            DAT_008451F0[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            DAT_008451F0[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            DAT_008451F0[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            DAT_008451F4[0].ulColor = ulColor;
            DAT_008451F0[0].xU = 1.0f;
            DAT_008451F0[0].xV = 1.0f;
            DAT_008451F0[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            DAT_008451F0[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            DAT_008451F0[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            DAT_008451F4[1].ulColor = ulColor;
            DAT_008451F0[1].xU = 0.0f;
            DAT_008451F0[1].xV = 1.0f;
            DAT_008451F0[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            DAT_008451F0[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            DAT_008451F0[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            DAT_008451F4[2].ulColor = ulColor;
            DAT_008451F0[2].xU = 0.0f;
            DAT_008451F0[2].xV = 0.0f;
            DAT_008451F0[3].stPosition.xX = (float)(xX - xAxisXX) + xAxisZX;
            DAT_008451F0[3].stPosition.xY = (float)(xY - xAxisXY) + xAxisZY;
            DAT_008451F0[3].stPosition.xZ = (float)(xZ - xAxisXZ) + xAxisZZ;
            DAT_008451F4[3].ulColor = ulColor;
            DAT_008451F0[3].xU = 1.0f;
            DAT_008451F0[3].xV = 0.0f;
            DAT_008451F0 += 4;
            DAT_008451F4 += 4;
            DAT_008451F8 += 4;
        }
        if (DAT_008451F8 >= 496)
            FUN_004254B0();
        pParticleArray++;
    }
    FUN_004254B0();
}

/* 0x00428090 */
void GLI_v_DisplayLightning(GLD_tdstViewportAttributes *p_stViewport, MTH3D_tdstVector *p_stEnd, MTH3D_tdstVector *p_stStart, struct GLI_tdstMaterial_ *hMaterial, float xSize)
{
    GLI_tdstDrawMatrix stMatrix;
    MAT_tdstTransformation stInverse;
    MTH3D_tdstVector stDelta, stStep, stPrevious, stCurrent, stNew, stDirection, stBranch;
    unsigned long ulColor, ulBranchColor;
    double xLength, xAlpha;
    float xAmplitude;
    long i;

    stMatrix.a4_a4_f[0][1] = stMatrix.a4_a4_f[0][2] = stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][2] = stMatrix.a4_a4_f[1][3] = 0.0f;
    stMatrix.a4_a4_f[2][0] = stMatrix.a4_a4_f[2][1] = stMatrix.a4_a4_f[2][3] = stMatrix.a4_a4_f[3][0] = stMatrix.a4_a4_f[3][1] = stMatrix.a4_a4_f[3][2] = 0.0f;
    stMatrix.a4_a4_f[0][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[2][2] = stMatrix.a4_a4_f[3][3] = 1.0f;
    DAT_008473A0.stWorld = stMatrix;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    FUN_0041F900();
    if (DAT_006152DC == NULL)
        GLI_xCreateMaterial(&DAT_006152DC);
    MTH3D_M_vSubVector(&stDelta, p_stEnd, p_stStart);
    MTH3D_M_vCopyVector(&stStep, &stDelta);
    stStep.xX = stStep.xX * (float)(1.0f / 7.0f);
    stStep.xY = stStep.xY * (float)(1.0f / 7.0f);
    stStep.xZ = stStep.xZ * (float)(1.0f / 7.0f);
    xLength = MTH3D_M_xNormVector(&stDelta);
    xAmplitude = xLength * (float)(1.0f / 14.0f);
    {
        double xInverse = 1.0f / xLength;

        MTH3D_M_vMulScalarVector(&stDelta, xInverse, &stDelta);
    }
    FUN_00425730(&stInverse, p_stViewport);
    MTH3D_M_vCopyVector(&stPrevious, p_stStart);
    MTH3D_M_vCopyVector(&stCurrent, &stPrevious);
    xAlpha = GLI_M_xRand(0.0f, 255.0f);
    GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha * (float)(1.0f / 255.0f);
    ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)xAlpha, 255, 255, 255);
    ulBranchColor = GLI_M_ulColorOfBytes((unsigned char)(long)(xAlpha * 0.1f), 255, 255, 255);
    for (i = 0; i < 7; i++)
    {
        MTH3D_M_vAddVector(&stNew, &stCurrent, &stStep);
        MTH3D_M_vCopyVector(&stCurrent, &stNew);
        if (i != 6)
        {
            stNew.xX += GLI_M_xRand(-xAmplitude, xAmplitude);
            stNew.xY += GLI_M_xRand(-xAmplitude, xAmplitude);
        }
        MTH3D_M_vSubVector(&stDirection, &stNew, &stPrevious);
        {
            double xInverse = 1.0f / MTH3D_M_xNormVector(&stDirection);

            MTH3D_M_vMulScalarVector(&stDirection, xInverse, &stDirection);
        }
        FUN_004276E0(&stInverse, &stDirection, xSize, 1.0f);
        DAT_008451F0[0].stPosition.xX = stPrevious.xX - DAT_00845210.xX;
        DAT_008451F0[0].stPosition.xY = stPrevious.xY - DAT_00845210.xY;
        DAT_008451F0[0].stPosition.xZ = stPrevious.xZ - DAT_00845210.xZ;
        DAT_008451F4[0].ulColor = ulColor;
        DAT_008451F0[0].xU = 0.0f;
        DAT_008451F0[0].xV = 0.0f;
        DAT_008451F0[1].stPosition.xX = stPrevious.xX + DAT_00845210.xX;
        DAT_008451F0[1].stPosition.xY = stPrevious.xY + DAT_00845210.xY;
        DAT_008451F0[1].stPosition.xZ = stPrevious.xZ + DAT_00845210.xZ;
        DAT_008451F4[1].ulColor = ulColor;
        DAT_008451F0[1].xU = 1.0f;
        DAT_008451F0[1].xV = 0.0f;
        DAT_008451F0[2].stPosition.xX = stNew.xX + DAT_00845210.xX;
        DAT_008451F0[2].stPosition.xY = stNew.xY + DAT_00845210.xY;
        DAT_008451F0[2].stPosition.xZ = stNew.xZ + DAT_00845210.xZ;
        DAT_008451F4[2].ulColor = ulColor;
        DAT_008451F0[2].xU = 1.0f;
        DAT_008451F0[2].xV = 1.0f;
        DAT_008451F0[3].stPosition.xX = stNew.xX - DAT_00845210.xX;
        DAT_008451F0[3].stPosition.xY = stNew.xY - DAT_00845210.xY;
        DAT_008451F0[3].stPosition.xZ = stNew.xZ - DAT_00845210.xZ;
        DAT_008451F4[3].ulColor = ulColor;
        DAT_008451F0[3].xU = 0.0f;
        DAT_008451F0[3].xV = 1.0f;
        DAT_008451F0 += 4;
        DAT_008451F4 += 4;
        DAT_008451F8 += 4;
        if (i != 6)
        {
            MTH3D_M_vCopyVector(&stBranch, &stNew);
            stBranch.xX += GLI_M_xRand((double)xAmplitude * -2.0f, (double)xAmplitude * 2.0f);
            stBranch.xY += GLI_M_xRand((double)xAmplitude * -2.0f, (double)xAmplitude * 2.0f);
            stBranch.xZ += GLI_M_xRand((double)xAmplitude * -2.0f, -xAmplitude);
            DAT_008451F0[0].stPosition.xX = stNew.xX - DAT_00845210.xX;
            DAT_008451F0[0].stPosition.xY = stNew.xY - DAT_00845210.xY;
            DAT_008451F0[0].stPosition.xZ = stNew.xZ - DAT_00845210.xZ;
            DAT_008451F4[0].ulColor = ulColor;
            DAT_008451F0[0].xU = 0.0f;
            DAT_008451F0[0].xV = 0.0f;
            DAT_008451F0[1].stPosition.xX = stNew.xX + DAT_00845210.xX;
            DAT_008451F0[1].stPosition.xY = stNew.xY + DAT_00845210.xY;
            DAT_008451F0[1].stPosition.xZ = stNew.xZ + DAT_00845210.xZ;
            DAT_008451F4[1].ulColor = ulColor;
            DAT_008451F0[1].xU = 1.0f;
            DAT_008451F0[1].xV = 0.0f;
            DAT_008451F0[2].stPosition.xX = stBranch.xX + DAT_00845210.xX;
            DAT_008451F0[2].stPosition.xY = stBranch.xY + DAT_00845210.xY;
            DAT_008451F0[2].stPosition.xZ = stBranch.xZ + DAT_00845210.xZ;
            DAT_008451F4[2].ulColor = ulBranchColor;
            DAT_008451F0[2].xU = 1.0f;
            DAT_008451F0[2].xV = 1.0f;
            DAT_008451F0[3].stPosition.xX = stBranch.xX - DAT_00845210.xX;
            DAT_008451F0[3].stPosition.xY = stBranch.xY - DAT_00845210.xY;
            DAT_008451F0[3].stPosition.xZ = stBranch.xZ - DAT_00845210.xZ;
            DAT_008451F4[3].ulColor = ulBranchColor;
            DAT_008451F0[3].xU = 0.0f;
            DAT_008451F0[3].xV = 1.0f;
            DAT_008451F0 += 4;
            DAT_008451F4 += 4;
            DAT_008451F8 += 4;
        }
        MTH3D_M_vCopyVector(&stPrevious, &stNew);
        if (DAT_008451F8 >= 492)
            FUN_004254B0();
    }
    FUN_004254B0();
}

/* 0x004289F0 */
void GLI_vDisplaySerialLeaves(GLD_tdstViewportAttributes *p_stViewportAttributes, AGO2_LeavesParticle *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    double xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ, xX, xY, xZ;
    unsigned long ulColor;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    FUN_0041F900();
    for (i = NumberOfParticles; i != 0; i--)
    {
        if (pParticleArray->Flags == 0)
        {
            ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)pParticleArray->xTransparency, 255, 255, 255);
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            xAxisXX = pParticleArray->UsedV1.xX;
            xAxisXY = pParticleArray->UsedV1.xY;
            xAxisXZ = pParticleArray->UsedV1.xZ;
            xAxisZX = pParticleArray->UsedV2.xX;
            xAxisZY = pParticleArray->UsedV2.xY;
            xAxisZZ = pParticleArray->UsedV2.xZ;
            DAT_008451F0[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            DAT_008451F0[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            DAT_008451F0[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            DAT_008451F4[0].ulColor = ulColor;
            DAT_008451F0[0].xU = 1.0f;
            DAT_008451F0[0].xV = 1.0f;
            DAT_008451F0[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            DAT_008451F0[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            DAT_008451F0[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            DAT_008451F4[1].ulColor = ulColor;
            DAT_008451F0[1].xU = 0.0f;
            DAT_008451F0[1].xV = 1.0f;
            DAT_008451F0[2].stPosition.xX = xAxisZX + xAxisXX + xX;
            DAT_008451F0[2].stPosition.xY = xAxisZY + xAxisXY + xY;
            DAT_008451F0[2].stPosition.xZ = xAxisZZ + xAxisXZ + xZ;
            DAT_008451F4[2].ulColor = ulColor;
            DAT_008451F0[2].xU = 0.0f;
            DAT_008451F0[2].xV = 0.0f;
            DAT_008451F0[3].stPosition.xX = (float)(xX - xAxisXX) + xAxisZX;
            DAT_008451F0[3].stPosition.xY = (float)(xY - xAxisXY) + xAxisZY;
            DAT_008451F0[3].stPosition.xZ = (float)(xZ - xAxisXZ) + xAxisZZ;
            DAT_008451F4[3].ulColor = ulColor;
            DAT_008451F0[3].xU = 1.0f;
            DAT_008451F0[3].xV = 0.0f;
            DAT_008451F0 += 4;
            DAT_008451F4 += 4;
            DAT_008451F8 += 4;
        }
        if (DAT_008451F8 >= 496)
            FUN_004254B0();
        pParticleArray++;
    }
    FUN_004254B0();
}

/* 0x00428D60 */
void GLI_vDisplaySerialBees(GLD_tdstViewportAttributes *p_stViewportAttributes, struct AGO2_BeeParticle_ *_pParticleArray_, int NumberOfParticles, void *pMaterial, void *pMaterial2, float sx, float sy)
{
    MAT_tdstTransformation stInverse;
    MTH3D_tdstVector stUp, stWing;
    AGO2_BeeParticle *pParticleArray;
    double xX, xY, xZ, xHeight;
    float xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial2;
    FUN_0041F900();
    GLI_v_StartDrawingRain(p_stViewportAttributes);
    FUN_00425730(&stInverse, p_stViewportAttributes);
    xAxisXX = stInverse.stTransformMatrix.stCol_0.xX * sx;
    xAxisXY = stInverse.stTransformMatrix.stCol_0.xY * sx;
    xAxisXZ = stInverse.stTransformMatrix.stCol_0.xZ * sx;
    xAxisZX = stInverse.stTransformMatrix.stCol_1.xX * sy;
    xAxisZY = stInverse.stTransformMatrix.stCol_1.xY * sy;
    xAxisZZ = stInverse.stTransformMatrix.stCol_1.xZ * sy;
    pParticleArray = _pParticleArray_;
    for (i = NumberOfParticles; i != 0; i--)
    {
        if (pParticleArray->Flags == 0)
        {
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            DAT_008451F0[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            DAT_008451F0[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            DAT_008451F0[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            DAT_008451F4[0].ulColor = 0xFFFFFFFF;
            DAT_008451F0[0].xU = 1.0f;
            DAT_008451F0[0].xV = 1.0f;
            DAT_008451F0[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            DAT_008451F0[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            DAT_008451F0[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            DAT_008451F4[1].ulColor = 0xFFFFFFFF;
            DAT_008451F0[1].xU = 0.0f;
            DAT_008451F0[1].xV = 1.0f;
            DAT_008451F0[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            DAT_008451F0[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            DAT_008451F0[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            DAT_008451F4[2].ulColor = 0xFFFFFFFF;
            DAT_008451F0[2].xU = 0.0f;
            DAT_008451F0[2].xV = 0.0f;
            DAT_008451F0[3].stPosition.xX = (float)(xX - xAxisXX) + xAxisZX;
            DAT_008451F0[3].stPosition.xY = (float)(xY - xAxisXY) + xAxisZY;
            DAT_008451F0[3].stPosition.xZ = (float)(xZ - xAxisXZ) + xAxisZZ;
            DAT_008451F4[3].ulColor = 0xFFFFFFFF;
            DAT_008451F0[3].xU = 1.0f;
            DAT_008451F0[3].xV = 0.0f;
            DAT_008451F0 += 4;
            DAT_008451F4 += 4;
            DAT_008451F8 += 4;
        }
        if (DAT_008451F8 >= 496)
            FUN_004254B0();
        pParticleArray++;
    }
    FUN_004254B0();
    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    FUN_0041F900();
    GLI_v_StartDrawingRain(p_stViewportAttributes);
    stUp.xX = 0.0f;
    stUp.xY = 0.0f;
    stUp.xZ = -1.0f;
    pParticleArray = _pParticleArray_;
    for (i = NumberOfParticles; i != 0; i--)
    {
        if (pParticleArray->Flags == 0)
        {
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            MTH3D_M_vCrossProductVector(&stWing, (MTH3D_tdstVector *)&pParticleArray->PreviousPosition, &stUp);
            xHeight = GLI_M_xRand((double)sx * -1.0f, sx);
            xAxisXX = pParticleArray->Direction.xX * sx;
            xAxisXY = pParticleArray->Direction.xY * sx;
            xAxisXZ = pParticleArray->Direction.xZ * sx;
            stWing.xX = (double)stWing.xX * sx * 3.0f;
            stWing.xY = (double)stWing.xY * sx * 3.0f;
            stWing.xZ = (double)stWing.xZ * sx * 3.0f;
            DAT_008451F0[0].stPosition.xX = xX - xAxisXX;
            DAT_008451F0[0].stPosition.xY = xY - xAxisXY;
            DAT_008451F0[0].stPosition.xZ = xZ - xAxisXZ;
            DAT_008451F4[0].ulColor = 0xFFFFFFFF;
            DAT_008451F0[0].xU = 1.0f;
            DAT_008451F0[0].xV = 1.0f;
            DAT_008451F0[1].stPosition.xX = xX + xAxisXX;
            DAT_008451F0[1].stPosition.xY = xY + xAxisXY;
            DAT_008451F0[1].stPosition.xZ = xZ + xAxisXZ;
            DAT_008451F4[1].ulColor = 0xFFFFFFFF;
            DAT_008451F0[1].xU = 0.0f;
            DAT_008451F0[1].xV = 1.0f;
            DAT_008451F0[2].stPosition.xX = xX + stWing.xX + xAxisXX;
            DAT_008451F0[2].stPosition.xY = xY + stWing.xY + xAxisXY;
            DAT_008451F0[2].stPosition.xZ = xZ + stWing.xZ + xAxisXZ + xHeight;
            DAT_008451F4[2].ulColor = 0xFFFFFFFF;
            DAT_008451F0[2].xU = 0.0f;
            DAT_008451F0[2].xV = 0.0f;
            DAT_008451F0[3].stPosition.xX = (float)(xX - xAxisXX) + stWing.xX;
            DAT_008451F0[3].stPosition.xY = (float)(xY - xAxisXY) + stWing.xY;
            DAT_008451F0[3].stPosition.xZ = (double)(float)(xZ - xAxisXZ) + stWing.xZ + xHeight;
            DAT_008451F4[3].ulColor = 0xFFFFFFFF;
            DAT_008451F0[3].xU = 1.0f;
            DAT_008451F0[3].xV = 0.0f;
            DAT_008451F0 += 4;
            DAT_008451F4 += 4;
            DAT_008451F8 += 4;
            DAT_008451F0[0].stPosition.xX = xX - xAxisXX;
            DAT_008451F0[0].stPosition.xY = xY - xAxisXY;
            DAT_008451F0[0].stPosition.xZ = xZ - xAxisXZ;
            DAT_008451F4[0].ulColor = 0xFFFFFFFF;
            DAT_008451F0[0].xU = 1.0f;
            DAT_008451F0[0].xV = 1.0f;
            DAT_008451F0[1].stPosition.xX = xX + xAxisXX;
            DAT_008451F0[1].stPosition.xY = xY + xAxisXY;
            DAT_008451F0[1].stPosition.xZ = xZ + xAxisXZ;
            DAT_008451F4[1].ulColor = 0xFFFFFFFF;
            DAT_008451F0[1].xU = 0.0f;
            DAT_008451F0[1].xV = 1.0f;
            DAT_008451F0[2].stPosition.xX = (float)(xX + xAxisXX) - stWing.xX;
            DAT_008451F0[2].stPosition.xY = (float)(xY + xAxisXY) - stWing.xY;
            DAT_008451F0[2].stPosition.xZ = (double)(float)(xZ + xAxisXZ) - stWing.xZ + xHeight;
            DAT_008451F4[2].ulColor = 0xFFFFFFFF;
            DAT_008451F0[2].xU = 0.0f;
            DAT_008451F0[2].xV = 0.0f;
            DAT_008451F0[3].stPosition.xX = (float)(xX - xAxisXX) - stWing.xX;
            DAT_008451F0[3].stPosition.xY = (float)(xY - xAxisXY) - stWing.xY;
            DAT_008451F0[3].stPosition.xZ = (double)(float)(xZ - xAxisXZ) - stWing.xZ + xHeight;
            DAT_008451F4[3].ulColor = 0xFFFFFFFF;
            DAT_008451F0[3].xU = 1.0f;
            DAT_008451F0[3].xV = 0.0f;
            DAT_008451F0 += 4;
            DAT_008451F4 += 4;
            DAT_008451F8 += 4;
        }
        if (DAT_008451F8 >= 492)
            FUN_004254B0();
        pParticleArray++;
    }
    FUN_004254B0();
}

void GLI_v_StopDrawingRain(GLD_tdstViewportAttributes *_p_stViewport)
{
}
