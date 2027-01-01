/* GLI/Specif/WII_Render.c -- the renderer of the Wii (GLI/Specif/Render.h), on GX. The chip does what the two programs of
 * SDL_Render.hlsl do, but for the light, which is computed here: GX has no range for a light. SDL has started video and chip */
#ifdef GEKKO

#include <gccore.h>
#include <malloc.h>
#include <math.h>
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GLI/Specif/Render.h"
#include "VIG/Specif/PC_Vignette.h"
#include "app/regress.h"

#define C_lNone -1

/* 16 bits a point: 5 for each colour, or 4 and 3 for alpha */
typedef struct tdstTexture_
{
    unsigned short *d_uwPixels;         /* NULL: no picture yet, white */
    int lWidth, lHeight, lNbLevels;
} tdstTexture;

typedef struct tdstRect_
{
    int lLeft, lTop, lWidth, lHeight;
} tdstRect;

static GXRModeObj *gs_p_stMode;
static void *gs_a2_p_vShown[2];         /* pictures for the screen */
static int gs_lShown;                   /* the one that is seen, or will be at the next retrace */
static unsigned int gs_ulRetrace;       /* when it was given to the screen */
static int gs_lScreenWidth, gs_lScreenHeight;
static tdstRect gs_stViewport;
static unsigned int gs_ulFrame = 1;
static tdstTexture *gs_p_stBlit;

/* the element that is drawn: first vertex, floats from one to the next, where in it colour and coordinates are */
static const float *gs_d_xVertex;
static const unsigned int *gs_d_ulColor;
static int gs_lStride, gs_lColor, gs_a2_lUV[2], gs_lNbVertices;
static unsigned int *gs_d_ulLit;
static int gs_lMaxLit;
static unsigned char gs_bLit;

/*------------------------------------------------ start and end ------------------------------------------------*/

void GLI_fn_vStartRender(void *_p_vWindow, int lWidth, int lHeight)
{
    int i;

    gs_lScreenWidth = lWidth;
    gs_lScreenHeight = lHeight;
    gs_p_stMode = VIDEO_GetPreferredMode(NULL);
    for (i = 0; i < 2; i++)
    {
        gs_a2_p_vShown[i] = MEM_K0_TO_K1(SYS_AllocateFramebuffer(gs_p_stMode));
        VIDEO_ClearFrameBuffer(gs_p_stMode, gs_a2_p_vShown[i], COLOR_BLACK);
    }
    GX_SetDispCopySrc(0, 0, lWidth, lHeight);
    GX_SetDispCopyDst(gs_p_stMode->fbWidth, gs_p_stMode->xfbHeight);
    GX_SetDispCopyYScale((f32)gs_p_stMode->xfbHeight / (f32)lHeight);
    GX_SetCopyFilter(GX_FALSE, NULL, GX_FALSE, NULL);
    GX_SetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
    GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GX_SetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    GX_SetNumChans(1);
    GX_SetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHTNULL, GX_DF_NONE, GX_AF_NONE);
    GX_SetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
    GX_SetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_1);
    GX_SetDither(GX_FALSE);
    GLI_fn_vSetViewport(0, 0, lWidth, lHeight);
}

/* the television's own */
void GLI_fn_vResizePicture(int lWidth, int lHeight)
{
}

void GLI_fn_vStopRender(void)
{
    int i;

    GX_DrawDone();
    VIDEO_SetBlack(TRUE);
    VIDEO_Flush();
    VIDEO_WaitVSync();
    for (i = 0; i < 2; i++)
    {
        free(MEM_K1_TO_K0(gs_a2_p_vShown[i]));
        gs_a2_p_vShown[i] = NULL;
    }
    GLI_fn_vReleaseTexture(gs_p_stBlit);
    gs_p_stBlit = NULL;
    SDL_free(gs_d_ulLit);
    gs_d_ulLit = NULL;
    gs_lMaxLit = 0;
}

double GLI_fn_xGetRefreshRate(void)
{
    return VIDEO_GetPreferredMode(NULL)->viTVMode >> 2 == VI_PAL ? 50.0 : 60.0;
}

/* the picture is the whole screen */
void GLI_fn_vGetPictureInWindow(int lWindowWidth, int lWindowHeight, int *p_lLeft, int *p_lTop, int *p_lWidth, int *p_lHeight)
{
    *p_lLeft = *p_lTop = 0;
    *p_lWidth = lWindowWidth;
    *p_lHeight = lWindowHeight;
}

/*------------------------------------------------ state ------------------------------------------------*/

static u8 fn_ucBlend(int lBlend)
{
    switch (lBlend)
    {
    case GLI_C_lBlendZero:        return GX_BL_ZERO;
    case GLI_C_lBlendSrcColor:    return GX_BL_SRCCLR;
    case GLI_C_lBlendSrcAlpha:    return GX_BL_SRCALPHA;
    case GLI_C_lBlendInvSrcAlpha: return GX_BL_INVSRCALPHA;
    case GLI_C_lBlendDstColor:    return GX_BL_DSTCLR;
    default:                      return GX_BL_ONE;
    }
}

/* what a stage takes: a stage without a picture has a white one, and before the first the current colour is the diffuse one */
static u8 fn_ucColorIn(int lStage, int lArg)
{
    if (lArg == GLI_C_lArgTexture)
        return GLI_g_a2_stTextureStage[lStage].p_vTexture != NULL ? GX_CC_TEXC : GX_CC_ONE;
    return lArg == GLI_C_lArgCurrent && lStage > 0 ? GX_CC_CPREV : GX_CC_RASC;
}

static u8 fn_ucAlphaIn(int lStage, int lArg)
{
    if (lArg == GLI_C_lArgTexture)
        return GLI_g_a2_stTextureStage[lStage].p_vTexture != NULL ? GX_CA_TEXA : GX_CA_KONST;
    return lArg == GLI_C_lArgCurrent && lStage > 0 ? GX_CA_APREV : GX_CA_RASA;
}

