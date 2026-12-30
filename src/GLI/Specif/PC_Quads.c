#include "GLI/Specif/SDL_Render.h"
#include "GLI/Material.h"
#include "GLI/mater_st.h"
#include "AGO/AGO2.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Particle.h"
#include "GLI/Specif/PC_Quads.h"
#include "IPO/IPOFunct.h"
#include "ISI/ISI.h"

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */

GLI_tdstSpriteVertex      GLI_g_a500_stQuadVertex[500];             /* 0x006152D4 */
struct GLI_tdstMaterial_ *GLI_g_hQuadMaterial = NULL;           /* 0x006152DC */
long GLI_g_lMaxNbParticles = 10000;
unsigned long GLI_g_ulNbParticlesToDisplay = 0;
GLI_tdstSpriteVertex     *GLI_g_p_stNextQuad = GLI_g_a500_stQuadVertex;   /* 0x008451F0, the next quad: all but the colours */
GLI_tdstSpriteVertex     *GLI_g_p_stNextQuadColor = GLI_g_a500_stQuadVertex;   /* 0x008451F4, the same: the colours */
unsigned long             GLI_g_ulNbQuadVertices;        /* 0x008451F8 */
MTH3D_tdstVector          GLI_g_stQuadAxisY;             /* 0x00845200 */
MTH3D_tdstVector          GLI_g_stQuadAxisX;             /* 0x00845210 */
struct GLI_tdstCamera_   *GLI_g_p_stQuadCamera;          /* 0x0084521C */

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

struct GLD_tdstViewportAttributes_ *GLI_g_p_stCurrentViewport; /* 0x00845220 */
#define GLI_M_xRand(x, y) MTH_M_xRandom(x, y)

unsigned long GLI_g_ulNbParticleTextures = 0;
extern float g_ffFrameTime;

/* 0x00424DD0 */
void GLI_fn_vProjectPoints(struct GLI_tdstCamera_ *p_stCam, long lNbPoints, GLI_tdstAligned3DVector *p_stSource, GLI_tdstAligned3DVector *p_stDest)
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
void GLI_fn_vTransformPoints(long lNbPoints, MTH3D_tdstVector* a_stSource, GLI_tdstAligned3DVector* a_stDest, MAT_tdstTransformation* p_stMatrix)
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
void GLI_fn_vFlushQuads(void)
{
    if (GLI_g_ulNbQuadVertices > 0)
        GLI_fn_vDrawSprites(GLI_g_a500_stQuadVertex, GLI_g_ulNbQuadVertices, 1);
    GLI_g_p_stNextQuad = GLI_g_p_stNextQuadColor = GLI_g_a500_stQuadVertex;
    GLI_g_ulNbQuadVertices = 0;
}

/* 0x00425730 */
void GLI_fn_vSetQuadCamera(MAT_tdstTransformation *p_stInverse, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stQuadCamera = *(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD;
    MAT_fn_vInvert(p_stInverse, &GLI_g_p_stQuadCamera->stMatrix);
}

/* 0x00426620 */
double GLI_fn_xGetDistanceToCamera(MTH3D_tdstVector *p_stVertex)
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
    GLI_g_lMaxNbParticles = 10000;
    GLI_g_ulNbParticlesToDisplay = 0;
    return MTH_M_xSqrt(xY * xY + xX * xX + xZ * xZ);
}

/* 0x00427580 */
void GLI_v_StartDrawingRain(GLD_tdstViewportAttributes *_p_stViewport)
{
    GLI_tdstDrawMatrix stMatrix;

    stMatrix.a4_a4_f[0][1] = stMatrix.a4_a4_f[0][2] = stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][2] = stMatrix.a4_a4_f[1][3] = 0.0f;
    stMatrix.a4_a4_f[2][0] = stMatrix.a4_a4_f[2][1] = stMatrix.a4_a4_f[2][3] = stMatrix.a4_a4_f[3][0] = stMatrix.a4_a4_f[3][1] = stMatrix.a4_a4_f[3][2] = 0.0f;
    stMatrix.a4_a4_f[0][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[2][2] = stMatrix.a4_a4_f[3][3] = 1.0f;
    GLI_g_stRenderStates.stWorld = stMatrix;
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
}

/* 0x004276B0 */
long GLI_xRefreshAnimatedTextureIfNeeded(struct GLI_tdstMaterial_ *hMaterial)
{
    if (hMaterial != NULL && hMaterial->uwNumberOfDisplayNode > 1)
    {
        GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
        GLI_xRefreshAnimatedTexture(hMaterial);
    }
    return 0;
}

