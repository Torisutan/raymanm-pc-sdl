/* The renderer (src/GLI/Specif/SDL_Render.c) against Direct3D 8: every scene is drawn by both with the same state, vertices and
 * textures, and the pictures are compared. The scenes have what the game's levels never show too (docs/RENDERER.md). The windows are
 * hidden. rendertest [FOLDER]: writes the pictures there, the renderer's on the left, Direct3D's on the right. */
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "d3d8.h"
#include "GLI/Specif/Render.h"
#include "VIG/Specif/PC_Vignette.h"

#define C_lWidth  320
#define C_lHeight 240
#define C_lGrid   12            /* the surface has this many squares on a side */
#define C_lNbSets 2

typedef struct tdstVertex_
{
    float a3_xPosition[3], a3_xNormal[3];
    Uint32 ulColor;
    float a2_a2_xUV[C_lNbSets][2];
} tdstVertex;

typedef struct tdstTexture_
{
    SDL_GPUTexture *p_stSdl;
    IDirect3DTexture8 *p_stD3d;
} tdstTexture;

static IDirect3DDevice8 *gs_p_stDevice;
static tdstTexture gs_stPicture, gs_stHoles, gs_stTarget;
static IDirect3DTexture8 *gs_a2_p_stBound[2];
static tdstVertex gs_a_stVertex[(C_lGrid + 1) * (C_lGrid + 1)];
static short gs_a_xIndex[C_lGrid * C_lGrid * 6];
static const char *gs_szFolder;
static int gs_iScenes, gs_iErrors;

#define D3D(name) gs_p_stDevice->lpVtbl->name

static void fn_vCheck(long lResult, int iLine)
{
    if (lResult < 0)
    {
        printf("line %d: Direct3D says %08lx\n", iLine, lResult);
        exit(2);
    }
}
#define CHECK(x) fn_vCheck((x), __LINE__)

static DWORD fn_ulBits(float x)
{
    DWORD ul;

    memcpy(&ul, &x, sizeof(ul));
    return ul;
}

/**** The state, given to Direct3D ****/

static void fn_vStage(int i)
{
    static const DWORD c_a_ulArg[] = { 0, 1, 2 };
    const GLI_tdstTextureStage *p_st = &GLI_g_a2_stTextureStage[i];
    int iSets = i;

    D3D(SetTextureStageState)(gs_p_stDevice, i, 1, p_st->lColorOp);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 2, c_a_ulArg[p_st->lColorArg1]);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 3, c_a_ulArg[p_st->lColorArg2]);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 4, p_st->lAlphaOp);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 5, c_a_ulArg[p_st->lAlphaArg1]);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 6, c_a_ulArg[p_st->lAlphaArg2]);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 11, p_st->lCoordinate == GLI_C_lCameraNormal ? 0x10000 | iSets : p_st->lCoordinate);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 13, p_st->lAddressU);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 14, p_st->lAddressV);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 16, 2);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 17, 2);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 18, i == 0 ? GLI_g_stRenderStates.lMipFilter : 0);
    D3D(SetTextureStageState)(gs_p_stDevice, i, 24, p_st->lTransform ? 2 : 0);
    D3D(SetTransform)(gs_p_stDevice, 16 + i, &p_st->stMatrix);
    CHECK(D3D(SetTexture)(gs_p_stDevice, i, gs_a2_p_stBound[i]));
}

static void fn_vState(void)
{
    const GLI_tdstRenderStates *p_st = &GLI_g_stRenderStates;
    D3DMATERIAL8 stMaterial = { 0 };
    int i;

    D3D(SetRenderState)(gs_p_stDevice, 7, p_st->lZTest);
    D3D(SetRenderState)(gs_p_stDevice, 14, p_st->lZWriteEnable);
    D3D(SetRenderState)(gs_p_stDevice, 23, p_st->lZFunc);
    D3D(SetRenderState)(gs_p_stDevice, 15, p_st->lAlphaTest);
    D3D(SetRenderState)(gs_p_stDevice, 24, 0xC0);
    D3D(SetRenderState)(gs_p_stDevice, 25, 7);
    D3D(SetRenderState)(gs_p_stDevice, 27, p_st->lAlphaBlend);
    D3D(SetRenderState)(gs_p_stDevice, 19, p_st->lSrcBlend);
    D3D(SetRenderState)(gs_p_stDevice, 20, p_st->lDstBlend);
    D3D(SetRenderState)(gs_p_stDevice, 22, p_st->lCullMode);
    D3D(SetRenderState)(gs_p_stDevice, 26, 1);
    D3D(SetRenderState)(gs_p_stDevice, 28, p_st->lFog);
    D3D(SetRenderState)(gs_p_stDevice, 34, p_st->ulFogColor);
    D3D(SetRenderState)(gs_p_stDevice, 36, fn_ulBits(p_st->xFogStart));
    D3D(SetRenderState)(gs_p_stDevice, 37, fn_ulBits(p_st->xFogEnd));
    D3D(SetRenderState)(gs_p_stDevice, 140, 3);
    D3D(SetRenderState)(gs_p_stDevice, 137, p_st->lLighting);
    D3D(SetRenderState)(gs_p_stDevice, 139, p_st->ulAmbientColor);
    D3D(SetRenderState)(gs_p_stDevice, 143, p_st->lNormalizeNormals);
    D3D(SetTransform)(gs_p_stDevice, 256, &p_st->stWorld);
    D3D(SetTransform)(gs_p_stDevice, 2, &p_st->stView);
    D3D(SetTransform)(gs_p_stDevice, 3, &p_st->stProjection);
    memcpy(&stMaterial.Diffuse, &GLI_g_stDeviceMaterial.stDiffuse, sizeof(D3DCOLORVALUE));
    memcpy(&stMaterial.Ambient, &GLI_g_stDeviceMaterial.stAmbient, sizeof(D3DCOLORVALUE));
    memcpy(&stMaterial.Emissive, &GLI_g_stDeviceMaterial.stEmissive, sizeof(D3DCOLORVALUE));
    CHECK(D3D(SetMaterial)(gs_p_stDevice, &stMaterial));
    for (i = 0; i < 8; i++)
    {
        const GLI_tdstDeviceLight *p_stLight = &p_st->a8_stLight[i];
        D3DLIGHT8 stLight = { 0 };

        if (i < p_st->lNbLights)
        {
            stLight.Type = (DWORD)p_stLight->xType;
            memcpy(&stLight.Diffuse, &p_stLight->stDiffuse, sizeof(D3DCOLORVALUE));
            memcpy(&stLight.Ambient, &p_stLight->stAmbient, sizeof(D3DCOLORVALUE));
            memcpy(&stLight.Position, &p_stLight->stPosition, sizeof(D3DVECTOR));
            memcpy(&stLight.Direction, &p_stLight->stDirection, sizeof(D3DVECTOR));
            stLight.Range = p_stLight->xRange;
            stLight.Falloff = 1.0f;
            stLight.Attenuation0 = p_stLight->a4_xAttenuation[0];
            stLight.Attenuation1 = p_stLight->a4_xAttenuation[1];
            stLight.Attenuation2 = p_stLight->a4_xAttenuation[2];
            stLight.Theta = 2.0f * acosf(p_stLight->xCosTheta);
            stLight.Phi = 2.0f * acosf(p_stLight->xCosPhi);
            CHECK(D3D(SetLight)(gs_p_stDevice, i, &stLight));
        }
        D3D(LightEnable)(gs_p_stDevice, i, i < p_st->lNbLights);
    }
    fn_vStage(0);
    fn_vStage(1);
}