/* a stage of GX gives d + a * (1 - c) + b * c. The numbers for zero differ between colour and alpha */
static void fn_vOperation(int lOp, u8 ucZero, u8 ucA, u8 ucB, u8 ucCurrent, u8 ucCurrentAlpha, u8 *a4_ucIn, u8 *p_ucScale)
{
    a4_ucIn[0] = a4_ucIn[1] = a4_ucIn[2] = a4_ucIn[3] = ucZero;
    *p_ucScale = GX_CS_SCALE_1;
    switch (lOp)
    {
    case GLI_C_lOpArg1:
        a4_ucIn[3] = ucA;
        break;
    case GLI_C_lOpArg2:
        a4_ucIn[3] = ucB;
        break;
    case GLI_C_lOpModulate2X:
        *p_ucScale = GX_CS_SCALE_2;
        /* fall through */
    case GLI_C_lOpModulate:
        a4_ucIn[1] = ucA;
        a4_ucIn[2] = ucB;
        break;
    case GLI_C_lOpAdd:
        a4_ucIn[0] = ucA;
        a4_ucIn[3] = ucB;
        break;
    case GLI_C_lOpBlendCurrentAlpha:
        a4_ucIn[0] = ucB;
        a4_ucIn[1] = ucA;
        a4_ucIn[2] = ucCurrentAlpha;
        break;
    default:
        a4_ucIn[3] = ucCurrent;
        break;
    }
}