/* 0x00425010 */
void GLI_fn_vBeginParticleQuads(void *p_vUnused, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, long lParam)
{
    MAT_tdstTransformation stInverse;

    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    *GLI_g_hQuadMaterial = *GLI_BIG_GLOBALS->hCurrentMaterial;
    GLI_g_hQuadMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[0] = 0.0f;
    GLI_g_hQuadMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[1] = 0.0f;
    GLI_BIG_GLOBALS->hCurrentMaterial = GLI_g_hQuadMaterial;
    GLI_BIG_GLOBALS->d_xLightMapU = NULL;
    GLI_fn_vDoSpriteTextureSelection();
    GLI_g_p_stQuadCamera = *(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD;
    MAT_fn_vInvert(&stInverse, &GLI_g_p_stQuadCamera->stMatrix);
    GLI_g_stQuadAxisX.xX = stInverse.stTransformMatrix.stCol_0.xX * xSizeX;
    GLI_g_stQuadAxisX.xY = stInverse.stTransformMatrix.stCol_0.xY * xSizeX;
    GLI_g_stQuadAxisX.xZ = stInverse.stTransformMatrix.stCol_0.xZ * xSizeX;
    GLI_g_stQuadAxisY.xX = stInverse.stTransformMatrix.stCol_1.xX * xSizeY;
    GLI_g_stQuadAxisY.xY = stInverse.stTransformMatrix.stCol_1.xY * xSizeY;
    GLI_g_stQuadAxisY.xZ = stInverse.stTransformMatrix.stCol_1.xZ * xSizeY;
}

/* 0x00425160 */
void GLI_fn_vAddParticleQuad(MTH3D_tdstVector *p_stCenter, GEO_tdstColor *p_stColor)
{
    MTH3D_tdstVector stCenter, stInCamera;
    double xAlpha;
    float xDistance;
    unsigned long ulColor;

    MTH3D_M_vCopyVector(&stCenter, p_stCenter);
    MAT_fn_vApplyOnVertex(&stInCamera, &GLI_g_p_stQuadCamera->stMatrix, &stCenter);
    xDistance = stInCamera.xZ * stInCamera.xZ;
    xAlpha = p_stColor->xA;
    if (xDistance <= 9.0f)
        xAlpha = 0.0f;
    else if (xDistance < 25.0f)
        xAlpha = xAlpha * ((double)xDistance - 9.0f) * 0.0625f;
    ulColor = ((((((long)(xAlpha * 255.0f) << 8) | (long)((double)p_stColor->xR * 255.0f)) << 8) | (long)((double)p_stColor->xG * 255.0f)) << 8) | (long)((double)p_stColor->xB * 255.0f);
    GLI_g_p_stNextQuad[0].stPosition.xX = (double)p_stCenter->xX - GLI_g_stQuadAxisX.xX - GLI_g_stQuadAxisY.xX;
    GLI_g_p_stNextQuad[0].stPosition.xY = (double)p_stCenter->xY - GLI_g_stQuadAxisX.xY - GLI_g_stQuadAxisY.xY;
    GLI_g_p_stNextQuad[0].stPosition.xZ = (double)p_stCenter->xZ - GLI_g_stQuadAxisX.xZ - GLI_g_stQuadAxisY.xZ;
    GLI_g_p_stNextQuadColor[0].ulColor = ulColor;
    GLI_g_p_stNextQuad[0].xU = 0.0f;
    GLI_g_p_stNextQuad[0].xV = 0.0f;
    GLI_g_p_stNextQuad[1].stPosition.xX = (double)GLI_g_stQuadAxisX.xX + p_stCenter->xX - GLI_g_stQuadAxisY.xX;
    GLI_g_p_stNextQuad[1].stPosition.xY = (double)GLI_g_stQuadAxisX.xY + p_stCenter->xY - GLI_g_stQuadAxisY.xY;
    GLI_g_p_stNextQuad[1].stPosition.xZ = (double)GLI_g_stQuadAxisX.xZ + p_stCenter->xZ - GLI_g_stQuadAxisY.xZ;
    GLI_g_p_stNextQuadColor[1].ulColor = ulColor;
    GLI_g_p_stNextQuad[1].xU = 1.0f;
    GLI_g_p_stNextQuad[1].xV = 0.0f;
    GLI_g_p_stNextQuad[2].stPosition.xX = (double)GLI_g_stQuadAxisY.xX + p_stCenter->xX + GLI_g_stQuadAxisX.xX;
    GLI_g_p_stNextQuad[2].stPosition.xY = (double)GLI_g_stQuadAxisY.xY + p_stCenter->xY + GLI_g_stQuadAxisX.xY;
    GLI_g_p_stNextQuad[2].stPosition.xZ = (double)GLI_g_stQuadAxisY.xZ + p_stCenter->xZ + GLI_g_stQuadAxisX.xZ;
    GLI_g_p_stNextQuadColor[2].ulColor = ulColor;
    GLI_g_p_stNextQuad[2].xU = 1.0f;
    GLI_g_p_stNextQuad[2].xV = 1.0f;
    GLI_g_p_stNextQuad[3].stPosition.xX = (double)p_stCenter->xX - GLI_g_stQuadAxisX.xX + GLI_g_stQuadAxisY.xX;
    GLI_g_p_stNextQuad[3].stPosition.xY = (double)p_stCenter->xY - GLI_g_stQuadAxisX.xY + GLI_g_stQuadAxisY.xY;
    GLI_g_p_stNextQuad[3].stPosition.xZ = (double)p_stCenter->xZ - GLI_g_stQuadAxisX.xZ + GLI_g_stQuadAxisY.xZ;
    GLI_g_p_stNextQuadColor[3].ulColor = ulColor;
    GLI_g_p_stNextQuad[3].xU = 0.0f;
    GLI_g_p_stNextQuad[3].xV = 1.0f;
    GLI_g_p_stNextQuad += 4;
    GLI_g_p_stNextQuadColor += 4;
    GLI_g_ulNbQuadVertices += 4;
    if (GLI_g_ulNbQuadVertices >= 496)
        GLI_fn_vFlushQuads();
}

/* 0x004255E0 */
void GLI_fn_vSetQuadAxisAlongMatrix(MAT_tdstTransformation *p_stTransform, MAT_tdstTransformation *p_stObject, float xSizeX, float xSizeY)
{
    MTH3D_tdstVector stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stTransform, &stFront);
    GLI_g_stQuadAxisY.xX = p_stObject->stTransformMatrix.stCol_2.xX;
    GLI_g_stQuadAxisY.xY = p_stObject->stTransformMatrix.stCol_2.xY;
    GLI_g_stQuadAxisY.xZ = p_stObject->stTransformMatrix.stCol_2.xZ;
    MTH3D_M_vCrossProductVector(&stCross, &GLI_g_stQuadAxisY, &stDirection);
    MTH3D_M_vNormalizeVector(&GLI_g_stQuadAxisX, &stCross);
    GLI_g_stQuadAxisX.xX *= xSizeX;
    GLI_g_stQuadAxisX.xY *= xSizeX;
    GLI_g_stQuadAxisX.xZ *= xSizeX;
    GLI_g_stQuadAxisY.xX *= xSizeY;
    GLI_g_stQuadAxisY.xY *= xSizeY;
    GLI_g_stQuadAxisY.xZ *= xSizeY;
}

/* 0x004276E0 */
void GLI_fn_vSetQuadAxisAlongVector(MAT_tdstTransformation *p_stTransform, MTH3D_tdstVector *p_stAxis, float xSizeX, float xSizeY)
{
    MTH3D_tdstVector stCross, stFront, stDirection;

    MTH3D_M_vSetVectorElements(&stFront, 0.0f, 0.0f, -1.0f);
    MAT_fn_vApplyOnVector(&stDirection, p_stTransform, &stFront);
    GLI_g_stQuadAxisY.xX = p_stAxis->xX;
    GLI_g_stQuadAxisY.xY = p_stAxis->xY;
    GLI_g_stQuadAxisY.xZ = p_stAxis->xZ;
    MTH3D_M_vNormalizeVector(&GLI_g_stQuadAxisY, &GLI_g_stQuadAxisY);
    MTH3D_M_vCrossProductVector(&stCross, &GLI_g_stQuadAxisY, &stDirection);
    MTH3D_M_vNormalizeVector(&GLI_g_stQuadAxisX, &stCross);
    GLI_g_stQuadAxisX.xX = GLI_g_stQuadAxisX.xX * xSizeX;
    GLI_g_stQuadAxisX.xY = GLI_g_stQuadAxisX.xY * xSizeX;
    GLI_g_stQuadAxisX.xZ = GLI_g_stQuadAxisX.xZ * xSizeX;
    GLI_g_stQuadAxisY.xX = GLI_g_stQuadAxisY.xX * xSizeY;
    GLI_g_stQuadAxisY.xY = GLI_g_stQuadAxisY.xY * xSizeY;
    GLI_g_stQuadAxisY.xZ = GLI_g_stQuadAxisY.xZ * xSizeY;
}