/**** Draws, by both ****/

/* iColor: 0 none, 1 in the vertex, 2 in a list of their own */
static void fn_vDraw(const tdstVertex *d_stVertex, long lNbVertices, const short *d_xIndex, long lNbIndices, unsigned char bStrip, int iColor)
{
    static float s_a_xVertex[1000 * 11];
    static unsigned long s_a_ulColor[1000];
    GLI_tdstElementBuffers stBuffers = { 0 };
    long lStride = 6 + (iColor == 1) + 2 * C_lNbSets, lD3d = 6 + (iColor != 0) + 2 * C_lNbSets, i;
    static float s_a_xD3d[1000 * 11];

    for (i = 0; i < lNbVertices; i++)
    {
        float *p_x = s_a_xVertex + i * lStride, *p_xD3d = s_a_xD3d + i * lD3d;

        memcpy(p_x, d_stVertex + i, 6 * sizeof(float));
        memcpy(p_xD3d, d_stVertex + i, 6 * sizeof(float));
        if (iColor == 1)
            memcpy(p_x + 6, &d_stVertex[i].ulColor, 4);
        if (iColor != 0)
            memcpy(p_xD3d + 6, &d_stVertex[i].ulColor, 4);
        memcpy(p_x + 6 + (iColor == 1), d_stVertex[i].a2_a2_xUV, sizeof(d_stVertex[i].a2_a2_xUV));
        memcpy(p_xD3d + 6 + (iColor != 0), d_stVertex[i].a2_a2_xUV, sizeof(d_stVertex[i].a2_a2_xUV));
        s_a_ulColor[i] = d_stVertex[i].ulColor;
    }
    stBuffers.d_xVertex = s_a_xVertex;
    stBuffers.lNbVertices = lNbVertices;
    stBuffers.ulVertexSize = lStride * sizeof(float);
    stBuffers.ulVertexFormat = 0x12 | C_lNbSets << 8 | (iColor == 1 ? 0x40 : 0);
    stBuffers.a5_d_ulColor[0] = iColor == 2 ? s_a_ulColor : NULL;
    GLI_fn_vDrawElement(GLI_fn_lAddElement(&stBuffers, 0), d_xIndex, lNbIndices, bStrip);

    fn_vState();
    CHECK(D3D(SetVertexShader)(gs_p_stDevice, 0x12 | C_lNbSets << 8 | (iColor ? 0x40 : 0)));
    CHECK(D3D(DrawIndexedPrimitiveUP)(gs_p_stDevice, bStrip ? 5 : 4, 0, lNbVertices, bStrip ? lNbIndices - 2 : lNbIndices / 3, d_xIndex, (D3DFORMAT)101,
        s_a_xD3d, lD3d * sizeof(float)));
}

static void fn_vSurface(int iColor)
{
    fn_vDraw(gs_a_stVertex, SDL_arraysize(gs_a_stVertex), gs_a_xIndex, SDL_arraysize(gs_a_xIndex), 0, iColor);
}

static void fn_vQuadIndices(short *a_x, long lNbQuads)
{
    static const short c_a_x[6] = { 0, 1, 2, 0, 2, 3 };
    long i;

    for (i = 0; i < lNbQuads * 6; i++)
        a_x[i] = (short)(i / 6 * 4 + c_a_x[i % 6]);
}