static void fn_vSetStage(int lStage)
{
    const GLI_tdstTextureStage *p_stStage = &GLI_g_a2_stTextureStage[lStage];
    const tdstTexture *p_stTexture = p_stStage->p_vTexture;
    u8 a4_ucIn[4], ucScale, ucWrapU, ucWrapV, ucFilter = GX_LINEAR;
    GXTexObj stObject;

    fn_vOperation(p_stStage->lColorOp, GX_CC_ZERO, fn_ucColorIn(lStage, p_stStage->lColorArg1), fn_ucColorIn(lStage, p_stStage->lColorArg2),
                  fn_ucColorIn(lStage, GLI_C_lArgCurrent), lStage > 0 ? GX_CC_APREV : GX_CC_RASA, a4_ucIn, &ucScale);
    GX_SetTevColorIn(lStage, a4_ucIn[0], a4_ucIn[1], a4_ucIn[2], a4_ucIn[3]);
    GX_SetTevColorOp(lStage, GX_TEV_ADD, GX_TB_ZERO, ucScale, GX_TRUE, GX_TEVPREV);
    fn_vOperation(p_stStage->lAlphaOp, GX_CA_ZERO, fn_ucAlphaIn(lStage, p_stStage->lAlphaArg1), fn_ucAlphaIn(lStage, p_stStage->lAlphaArg2),
                  fn_ucAlphaIn(lStage, GLI_C_lArgCurrent), fn_ucAlphaIn(lStage, GLI_C_lArgCurrent), a4_ucIn, &ucScale);
    GX_SetTevAlphaIn(lStage, a4_ucIn[0], a4_ucIn[1], a4_ucIn[2], a4_ucIn[3]);
    GX_SetTevAlphaOp(lStage, GX_TEV_ADD, GX_TB_ZERO, ucScale, GX_TRUE, GX_TEVPREV);
    if (p_stTexture == NULL || p_stTexture->d_uwPixels == NULL)
    {
        GX_SetTevOrder(lStage, GX_TEXCOORDNULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        return;
    }
    GX_SetTevOrder(lStage, GX_TEXCOORD0 + lStage, GX_TEXMAP0 + lStage, GX_COLOR0A0);
    ucWrapU = p_stStage->lAddressU == GLI_C_lAddressClamp ? GX_CLAMP : GX_REPEAT;
    ucWrapV = p_stStage->lAddressV == GLI_C_lAddressClamp ? GX_CLAMP : GX_REPEAT;
    if (lStage == 0 && p_stTexture->lNbLevels > 1 && GLI_g_stRenderStates.lMipFilter != GLI_C_lMipNone)
        ucFilter = GLI_g_stRenderStates.lMipFilter == GLI_C_lMipLinear ? GX_LIN_MIP_LIN : GX_LIN_MIP_NEAR;
    GX_InitTexObj(&stObject, p_stTexture->d_uwPixels, p_stTexture->lWidth, p_stTexture->lHeight, GX_TF_RGB5A3, ucWrapU, ucWrapV, ucFilter != GX_LINEAR);
    GX_InitTexObjLOD(&stObject, ucFilter, GX_LINEAR, 0.0f, (f32)(p_stTexture->lNbLevels - 1), 0.0f, GX_DISABLE, GX_DISABLE, GX_ANISO_1);
    GX_LoadTexObj(&stObject, GX_TEXMAP0 + lStage);
}

/* the engine multiplies a row with a matrix from the left, GX a matrix with a column */
static void fn_vMultiply(const GLI_tdstDrawMatrix *p_stA, const GLI_tdstDrawMatrix *p_stB, GLI_tdstDrawMatrix *p_stOut)
{
    int i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            p_stOut->a4_a4_f[i][j] = p_stA->a4_a4_f[i][0] * p_stB->a4_a4_f[0][j] + p_stA->a4_a4_f[i][1] * p_stB->a4_a4_f[1][j]
                                   + p_stA->a4_a4_f[i][2] * p_stB->a4_a4_f[2][j] + p_stA->a4_a4_f[i][3] * p_stB->a4_a4_f[3][j];
}

/* cofactors: with the determinant's sign, as in SDL_Render.c the length does not matter once it is made a unit vector */
static void fn_vNormalMatrix(float (*a3_a3_xDest)[3], const GLI_tdstDrawMatrix *p_stSrc)
{
    const float (*m)[4] = p_stSrc->a4_a4_f;
    float xDet;
    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            a3_a3_xDest[i][j] = m[(i + 1) % 3][(j + 1) % 3] * m[(i + 2) % 3][(j + 2) % 3] - m[(i + 1) % 3][(j + 2) % 3] * m[(i + 2) % 3][(j + 1) % 3];
    xDet = m[0][0] * a3_a3_xDest[0][0] + m[0][1] * a3_a3_xDest[0][1] + m[0][2] * a3_a3_xDest[0][2];
    if (xDet != 0.0f)
        for (i = 0; i < 3; i++)
            for (j = 0; j < 3; j++)
                a3_a3_xDest[i][j] /= xDet;
}

/* the coordinates of a stage: from the vertex or the normal seen from the camera, times the matrix of the stage */
static void fn_vSetCoordinate(int lStage, unsigned char bScreen, const GLI_tdstDrawMatrix *p_stView)
{
    const GLI_tdstTextureStage *p_stStage = &GLI_g_a2_stTextureStage[lStage];
    const float (*m)[4] = p_stStage->stMatrix.a4_a4_f;
    unsigned char bNormal = !bScreen && p_stStage->lCoordinate == GLI_C_lCameraNormal;
    float a3_a3_xNormal[3][3], a3_xRow[3];
    u32 ulSource = bNormal ? GX_TG_NRM : gs_a2_lUV[lStage] < 0 && !bScreen ? GX_TG_POS : GX_TG_TEX0 + lStage;
    Mtx a_xMatrix;
    int i, j, k;

    memset(a_xMatrix, 0, sizeof(a_xMatrix));
    for (i = 0; i < 2; i++)
    {
        if (bScreen || !p_stStage->lTransform)
            a_xMatrix[i][i] = 1.0f;
        else
        {
            a_xMatrix[i][0] = m[0][i];
            a_xMatrix[i][1] = m[1][i];
            a_xMatrix[i][2] = m[2][i];
            if (bNormal)
                a_xMatrix[i][3] = m[3][i];
        }
        if (bNormal)
        {
            if (i == 0)
                fn_vNormalMatrix(a3_a3_xNormal, &GLI_g_stRenderStates.stWorld);
            for (j = 0; j < 3; j++)
                a3_xRow[j] = p_stView->a4_a4_f[j][0] * a_xMatrix[i][0] + p_stView->a4_a4_f[j][1] * a_xMatrix[i][1] + p_stView->a4_a4_f[j][2] * a_xMatrix[i][2];
            for (j = 0; j < 3; j++)
                for (k = 0, a_xMatrix[i][j] = 0.0f; k < 3; k++)
                    a_xMatrix[i][j] += a3_a3_xNormal[j][k] * a3_xRow[k];
        }
        else if (ulSource == GX_TG_POS)     /* the vertex has none: 0, 0 */
        {
            a_xMatrix[i][3] = a_xMatrix[i][2];
            a_xMatrix[i][0] = a_xMatrix[i][1] = a_xMatrix[i][2] = 0.0f;
        }
    }
    GX_LoadTexMtxImm(a_xMatrix, GX_TEXMTX0 + 3 * lStage, GX_MTX2x4);
    GX_SetTexCoordGen(GX_TEXCOORD0 + lStage, GX_TG_MTX2x4, ulSource, GX_TEXMTX0 + 3 * lStage);
}

/* a vertex on the screen has its place in pixels and the depth from 0 to 1 */
static void fn_vSetScreenMatrices(void)
{
    Mtx a_xModel;
    Mtx44 a_xProjection;

    guMtxIdentity(a_xModel);
    GX_LoadPosMtxImm(a_xModel, GX_PNMTX0);
    memset(a_xProjection, 0, sizeof(a_xProjection));
    a_xProjection[0][0] = 2.0f / gs_stViewport.lWidth;
    a_xProjection[0][3] = (1.0f - 2.0f * gs_stViewport.lLeft) / gs_stViewport.lWidth - 1.0f;    /* half a pixel, see SDL_Render.hlsl */
    a_xProjection[1][1] = -2.0f / gs_stViewport.lHeight;
    a_xProjection[1][3] = 1.0f - (1.0f - 2.0f * gs_stViewport.lTop) / gs_stViewport.lHeight;
    a_xProjection[2][2] = 1.0f;
    a_xProjection[2][3] = -1.0f;
    a_xProjection[3][3] = 1.0f;
    GX_LoadProjectionMtx(a_xProjection, GX_ORTHOGRAPHIC);
}

/* GX looks along -z and has depths from -w to 0 */
static void fn_vSetMatrices(void)
{
    const GLI_tdstRenderStates *p_stRS = &GLI_g_stRenderStates;
    const float (*m)[4] = p_stRS->stProjection.a4_a4_f;
    GLI_tdstDrawMatrix stModel;
    Mtx a_xModel;
    Mtx44 a_xProjection;
    float xW = m[2][3] != 0.0f ? m[2][3] : 1.0f;
    GXColor stFog;
    int i;

    fn_vMultiply(&p_stRS->stWorld, &p_stRS->stView, &stModel);
    for (i = 0; i < 4; i++)
    {
        a_xModel[0][i] = stModel.a4_a4_f[i][0];
        a_xModel[1][i] = stModel.a4_a4_f[i][1];
        a_xModel[2][i] = -stModel.a4_a4_f[i][2];
    }
    GX_LoadPosMtxImm(a_xModel, GX_PNMTX0);
    memset(a_xProjection, 0, sizeof(a_xProjection));
    a_xProjection[0][0] = m[0][0] / xW;
    a_xProjection[0][2] = -(m[2][0] / xW + 1.0f / gs_stViewport.lWidth);
    a_xProjection[1][1] = m[1][1] / xW;
    a_xProjection[1][2] = -(m[2][1] / xW - 1.0f / gs_stViewport.lHeight);
    a_xProjection[2][2] = 1.0f - m[2][2] / xW;
    a_xProjection[2][3] = m[3][2] / xW;
    a_xProjection[3][2] = -1.0f;
    GX_LoadProjectionMtx(a_xProjection, GX_PERSPECTIVE);
    if (p_stRS->lFog)
    {
        stFog.r = p_stRS->ulFogColor >> 16;
        stFog.g = p_stRS->ulFogColor >> 8;
        stFog.b = p_stRS->ulFogColor;
        stFog.a = 0xFF;
        GX_SetFog(GX_FOG_LIN, p_stRS->xFogStart, p_stRS->xFogEnd, -m[3][2] / m[2][2], -m[3][2] / (m[2][2] - xW), stFog);
    }
}

static void fn_vSetState(unsigned char bScreen)
{
    static const GXColor c_stBlack = { 0, 0, 0, 0xFF };
    const GLI_tdstRenderStates *p_stRS = &GLI_g_stRenderStates;
    int lNbStages, i;

    if (bScreen)
        fn_vSetScreenMatrices();
    else
        fn_vSetMatrices();
    if (bScreen || !p_stRS->lFog)
        GX_SetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.1f, 1.0f, c_stBlack);

    GX_SetBlendMode(p_stRS->lAlphaBlend ? GX_BM_BLEND : GX_BM_NONE, fn_ucBlend(p_stRS->lSrcBlend), fn_ucBlend(p_stRS->lDstBlend), GX_LO_CLEAR);
    GX_SetAlphaCompare(p_stRS->lAlphaTest ? GX_GEQUAL : GX_ALWAYS, 192, GX_AOP_AND, GX_ALWAYS, 0);
    GX_SetZCompLoc(p_stRS->lAlphaTest ? GX_FALSE : GX_TRUE);
    GX_SetZMode(p_stRS->lZTest ? GX_TRUE : GX_FALSE, p_stRS->lZFunc == GLI_C_lDepthEqual ? GX_EQUAL : p_stRS->lZFunc == GLI_C_lDepthAlways ? GX_ALWAYS : GX_LEQUAL,
                p_stRS->lZWriteEnable ? GX_TRUE : GX_FALSE);
    GX_SetCullMode(p_stRS->lCullMode == GLI_C_lCullCW ? GX_CULL_FRONT : p_stRS->lCullMode == GLI_C_lCullCCW ? GX_CULL_BACK : GX_CULL_NONE);

    lNbStages = GLI_g_a2_stTextureStage[0].lColorOp == GLI_C_lOpOff || GLI_g_a2_stTextureStage[1].lColorOp == GLI_C_lOpOff ? 1 : 2;
    GX_SetNumTevStages(lNbStages);
    GX_SetNumTexGens(lNbStages);
    for (i = 0; i < lNbStages; i++)
    {
        fn_vSetStage(i);
        fn_vSetCoordinate(i, bScreen, &p_stRS->stView);
    }
}