/* 0x00425540 */
void GLI_fn_vDisplayParticles(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
{
    float xSizeX, xSizeY;
    unsigned long i;

    xSizeX = p_stGenerator->xSizeX * 10.0f;
    xSizeY = p_stGenerator->xSizeY * 10.0f;
    if (xSizeX <= 0.0f)
        xSizeX = 0.01f;
    if (xSizeY <= 0.0f)
        xSizeY = 0.01f;
    GLI_fn_vBeginParticleQuads(p_stGenerator, xSizeX, xSizeY, GLI_g_p_stCurrentViewport, 1);
    for (i = 0; i < ulNbParticles; i++)
        GLI_fn_vAddParticleQuad(&d_stParticle[i].stPosition, &d_stParticle[i].stColor);
    GLI_fn_vFlushQuads();
}

/* 0x00425750 */
void GLI_fn_vDisplayAnimatedParticles(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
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
    GLI_fn_vSetQuadCamera(&stInverse, GLI_g_p_stCurrentViewport);
    GLI_fn_vBeginParticleQuads(p_stGenerator, xSizeX, xSizeY, GLI_g_p_stCurrentViewport, 1);
    xStepU = -xStepU;
    xStepV = -xStepV;
    ulNbLayers = GLI_g_ulNbParticleTextures;
    xSumX = GLI_g_stQuadAxisX.xX + GLI_g_stQuadAxisY.xX;
    xSumY = GLI_g_stQuadAxisX.xY + GLI_g_stQuadAxisY.xY;
    xSumZ = GLI_g_stQuadAxisX.xZ + GLI_g_stQuadAxisY.xZ;
    xDiffX = GLI_g_stQuadAxisX.xX - GLI_g_stQuadAxisY.xX;
    xDiffY = GLI_g_stQuadAxisX.xY - GLI_g_stQuadAxisY.xY;
    xDiffZ = GLI_g_stQuadAxisX.xZ - GLI_g_stQuadAxisY.xZ;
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
            GLI_g_p_stNextQuad[0].stPosition.xX = xPositionX - xSumX;
            GLI_g_p_stNextQuad[0].stPosition.xY = xPositionY - xSumY;
            GLI_g_p_stNextQuad[0].stPosition.xZ = xPositionZ - xSumZ;
            GLI_g_p_stNextQuadColor[0].ulColor = ulColor;
            GLI_g_p_stNextQuad[0].xU = xU;
            GLI_g_p_stNextQuad[0].xV = xV + xStepV;
            GLI_g_p_stNextQuad[1].stPosition.xX = xPositionX + xDiffX;
            GLI_g_p_stNextQuad[1].stPosition.xY = xPositionY + xDiffY;
            GLI_g_p_stNextQuad[1].stPosition.xZ = xPositionZ + xDiffZ;
            GLI_g_p_stNextQuadColor[1].ulColor = ulColor;
            GLI_g_p_stNextQuad[1].xU = xU - xStepU;
            GLI_g_p_stNextQuad[1].xV = xV + xStepV;
            GLI_g_p_stNextQuad[2].stPosition.xX = xPositionX + xSumX;
            GLI_g_p_stNextQuad[2].stPosition.xY = xPositionY + xSumY;
            GLI_g_p_stNextQuad[2].stPosition.xZ = xPositionZ + xSumZ;
            GLI_g_p_stNextQuadColor[2].ulColor = ulColor;
            GLI_g_p_stNextQuad[2].xU = xU - xStepU;
            GLI_g_p_stNextQuad[2].xV = xV;
            GLI_g_p_stNextQuad[3].stPosition.xX = xPositionX - xDiffX;
            GLI_g_p_stNextQuad[3].stPosition.xY = xPositionY - xDiffY;
            GLI_g_p_stNextQuad[3].stPosition.xZ = xPositionZ - xDiffZ;
            GLI_g_p_stNextQuadColor[3].ulColor = ulColor;
            GLI_g_p_stNextQuad[3].xU = xU;
            GLI_g_p_stNextQuad[3].xV = xV;
            GLI_g_p_stNextQuad += 4;
            GLI_g_p_stNextQuadColor += 4;
            GLI_g_ulNbQuadVertices += 4;
            if (GLI_g_ulNbQuadVertices >= 496)
                GLI_fn_vFlushQuads();
        }
    }
    GLI_fn_vFlushQuads();
}

/* 0x00425C30 */
void GLI_fn_vDisplayOrientedParticles(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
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
    GLI_fn_vSetQuadCamera(&stInverse, GLI_g_p_stCurrentViewport);
    GLI_fn_vBeginParticleQuads(p_stGenerator, xSizeX, xSizeY, GLI_g_p_stCurrentViewport, 1);
    ulNbLayers = GLI_g_ulNbParticleTextures;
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
        GLI_fn_vSetQuadAxisAlongMatrix(&stInverse, (MAT_tdstTransformation *)&d_stParticle[i], xSizeX, xSizeY);
        xSumX = GLI_g_stQuadAxisX.xX + GLI_g_stQuadAxisY.xX;
        xSumY = GLI_g_stQuadAxisX.xY + GLI_g_stQuadAxisY.xY;
        xSumZ = GLI_g_stQuadAxisX.xZ + GLI_g_stQuadAxisY.xZ;
        xDiffX = GLI_g_stQuadAxisX.xX - GLI_g_stQuadAxisY.xX;
        xDiffY = GLI_g_stQuadAxisX.xY - GLI_g_stQuadAxisY.xY;
        xDiffZ = GLI_g_stQuadAxisX.xZ - GLI_g_stQuadAxisY.xZ;
    }
    if (d_stParticle[i].ucState != 2)
    {
        xPositionX = d_stParticle[i].stPosition.xX;
        xPositionY = d_stParticle[i].stPosition.xY;
        xPositionZ = d_stParticle[i].stPosition.xZ;
        ulColor = ((((((long)((double)d_stParticle[i].stColor.xA * 255.0f) << 8) | (long)((double)d_stParticle[i].stColor.xR * 255.0f)) << 8) | (long)((double)d_stParticle[i].stColor.xG * 255.0f)) << 8) | (long)((double)d_stParticle[i].stColor.xB * 255.0f);
        GLI_g_p_stNextQuad[0].stPosition.xX = xPositionX - xSumX;
        GLI_g_p_stNextQuad[0].stPosition.xY = xPositionY - xSumY;
        GLI_g_p_stNextQuad[0].stPosition.xZ = xPositionZ - xSumZ;
        GLI_g_p_stNextQuadColor[0].ulColor = ulColor;
        GLI_g_p_stNextQuad[0].xU = 0.0f;
        GLI_g_p_stNextQuad[0].xV = 0.0f;
        GLI_g_p_stNextQuad[1].stPosition.xX = xPositionX + xSumX;
        GLI_g_p_stNextQuad[1].stPosition.xY = xPositionY + xSumY;
        GLI_g_p_stNextQuad[1].stPosition.xZ = xPositionZ + xSumZ;
        GLI_g_p_stNextQuadColor[1].ulColor = ulColor;
        GLI_g_p_stNextQuad[1].xU = 1.0f;
        GLI_g_p_stNextQuad[1].xV = 0.0f;
        GLI_g_p_stNextQuad[2].stPosition.xX = xPositionX + xDiffX;
        GLI_g_p_stNextQuad[2].stPosition.xY = xPositionY + xDiffY;
        GLI_g_p_stNextQuad[2].stPosition.xZ = xPositionZ + xDiffZ;
        GLI_g_p_stNextQuadColor[2].ulColor = ulColor;
        GLI_g_p_stNextQuad[2].xU = 1.0f;
        GLI_g_p_stNextQuad[2].xV = 1.0f;
        GLI_g_p_stNextQuad[3].stPosition.xX = xPositionX - xDiffX;
        GLI_g_p_stNextQuad[3].stPosition.xY = xPositionY - xDiffY;
        GLI_g_p_stNextQuad[3].stPosition.xZ = xPositionZ - xDiffZ;
        GLI_g_p_stNextQuadColor[3].ulColor = ulColor;
        GLI_g_p_stNextQuad[3].xU = 0.0f;
        GLI_g_p_stNextQuad[3].xV = 1.0f;
        GLI_g_p_stNextQuad += 4;
        GLI_g_p_stNextQuadColor += 4;
        GLI_g_ulNbQuadVertices += 4;
        if (GLI_g_ulNbQuadVertices >= 496)
            GLI_fn_vFlushQuads();
    }
    for (j = i + 1; j <= i + ulNbLayers; j++)
    {
        if (d_stParticle[j].bNewStrip)
            bNewStrip = 1;
    }
    }
    GLI_fn_vFlushQuads();
}