/* a rectangle on the screen */
static void fn_vRectangle(float xLeft, float xTop, float xRight, float xBottom, float xZ, unsigned long ulColor)
{
    GLI_tdstScreenVertex a4_st[4] = { 0 };
    short a_x[6];
    int i;

    for (i = 0; i < 4; i++)
    {
        a4_st[i].xX = i == 1 || i == 2 ? xRight : xLeft;
        a4_st[i].xY = i >= 2 ? xBottom : xTop;
        a4_st[i].xZ = xZ;
        a4_st[i].xRHW = 1.0f;
        a4_st[i].ulColor = i == 0 ? ulColor ^ 0x00404040 : ulColor;
        a4_st[i].xU = i == 1 || i == 2 ? 1.0f : 0.0f;
        a4_st[i].xV = i >= 2 ? 1.0f : 0.0f;
    }
    GLI_fn_vDrawScreen(a4_st, 4, 1);
    fn_vState();
    fn_vQuadIndices(a_x, 1);
    CHECK(D3D(SetVertexShader)(gs_p_stDevice, 0x144));
    CHECK(D3D(DrawIndexedPrimitiveUP)(gs_p_stDevice, 4, 0, 4, 2, a_x, (D3DFORMAT)101, a4_st, sizeof(a4_st[0])));
}

static void fn_vSprites(void)
{
    GLI_tdstSpriteVertex a_st[24] = { 0 };
    short a_x[36];
    int i;

    for (i = 0; i < 24; i++)
    {
        int c = i % 4;

        a_st[i].stPosition.xX = (i / 4) * 0.8f - 2.4f + (c == 1 || c == 2 ? 0.7f : 0.0f);
        a_st[i].stPosition.xY = (c >= 2 ? 0.7f : 0.0f) - 0.3f;
        a_st[i].stPosition.xZ = (i / 4) * 0.2f;
        a_st[i].ulColor = 0xFF204080 * (i / 4 + 1) | 0xC0000000;
        a_st[i].xU = c == 1 || c == 2 ? 1.0f : 0.0f;
        a_st[i].xV = c >= 2 ? 1.0f : 0.0f;
    }
    GLI_fn_vDrawSprites(a_st, 24, 1);
    fn_vState();
    fn_vQuadIndices(a_x, 6);
    CHECK(D3D(SetVertexShader)(gs_p_stDevice, 0x142));
    CHECK(D3D(DrawIndexedPrimitiveUP)(gs_p_stDevice, 4, 0, 24, 12, a_x, (D3DFORMAT)101, a_st, sizeof(a_st[0])));
}

static void fn_vClear(unsigned char bDepth, unsigned char bColor, unsigned long ulColor)
{
    GLI_fn_vClearTarget(bDepth, bColor, ulColor);
    CHECK(D3D(Clear)(gs_p_stDevice, 0, NULL, (bDepth ? 2 : 0) | (bColor ? 1 : 0), ulColor, 1.0f, 0));
}

static void fn_vViewport(long lLeft, long lTop, long lWidth, long lHeight)
{
    D3DVIEWPORT8 st = { lLeft, lTop, lWidth, lHeight, 0.0f, 1.0f };

    GLI_fn_vSetViewport(lLeft, lTop, lWidth, lHeight);
    CHECK(D3D(SetViewport)(gs_p_stDevice, &st));
}

static void fn_vTexture(int iStage, const tdstTexture *p_st)
{
    GLI_g_a2_stTextureStage[iStage].p_vTexture = p_st ? p_st->p_stSdl : NULL;
    gs_a2_p_stBound[iStage] = p_st ? p_st->p_stD3d : NULL;
}

/**** Things to draw ****/

static void fn_vIdentity(GLI_tdstDrawMatrix *p_st)
{
    int i;

    memset(p_st, 0, sizeof(*p_st));
    for (i = 0; i < 4; i++)
        p_st->a4_a4_f[i][i] = 1.0f;
}

/* rows: turned around x and y, each axis with its size, then moved */
static void fn_vWorld(float xTurnX, float xTurnY, float xSizeX, float xSizeY, float xSizeZ, float xZ)
{
    float (*m)[4] = GLI_g_stRenderStates.stWorld.a4_a4_f;
    float cx = cosf(xTurnX), sx = sinf(xTurnX), cy = cosf(xTurnY), sy = sinf(xTurnY);
    float a3_a3_x[3][3] = { { cy, 0, -sy }, { sx * sy, cx, sx * cy }, { cx * sy, -sx, cx * cy } };
    float a3_xSize[3] = { xSizeX, xSizeY, xSizeZ };
    int i, j;

    fn_vIdentity(&GLI_g_stRenderStates.stWorld);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            m[i][j] = a3_a3_x[i][j] * a3_xSize[i];
    m[3][2] = xZ;
}

static void fn_vLoad(tdstTexture *p_st, long lSize, long lNbLevels, const Uint32 *d_ulPixels)
{
    long i, y, lLevel = lSize;
    D3DLOCKED_RECT stLock;
    const Uint32 *p_ul = d_ulPixels;

    p_st->p_stSdl = GLI_fn_p_vCreateTexture(lSize, lSize, lNbLevels);
    GLI_fn_vLoadTexture(p_st->p_stSdl, lSize, lSize, lNbLevels, GLI_ePixelA8R8G8B8, d_ulPixels);
    CHECK(D3D(CreateTexture)(gs_p_stDevice, lSize, lSize, lNbLevels, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &p_st->p_stD3d));
    for (i = 0; i < lNbLevels; i++, lLevel /= 2)
    {
        CHECK(p_st->p_stD3d->lpVtbl->LockRect(p_st->p_stD3d, i, &stLock, NULL, 0));
        for (y = 0; y < lLevel; y++, p_ul += lLevel)
            memcpy((char *)stLock.pBits + y * stLock.Pitch, p_ul, lLevel * 4);
        p_st->p_stD3d->lpVtbl->UnlockRect(p_st->p_stD3d, i);
    }
}