/*------------------------------------------------ elements ------------------------------------------------*/

/* the chip reads the engine's vertices where they are, after the draw has been told to it */
void GLI_fn_vInitKeptVertices(GLI_tdstElementBuffers *p_stBuffers)
{
    p_stBuffers->ulChange = 0;
    memset(p_stBuffers->a5_stKept, 0, sizeof(p_stBuffers->a5_stKept));
}

void GLI_fn_vReleaseKeptVertices(GLI_tdstElementBuffers *p_stBuffers)
{
    if (p_stBuffers->a5_stKept[0].ulDrawn == gs_ulFrame)
        GX_DrawDone();
}

int GLI_fn_lAddElement(GLI_tdstElementBuffers *p_stBuffers, int lPass)
{
    GLI_tdstKeptVertices *p_stKept = &p_stBuffers->a5_stKept[0];
    int lNbSets = (p_stBuffers->ulVertexFormat >> 8) & 0xF, lSet, i;

    gs_lStride = p_stBuffers->ulVertexSize / sizeof(float);
    gs_lNbVertices = p_stBuffers->lNbVertices;
    gs_d_xVertex = p_stBuffers->d_xVertex + p_stBuffers->lFirstVertex * gs_lStride;
    gs_d_ulColor = p_stBuffers->a5_d_ulColor[lPass];
    if (gs_d_ulColor != NULL)
        gs_d_ulColor += p_stBuffers->lFirstVertex;
    gs_lColor = p_stBuffers->ulVertexFormat & 0x40 ? 6 : C_lNone;
    for (i = 0; i < 2; i++)
    {
        lSet = GLI_g_a2_stTextureStage[i].lCoordinate;
        gs_a2_lUV[i] = lSet >= 0 && lSet < lNbSets ? 6 + (gs_lColor > 0) + 2 * lSet : C_lNone;
    }
    gs_bLit = 0;

    /* new or changed: out of the processor's cache, but not under a draw that still needs the old ones */
    if (p_stKept->ulSeen == 0 || p_stKept->ulChange != p_stBuffers->ulChange)
    {
        if (p_stKept->ulDrawn == gs_ulFrame)
            GX_DrawDone();
        DCStoreRange((void *)gs_d_xVertex, gs_lNbVertices * p_stBuffers->ulVertexSize);
        GX_InvVtxCache();
        p_stKept->ulSeen = gs_ulFrame;
        p_stKept->ulChange = p_stBuffers->ulChange;
    }
    p_stKept->ulDrawn = gs_ulFrame;
    return 0;
}

static unsigned int fn_ulByte(float xValue)
{
    return xValue <= 0.0f ? 0 : xValue >= 1.0f ? 255 : (unsigned int)(xValue * 255.0f + 0.5f);
}

