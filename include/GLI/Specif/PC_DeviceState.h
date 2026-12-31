/*
 * GLI/Specif/PC_DeviceState.h - Rayman M: how the next draw is done. The two blocks were retail's memory of what it had told the
 * Direct3D device; here they are the state itself, which the renderer reads at each draw. The numbers are Direct3D 8's.
 */
#ifndef __PC_DEVICESTATE_H__
#define __PC_DEVICESTATE_H__

#include "GEO/color.h"
#include "GLI/Specif/PC_DrawList.h"

enum { GLI_C_lBlendZero = 1, GLI_C_lBlendOne, GLI_C_lBlendSrcColor, GLI_C_lBlendSrcAlpha = 5, GLI_C_lBlendInvSrcAlpha, GLI_C_lBlendDstColor = 9 };
enum { GLI_C_lCullNone = 1, GLI_C_lCullCW, GLI_C_lCullCCW };
enum { GLI_C_lDepthEqual = 3, GLI_C_lDepthLessEqual, GLI_C_lDepthAlways = 8 };
enum { GLI_C_lMipNone, GLI_C_lMipPoint, GLI_C_lMipLinear };

/* texture stages: operation, arguments, addresses, and the coordinate that is not one of the vertex */
enum { GLI_C_lOpOff = 1, GLI_C_lOpArg1, GLI_C_lOpArg2, GLI_C_lOpModulate, GLI_C_lOpModulate2X, GLI_C_lOpAdd = 7, GLI_C_lOpBlendCurrentAlpha = 16 };
enum { GLI_C_lArgDiffuse, GLI_C_lArgCurrent, GLI_C_lArgTexture };
enum { GLI_C_lAddressWrap = 1, GLI_C_lAddressClamp = 3 };
#define GLI_C_lCameraNormal 0x10000

/* a light in the world, laid out as the vertex program reads it (names not known) */
typedef struct GLI_tdstDeviceLight_
{
    MTH3D_tdstVector stPosition;
    float            xType;             /* 1 point, 2 spot, 3 directional */
    MTH3D_tdstVector stDirection;
    float            xRange;
    GEO_tdstColor    stDiffuse;
    GEO_tdstColor    stAmbient;
    float            a4_xAttenuation[4];
    float            xCosTheta, xCosPhi, a2_xUnused[2];
} GLI_tdstDeviceLight;

/* 0x008473E0 */
typedef struct GLI_tdstDeviceMaterial_
{
    GEO_tdstColor stDiffuse;
    GEO_tdstColor stAmbient;
    GEO_tdstColor stEmissive;
} GLI_tdstDeviceMaterial;

typedef struct GLI_tdstRenderStates_
{
    int   lSrcBlend;
    int   lDstBlend;
    int   lCullMode;
    unsigned int ulAmbientColor;
    float xFogStart;
    float xFogEnd;
    unsigned int ulFogColor;
    int   lFog;
    int   lAlphaTest;                   /* leaves out what has less than 192 */
    int   lAlphaBlend;
    int   lLighting;
    int   lZWriteEnable;
    /* what retail set without remembering it */
    int   lZTest;
    int   lZFunc;
    int   lNormalizeNormals;
    int   lMipFilter;                   /* of the first stage; the second has none */
    GLI_tdstDrawMatrix  stWorld;
    GLI_tdstDrawMatrix  stView;
    GLI_tdstDrawMatrix  stProjection;
    int                 lNbLights;
    GLI_tdstDeviceLight a8_stLight[8];
} GLI_tdstRenderStates;

typedef struct GLI_tdstTextureStage_
{
    int             lColorOp, lColorArg1, lColorArg2;
    int             lAlphaOp, lAlphaArg1, lAlphaArg2;
    int             lAddressU, lAddressV;
    int             lTransform;         /* the coordinates go through stMatrix */
    int             lCoordinate;        /* number of the set in the vertex, or GLI_C_lCameraNormal */
    GLI_tdstDrawMatrix stMatrix;
    void           *p_vTexture;
} GLI_tdstTextureStage;

/* what the renderer keeps of a layer of an element (Render.h) */
typedef struct GLI_tdstKeptVertices_
{
    int             lPage;              /* the place on the card, 0: none yet */
    int             lFirst;
    int             a2_lUV[2];          /* the coordinates that were taken */
    unsigned int    ulChange;           /* of the element, when these were taken or last drawn */
    unsigned int    ulSeen, ulDrawn;    /* frames: first drawn like this, last drawn from the card */
    unsigned char   bOnCard;            /* the place holds them */
} GLI_tdstKeptVertices;

/* buffers of one element, at GEO_tdstElementIndexedTriangles +0x2C (names not known). The elements of a level share their
 * vertices and colours: these belong to the one with lFirstVertex 0 */
typedef struct GLI_tdstElementBuffers_
{
    unsigned int    ulCoefChangeCounter;
    unsigned int    ulLightMapUVSet;
    float          *d_xVertex;
    unsigned int   *a5_d_ulColor[5];    /* per layer: colours in the place of those in the vertex, or NULL */
    int             lNbVertices;
    unsigned int    ulVertexSize;
    unsigned int    ulVertexFormat;     /* 0x12: position and normal, 0x40: colour, 0x100 for each set of coordinates */
    short          *d_xFaceIndex;
    int             lFirstVertex;
    unsigned int    ulFlags;
    unsigned int    ulChange;           /* counts the changes of vertices and colours */
    GLI_tdstKeptVertices a5_stKept[5];  /* per layer */
    short           a_xIndex[1];        /* per vertex: point index, then one UV index per stage */
} GLI_tdstElementBuffers;

extern GLI_tdstDeviceMaterial GLI_g_stDeviceMaterial;         /* 0x008473E0 */
extern GLI_tdstRenderStates   GLI_g_stRenderStates;         /* 0x008473A0 */
extern GLI_tdstTextureStage   GLI_g_a2_stTextureStage[2];      /* 0x00847440 */

/* both operations of a stage with their arguments (name not known) */
#define GLI_M_vSetTextureStage(_lStage, _lColorOp, _lColorArg1, _lColorArg2, _lAlphaOp, _lAlphaArg1, _lAlphaArg2) \
    ( \
        GLI_g_a2_stTextureStage[_lStage].lColorOp = (_lColorOp), \
        GLI_g_a2_stTextureStage[_lStage].lColorArg1 = (_lColorArg1), \
        GLI_g_a2_stTextureStage[_lStage].lColorArg2 = (_lColorArg2), \
        GLI_g_a2_stTextureStage[_lStage].lAlphaOp = (_lAlphaOp), \
        GLI_g_a2_stTextureStage[_lStage].lAlphaArg1 = (_lAlphaArg1), \
        GLI_g_a2_stTextureStage[_lStage].lAlphaArg2 = (_lAlphaArg2) \
    )

#endif