static void fn_vMakeThings(void)
{
    static Uint32 s_a_ul[2][64 * 64 * 2];
    Uint32 *p_ul = s_a_ul[0], *p_ulHoles = s_a_ul[1];
    long l, x, y, n = 0;

    for (l = 64; l > 0; l /= 2)
        for (y = 0; y < l; y++)
            for (x = 0; x < l; x++)
            {
                float u = (x + 0.5f) / l, v = (y + 0.5f) / l;
                int bCheck = ((int)(u * 8) ^ (int)(v * 8)) & 1;

                /* the levels have different colours, so that a wrong one is seen */
                *p_ul++ = (Uint32)(u * 255) << 16 | (Uint32)(v * 255) << 8 | (bCheck ? 0xC0 : 0x20) | (Uint32)(64 + 191 * v) << 24;
                *p_ulHoles++ = ((int)(u * 4) + (int)(v * 4)) % 2 ? 0xFFE0D0A0 - (l < 32 ? 0x00804020 : 0) : 0x40305070;
            }
    fn_vLoad(&gs_stPicture, 64, 7, s_a_ul[0]);
    fn_vLoad(&gs_stHoles, 64, 7, s_a_ul[1]);
    gs_stTarget.p_stSdl = GLI_fn_p_vCreateTexture(128, 128, 0);
    CHECK(D3D(CreateTexture)(gs_p_stDevice, 128, 128, 1, D3DUSAGE_RENDERTARGET, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &gs_stTarget.p_stD3d));

    /* a wavy surface */
    for (y = 0; y <= C_lGrid; y++)
        for (x = 0; x <= C_lGrid; x++)
        {
            tdstVertex *p_st = &gs_a_stVertex[y * (C_lGrid + 1) + x];
            float u = (float)x / C_lGrid, v = (float)y / C_lGrid, xSlopeX = 0.6f * cosf(u * 9), xSlopeY = -0.5f * sinf(v * 7), xLength;

            p_st->a3_xPosition[0] = u * 2 - 1;
            p_st->a3_xPosition[1] = v * 2 - 1;
            p_st->a3_xPosition[2] = 0.13f * sinf(u * 9) + 0.14f * cosf(v * 7);
            xLength = sqrtf(xSlopeX * xSlopeX + xSlopeY * xSlopeY + 1);
            p_st->a3_xNormal[0] = xSlopeX / xLength;
            p_st->a3_xNormal[1] = xSlopeY / xLength;
            p_st->a3_xNormal[2] = -1 / xLength;
            p_st->ulColor = (Uint32)(u * 255) << 24 | (Uint32)(v * 255) << 16 | (Uint32)((1 - u) * 255) << 8 | 0x80;
            p_st->a2_a2_xUV[0][0] = u * 1.5f - 0.25f;
            p_st->a2_a2_xUV[0][1] = v * 1.5f - 0.25f;
            p_st->a2_a2_xUV[1][0] = v * 3;
            p_st->a2_a2_xUV[1][1] = u;
            if (x < C_lGrid && y < C_lGrid)
            {
                short a4_x[4] = { (short)(y * (C_lGrid + 1) + x), (short)(y * (C_lGrid + 1) + x + 1), (short)((y + 1) * (C_lGrid + 1) + x + 1), (short)((y + 1) * (C_lGrid + 1) + x) };
                static const int c_a_i[6] = { 0, 1, 2, 0, 2, 3 };
                int i;

                for (i = 0; i < 6; i++)
                    gs_a_xIndex[n++] = a4_x[c_a_i[i]];
            }
        }
}

/**** Scenes ****/

/* the state each scene starts with: a textured surface without light over a background in two colours */
static void fn_vBegin(void)
{
    GLI_tdstRenderStates *p_st = &GLI_g_stRenderStates;
    int i;

    memset(p_st, 0, sizeof(*p_st));
    memset(GLI_g_a2_stTextureStage, 0, sizeof(GLI_tdstTextureStage) * 2);
    p_st->lSrcBlend = GLI_C_lBlendOne;
    p_st->lDstBlend = GLI_C_lBlendZero;
    p_st->lCullMode = GLI_C_lCullNone;
    p_st->lZWriteEnable = p_st->lZTest = 1;
    p_st->lZFunc = GLI_C_lDepthLessEqual;
    p_st->lMipFilter = GLI_C_lMipLinear;
    fn_vIdentity(&p_st->stView);
    fn_vIdentity(&p_st->stProjection);
    /* as the engine makes it: w is z */
    p_st->stProjection.a4_a4_f[0][0] = 1.5f;
    p_st->stProjection.a4_a4_f[1][1] = 2.0f;
    p_st->stProjection.a4_a4_f[2][2] = 100.0f / 99.9f;
    p_st->stProjection.a4_a4_f[2][3] = 1.0f;
    p_st->stProjection.a4_a4_f[3][2] = -0.1f * 100.0f / 99.9f;
    p_st->stProjection.a4_a4_f[3][3] = 0.0f;
    fn_vWorld(0.5f, 0.6f, 1, 1, 1, 2.6f);
    for (i = 0; i < 2; i++)
    {
        fn_vIdentity(&GLI_g_a2_stTextureStage[i].stMatrix);
        GLI_g_a2_stTextureStage[i].lAddressU = GLI_g_a2_stTextureStage[i].lAddressV = GLI_C_lAddressWrap;
        GLI_g_a2_stTextureStage[i].lCoordinate = i;
        fn_vTexture(i, NULL);
    }
    GLI_g_stDeviceMaterial.stDiffuse.xR = GLI_g_stDeviceMaterial.stDiffuse.xG = GLI_g_stDeviceMaterial.stDiffuse.xB = GLI_g_stDeviceMaterial.stDiffuse.xA = 1.0f;
    GLI_g_stDeviceMaterial.stAmbient = GLI_g_stDeviceMaterial.stDiffuse;
    memset(&GLI_g_stDeviceMaterial.stEmissive, 0, sizeof(GLI_g_stDeviceMaterial.stEmissive));
    fn_vViewport(0, 0, C_lWidth, C_lHeight);
    fn_vClear(1, 1, 0x00305070);

    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgDiffuse, GLI_C_lArgCurrent, GLI_C_lOpArg1, GLI_C_lArgDiffuse, GLI_C_lArgCurrent);
    GLI_M_vSetTextureStage(1, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgCurrent, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgCurrent);
    p_st->lZTest = 0;
    fn_vRectangle(-0.5f, 119.5f, C_lWidth - 0.5f, C_lHeight - 0.5f, 0.5f, 0xFFC08040);
    p_st->lZTest = 1;
    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    fn_vTexture(0, &gs_stPicture);
}