/* Direct3D's light, as Lit in SDL_Render.hlsl */
static void fn_vLight(void)
{
    const GLI_tdstRenderStates *p_stRS = &GLI_g_stRenderStates;
    const GLI_tdstDeviceMaterial *p_stMaterial = &GLI_g_stDeviceMaterial;
    const float (*w)[4] = p_stRS->stWorld.a4_a4_f;
    const GLI_tdstDeviceLight *p_stLight;
    const float *p_xIn = gs_d_xVertex;
    float a3_a3_xNormal[3][3], a8_a3_xTo[8][3];
    float x, y, z, nx, ny, nz, dx, dy, dz, xLength, xPart, xDot, xCone;
    float xAmbientR, xAmbientG, xAmbientB, xSumR, xSumG, xSumB, xR, xG, xB, xA;
    unsigned int ulColor;
    int i, j;

    if (gs_lNbVertices > gs_lMaxLit)
    {
        gs_lMaxLit = gs_lNbVertices * 2;
        gs_d_ulLit = SDL_realloc(gs_d_ulLit, gs_lMaxLit * sizeof(unsigned int));
    }
    fn_vNormalMatrix(a3_a3_xNormal, &p_stRS->stWorld);
    for (j = 0; j < p_stRS->lNbLights; j++)
    {
        p_stLight = &p_stRS->a8_stLight[j];
        dx = p_stLight->stDirection.xX;
        dy = p_stLight->stDirection.xY;
        dz = p_stLight->stDirection.xZ;
        xLength = sqrtf(dx * dx + dy * dy + dz * dz);
        xLength = xLength > 0.0f ? 1.0f / xLength : 0.0f;
        a8_a3_xTo[j][0] = -dx * xLength;
        a8_a3_xTo[j][1] = -dy * xLength;
        a8_a3_xTo[j][2] = -dz * xLength;
    }
    xR = p_stMaterial->stDiffuse.xR;
    xG = p_stMaterial->stDiffuse.xG;
    xB = p_stMaterial->stDiffuse.xB;
    xA = p_stMaterial->stDiffuse.xA;
    for (i = 0; i < gs_lNbVertices; i++, p_xIn += gs_lStride)
    {
        x = p_xIn[0] * w[0][0] + p_xIn[1] * w[1][0] + p_xIn[2] * w[2][0] + w[3][0];
        y = p_xIn[0] * w[0][1] + p_xIn[1] * w[1][1] + p_xIn[2] * w[2][1] + w[3][1];
        z = p_xIn[0] * w[0][2] + p_xIn[1] * w[1][2] + p_xIn[2] * w[2][2] + w[3][2];
        nx = p_xIn[3] * a3_a3_xNormal[0][0] + p_xIn[4] * a3_a3_xNormal[1][0] + p_xIn[5] * a3_a3_xNormal[2][0];
        ny = p_xIn[3] * a3_a3_xNormal[0][1] + p_xIn[4] * a3_a3_xNormal[1][1] + p_xIn[5] * a3_a3_xNormal[2][1];
        nz = p_xIn[3] * a3_a3_xNormal[0][2] + p_xIn[4] * a3_a3_xNormal[1][2] + p_xIn[5] * a3_a3_xNormal[2][2];
        if (p_stRS->lNormalizeNormals)
        {
            xLength = sqrtf(nx * nx + ny * ny + nz * nz);
            xLength = xLength > 0.0f ? 1.0f / xLength : 0.0f;
            nx *= xLength;
            ny *= xLength;
            nz *= xLength;
        }
        xAmbientR = ((p_stRS->ulAmbientColor >> 16) & 0xFF) * (1.0f / 255.0f);
        xAmbientG = ((p_stRS->ulAmbientColor >> 8) & 0xFF) * (1.0f / 255.0f);
        xAmbientB = (p_stRS->ulAmbientColor & 0xFF) * (1.0f / 255.0f);
        xSumR = xSumG = xSumB = 0.0f;
        for (j = 0; j < p_stRS->lNbLights; j++)
        {
            p_stLight = &p_stRS->a8_stLight[j];
            dx = a8_a3_xTo[j][0];
            dy = a8_a3_xTo[j][1];
            dz = a8_a3_xTo[j][2];
            xPart = 1.0f;
            if (p_stLight->xType != 3.0f)
            {
                dx = p_stLight->stPosition.xX - x;
                dy = p_stLight->stPosition.xY - y;
                dz = p_stLight->stPosition.xZ - z;
                xLength = sqrtf(dx * dx + dy * dy + dz * dz);
                if (xLength > p_stLight->xRange)
                    continue;
                xPart = 1.0f / (p_stLight->a4_xAttenuation[0] + (p_stLight->a4_xAttenuation[1] + p_stLight->a4_xAttenuation[2] * xLength) * xLength + 1e-20f);
                xLength = 1.0f / (xLength + 1e-20f);
                dx *= xLength;
                dy *= xLength;
                dz *= xLength;
                if (p_stLight->xType == 2.0f)
                {
                    xCone = (dx * a8_a3_xTo[j][0] + dy * a8_a3_xTo[j][1] + dz * a8_a3_xTo[j][2] - p_stLight->xCosPhi) / (p_stLight->xCosTheta - p_stLight->xCosPhi + 1e-20f);
                    xPart *= xCone < 0.0f ? 0.0f : xCone > 1.0f ? 1.0f : xCone;
                }
            }
            xAmbientR += p_stLight->stAmbient.xR * xPart;
            xAmbientG += p_stLight->stAmbient.xG * xPart;
            xAmbientB += p_stLight->stAmbient.xB * xPart;
            xDot = (nx * dx + ny * dy + nz * dz) * xPart;
            if (xDot > 0.0f)
            {
                xSumR += p_stLight->stDiffuse.xR * xDot;
                xSumG += p_stLight->stDiffuse.xG * xDot;
                xSumB += p_stLight->stDiffuse.xB * xDot;
            }
        }
        if (gs_d_ulColor != NULL || gs_lColor > 0)
        {
            ulColor = gs_d_ulColor != NULL ? gs_d_ulColor[i] : *(const unsigned int *)(p_xIn + gs_lColor);
            xR = ((ulColor >> 16) & 0xFF) * (1.0f / 255.0f);
            xG = ((ulColor >> 8) & 0xFF) * (1.0f / 255.0f);
            xB = (ulColor & 0xFF) * (1.0f / 255.0f);
            xA = (ulColor >> 24) * (1.0f / 255.0f);
        }
        gs_d_ulLit[i] = fn_ulByte(xA) << 24
            | fn_ulByte(p_stMaterial->stEmissive.xR + p_stMaterial->stAmbient.xR * xAmbientR + xR * xSumR) << 16
            | fn_ulByte(p_stMaterial->stEmissive.xG + p_stMaterial->stAmbient.xG * xAmbientG + xG * xSumG) << 8
            | fn_ulByte(p_stMaterial->stEmissive.xB + p_stMaterial->stAmbient.xB * xAmbientB + xB * xSumB);
    }
    gs_bLit = 1;
}

/* the colours are the engine's, alpha first, the chip wants it last */
static void fn_vPutColor(unsigned int ulColor)
{
    GX_Color1u32(ulColor << 8 | ulColor >> 24);
}

void GLI_fn_vDrawElement(int lFirstVertex, const short *d_xIndex, int lNbIndices, unsigned char bStrip)
{
    const unsigned int *d_ulColor = gs_d_ulColor;
    unsigned char bNormal = 0;
    unsigned short uwIndex;
    int lColorStride = 1, lNbInDraw, i;

    if (lNbIndices < 3)
        return;
    if (GLI_g_stRenderStates.lLighting)
    {
        if (!gs_bLit)
            fn_vLight();
        d_ulColor = gs_d_ulLit;
    }
    else if (d_ulColor == NULL && gs_lColor > 0)
    {
        d_ulColor = (const unsigned int *)gs_d_xVertex + gs_lColor;
        lColorStride = gs_lStride;
    }
    fn_vSetState(0);
    GX_ClearVtxDesc();
    GX_SetVtxDesc(GX_VA_POS, GX_INDEX16);
    GX_SetArray(GX_VA_POS, (void *)gs_d_xVertex, gs_lStride * sizeof(float));
    for (i = 0; i < 2; i++)
        bNormal |= GLI_g_a2_stTextureStage[i].lCoordinate == GLI_C_lCameraNormal;
    if (bNormal)
    {
        GX_SetVtxDesc(GX_VA_NRM, GX_INDEX16);
        GX_SetArray(GX_VA_NRM, (void *)(gs_d_xVertex + 3), gs_lStride * sizeof(float));
    }
    GX_SetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    for (i = 0; i < 2; i++)
        if (gs_a2_lUV[i] > 0)
        {
            GX_SetVtxDesc(GX_VA_TEX0 + i, GX_INDEX16);
            GX_SetArray(GX_VA_TEX0 + i, (void *)(gs_d_xVertex + gs_a2_lUV[i]), gs_lStride * sizeof(float));
        }
    for (; lNbIndices >= 3; lNbIndices -= lNbInDraw, d_xIndex += lNbInDraw)
    {
        lNbInDraw = SDL_min(lNbIndices, 65535);     /* a multiple of 3 */
        GX_Begin(bStrip ? GX_TRIANGLESTRIP : GX_TRIANGLES, GX_VTXFMT0, lNbInDraw);
        for (i = 0; i < lNbInDraw; i++)
        {
            uwIndex = (unsigned short)(lFirstVertex + (unsigned short)d_xIndex[i]);
            GX_Position1x16(uwIndex);
            if (bNormal)
                GX_Normal1x16(uwIndex);
            fn_vPutColor(d_ulColor != NULL ? d_ulColor[uwIndex * lColorStride] : 0xFFFFFFFF);
            if (gs_a2_lUV[0] > 0)
                GX_TexCoord1x16(uwIndex);
            if (gs_a2_lUV[1] > 0)
                GX_TexCoord1x16(uwIndex);
        }
        GX_End();
    }
}