/* 0x00426090 */
void GLI_fn_vDisplayAnimatedOrientedParticles(GLI_tdstQuadGenerator *p_stGenerator, GLI_tdstQuadParticle *d_stParticle, unsigned long ulNbParticles)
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
    GLI_fn_vSetQuadCamera(&stInverse, GLI_g_p_stCurrentViewport);
    GLI_fn_vBeginParticleQuads(p_stGenerator, xSizeX, xSizeY, GLI_g_p_stCurrentViewport, 1);
    ulNbLayers = GLI_g_ulNbParticleTextures;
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
            GLI_fn_vSetQuadAxisAlongMatrix(&stInverse, (MAT_tdstTransformation *)&d_stParticle[i], xSizeX, xSizeY);
            xSumX = GLI_g_stQuadAxisX.xX + GLI_g_stQuadAxisY.xX;
            xSumY = GLI_g_stQuadAxisX.xY + GLI_g_stQuadAxisY.xY;
            xSumZ = GLI_g_stQuadAxisX.xZ + GLI_g_stQuadAxisY.xZ;
            xDiffX = GLI_g_stQuadAxisX.xX - GLI_g_stQuadAxisY.xX;
            xDiffY = GLI_g_stQuadAxisX.xY - GLI_g_stQuadAxisY.xY;
            xDiffZ = GLI_g_stQuadAxisX.xZ - GLI_g_stQuadAxisY.xZ;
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
            GLI_g_p_stNextQuad[0].stPosition.xX = xPositionX - xSumX;
            GLI_g_p_stNextQuad[0].stPosition.xY = xPositionY - xSumY;
            GLI_g_p_stNextQuad[0].stPosition.xZ = xPositionZ - xSumZ;
            GLI_g_p_stNextQuadColor[0].ulColor = ulColor;
            GLI_g_p_stNextQuad[0].xU = xU;
            GLI_g_p_stNextQuad[0].xV = xV + xStepV;
            GLI_g_p_stNextQuad[1].stPosition.xX = xPositionX + xDiffX;
            GLI_g_p_stNextQuad[1].stPosition.xY = xPositionY + xDiffY;
            GLI_g_p_stNextQuad[1].stPosition.xZ = xPositionZ + xDiffZ;
            GLI_g_p_stNextQuadColor[1].ulColor = ulColor;
            GLI_g_p_stNextQuad[1].xU = xU - xStepU;
            GLI_g_p_stNextQuad[1].xV = xV + xStepV;
            GLI_g_p_stNextQuad[2].stPosition.xX = xPositionX + xSumX;
            GLI_g_p_stNextQuad[2].stPosition.xY = xPositionY + xSumY;
            GLI_g_p_stNextQuad[2].stPosition.xZ = xPositionZ + xSumZ;
            GLI_g_p_stNextQuadColor[2].ulColor = ulColor;
            GLI_g_p_stNextQuad[2].xU = xU - xStepU;
            GLI_g_p_stNextQuad[2].xV = xV;
            GLI_g_p_stNextQuad[3].stPosition.xX = xPositionX - xDiffX;
            GLI_g_p_stNextQuad[3].stPosition.xY = xPositionY - xDiffY;
            GLI_g_p_stNextQuad[3].stPosition.xZ = xPositionZ - xDiffZ;
            GLI_g_p_stNextQuadColor[3].ulColor = ulColor;
            GLI_g_p_stNextQuad[3].xU = xU;
            GLI_g_p_stNextQuad[3].xV = xV;
            GLI_g_p_stNextQuad += 4;
            GLI_g_p_stNextQuadColor += 4;
            GLI_g_ulNbQuadVertices += 4;
            if (GLI_g_ulNbQuadVertices >= 496)
                GLI_fn_vFlushQuads();
        }
        for (j = i + 1; j <= i + ulNbLayers; j++)
        {
            if (d_stParticle[j].bNewStrip)
                bNewStrip = 1;
        }
    }
    GLI_fn_vFlushQuads();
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