static void fn_vEnd(const char *szName, double xLimit)
{
    static IDirect3DSurface8 *s_p_stImage;
    IDirect3DSurface8 *p_stBack;
    D3DLOCKED_RECT stLock;
    GLI_tdstSurface *p_stMine = GLI_fn_p_stGetPicture(0);
    long x, y, c, lSum = 0, lBad = 0, lMax = 0;
    double xBad;

    if (s_p_stImage == NULL)
        CHECK(D3D(CreateImageSurface)(gs_p_stDevice, C_lWidth, C_lHeight, D3DFMT_X8R8G8B8, &s_p_stImage));
    CHECK(D3D(GetBackBuffer)(gs_p_stDevice, 0, 0, &p_stBack));
    CHECK(D3D(CopyRects)(gs_p_stDevice, p_stBack, NULL, 0, s_p_stImage, NULL));
    p_stBack->lpVtbl->Release(p_stBack);
    CHECK(s_p_stImage->lpVtbl->LockRect(s_p_stImage, &stLock, NULL, D3DLOCK_READONLY));
    for (y = 0; y < C_lHeight; y++)
    {
        const Uint8 *a = p_stMine->p_ucPixels + y * C_lWidth * 4, *b = (Uint8 *)stLock.pBits + y * stLock.Pitch;

        for (x = 0; x < C_lWidth; x++)
        {
            long lWorst = 0;

            for (c = 0; c < 3; c++)
                lWorst = SDL_max(lWorst, SDL_abs(a[x * 4 + c] - b[x * 4 + c]));
            lSum += lWorst;
            lMax = SDL_max(lMax, lWorst);
            lBad += lWorst > 12;
        }
    }
    xBad = 100.0 * lBad / (C_lWidth * C_lHeight);
    gs_iScenes++;
    gs_iErrors += xBad > xLimit;
    printf("%-28s mean %6.3f, over 12: %6.3f %%, most %3ld%s\n", szName, (double)lSum / (C_lWidth * C_lHeight), xBad, lMax, xBad > xLimit ? "  WRONG" : "");
    if (gs_szFolder != NULL)
    {
        SDL_Surface *p_stBoth = SDL_CreateSurface(C_lWidth * 2, C_lHeight, SDL_PIXELFORMAT_XRGB8888);
        char szFile[300];

        for (y = 0; y < C_lHeight; y++)
        {
            memcpy((char *)p_stBoth->pixels + y * p_stBoth->pitch, p_stMine->p_ucPixels + y * C_lWidth * 4, C_lWidth * 4);
            memcpy((char *)p_stBoth->pixels + y * p_stBoth->pitch + C_lWidth * 4, (char *)stLock.pBits + y * stLock.Pitch, C_lWidth * 4);
        }
        SDL_snprintf(szFile, sizeof(szFile), "%s/%s.bmp", gs_szFolder, szName);
        SDL_SaveBMP(p_stBoth, szFile);
        SDL_DestroySurface(p_stBoth);
    }
    s_p_stImage->lpVtbl->UnlockRect(s_p_stImage);
    GLI_fn_vFreeSurfaceForBlit(&p_stMine);
}

#define C_xLimit 0.6    /* percent: single pixels at edges fall to one side or the other */

static GLI_tdstDeviceLight *fn_p_stLight(float xType, float xR, float xG, float xB)
{
    GLI_tdstDeviceLight *p_st = &GLI_g_stRenderStates.a8_stLight[GLI_g_stRenderStates.lNbLights++];

    memset(p_st, 0, sizeof(*p_st));
    p_st->xType = xType;
    p_st->stDiffuse.xR = xR;
    p_st->stDiffuse.xG = xG;
    p_st->stDiffuse.xB = xB;
    p_st->stDirection.xX = 0.4f;
    p_st->stDirection.xY = -0.3f;
    p_st->stDirection.xZ = 2.0f;
    p_st->xRange = 8.0f;
    p_st->a4_xAttenuation[0] = 1.0f;
    p_st->xCosTheta = p_st->xCosPhi = 1.0f;
    GLI_g_stRenderStates.lLighting = 1;
    return p_st;
}

static void fn_vBlendScenes(void)
{
    static const struct { const char *szName; long lSrc, lDst; } c_a_st[] =
    {
        { "blend-alpha", GLI_C_lBlendSrcAlpha, GLI_C_lBlendInvSrcAlpha }, { "blend-add", GLI_C_lBlendSrcAlpha, GLI_C_lBlendOne },
        { "blend-modulate2x", GLI_C_lBlendDstColor, GLI_C_lBlendSrcColor }, { "blend-operator0", GLI_C_lBlendDstColor, GLI_C_lBlendZero },
    };
    int i;

    for (i = 0; i < SDL_arraysize(c_a_st); i++)
    {
        fn_vBegin();
        GLI_g_stRenderStates.lAlphaBlend = 1;
        GLI_g_stRenderStates.lSrcBlend = c_a_st[i].lSrc;
        GLI_g_stRenderStates.lDstBlend = c_a_st[i].lDst;
        fn_vSurface(1 + i % 2);
        fn_vEnd(c_a_st[i].szName, C_xLimit);
    }
}