/*------------------------------------------------ sprites and the screen ------------------------------------------------*/

static void fn_vBeginQuads(int lNbVertices, unsigned char bQuads, unsigned char bScreen)
{
    gs_a2_lUV[0] = gs_a2_lUV[1] = 0;        /* both stages take the coordinates of the vertex */
    fn_vSetState(bScreen);
    GX_ClearVtxDesc();
    GX_SetVtxDesc(GX_VA_POS, GX_DIRECT);
    GX_SetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GX_SetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GX_SetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GX_Begin(bQuads ? GX_QUADS : GX_TRIANGLES, GX_VTXFMT0, lNbVertices);
}

/* triangles, or quads whose corners follow each other around */
void GLI_fn_vDrawSprites(const GLI_tdstSpriteVertex *d_stVertex, int lNbVertices, unsigned char bQuads)
{
    int lNbInDraw, i;

    for (lNbVertices -= lNbVertices % (bQuads ? 4 : 3); lNbVertices > 0; lNbVertices -= lNbInDraw)
    {
        lNbInDraw = SDL_min(lNbVertices, 65532);    /* a multiple of 3 and 4 */
        fn_vBeginQuads(lNbInDraw, bQuads, 0);
        for (i = 0; i < lNbInDraw; i++, d_stVertex++)
        {
            GX_Position3f32(d_stVertex->stPosition.xX, d_stVertex->stPosition.xY, d_stVertex->stPosition.xZ);
            fn_vPutColor(d_stVertex->ulColor);
            GX_TexCoord2f32(d_stVertex->xU, d_stVertex->xV);
            GX_TexCoord2f32(d_stVertex->xU, d_stVertex->xV);
        }
        GX_End();
    }
}

/* triangles, or quads, given in pixels of the target. All corners of one have the same depth in space (xRHW) */
void GLI_fn_vDrawScreen(const GLI_tdstScreenVertex *d_stVertex, int lNbVertices, unsigned char bQuads)
{
    int i;

    lNbVertices -= lNbVertices % (bQuads ? 4 : 3);
    if (lNbVertices <= 0)
        return;
    fn_vBeginQuads(lNbVertices, bQuads, 1);
    for (i = 0; i < lNbVertices; i++, d_stVertex++)
    {
        GX_Position3f32(d_stVertex->xX, d_stVertex->xY, d_stVertex->xZ);
        fn_vPutColor(d_stVertex->ulColor);
        GX_TexCoord2f32(d_stVertex->xU, d_stVertex->xV);
        GX_TexCoord2f32(d_stVertex->xU, d_stVertex->xV);
    }
    GX_End();
}

/* a rectangle that replaces what is there, with a texture or in one colour */
static void fn_vFill(const tdstRect *p_stRect, tdstTexture *p_stTexture, unsigned int ulColor, unsigned char bDepth, unsigned char bColor)
{
    static GLI_tdstRenderStates s_stStates;
    GLI_tdstTextureStage a2_stStage[2];
    GLI_tdstScreenVertex a4_stVertex[4];
    int i;

    s_stStates = GLI_g_stRenderStates;
    memcpy(a2_stStage, GLI_g_a2_stTextureStage, sizeof(a2_stStage));
    GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
    GLI_g_stRenderStates.lAlphaTest = 0;
    GLI_g_stRenderStates.lAlphaBlend = !bColor;
    GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendZero;
    GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendOne;
    GLI_g_stRenderStates.lZTest = GLI_g_stRenderStates.lZWriteEnable = bDepth;
    GLI_g_stRenderStates.lZFunc = GLI_C_lDepthAlways;
    GLI_g_stRenderStates.lMipFilter = GLI_C_lMipNone;
    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, p_stTexture ? GLI_C_lArgTexture : GLI_C_lArgDiffuse, 0, GLI_C_lOpArg1, GLI_C_lArgDiffuse, 0);
    GLI_g_a2_stTextureStage[0].lAddressU = GLI_g_a2_stTextureStage[0].lAddressV = GLI_C_lAddressClamp;
    GLI_g_a2_stTextureStage[0].p_vTexture = p_stTexture;
    GLI_g_a2_stTextureStage[1].lColorOp = GLI_C_lOpOff;
    for (i = 0; i < 4; i++)
    {
        a4_stVertex[i].xU = i == 1 || i == 2 ? 1.0f : 0.0f;
        a4_stVertex[i].xV = i >= 2 ? 1.0f : 0.0f;
        a4_stVertex[i].xX = p_stRect->lLeft + a4_stVertex[i].xU * p_stRect->lWidth - 0.5f;
        a4_stVertex[i].xY = p_stRect->lTop + a4_stVertex[i].xV * p_stRect->lHeight - 0.5f;
        a4_stVertex[i].xZ = 1.0f;
        a4_stVertex[i].xRHW = 1.0f;
        a4_stVertex[i].ulColor = ulColor | 0xFF000000;
    }
    GLI_fn_vDrawScreen(a4_stVertex, 4, 1);
    GLI_g_stRenderStates = s_stStates;
    memcpy(GLI_g_a2_stTextureStage, a2_stStage, sizeof(a2_stStage));
}

/* the part of the target in the viewport */
void GLI_fn_vClearTarget(unsigned char bDepth, unsigned char bColor, unsigned int ulColor)
{
    fn_vFill(&gs_stViewport, NULL, ulColor, bDepth, bColor);
}