extern struct IPO_tdstInstanciatedPhysicalObject_ *HIE_g_p_stCurrentIPO; /* 0x007D1168 */
extern float GLI_g_a512_fLightMapTable[];                /* 0x0084B720 */
extern unsigned char GLI_g_ucColorsOfVertices;              /* 0x0084B658 */
long GLI_g_lParticlesAreAnimated = 0;
long GLI_g_lNbParticlesOfElement = 0;
long GLI_g_lParticlesAreOriented = 1;
unsigned long GLI_g_ulTotalNbParticles = 0;
unsigned long GLI_g_ulCurrentParticleTexture = 0;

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
void GLI_fn_vDrawParticlesOfElement(GEO_tdstElementIndexedTriangles *p_stElement)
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
    p_stBuffer = (GLI_tdstQuadBuffer *)p_stElement->p_vBuffers;
    if (HIE_g_p_stCurrentIPO)
        hRLI = IPO_fn_hGetRadiosity(HIE_g_p_stCurrentIPO);
    else
        hRLI = NULL;
    xDist = GLI_fn_xGetDistanceToCamera(d_stPoint);
    GLI_g_lNbParticlesOfElement = 0;
    GLI_g_ulNbParticleTextures = 0;
    if (xDist > 5000.0f)
        return;
    GLI_g_lParticlesAreAnimated = 0;
    if (GLI_fn_lIsAnimatedParticleMaterial(p_stElement->hVisualMaterial))
        GLI_g_lParticlesAreAnimated = 1;
    GLI_g_lParticlesAreOriented = 0;
    if (GLI_fn_lIsOrientedParticleMaterial(p_stElement->hVisualMaterial))
        GLI_g_lParticlesAreOriented = 1;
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
            p_stElement->p_vBuffers = (unsigned long)p_stBuffer;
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
                GLI_M_vRLIToColor(&stTriangle.a3_stColor[0], &ISI_fn_dGetVertexRLI(hRLI)[lA], GLI_g_a512_fLightMapTable);
                GLI_M_vRLIToColor(&stTriangle.a3_stColor[1], &ISI_fn_dGetVertexRLI(hRLI)[lB], GLI_g_a512_fLightMapTable);
                GLI_M_vRLIToColor(&stTriangle.a3_stColor[2], &ISI_fn_dGetVertexRLI(hRLI)[lC], GLI_g_a512_fLightMapTable);
            }
            stTriangle.a3_stUV[0].xX = d_stUV[p_stIndexUV->a3_xIndex[0]].xU + xScrollU;
            stTriangle.a3_stUV[0].xY = d_stUV[p_stIndexUV->a3_xIndex[0]].xV + xScrollV;
            stTriangle.a3_stUV[1].xX = d_stUV[p_stIndexUV->a3_xIndex[1]].xU + xScrollU;
            stTriangle.a3_stUV[1].xY = d_stUV[p_stIndexUV->a3_xIndex[1]].xV + xScrollV;
            stTriangle.a3_stUV[2].xX = d_stUV[p_stIndexUV->a3_xIndex[2]].xU + xScrollU;
            stTriangle.a3_stUV[2].xY = d_stUV[p_stIndexUV->a3_xIndex[2]].xV + xScrollV;
            ulNbParticles += GLI_fn_ulFillTriangleWithParticles((GLI_tdstNoiseVertex *)&d_stParticle[ulNbParticles], 0x1FFF - ulNbParticles, (GLI_tdstClipTriangle *)&stTriangle, xStepU, xStepV, xNoise);
            p_stIndex++;
            p_stIndexUV++;
        }
        GLI_fn_vMarkDoubleParticles((GLI_tdstParticle *)d_stParticle, ulNbParticles);
        if (bStatic)
        {
            d_stParticle = p_stBuffer->a_stParticle;
            p_stNewBuffer->ulNbParticles = ulNbParticles;
        }
    }
    GLI_g_ulTotalNbParticles += ulNbParticles;
    if ((float)xDist <= 40.0f)
        GLI_g_ulNbParticlesToDisplay = ulNbParticles;
    else
        GLI_g_ulNbParticlesToDisplay = (unsigned long)((1.0f - ((double)(float)xDist - 40.0f) * (float)(1.0f / 4960.0f)) * ulNbParticles);
    GLI_g_ulNbParticleTextures = p_stElement->hVisualMaterial->uwNumberOfDisplayNode ? p_stElement->hVisualMaterial->uwNumberOfDisplayNode : 1;
    GLI_g_ucColorsOfVertices = 1;
    for (GLI_g_ulCurrentParticleTexture = 0; GLI_g_ulCurrentParticleTexture < GLI_g_ulNbParticleTextures; GLI_g_ulCurrentParticleTexture++)
    {
        if (GLI_g_lParticlesAreOriented)
        {
            if (GLI_g_lParticlesAreAnimated)
            {
                GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
                if (GLI_g_ulNbParticlesToDisplay && GLI_g_ulNbParticlesToDisplay > GLI_g_ulCurrentParticleTexture)
                    GLI_fn_vDisplayAnimatedOrientedParticles((GLI_tdstQuadGenerator *)p_stElement->hVisualMaterial, &d_stParticle[GLI_g_ulCurrentParticleTexture], GLI_g_ulNbParticlesToDisplay - GLI_g_ulCurrentParticleTexture);
            }
            else if (GLI_g_ulNbParticlesToDisplay && GLI_g_ulNbParticlesToDisplay > GLI_g_ulCurrentParticleTexture)
                GLI_fn_vDisplayOrientedParticles((GLI_tdstQuadGenerator *)p_stElement->hVisualMaterial, &d_stParticle[GLI_g_ulCurrentParticleTexture], GLI_g_ulNbParticlesToDisplay - GLI_g_ulCurrentParticleTexture);
        }
        else
        {
            if (GLI_g_lParticlesAreAnimated)
            {
                GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
                if (GLI_g_ulNbParticlesToDisplay && GLI_g_ulNbParticlesToDisplay > GLI_g_ulCurrentParticleTexture)
                    GLI_fn_vDisplayAnimatedParticles((GLI_tdstQuadGenerator *)p_stElement->hVisualMaterial, &d_stParticle[GLI_g_ulCurrentParticleTexture], GLI_g_ulNbParticlesToDisplay - GLI_g_ulCurrentParticleTexture);
            }
            else if (GLI_g_ulNbParticlesToDisplay && GLI_g_ulNbParticlesToDisplay > GLI_g_ulCurrentParticleTexture)
                GLI_fn_vDisplayParticles((GLI_tdstQuadGenerator *)p_stElement->hVisualMaterial, &d_stParticle[GLI_g_ulCurrentParticleTexture], GLI_g_ulNbParticlesToDisplay - GLI_g_ulCurrentParticleTexture);
        }
    }
    GLI_g_ucColorsOfVertices = 0;
}