static void fn_vStageScenes(void)
{
    enum { D = GLI_C_lArgDiffuse, C = GLI_C_lArgCurrent, T = GLI_C_lArgTexture };
    static const struct { const char *szName; long a_l[6], a_lSecond[6]; } c_a_st[] =
    {
        { "stage-modulate", { 4, T, D, 4, T, D }, { 1 } },
        { "stage-modulate2x", { 5, T, D, 2, T, D }, { 1 } },
        { "stage-texture-alone", { 2, T, C, 2, T, C }, { 1 } },
        { "stage-texture-alpha-both", { 2, T, C, 4, T, D }, { 1 } },
        { "stage-diffuse", { 3, T, D, 3, T, D }, { 1 } },
        { "stage-blend-current", { 2, T, D, 4, T, D }, { 16, T, C, 2, C, C } },
        { "stage-add", { 4, T, D, 4, T, D }, { 7, C, T, 4, C, T } },
        { "stage-second-modulate", { 4, T, D, 4, T, D }, { 4, T, C, 4, T, C } },
    };
    int i;

    for (i = 0; i < SDL_arraysize(c_a_st); i++)
    {
        const long *a = c_a_st[i].a_l, *b = c_a_st[i].a_lSecond;

        fn_vBegin();
        GLI_g_stRenderStates.lAlphaBlend = 1;
        GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
        GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
        GLI_M_vSetTextureStage(0, a[0], a[1], a[2], a[3], a[4], a[5]);
        if (b[0] != GLI_C_lOpOff)
        {
            GLI_M_vSetTextureStage(1, b[0], b[1], b[2], b[3], b[4], b[5]);
            fn_vTexture(1, &gs_stHoles);
        }
        fn_vSurface(2);
        fn_vEnd(c_a_st[i].szName, C_xLimit);
    }
}

static void fn_vLightScenes(void)
{
    GLI_tdstDeviceLight *p_st;
    int i;

    for (i = 0; i < 9; i++)
    {
        static const char *const c_a_sz[] = { "light-none", "light-ambient", "light-directional", "light-point", "light-spot", "light-spot-soft", "light-painting",
            "light-three", "light-scaled" };

        fn_vBegin();
        if (i < 7)
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgDiffuse, GLI_C_lArgCurrent, GLI_C_lOpArg1, GLI_C_lArgDiffuse, GLI_C_lArgCurrent);
        GLI_g_stDeviceMaterial.stDiffuse.xG = 0.7f;
        GLI_g_stDeviceMaterial.stEmissive.xB = 0.1f;
        if (i == 0)
        {
            fn_vSurface(0);
            fn_vEnd(c_a_sz[i], C_xLimit);
            continue;
        }
        GLI_g_stRenderStates.lLighting = 1;
        GLI_g_stRenderStates.ulAmbientColor = 0x00302010;
        if (i == 2 || i >= 7)
            fn_p_stLight(3, 0.9f, 0.7f, 0.5f);
        if (i == 3 || i >= 6)
        {
            p_st = fn_p_stLight(1, 0.8f, 0.9f, 1.0f);
            p_st->stPosition.xX = 0.5f;
            p_st->stPosition.xZ = 1.2f;
            p_st->xRange = i == 3 ? 1.9f : 20.0f;     /* the range ends on the surface */
            p_st->a4_xAttenuation[1] = 9.0f / 20.0f;
            if (i == 6)
            {
                p_st->stAmbient = p_st->stDiffuse;
                p_st->stAmbient.xR = 0.2f;
                p_st->stDiffuse.xR = p_st->stDiffuse.xG = p_st->stDiffuse.xB = 1.0f;
            }
        }
        if (i == 4 || i == 5 || i == 7)
        {
            p_st = fn_p_stLight(2, 1.0f, 0.9f, 0.3f);
            p_st->a4_xAttenuation[2] = 0.05f;
            /* Next to nothing inside the inner cone: Direct3D is documented to light it fully there, the driver this was written with
             * goes on beyond, up to nine times as bright. The renderer keeps to the documentation; no level has such a light. */
            p_st->xCosTheta = cosf(i == 5 ? 0.05f : 0.02f);
            p_st->xCosPhi = cosf(i == 5 ? 0.35f : 0.18f);
            p_st->xRange = 50.0f;
        }
        if (i == 8)
        {
            fn_vWorld(0.5f, 0.6f, 1.4f, 0.8f, 1.7f, 3.0f);
            GLI_g_stRenderStates.lNormalizeNormals = 1;
        }
        fn_vSurface(i == 7 ? 1 : 0);
        fn_vEnd(c_a_sz[i], C_xLimit);
    }
    fn_vBegin();
    fn_p_stLight(3, 0.9f, 0.7f, 0.5f);
    fn_vWorld(0.5f, 0.6f, 0.7f, 0.7f, 0.7f, 2.0f);
    fn_vSurface(0);
    fn_vEnd("light-scaled-not-normalized", C_xLimit);
}