void GLI_fn_vSetViewport(int lLeft, int lTop, int lWidth, int lHeight)
{
    gs_stViewport.lLeft = lLeft;
    gs_stViewport.lTop = lTop;
    gs_stViewport.lWidth = lWidth;
    gs_stViewport.lHeight = lHeight;
    GX_SetViewport(lLeft, lTop, lWidth, lHeight, 0.0f, 1.0f);
    GX_SetScissor(lLeft, lTop, lWidth, lHeight);
}

/*------------------------------------------------ textures ------------------------------------------------*/

/* the memory comes with the picture: a texture that can be drawn to gets none, see GLI_fn_vSetTarget */
void *GLI_fn_p_vCreateTexture(int lWidth, int lHeight, int lNbLevels)
{
    tdstTexture *p_stTexture = SDL_calloc(1, sizeof(tdstTexture));

    p_stTexture->lWidth = lWidth;
    p_stTexture->lHeight = lHeight;
    p_stTexture->lNbLevels = SDL_max(lNbLevels, 1);
    return p_stTexture;
}

static unsigned short fn_uwPixel(Uint32 ulColor)
{
    unsigned int ulA = ulColor >> 24, ulR = (ulColor >> 16) & 0xFF, ulG = (ulColor >> 8) & 0xFF, ulB = ulColor & 0xFF;

    ulA = (ulA * 7 + 127) / 255;
    if (ulA == 7)
        return (unsigned short)(0x8000 | (ulR * 31 + 127) / 255 << 10 | (ulG * 31 + 127) / 255 << 5 | (ulB * 31 + 127) / 255);
    return (unsigned short)(ulA << 12 | (ulR * 15 + 127) / 255 << 8 | (ulG * 15 + 127) / 255 << 4 | (ulB * 15 + 127) / 255);
}

/* the chip has a picture in squares of 4 by 4 */
void GLI_fn_vLoadTexture(void *_p_vTexture, int lWidth, int lHeight, int lNbLevels, GLI_tdePixel ePixel, const void *p_vPixels)
{
    static const SDL_PixelFormat c_a_eFormat[] =    /* by GLI_tdePixel */
    {
        SDL_PIXELFORMAT_BGRX32, SDL_PIXELFORMAT_BGRA32, SDL_PIXELFORMAT_BGR24, SDL_PIXELFORMAT_RGB565, SDL_PIXELFORMAT_ARGB1555, SDL_PIXELFORMAT_ARGB4444
    };
    static Uint32 s_a4_a_ulLine[4][1024];
    static Uint16 s_a4_a_uwSwapped[4][1024];
    tdstTexture *p_stTexture = _p_vTexture;
    SDL_PixelFormat eFormat = c_a_eFormat[ePixel];
    int lPitch, lLinePitch, i, w, h, x, y, xx, yy;
    const Uint8 *p_ucPixels = p_vPixels;
    const void *p_vLines;
    unsigned short *p_uwOut;
    u32 ulSize = 0;

    for (i = 0, w = p_stTexture->lWidth, h = p_stTexture->lHeight; i < p_stTexture->lNbLevels; i++, w = SDL_max(w / 2, 1), h = SDL_max(h / 2, 1))
        ulSize += (w + 3) / 4 * ((h + 3) / 4) * 32;
    if (p_stTexture->d_uwPixels != NULL)
        GX_DrawDone();                              /* what is drawn already has the old picture */
    else if ((p_stTexture->d_uwPixels = memalign(32, ulSize)) == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "no memory for a texture of %d x %d", p_stTexture->lWidth, p_stTexture->lHeight);
        return;
    }
    p_uwOut = p_stTexture->d_uwPixels;
    if (lWidth > p_stTexture->lWidth || lHeight > p_stTexture->lHeight)
        return;
    for (i = 0, w = lWidth, h = lHeight; i < SDL_min(lNbLevels, p_stTexture->lNbLevels); i++, w = SDL_max(w / 2, 1), h = SDL_max(h / 2, 1))
    {
        lPitch = w * SDL_BYTESPERPIXEL(eFormat);
        for (y = 0; y < h; y += 4)
        {
            p_vLines = p_ucPixels + y * lPitch;
            lLinePitch = lPitch;
            if (SDL_BYTESPERPIXEL(eFormat) == 2)    /* SDL has these only in the machine's order */
            {
                for (yy = 0; yy < SDL_min(h - y, 4); yy++)
                    for (xx = 0; xx < w; xx++)
                        s_a4_a_uwSwapped[yy][xx] = SDL_Swap16LE(((const Uint16 *)p_vLines)[yy * w + xx]);
                p_vLines = s_a4_a_uwSwapped;
                lLinePitch = sizeof(s_a4_a_uwSwapped[0]);
            }
            SDL_ConvertPixels(w, SDL_min(h - y, 4), eFormat, p_vLines, lLinePitch, SDL_PIXELFORMAT_ARGB8888, s_a4_a_ulLine, sizeof(s_a4_a_ulLine[0]));
            for (x = 0; x < w; x += 4)
                for (yy = 0; yy < 4; yy++)
                    for (xx = 0; xx < 4; xx++)
                        *p_uwOut++ = fn_uwPixel(s_a4_a_ulLine[SDL_min(yy, h - y - 1)][SDL_min(x + xx, w - 1)]);
            if (w < p_stTexture->lWidth && i == 0)  /* a part of a larger one */
                p_uwOut += ((p_stTexture->lWidth + 3) / 4 - (w + 3) / 4) * 16;
        }
        p_ucPixels += h * lPitch;
    }
    DCFlushRange(p_stTexture->d_uwPixels, ulSize);
    GX_InvalidateTexAll();
}

void GLI_fn_vReleaseTexture(void *_p_vTexture)
{
    tdstTexture *p_stTexture = _p_vTexture;
    int i;

    if (p_stTexture == NULL)
        return;
    GX_DrawDone();
    for (i = 0; i < 2; i++)
        if (GLI_g_a2_stTextureStage[i].p_vTexture == p_stTexture)
            GLI_g_a2_stTextureStage[i].p_vTexture = NULL;
    free(p_stTexture->d_uwPixels);
    SDL_free(p_stTexture);
}

/* no level draws to a texture (docs/RENDERER.md): the chip has one place to draw, which would have to be kept aside */
void GLI_fn_vSetTarget(void *_p_vTexture, int lWidth, int lHeight)
{
}

/*------------------------------------------------ pictures ------------------------------------------------*/