/* 0x00427870 */
void GLI_vDisplaySerialParticleRain(GLD_tdstViewportAttributes *p_stViewportAttributes, AGO2_RainParticle *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    MAT_tdstTransformation stInverse;
    double xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ, xX, xY, xZ;
    unsigned long ulColor;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    GLI_fn_vDoSpriteTextureSelection();
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
    GLI_fn_vSetQuadCamera(&stInverse, p_stViewportAttributes);
    GLI_fn_vSetQuadAxisAlongVector(&stInverse, (MTH3D_tdstVector *)&pParticleArray->Direction, sx, sy);
    xAxisXX = GLI_g_stQuadAxisX.xX;
    xAxisXY = GLI_g_stQuadAxisX.xY;
    xAxisXZ = GLI_g_stQuadAxisX.xZ;
    xAxisZX = GLI_g_stQuadAxisY.xX;
    xAxisZY = GLI_g_stQuadAxisY.xY;
    xAxisZZ = GLI_g_stQuadAxisY.xZ;
    for (i = NumberOfParticles; i != 0; i--)
    {
        if (pParticleArray->Flags == 0)
        {
            ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)pParticleArray->xTransparency, 255, 255, 255);
            xX = pParticleArray->Position.xX;
            xY = pParticleArray->Position.xY;
            xZ = pParticleArray->Position.xZ;
            GLI_g_p_stNextQuad[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            GLI_g_p_stNextQuad[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            GLI_g_p_stNextQuad[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            GLI_g_p_stNextQuadColor[0].ulColor = ulColor;
            GLI_g_p_stNextQuad[0].xU = 1.0f;
            GLI_g_p_stNextQuad[0].xV = 1.0f;
            GLI_g_p_stNextQuad[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            GLI_g_p_stNextQuad[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            GLI_g_p_stNextQuad[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            GLI_g_p_stNextQuadColor[1].ulColor = ulColor;
            GLI_g_p_stNextQuad[1].xU = 0.0f;
            GLI_g_p_stNextQuad[1].xV = 1.0f;
            GLI_g_p_stNextQuad[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            GLI_g_p_stNextQuad[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            GLI_g_p_stNextQuad[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            GLI_g_p_stNextQuadColor[2].ulColor = ulColor;
            GLI_g_p_stNextQuad[2].xU = 0.0f;
            GLI_g_p_stNextQuad[2].xV = 0.0f;
            GLI_g_p_stNextQuad[3].stPosition.xX = (float)(xX - xAxisXX) + xAxisZX;
            GLI_g_p_stNextQuad[3].stPosition.xY = (float)(xY - xAxisXY) + xAxisZY;
            GLI_g_p_stNextQuad[3].stPosition.xZ = (float)(xZ - xAxisXZ) + xAxisZZ;
            GLI_g_p_stNextQuadColor[3].ulColor = ulColor;
            GLI_g_p_stNextQuad[3].xU = 1.0f;
            GLI_g_p_stNextQuad[3].xV = 0.0f;
            GLI_g_p_stNextQuad += 4;
            GLI_g_p_stNextQuadColor += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= 496)
            GLI_fn_vFlushQuads();
        pParticleArray++;
    }
    GLI_fn_vFlushQuads();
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
    GLI_fn_vDoSpriteTextureSelection();
    GLI_fn_vSetQuadCamera(&stInverse, p_stViewportAttributes);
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
            GLI_g_p_stNextQuad[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            GLI_g_p_stNextQuad[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            GLI_g_p_stNextQuad[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            GLI_g_p_stNextQuadColor[0].ulColor = ulColor;
            GLI_g_p_stNextQuad[0].xU = 1.0f;
            GLI_g_p_stNextQuad[0].xV = 1.0f;
            GLI_g_p_stNextQuad[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            GLI_g_p_stNextQuad[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            GLI_g_p_stNextQuad[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            GLI_g_p_stNextQuadColor[1].ulColor = ulColor;
            GLI_g_p_stNextQuad[1].xU = 0.0f;
            GLI_g_p_stNextQuad[1].xV = 1.0f;
            GLI_g_p_stNextQuad[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            GLI_g_p_stNextQuad[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            GLI_g_p_stNextQuad[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            GLI_g_p_stNextQuadColor[2].ulColor = ulColor;
            GLI_g_p_stNextQuad[2].xU = 0.0f;
            GLI_g_p_stNextQuad[2].xV = 0.0f;
            GLI_g_p_stNextQuad[3].stPosition.xX = (float)(xX - xAxisXX) + xAxisZX;
            GLI_g_p_stNextQuad[3].stPosition.xY = (float)(xY - xAxisXY) + xAxisZY;
            GLI_g_p_stNextQuad[3].stPosition.xZ = (float)(xZ - xAxisXZ) + xAxisZZ;
            GLI_g_p_stNextQuadColor[3].ulColor = ulColor;
            GLI_g_p_stNextQuad[3].xU = 1.0f;
            GLI_g_p_stNextQuad[3].xV = 0.0f;
            GLI_g_p_stNextQuad += 4;
            GLI_g_p_stNextQuadColor += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= 496)
            GLI_fn_vFlushQuads();
        pParticleArray++;
    }
    GLI_fn_vFlushQuads();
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
    GLI_g_stRenderStates.stWorld = stMatrix;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_fn_vDoSpriteTextureSelection();
    if (GLI_g_hQuadMaterial == NULL)
        GLI_xCreateMaterial(&GLI_g_hQuadMaterial);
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
    GLI_fn_vSetQuadCamera(&stInverse, p_stViewport);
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
        GLI_fn_vSetQuadAxisAlongVector(&stInverse, &stDirection, xSize, 1.0f);
        GLI_g_p_stNextQuad[0].stPosition.xX = stPrevious.xX - GLI_g_stQuadAxisX.xX;
        GLI_g_p_stNextQuad[0].stPosition.xY = stPrevious.xY - GLI_g_stQuadAxisX.xY;
        GLI_g_p_stNextQuad[0].stPosition.xZ = stPrevious.xZ - GLI_g_stQuadAxisX.xZ;
        GLI_g_p_stNextQuadColor[0].ulColor = ulColor;
        GLI_g_p_stNextQuad[0].xU = 0.0f;
        GLI_g_p_stNextQuad[0].xV = 0.0f;
        GLI_g_p_stNextQuad[1].stPosition.xX = stPrevious.xX + GLI_g_stQuadAxisX.xX;
        GLI_g_p_stNextQuad[1].stPosition.xY = stPrevious.xY + GLI_g_stQuadAxisX.xY;
        GLI_g_p_stNextQuad[1].stPosition.xZ = stPrevious.xZ + GLI_g_stQuadAxisX.xZ;
        GLI_g_p_stNextQuadColor[1].ulColor = ulColor;
        GLI_g_p_stNextQuad[1].xU = 1.0f;
        GLI_g_p_stNextQuad[1].xV = 0.0f;
        GLI_g_p_stNextQuad[2].stPosition.xX = stNew.xX + GLI_g_stQuadAxisX.xX;
        GLI_g_p_stNextQuad[2].stPosition.xY = stNew.xY + GLI_g_stQuadAxisX.xY;
        GLI_g_p_stNextQuad[2].stPosition.xZ = stNew.xZ + GLI_g_stQuadAxisX.xZ;
        GLI_g_p_stNextQuadColor[2].ulColor = ulColor;
        GLI_g_p_stNextQuad[2].xU = 1.0f;
        GLI_g_p_stNextQuad[2].xV = 1.0f;
        GLI_g_p_stNextQuad[3].stPosition.xX = stNew.xX - GLI_g_stQuadAxisX.xX;
        GLI_g_p_stNextQuad[3].stPosition.xY = stNew.xY - GLI_g_stQuadAxisX.xY;
        GLI_g_p_stNextQuad[3].stPosition.xZ = stNew.xZ - GLI_g_stQuadAxisX.xZ;
        GLI_g_p_stNextQuadColor[3].ulColor = ulColor;
        GLI_g_p_stNextQuad[3].xU = 0.0f;
        GLI_g_p_stNextQuad[3].xV = 1.0f;
        GLI_g_p_stNextQuad += 4;
        GLI_g_p_stNextQuadColor += 4;
        GLI_g_ulNbQuadVertices += 4;
        if (i != 6)
        {
            MTH3D_M_vCopyVector(&stBranch, &stNew);
            stBranch.xX += GLI_M_xRand((double)xAmplitude * -2.0f, (double)xAmplitude * 2.0f);
            stBranch.xY += GLI_M_xRand((double)xAmplitude * -2.0f, (double)xAmplitude * 2.0f);
            stBranch.xZ += GLI_M_xRand((double)xAmplitude * -2.0f, -xAmplitude);
            GLI_g_p_stNextQuad[0].stPosition.xX = stNew.xX - GLI_g_stQuadAxisX.xX;
            GLI_g_p_stNextQuad[0].stPosition.xY = stNew.xY - GLI_g_stQuadAxisX.xY;
            GLI_g_p_stNextQuad[0].stPosition.xZ = stNew.xZ - GLI_g_stQuadAxisX.xZ;
            GLI_g_p_stNextQuadColor[0].ulColor = ulColor;
            GLI_g_p_stNextQuad[0].xU = 0.0f;
            GLI_g_p_stNextQuad[0].xV = 0.0f;
            GLI_g_p_stNextQuad[1].stPosition.xX = stNew.xX + GLI_g_stQuadAxisX.xX;
            GLI_g_p_stNextQuad[1].stPosition.xY = stNew.xY + GLI_g_stQuadAxisX.xY;
            GLI_g_p_stNextQuad[1].stPosition.xZ = stNew.xZ + GLI_g_stQuadAxisX.xZ;
            GLI_g_p_stNextQuadColor[1].ulColor = ulColor;
            GLI_g_p_stNextQuad[1].xU = 1.0f;
            GLI_g_p_stNextQuad[1].xV = 0.0f;
            GLI_g_p_stNextQuad[2].stPosition.xX = stBranch.xX + GLI_g_stQuadAxisX.xX;
            GLI_g_p_stNextQuad[2].stPosition.xY = stBranch.xY + GLI_g_stQuadAxisX.xY;
            GLI_g_p_stNextQuad[2].stPosition.xZ = stBranch.xZ + GLI_g_stQuadAxisX.xZ;
            GLI_g_p_stNextQuadColor[2].ulColor = ulBranchColor;
            GLI_g_p_stNextQuad[2].xU = 1.0f;
            GLI_g_p_stNextQuad[2].xV = 1.0f;
            GLI_g_p_stNextQuad[3].stPosition.xX = stBranch.xX - GLI_g_stQuadAxisX.xX;
            GLI_g_p_stNextQuad[3].stPosition.xY = stBranch.xY - GLI_g_stQuadAxisX.xY;
            GLI_g_p_stNextQuad[3].stPosition.xZ = stBranch.xZ - GLI_g_stQuadAxisX.xZ;
            GLI_g_p_stNextQuadColor[3].ulColor = ulBranchColor;
            GLI_g_p_stNextQuad[3].xU = 0.0f;
            GLI_g_p_stNextQuad[3].xV = 1.0f;
            GLI_g_p_stNextQuad += 4;
            GLI_g_p_stNextQuadColor += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        MTH3D_M_vCopyVector(&stPrevious, &stNew);
        if (GLI_g_ulNbQuadVertices >= 492)
            GLI_fn_vFlushQuads();
    }
    GLI_fn_vFlushQuads();
}

/* 0x004289F0 */
void GLI_vDisplaySerialLeaves(GLD_tdstViewportAttributes *p_stViewportAttributes, AGO2_LeavesParticle *pParticleArray, int NumberOfParticles, void *pMaterial, float sx, float sy)
{
    double xAxisXX, xAxisXY, xAxisXZ, xAxisZX, xAxisZY, xAxisZZ, xX, xY, xZ;
    unsigned long ulColor;
    int i;

    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    GLI_fn_vDoSpriteTextureSelection();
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
            GLI_g_p_stNextQuad[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            GLI_g_p_stNextQuad[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            GLI_g_p_stNextQuad[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            GLI_g_p_stNextQuadColor[0].ulColor = ulColor;
            GLI_g_p_stNextQuad[0].xU = 1.0f;
            GLI_g_p_stNextQuad[0].xV = 1.0f;
            GLI_g_p_stNextQuad[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            GLI_g_p_stNextQuad[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            GLI_g_p_stNextQuad[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            GLI_g_p_stNextQuadColor[1].ulColor = ulColor;
            GLI_g_p_stNextQuad[1].xU = 0.0f;
            GLI_g_p_stNextQuad[1].xV = 1.0f;
            GLI_g_p_stNextQuad[2].stPosition.xX = xAxisZX + xAxisXX + xX;
            GLI_g_p_stNextQuad[2].stPosition.xY = xAxisZY + xAxisXY + xY;
            GLI_g_p_stNextQuad[2].stPosition.xZ = xAxisZZ + xAxisXZ + xZ;
            GLI_g_p_stNextQuadColor[2].ulColor = ulColor;
            GLI_g_p_stNextQuad[2].xU = 0.0f;
            GLI_g_p_stNextQuad[2].xV = 0.0f;
            GLI_g_p_stNextQuad[3].stPosition.xX = (float)(xX - xAxisXX) + xAxisZX;
            GLI_g_p_stNextQuad[3].stPosition.xY = (float)(xY - xAxisXY) + xAxisZY;
            GLI_g_p_stNextQuad[3].stPosition.xZ = (float)(xZ - xAxisXZ) + xAxisZZ;
            GLI_g_p_stNextQuadColor[3].ulColor = ulColor;
            GLI_g_p_stNextQuad[3].xU = 1.0f;
            GLI_g_p_stNextQuad[3].xV = 0.0f;
            GLI_g_p_stNextQuad += 4;
            GLI_g_p_stNextQuadColor += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= 496)
            GLI_fn_vFlushQuads();
        pParticleArray++;
    }
    GLI_fn_vFlushQuads();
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
    GLI_fn_vDoSpriteTextureSelection();
    GLI_v_StartDrawingRain(p_stViewportAttributes);
    GLI_fn_vSetQuadCamera(&stInverse, p_stViewportAttributes);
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
            GLI_g_p_stNextQuad[0].stPosition.xX = xX - xAxisXX - xAxisZX;
            GLI_g_p_stNextQuad[0].stPosition.xY = xY - xAxisXY - xAxisZY;
            GLI_g_p_stNextQuad[0].stPosition.xZ = xZ - xAxisXZ - xAxisZZ;
            GLI_g_p_stNextQuadColor[0].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[0].xU = 1.0f;
            GLI_g_p_stNextQuad[0].xV = 1.0f;
            GLI_g_p_stNextQuad[1].stPosition.xX = xX + xAxisXX - xAxisZX;
            GLI_g_p_stNextQuad[1].stPosition.xY = xY + xAxisXY - xAxisZY;
            GLI_g_p_stNextQuad[1].stPosition.xZ = xZ + xAxisXZ - xAxisZZ;
            GLI_g_p_stNextQuadColor[1].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[1].xU = 0.0f;
            GLI_g_p_stNextQuad[1].xV = 1.0f;
            GLI_g_p_stNextQuad[2].stPosition.xX = xX + xAxisZX + xAxisXX;
            GLI_g_p_stNextQuad[2].stPosition.xY = xY + xAxisZY + xAxisXY;
            GLI_g_p_stNextQuad[2].stPosition.xZ = xZ + xAxisZZ + xAxisXZ;
            GLI_g_p_stNextQuadColor[2].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[2].xU = 0.0f;
            GLI_g_p_stNextQuad[2].xV = 0.0f;
            GLI_g_p_stNextQuad[3].stPosition.xX = (float)(xX - xAxisXX) + xAxisZX;
            GLI_g_p_stNextQuad[3].stPosition.xY = (float)(xY - xAxisXY) + xAxisZY;
            GLI_g_p_stNextQuad[3].stPosition.xZ = (float)(xZ - xAxisXZ) + xAxisZZ;
            GLI_g_p_stNextQuadColor[3].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[3].xU = 1.0f;
            GLI_g_p_stNextQuad[3].xV = 0.0f;
            GLI_g_p_stNextQuad += 4;
            GLI_g_p_stNextQuadColor += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= 496)
            GLI_fn_vFlushQuads();
        pParticleArray++;
    }
    GLI_fn_vFlushQuads();
    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pMaterial;
    GLI_fn_vDoSpriteTextureSelection();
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
            GLI_g_p_stNextQuad[0].stPosition.xX = xX - xAxisXX;
            GLI_g_p_stNextQuad[0].stPosition.xY = xY - xAxisXY;
            GLI_g_p_stNextQuad[0].stPosition.xZ = xZ - xAxisXZ;
            GLI_g_p_stNextQuadColor[0].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[0].xU = 1.0f;
            GLI_g_p_stNextQuad[0].xV = 1.0f;
            GLI_g_p_stNextQuad[1].stPosition.xX = xX + xAxisXX;
            GLI_g_p_stNextQuad[1].stPosition.xY = xY + xAxisXY;
            GLI_g_p_stNextQuad[1].stPosition.xZ = xZ + xAxisXZ;
            GLI_g_p_stNextQuadColor[1].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[1].xU = 0.0f;
            GLI_g_p_stNextQuad[1].xV = 1.0f;
            GLI_g_p_stNextQuad[2].stPosition.xX = xX + stWing.xX + xAxisXX;
            GLI_g_p_stNextQuad[2].stPosition.xY = xY + stWing.xY + xAxisXY;
            GLI_g_p_stNextQuad[2].stPosition.xZ = xZ + stWing.xZ + xAxisXZ + xHeight;
            GLI_g_p_stNextQuadColor[2].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[2].xU = 0.0f;
            GLI_g_p_stNextQuad[2].xV = 0.0f;
            GLI_g_p_stNextQuad[3].stPosition.xX = (float)(xX - xAxisXX) + stWing.xX;
            GLI_g_p_stNextQuad[3].stPosition.xY = (float)(xY - xAxisXY) + stWing.xY;
            GLI_g_p_stNextQuad[3].stPosition.xZ = (double)(float)(xZ - xAxisXZ) + stWing.xZ + xHeight;
            GLI_g_p_stNextQuadColor[3].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[3].xU = 1.0f;
            GLI_g_p_stNextQuad[3].xV = 0.0f;
            GLI_g_p_stNextQuad += 4;
            GLI_g_p_stNextQuadColor += 4;
            GLI_g_ulNbQuadVertices += 4;
            GLI_g_p_stNextQuad[0].stPosition.xX = xX - xAxisXX;
            GLI_g_p_stNextQuad[0].stPosition.xY = xY - xAxisXY;
            GLI_g_p_stNextQuad[0].stPosition.xZ = xZ - xAxisXZ;
            GLI_g_p_stNextQuadColor[0].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[0].xU = 1.0f;
            GLI_g_p_stNextQuad[0].xV = 1.0f;
            GLI_g_p_stNextQuad[1].stPosition.xX = xX + xAxisXX;
            GLI_g_p_stNextQuad[1].stPosition.xY = xY + xAxisXY;
            GLI_g_p_stNextQuad[1].stPosition.xZ = xZ + xAxisXZ;
            GLI_g_p_stNextQuadColor[1].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[1].xU = 0.0f;
            GLI_g_p_stNextQuad[1].xV = 1.0f;
            GLI_g_p_stNextQuad[2].stPosition.xX = (float)(xX + xAxisXX) - stWing.xX;
            GLI_g_p_stNextQuad[2].stPosition.xY = (float)(xY + xAxisXY) - stWing.xY;
            GLI_g_p_stNextQuad[2].stPosition.xZ = (double)(float)(xZ + xAxisXZ) - stWing.xZ + xHeight;
            GLI_g_p_stNextQuadColor[2].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[2].xU = 0.0f;
            GLI_g_p_stNextQuad[2].xV = 0.0f;
            GLI_g_p_stNextQuad[3].stPosition.xX = (float)(xX - xAxisXX) - stWing.xX;
            GLI_g_p_stNextQuad[3].stPosition.xY = (float)(xY - xAxisXY) - stWing.xY;
            GLI_g_p_stNextQuad[3].stPosition.xZ = (double)(float)(xZ - xAxisXZ) - stWing.xZ + xHeight;
            GLI_g_p_stNextQuadColor[3].ulColor = 0xFFFFFFFF;
            GLI_g_p_stNextQuad[3].xU = 1.0f;
            GLI_g_p_stNextQuad[3].xV = 0.0f;
            GLI_g_p_stNextQuad += 4;
            GLI_g_p_stNextQuadColor += 4;
            GLI_g_ulNbQuadVertices += 4;
        }
        if (GLI_g_ulNbQuadVertices >= 492)
            GLI_fn_vFlushQuads();
        pParticleArray++;
    }
    GLI_fn_vFlushQuads();
}

void GLI_v_StopDrawingRain(GLD_tdstViewportAttributes *_p_stViewport)
{
}