static void fn_vFogScenes(void)
{
    tdstVertex a4_st[4] = { 0 };
    static const short c_a_x[6] = { 0, 1, 2, 0, 2, 3 };
    int i, j;

    for (i = 0; i < 3; i++)
    {
        fn_vBegin();
        GLI_g_stRenderStates.lFog = 1;
        GLI_g_stRenderStates.ulFogColor = 0x00A0B0C0;
        GLI_g_stRenderStates.xFogStart = i == 0 ? 2.0f : 5.0f;
        GLI_g_stRenderStates.xFogEnd = i == 0 ? 3.2f : 20.0f;
        if (i == 0)
            fn_vSurface(1);
        else
        {
            /* a floor from behind the camera, or from its feet, to far away */
            fn_vIdentity(&GLI_g_stRenderStates.stWorld);
            for (j = 0; j < 4; j++)
            {
                a4_st[j].a3_xPosition[0] = j == 1 || j == 2 ? 3.0f : -3.0f;
                a4_st[j].a3_xPosition[1] = -1.0f;
                a4_st[j].a3_xPosition[2] = j >= 2 ? 60.0f : i == 1 ? 1.0f : -12.0f;
                a4_st[j].a2_a2_xUV[0][0] = a4_st[j].a3_xPosition[0];
                a4_st[j].a2_a2_xUV[0][1] = a4_st[j].a3_xPosition[2];
                a4_st[j].ulColor = 0xFFFFFFFF;
            }
            fn_vDraw(a4_st, 4, c_a_x, 6, 0, 1);
        }
        fn_vEnd(i == 0 ? "fog" : i == 1 ? "fog-long" : "fog-behind", C_xLimit);
    }
}

static void fn_vTextureScenes(void)
{
    static const char *const c_a_sz[] = { "texture-clamp", "texture-clamp-u", "texture-matrix", "texture-chrome", "texture-chrome-second", "mip-none", "mip-point", "mip-linear" };
    int i;

    for (i = 0; i < 8; i++)
    {
        GLI_tdstTextureStage *p_st = &GLI_g_a2_stTextureStage[i == 4];

        fn_vBegin();
        if (i <= 1)
            p_st->lAddressU = GLI_C_lAddressClamp;
        if (i == 0)
            p_st->lAddressV = GLI_C_lAddressClamp;
        if (i >= 2 && i <= 4)
        {
            p_st->lTransform = 1;
            p_st->stMatrix.a4_a4_f[0][0] = 0.5f;
            p_st->stMatrix.a4_a4_f[0][1] = 0.1f;
            p_st->stMatrix.a4_a4_f[1][1] = -0.5f;
            p_st->stMatrix.a4_a4_f[2][0] = i == 2 ? 0.3f : 0.0f;
            p_st->stMatrix.a4_a4_f[2][1] = i == 2 ? 0.2f : 0.0f;
            p_st->stMatrix.a4_a4_f[3][0] = p_st->stMatrix.a4_a4_f[3][1] = 0.5f;
        }
        if (i == 3 || i == 4)
            p_st->lCoordinate = GLI_C_lCameraNormal;
        if (i == 4)
        {
            GLI_M_vSetTextureStage(1, GLI_C_lOpAdd, GLI_C_lArgCurrent, GLI_C_lArgTexture, GLI_C_lOpModulate, GLI_C_lArgCurrent, GLI_C_lArgTexture);
            fn_vTexture(1, &gs_stHoles);
        }
        if (i >= 5)
        {
            GLI_g_stRenderStates.lMipFilter = i - 5;
            fn_vTexture(0, &gs_stHoles);
            fn_vWorld(1.2f, 0.3f, 1, 1, 1, 3.5f);
        }
        fn_vSurface(0);
        fn_vEnd(c_a_sz[i], i >= 5 ? 1.5 : C_xLimit);
    }
}

static void fn_vCullAndDepthScenes(void)
{
    static const char *const c_a_sz[] = { "cull-cw", "cull-ccw", "cull-cw-mirrored", "cull-ccw-mirrored" };
    short a_x[2 * (C_lGrid + 1)];
    int i;

    for (i = 0; i < 4; i++)
    {
        fn_vBegin();
        GLI_g_stRenderStates.lCullMode = i % 2 ? GLI_C_lCullCCW : GLI_C_lCullCW;
        fn_vWorld(1.3f, 0.4f, i >= 2 ? -1.0f : 1.0f, 1, 1, 2.6f);
        fn_vSurface(0);
        fn_vEnd(c_a_sz[i], C_xLimit);
    }

    /* a strip, and a second layer where the first one left pixels */
    fn_vBegin();
    GLI_g_stRenderStates.lAlphaTest = 1;
    fn_vTexture(0, &gs_stHoles);
    fn_vSurface(0);
    GLI_g_stRenderStates.lAlphaTest = 0;
    GLI_g_stRenderStates.lZFunc = GLI_C_lDepthEqual;
    GLI_g_stRenderStates.lAlphaBlend = 1;
    GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
    GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendSrcColor;
    fn_vTexture(0, &gs_stPicture);
    fn_vSurface(1);
    fn_vEnd("depth-equal-alpha-test", C_xLimit);

    fn_vBegin();
    for (i = 0; i <= C_lGrid; i++)
    {
        a_x[2 * i] = (short)(5 * (C_lGrid + 1) + i);
        a_x[2 * i + 1] = (short)(8 * (C_lGrid + 1) + i);
    }
    GLI_g_stRenderStates.lCullMode = GLI_C_lCullCCW;
    fn_vDraw(gs_a_stVertex, SDL_arraysize(gs_a_stVertex), a_x, SDL_arraysize(a_x), 1, 1);
    GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
    GLI_g_stRenderStates.lZWriteEnable = 0;
    fn_vSprites();
    fn_vWorld(-0.8f, 0.2f, 1, 1, 1, 2.6f);
    fn_vSurface(1);
    fn_vEnd("depth-strip-sprites", C_xLimit);
}