/* stretched over the rectangle, whatever the viewport is */
void GLI_fn_vBlitToTarget(const GLI_tdstSurface *p_stSurface, int lLeft, int lTop, int lWidth, int lHeight)
{
    tdstRect stViewport = gs_stViewport, stDest = { lLeft, lTop, lWidth, lHeight };

    GLI_fn_vReleaseTexture(gs_p_stBlit);
    gs_p_stBlit = GLI_fn_p_vCreateTexture(p_stSurface->lWidth, p_stSurface->lHeight, 1);
    GLI_fn_vLoadTexture(gs_p_stBlit, p_stSurface->lWidth, p_stSurface->lHeight, 1, p_stSurface->ePixel, p_stSurface->p_ucPixels);
    GLI_fn_vSetViewport(0, 0, gs_lScreenWidth, gs_lScreenHeight);
    fn_vFill(&stDest, gs_p_stBlit, 0xFFFFFFFF, 0, 1);
    GLI_fn_vSetViewport(stViewport.lLeft, stViewport.lTop, stViewport.lWidth, stViewport.lHeight);
}

static Uint32 fn_ulFromYuv(int lY, int lU, int lV)
{
    int lC = 298 * (lY - 16) + 128, lR = lC + 409 * (lV - 128), lG = lC - 100 * (lU - 128) - 208 * (lV - 128), lB = lC + 516 * (lU - 128);

    return SDL_clamp(lR >> 8, 0, 255) << 16 | SDL_clamp(lG >> 8, 0, 255) << 8 | SDL_clamp(lB >> 8, 0, 255);
}

/* what the screen shows, from its own memory: two points share their colour there */
static void fn_vGetShown(Uint32 *p_ulOut)
{
    const Uint8 *p_ucLine, *p_ucPair;
    int x, y;

    for (y = 0; y < gs_lScreenHeight; y++)
    {
        p_ucLine = (const Uint8 *)gs_a2_p_vShown[gs_lShown] + y * gs_p_stMode->xfbHeight / gs_lScreenHeight * VIDEO_PadFramebufferWidth(gs_p_stMode->fbWidth) * 2;
        for (x = 0; x < gs_lScreenWidth; x++)
        {
            p_ucPair = p_ucLine + x * gs_p_stMode->fbWidth / gs_lScreenWidth / 2 * 4;
            *p_ulOut++ = SDL_Swap32LE(fn_ulFromYuv(p_ucPair[(x & 1) * 2], p_ucPair[1], p_ucPair[3]));
        }
    }
}

/* what is drawn so far: a copy as a texture of 32 bits, squares with alpha and red first, green and blue behind */
static void fn_vGetDrawn(Uint32 *p_ulOut)
{
    int lWidth = (gs_lScreenWidth + 3) & ~3, x, y;
    u32 ulSize = GX_GetTexBufferSize(lWidth, gs_lScreenHeight, GX_TF_RGBA8, GX_FALSE, 0);
    Uint8 *d_ucCopy = memalign(32, ulSize), *p_uc;

    if (d_ucCopy == NULL)
        return;
    DCInvalidateRange(d_ucCopy, ulSize);
    GX_SetTexCopySrc(0, 0, lWidth, gs_lScreenHeight);
    GX_SetTexCopyDst(lWidth, gs_lScreenHeight, GX_TF_RGBA8, GX_FALSE);
    GX_CopyTex(d_ucCopy, GX_FALSE);
    GX_PixModeSync();
    GX_DrawDone();
    for (y = 0; y < gs_lScreenHeight; y++)
        for (x = 0; x < gs_lScreenWidth; x++)
        {
            p_uc = d_ucCopy + (y / 4 * (lWidth / 4) + x / 4) * 64 + (y % 4 * 4 + x % 4) * 2;
            *p_ulOut++ = SDL_Swap32LE(p_uc[1] << 16 | p_uc[32] << 8 | p_uc[33]);
        }
    free(d_ucCopy);
}

GLI_tdstSurface *GLI_fn_p_stGetPicture(unsigned char bPresented)
{
    GLI_tdstSurface *p_stSurface;

    GLI_fn_ucCreateSurfaceForBlit(&p_stSurface, gs_lScreenWidth, gs_lScreenHeight, 32);
    if (bPresented)
        fn_vGetShown((Uint32 *)p_stSurface->p_ucPixels);
    else
        fn_vGetDrawn((Uint32 *)p_stSurface->p_ucPixels);
    return p_stSurface;
}

/* until the picture before is seen: the next one goes where the one before that is */
void GLI_fn_vWaitForScreen(void)
{
    if (!REGRESS_fn_bActive() && VIDEO_GetRetraceCount() == gs_ulRetrace)
        VIDEO_WaitVSync();
}

void GLI_fn_vPresent(void)
{
    GLI_tdstSurface *p_stSurface;
    SDL_Surface *p_stShot;
    static unsigned int s_ulLastShot = 0xFFFFFFFF;
    unsigned int ulPicture = REGRESS_fn_ulFrame() + 1;      /* as the original counts, which reads the input before it shows */
    char szName[32];

    if (REGRESS_fn_bShot(ulPicture) && s_ulLastShot != ulPicture)
    {
        s_ulLastShot = ulPicture;
        p_stSurface = GLI_fn_p_stGetPicture(0);
        p_stShot = SDL_CreateSurfaceFrom(p_stSurface->lWidth, p_stSurface->lHeight, SDL_PIXELFORMAT_BGRX32, p_stSurface->p_ucPixels, p_stSurface->lWidth * 4);
        SDL_snprintf(szName, sizeof(szName), "shot%05u.bmp", s_ulLastShot);
        SDL_SaveBMP(p_stShot, szName);
        SDL_DestroySurface(p_stShot);
        GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
    }
    GX_DrawDone();
    GLI_fn_vWaitForScreen();
    GX_CopyDisp(gs_a2_p_vShown[!gs_lShown], GX_FALSE);
    GX_DrawDone();
    gs_lShown = !gs_lShown;
    VIDEO_SetNextFramebuffer(gs_a2_p_vShown[gs_lShown]);
    VIDEO_Flush();
    gs_ulRetrace = VIDEO_GetRetraceCount();
    gs_ulFrame++;
}

/* the screen has no more pictures a second than the game */
unsigned char GLI_fn_bCanPresentBetween(void)
{
    return 0;
}

unsigned char GLI_fn_bPresentBetween(float (*p_fn_xPart)(void), unsigned long long ulEnd)
{
    return 0;
}

void GLI_fn_vEndPresentBetween(void)
{
}

#endif