static void fn_vScreenScenes(void)
{
    IDirect3DSurface8 *p_stBack, *p_stDepth, *p_stSurface, *p_stOwnDepth;
    int i;

    /* textures pixel by pixel, at whole and half places */
    fn_vBegin();
    GLI_g_stRenderStates.lZTest = 0;
    GLI_g_stRenderStates.lAlphaBlend = 1;
    GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
    GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
    fn_vRectangle(10.0f, 10.0f, 74.0f, 74.0f, 0.0f, 0xFFFFFFFF);
    fn_vRectangle(99.5f, 9.5f, 163.5f, 73.5f, 0.0f, 0xFFFFFFFF);
    fn_vRectangle(180.0f, 10.0f, 300.0f, 200.0f, 0.0f, 0x80FFC0FF);
    fn_vEnd("screen", 0.1);

    /* two halves with a clear of their own */
    fn_vBegin();
    for (i = 0; i < 2; i++)
    {
        fn_vViewport(i * C_lWidth / 2, i * 20, C_lWidth / 2, C_lHeight - 40);
        fn_vClear(1, i, 0x00206020);
        fn_vSurface(i);
    }
    fn_vRectangle(170.0f, 30.0f, 200.0f, 90.0f, 0.0f, 0xFFFFFFFF);
    fn_vEnd("viewports", C_xLimit);

    /* a picture drawn into a texture, then on the surface */
    fn_vBegin();
    CHECK(D3D(GetBackBuffer)(gs_p_stDevice, 0, 0, &p_stBack));
    CHECK(D3D(GetDepthStencilSurface)(gs_p_stDevice, &p_stDepth));
    CHECK(gs_stTarget.p_stD3d->lpVtbl->GetSurfaceLevel(gs_stTarget.p_stD3d, 0, &p_stSurface));
    CHECK(D3D(CreateDepthStencilSurface)(gs_p_stDevice, 128, 128, D3DFMT_D16, 0, &p_stOwnDepth));
    CHECK(D3D(SetRenderTarget)(gs_p_stDevice, p_stSurface, p_stOwnDepth));
    GLI_fn_vSetTarget(gs_stTarget.p_stSdl, 128, 128);
    fn_vViewport(0, 0, 128, 128);
    fn_vClear(1, 1, 0x00802040);
    fn_vSurface(1);
    CHECK(D3D(SetRenderTarget)(gs_p_stDevice, p_stBack, p_stDepth));
    GLI_fn_vSetTarget(NULL, 0, 0);
    fn_vViewport(0, 0, C_lWidth, C_lHeight);
    fn_vTexture(0, &gs_stTarget);
    GLI_g_stRenderStates.lMipFilter = GLI_C_lMipNone;
    fn_vSurface(0);
    fn_vEnd("render-to-texture", C_xLimit);
    p_stBack->lpVtbl->Release(p_stBack);
    p_stDepth->lpVtbl->Release(p_stDepth);
    p_stSurface->lpVtbl->Release(p_stSurface);
    p_stOwnDepth->lpVtbl->Release(p_stOwnDepth);
}

static void fn_vStartD3d(void)
{
    SDL_Window *p_stWindow = SDL_CreateWindow("rendertest d3d8", C_lWidth, C_lHeight, SDL_WINDOW_HIDDEN);
    SDL_SharedObject *p_stDll = SDL_LoadObject("d3d8.dll");
    IDirect3D8 *(WINAPI *pfn)(UINT) = (void *)(p_stDll ? SDL_LoadFunction(p_stDll, "Direct3DCreate8") : NULL);
    IDirect3D8 *p_st = pfn ? pfn(120) : NULL;
    D3DPRESENT_PARAMETERS stParam = { 0 };

    if (p_st == NULL)
    {
        printf("no Direct3D 8: nothing to compare with\n");
        exit(2);
    }
    stParam.Windowed = TRUE;
    stParam.SwapEffect = 4;
    stParam.BackBufferFormat = D3DFMT_X8R8G8B8;
    stParam.BackBufferWidth = C_lWidth;
    stParam.BackBufferHeight = C_lHeight;
    stParam.BackBufferCount = 1;
    stParam.EnableAutoDepthStencil = TRUE;
    stParam.AutoDepthStencilFormat = (D3DFORMAT)77;     /* D24X8 */
    CHECK(p_st->lpVtbl->CreateDevice(p_st, 0, D3DDEVTYPE_HAL, SDL_GetPointerProperty(SDL_GetWindowProperties(p_stWindow), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL),
        0x42, &stParam, &gs_p_stDevice));
    CHECK(D3D(BeginScene)(gs_p_stDevice));
}

int main(int argc, char **argv)
{
    SDL_Window *p_stWindow;

    gs_szFolder = argc > 1 ? argv[1] : NULL;
    SDL_SetMainReady();
    if (!SDL_Init(SDL_INIT_VIDEO) || (p_stWindow = SDL_CreateWindow("rendertest", C_lWidth, C_lHeight, SDL_WINDOW_HIDDEN)) == NULL)
    {
        printf("%s\n", SDL_GetError());
        return 2;
    }
    GLI_fn_vStartRender(p_stWindow, C_lWidth, C_lHeight);
    fn_vStartD3d();
    fn_vMakeThings();
    fn_vBlendScenes();
    fn_vStageScenes();
    fn_vLightScenes();
    fn_vFogScenes();
    fn_vTextureScenes();
    fn_vCullAndDepthScenes();
    fn_vScreenScenes();
    GLI_fn_vStopRender();
    printf("%d scenes, %d wrong\n", gs_iScenes, gs_iErrors);
    return gs_iErrors != 0;
}
