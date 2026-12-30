#include "GLI/Specif/SDL_Render.h"
#include "GLI/Material.h"
#include "GLI/mater_st.h"
#include "IPO/IPOFunct.h"
#include "PO/POProto.h"
#include "GEO/GeoSprit.h"
#include "GLI/light_st.h"
#include "GAM/Family.h"
#include "GLI/watrplan.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Particle.h"
#include "GLI/Specif/PC_Quads.h"
#include "GLI/u_Draw.h"
#include "ISI/ISI.h"
#include "ISI/ISI_Func.h"
#include "Mat/matspscl.h"
#include <math.h>

long                     GLI_g_lNbWorldQuads = 0;               /* 0x00611254 */
ISI_tdstColor           *GLI_g_d_stRLIForNextObjectToDraw;   /* 0x008483A4 */
extern struct GLD_tdstViewportAttributes_ *GLI_g_p_stCurrentViewport;
ACP_tdxHandleOfMaterial  GLI_g_hFadeMaterial;              /* 0x00847AB4 */

long GLI_fn_lCreateShadowBuffersOfElement(ACP_tdxHandleOfObject hObject, short xElement);
void GLI_fn_vFreeBuffersOfElement(ACP_tdxHandleOfObject hObject, short xElement);
void GLI_fn_vSendElement(short xElement);
long              GLI_g_lUnknown5AE7FC = 100;            /* 0x005AE7FC */
extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */
long GLI_fn_lFreeShadowBuffersOfObject(ACP_tdxHandleOfObject hObject);

struct GLI_tdstMaterial_ *GLI_g_CurrentSkinMaterial;  /* 0x0084B650 */
long GLI_g_CurrentSkinIndex;                         /* 0x0084B654 */
extern long HIE_g_lCurrentDisplayPriority;                         /* 0x005C0248 */
void GLI_fn_vResetDrawStates(void);
void GLI_fn_vClearWorldQuads(void);
static __inline unsigned char GLI_fn_bIsScaledMatrix(MAT_tdstTransformation *p)
{
    return (unsigned char)((p->eType == 4 || p->eType == 3 || p->eType == 7 || p->eType == 6 || p->eType == 8) ? 1 : 0);
}

unsigned long *GLI_g_a5_a2_d_ulSharedColors[5][2];      /* 0x0084B620 */
long GLI_g_lSharedNbUVSets;                      /* 0x0084B600 */
char GLI_g_cCurrentSharedBuffer = 0;                 /* 0x005C02C4 */
unsigned long GLI_g_ulSharedVertexFormat;                       /* 0x0084B5F4 */
long GLI_g_lSharedColorsAreApart;                                /* 0x0084B5F8 */
long GLI_g_lSharedNbLayers;                                /* 0x0084B5FC */
unsigned long GLI_g_a2_ulSharedNbVertices[2];                    /* 0x0084B608 */
unsigned long GLI_g_ulSharedCurrentVertex;                       /* 0x0084B610 */
long GLI_g_lSharedCurrentColor;                                /* 0x0084B614 */
long GLI_g_lSharedCurrentFloat;                                /* 0x0084B618 */
long GLI_g_lSharedFloatsPerVertex;                                /* 0x0084B61C */
float *GLI_g_a2_d_xSharedVertices[2];                           /* 0x0084B648, the vertices all elements of a level share */
extern float GLI_g_a512_fLightMapTable[];                /* 0x0084B720 */

/* 0x004106A0 */
unsigned long GLI_fn_ulGetNumberOfVerticesOfElement(GEO_tdstElementIndexedTriangles *p_stElement)
{
    short *d_xPoints = (short *)p_stElement->d_stListOfFacesTripled;
    short *d_xUVs = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    short *d_xVertices;
    unsigned long ulNbVertices, i, j, k;
    long bFound;

    d_xVertices = (short *)HMU_fn_p_vMalloc((p_stElement->xNbUVStages + 1) * p_stElement->xNbFaces * 3 * sizeof(short), 1);
    ulNbVertices = 0;
    for (i = 0; i < (unsigned long)(p_stElement->xNbFaces * 3); i++)
    {
        bFound = 0;
        for (j = 0; j < ulNbVertices; j++)
        {
            if (d_xVertices[j * (p_stElement->xNbUVStages + 1)] == d_xPoints[i])
            {
                bFound = 1;
                for (k = 0; k < (unsigned long)p_stElement->xNbUVStages; k++)
                {
                    if (d_xVertices[j * (p_stElement->xNbUVStages + 1) + k + 1] != d_xUVs[k * p_stElement->xNbFaces * 3 + i])
                        bFound = 0;
                }
                if (bFound == 1)
                    break;
            }
        }
        if (!bFound)
        {
            if (ulNbVertices >= (unsigned long)(p_stElement->xNbFaces * 3))
            {
                abort();
            }
            d_xVertices[ulNbVertices * (p_stElement->xNbUVStages + 1)] = d_xPoints[i];
            for (k = 0; k < (unsigned long)p_stElement->xNbUVStages; k++)
                d_xVertices[ulNbVertices * (p_stElement->xNbUVStages + 1) + k + 1] = d_xUVs[k * p_stElement->xNbFaces * 3 + i];
            ulNbVertices++;
        }
    }
    HMU_fn_vFree((void **)&d_xVertices, 1);
    return ulNbVertices;
}

/* 0x00410840 */
long GLI_fn_lOneElementHasOwnColors(GLI_tdstElementBuffers **d_p_stBuffers, long lNbElements)
{
    long i;

    for (i = 0; i < lNbElements; i++)
    {
        if (d_p_stBuffers[i]->d_xVertex != NULL)
            return 1;
    }
    return 0;
}

/* 0x00410960 */
long GLI_fn_lObjectHasOnlyTriangles(GEO_tdstGeometricObject *p_stObj)
{
    long i;

    for (i = 0; i < p_stObj->xNbElements; i++)
    {
        if (p_stObj->d_xListOfElementsTypes[i] != 1 && p_stObj->d_xListOfElementsTypes[i] != 13)
            return 0;
    }
    return 1;
}
extern struct IPO_tdstInstanciatedPhysicalObject_ *HIE_g_p_stCurrentIPO; /* 0x007D1168 */
void GLI_fn_vAddElementToViewingList(void *p_vElement, long lType);
extern POS_tdstCompletePosition *g_p_stCurrentMatrix;    /* 0x0084E014 */
MAT_tdstTransformation GLI_g_stInverseCameraMatrix; /* 0x0084B5A0 */
void GLI_fn_vBeginDrawState(void);
void GLI_fn_vAddMatrixToViewingList(GLI_tdstDrawMatrix *p_stMatrix);
struct GLI_tdstMultiMaterial_ *GLI_g_p_stCurrentLayer; /* 0x008473D0 */
extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial; /* 0x008483A0 */
extern void GLI_fn_vDoMaterialSelectionForSorting(void);
extern void GLI_fn_vDoLayersMaterialSelection(unsigned long ulParam);
extern void GLI_fn_vDrawIndexedTriangles(void *p_vElement);
extern void GLI_fn_vDrawWorldQuad(GLI_tdstDrawQuad *p_stQuad);
extern void GLI_fn_vSetZWriteByDrawMask(void);
extern void GLI_vDoTransparentTextureSelection(void);
extern void GLI_vDrawIndexedSprite(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, GEO_tdstIndexedSprite *p_stSprite, GLI_tdstDrawMatrix *p_stMatrix);
extern void GLI_fn_vSelectLightsForObject(struct GLI_tdstLight_ **d_p_stLight, ACP_tdxHandleOfObject hObject, long lNbLights, long lParam);
extern void GLI_fn_vComputeEdgesOfObject(void);
extern struct GLI_tdstLight_ *gs_aDEF_p_CurrentListOfLight[300];
extern long gs_CurrentNumberOfLightInViewport;

long GLI_fn_lSetProjectionMatrix(struct GLI_tdstCamera_ *p_stCam);
void GLI_fn_vDrawIndexedSprites(GLI_tdstDrawSpriteList *p_stList);
GLI_tdstDrawMatrix GLI_g_stIdentityMatrix =        /* 0x005AE798 */
{
    {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }
};
unsigned char GLI_g_ucDrawWithEdges = 0;               /* 0x005C02F4 */
unsigned long GLI_g_ulEdgesColor = 0xFFFF0000;    /* 0x005AE7F0 */
float GLI_g_xEdgesWidth = 1.5f;                  /* 0x005AE7F4 */
extern void GLI_fn_vComputeEdgesOfElement(void);
unsigned long GLI_g_ulNbSpriteVertices;                  /* 0x008475AC */
unsigned long GLI_g_ulFirstSpriteVertexToDraw = 0;                 /* 0x00611244 */
GLI_tdstSpriteVertex GLI_g_a_stSpriteVertex[4000];     /* 0x008475A8 */
struct GLI_tdstMaterial_ *GLI_g_hMaterialOfSpriteVertices = NULL;         /* 0x0061123C */
unsigned char GLI_g_ucColorsOfVertices;                     /* 0x0084B658 */
struct GLI_tdstTexture_ *GLI_g_p_stTextureOfSpriteVertices = NULL;                    /* 0x00611240 */

extern unsigned char GLI_g_ucBuffersOfFamilies;                       /* 0x00879BF4 */

/* 0x004109A0 */
void GLI_fn_vChooseLayerMode(GEO_tdstElementIndexedTriangles *p_stElement, float **d_dfVertexTransparency);

long GLI_fn_lCreateSharedBuffers(ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long lNbObjects, long lPass)
{
    long lNbBuffers = 1;
    long lNbUV = 1;
    long lNbStages = 1;
    unsigned long a2_ulNbVertices[2] = { 0, 0 };
    long bColors = 0;
    long lMaxFloats = 0;
    long lFloats;
    long i, lObject, lBuffer, lStage;
    short k;

    GLI_g_ulSharedVertexFormat = 0x12;
    GLI_g_lSharedFloatsPerVertex = 6;
    if (GLI_g_ucBuffersOfFamilies)
        GLI_g_lSharedColorsAreApart = 0;
    else
        GLI_g_lSharedColorsAreApart = GLI_fn_lOneElementHasOwnColors((GLI_tdstElementBuffers **)d_hObjects, lNbObjects);
    for (i = 0; i < lNbObjects; i++)
    {
        ACP_tdxHandleOfObject hObject;
        GEO_tdstElementIndexedTriangles *p_stElement;
        void *hRLI;
        long j, l, bUVSource, lStages;

        hRLI = d_hRadiosities[i];
        if (hRLI && !bColors)
            bColors = 1;
        if ((long)d_pvUnknown[i] == lPass)
        {
            hObject = d_hObjects[i];
            if (GLI_fn_lObjectHasOnlyTriangles(hObject))
            {
                for (j = 0; j < hObject->xNbElements; j++)
                {
                    switch (hObject->d_xListOfElementsTypes[j])
                    {
                    case GEO_C_xElementIndexedTriangles:
                        p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[j];
                        if (!GLI_fn_lIsParticleMaterial(p_stElement->hVisualMaterial))
                        {
                            if (hRLI)
                                GLI_fn_vChooseLayerMode(p_stElement, hObject->d_dfVertexTransparency);
                            else
                                p_stElement->ulLayerMode = 0;
                            l = -1;
                            bUVSource = 0;
                            do
                            {
                                l++;
                                if (p_stElement->hVisualMaterial->a_stMultiMaterial[l].c_UVSource == 4)
                                    bUVSource = 1;
                            } while (p_stElement->hVisualMaterial->a_stMultiMaterial[l].c_Flags & 0x40);
                            if (bUVSource)
                                p_stElement->xNbUVStages++;
                            if (hRLI && p_stElement->ulLayerMode != 6)
                                p_stElement->xNbUVStages++;
                            if (lNbUV < p_stElement->xNbUVStages)
                                lNbUV = p_stElement->xNbUVStages;
                            if (bUVSource)
                                p_stElement->xNbUVStages--;
                            if (hRLI && p_stElement->ulLayerMode != 6)
                                p_stElement->xNbUVStages--;
                            lStages = p_stElement->hVisualMaterial->ulNbTextureStages ? p_stElement->hVisualMaterial->ulNbTextureStages : 1;
                            if (bUVSource)
                                lStages++;
                            if (hRLI && p_stElement->ulLayerMode != 6)
                                lStages++;
                            if (lNbStages < lStages)
                                lNbStages = lStages;
                        }
                    }
                }
            }
        }
    }
    GLI_g_lSharedNbLayers = lNbStages;
    GLI_g_lSharedNbUVSets = lNbUV;
    if (lNbUV <= 4)
        GLI_g_ulSharedVertexFormat |= lNbUV << 8;
    lFloats = 0;
    for (k = 0; k < lNbUV; k++)
        lFloats += 2;
    if (lFloats > lMaxFloats)
        lMaxFloats = lFloats;
    if (!GLI_g_lSharedColorsAreApart)
    {
        if (bColors)
            GLI_g_ulSharedVertexFormat |= 0x40;
        lMaxFloats += bColors;
        GLI_g_lSharedFloatsPerVertex += lMaxFloats;
    }
    else
        GLI_g_lSharedFloatsPerVertex += lMaxFloats;
    for (lObject = 0; lObject < lNbObjects; lObject++)
    {
        ACP_tdxHandleOfObject hObject;
        GEO_tdstElementIndexedTriangles *p_stElement;
        unsigned long ulNbVertices;
        long j;

        hObject = d_hObjects[lObject];
        for (j = 0; j < hObject->xNbElements; j++)
        {
            switch (hObject->d_xListOfElementsTypes[j])
            {
            case GEO_C_xElementIndexedTriangles:
                p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[j];
                if (!GLI_fn_lIsParticleMaterial(p_stElement->hVisualMaterial) && p_stElement->hVisualMaterial->ulMultiTextureType != 2)
                {
                    if (p_stElement->xNumberOfIndexsUsed == 0)
                        p_stElement->xNumberOfIndexsUsed = hObject->xNbPoints;
                    ulNbVertices = p_stElement->xNbOptimizedVertices ? p_stElement->xNbOptimizedVertices : GLI_fn_ulGetNumberOfVerticesOfElement(p_stElement);
                    a2_ulNbVertices[lNbBuffers - 1] += ulNbVertices;
                    if (a2_ulNbVertices[lNbBuffers - 1] > 0xFFFF)
                    {
                        a2_ulNbVertices[lNbBuffers - 1] -= ulNbVertices;
                        lNbBuffers++;
                        if (lNbBuffers > 2)
                        {
                            abort();
                        }
                        a2_ulNbVertices[lNbBuffers - 1] += ulNbVertices;
                    }
                }
            }
        }
    }
    for (lBuffer = 0; lBuffer < lNbBuffers; lBuffer++)
    {
        if (a2_ulNbVertices[lBuffer] == 0)
            break;
        GLI_g_a2_ulSharedNbVertices[lBuffer] = a2_ulNbVertices[lBuffer];
        GLI_g_a2_d_xSharedVertices[lBuffer] = SDL_calloc(a2_ulNbVertices[lBuffer] * GLI_g_lSharedFloatsPerVertex, sizeof(float));
        if (GLI_g_lSharedColorsAreApart)
        {
            for (lStage = 0; lStage < 5; lStage++)
                GLI_g_a5_a2_d_ulSharedColors[lStage][lBuffer] = lStage < GLI_g_lSharedNbLayers ? SDL_calloc(a2_ulNbVertices[lBuffer], sizeof(unsigned long)) : NULL;
        }
    }
    GLI_g_lSharedCurrentColor = GLI_g_cCurrentSharedBuffer = GLI_g_ulSharedCurrentVertex = GLI_g_lSharedCurrentFloat = 0;
    return 1;
}

/* 0x00410F50 */
long GLI_fn_lFillSharedBuffersOfElement(ACP_tdxHandleOfObject hObject, ACP_tdxHandleToRadiosity hRLI, short xElement, void *p_vUnknown)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    unsigned long *d_ulColor = NULL;
    unsigned long *d_ulLightMapColor = NULL;
    float *d_xLightMapU = NULL;
    GLI_tdstElementBuffers *p_stBuffers;
    unsigned long *a5_p_ulColor[5];
    float *p_xVertex;
    short *p_xIndex;
    short *p_xBufferIndex;
    short *p_xPoint;
    short *p_xUV;
    short *p_xColor;
    short xNbMax, xNbVertices;
    short i, j, k, l, xFace;
    long lNbVertices;
    long bFound;
    long lNbStages;

    if (!GLI_fn_lObjectHasOnlyTriangles(hObject) || p_stElement->p_vBuffers || GLI_fn_lIsParticleMaterial(p_stElement->hVisualMaterial)
        || p_stElement->hVisualMaterial->ulMultiTextureType == 2)
        return 0;
    xNbMax = p_stElement->xNbOptimizedVertices == 0 ? (short)GLI_fn_ulGetNumberOfVerticesOfElement(p_stElement) : p_stElement->xNbOptimizedVertices;
    if (GLI_g_ulSharedCurrentVertex >= GLI_g_a2_ulSharedNbVertices[GLI_g_cCurrentSharedBuffer])
    {
        GLI_g_cCurrentSharedBuffer++;
        GLI_g_lSharedCurrentFloat = 0;
        GLI_g_lSharedCurrentColor = 0;
        GLI_g_ulSharedCurrentVertex = 0;
    }
    p_xVertex = GLI_g_a2_d_xSharedVertices[GLI_g_cCurrentSharedBuffer] + GLI_g_lSharedCurrentFloat;
    if (GLI_g_lSharedColorsAreApart)
    {
        for (i = 0; i < GLI_g_lSharedNbLayers; i++)
            a5_p_ulColor[i] = GLI_g_a5_a2_d_ulSharedColors[i][GLI_g_cCurrentSharedBuffer] + GLI_g_lSharedCurrentColor;
    }
    lNbVertices = xNbMax;
    p_stBuffers = (GLI_tdstElementBuffers *)HMU_fn_p_vMalloc(sizeof(GLI_tdstElementBuffers) + (p_stElement->xNbUVStages + 1) * lNbVertices * sizeof(short), 1);
    p_stBuffers->ulVertexFormat = GLI_g_ulSharedVertexFormat;
    p_stBuffers->lFirstVertex = GLI_g_ulSharedCurrentVertex;
    p_stBuffers->ulCoefChangeCounter = 2;
    p_stBuffers->d_xVertex = GLI_g_a2_d_xSharedVertices[GLI_g_cCurrentSharedBuffer];
    p_stBuffers->d_xFaceIndex = SDL_calloc(p_stElement->xNbOptimizedVertices == 0 ? p_stElement->xNbFaces * 3 : p_stElement->xNbListIndices * 3 + p_stElement->xNbStripIndices, sizeof(short));
    p_stBuffers->ulVertexSize = GLI_g_lSharedFloatsPerVertex * sizeof(float);
    for (i = 0; i < GLI_g_lSharedNbLayers; i++)
    {
        if (GLI_g_lSharedColorsAreApart)
            p_stBuffers->a5_d_ulColor[i] = GLI_g_a5_a2_d_ulSharedColors[i][GLI_g_cCurrentSharedBuffer];
        else
            p_stBuffers->a5_d_ulColor[i] = NULL;
    }
    for (i = (short)GLI_g_lSharedNbLayers; i < 5; i++)
        p_stBuffers->a5_d_ulColor[i] = NULL;
    p_xIndex = p_stBuffers->d_xFaceIndex;
    p_xBufferIndex = p_stBuffers->a_xIndex;
    p_xPoint = (short *)p_stElement->d_stListOfFacesTripled;
    p_xUV = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    if (hRLI)
    {
        d_ulColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
        p_xColor = (short *)ISI_fn_dGetVertexRLI(hRLI);
        d_xLightMapU = ISI_fn_dGetVertexRLILODLightMapU(hRLI, 0);
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
            && (p_stElement->ucIsOpaque || !hObject->d_dfVertexTransparency || !hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction]))
        {
            if (p_stElement->ulLayerMode == 3 || p_stElement->ulLayerMode == 4 || p_stElement->ulLayerMode == 6)
            {
                d_ulLightMapColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
                ISI_fn_vColISIToRGBA32Square(d_ulLightMapColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), d_xLightMapU);
            }
            ISI_fn_vColISIToRGBA32Root(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), d_xLightMapU);
        }
        else
            ISI_fn_vColISIToRGBA32Table(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), GLI_g_a512_fLightMapTable);
    }
    p_stBuffers->lNbVertices = lNbVertices;
    if (p_stElement->xNbOptimizedVertices == 0)
    {
        xNbVertices = 0;
        for (xFace = 0; xFace < p_stElement->xNbFaces * 3; xFace++)
        {
            bFound = 0;
            for (i = 0; i < xNbVertices; i++)
            {
                if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1)] == *p_xPoint)
                {
                    bFound = 1;
                    for (j = 0; j < p_stElement->xNbUVStages; j++)
                    {
                        if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1) + j + 1] != p_xUV[j * p_stElement->xNbFaces * 3])
                            bFound = 0;
                    }
                    if (bFound == 1)
                    {
                        *p_xIndex = i;
                        break;
                    }
                }
            }
            if (!bFound)
            {
                if (xNbVertices >= xNbMax)
                {
                    abort();
                }
                p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1)] = *p_xPoint;
                *p_xIndex = xNbVertices;
                *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPoints[*p_xPoint];
                p_xVertex += 3;
                GLI_g_lSharedCurrentFloat += 3;
                *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPointsNormals[*p_xPoint];
                p_xVertex += 3;
                GLI_g_lSharedCurrentFloat += 3;
                if (hRLI && !GLI_g_lSharedColorsAreApart)
                {
                    if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                        *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint] | 0xFF000000;
                    else
                        *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint];
                    p_xVertex++;
                    GLI_g_lSharedCurrentFloat++;
                }
                for (l = 0; l < p_stElement->xNbUVStages; l++)
                {
                    p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1) + l + 1] = p_xUV[l * p_stElement->xNbFaces * 3];
                    *(ACP_tdst2DUVValues *)p_xVertex = p_stElement->d_stListOfElementUV[p_xUV[l * p_stElement->xNbFaces * 3]];
                    p_xVertex += 2;
                    GLI_g_lSharedCurrentFloat += 2;
                }
                for (l = 0; l < (long)p_stElement->hVisualMaterial->ulNbTextureStages; l++)
                {
                    if (GLI_g_lSharedColorsAreApart && hRLI)
                    {
                        if ((p_stElement->ulLayerMode == 3 || p_stElement->ulLayerMode == 4 || p_stElement->ulLayerMode == 6) && l < 2 && d_ulLightMapColor)
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint];
                            if (hObject->d_dfVertexTransparency && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                                *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)((double)hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        }
                        else
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                            if (hObject->d_dfVertexTransparency && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                                *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)((double)hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        }
                        a5_p_ulColor[l]++;
                    }
                }
                if (hRLI)
                {
                    p_xVertex[0] = 0.5f;
                    p_xVertex[1] = d_xLightMapU[*p_xPoint];
                    p_xVertex += 2;
                    GLI_g_lSharedCurrentFloat += 2;
                    if (GLI_g_lSharedColorsAreApart)
                    {
                        if ((p_stElement->ulLayerMode == 3 || p_stElement->ulLayerMode == 4 || p_stElement->ulLayerMode == 6) && d_ulLightMapColor)
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint];
                        }
                        else
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                        }
                        if (hObject->d_dfVertexTransparency && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                            *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)((double)hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        a5_p_ulColor[l]++;
                    }
                }
                if (!hRLI)
                    k = p_stElement->xNbUVStages;
                else
                    k = p_stElement->xNbUVStages + 1;
                for (; k < GLI_g_lSharedNbUVSets; k++)
                {
                    p_xVertex += 2;
                    GLI_g_lSharedCurrentFloat += 2;
                }
                if (!hRLI)
                    l = (short)p_stElement->hVisualMaterial->ulNbTextureStages;
                else
                    l = (short)p_stElement->hVisualMaterial->ulNbTextureStages + 1;
                for (; l < GLI_g_lSharedNbLayers; l++)
                {
                    if (GLI_g_lSharedColorsAreApart && hRLI)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                        else
                            *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                        if (hObject->d_dfVertexTransparency && l < 4 && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                            *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)((double)hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        a5_p_ulColor[l]++;
                    }
                }
                if (GLI_g_lSharedColorsAreApart)
                    GLI_g_lSharedCurrentColor++;
                xNbVertices++;
                GLI_g_ulSharedCurrentVertex++;
            }
            p_xIndex++;
            p_xPoint++;
            p_xUV++;
        }
    }
    else
    {
        for (xFace = 0; xFace < p_stElement->xNbOptimizedVertices; xFace++)
        {
            p_xBufferIndex[xFace * (p_stElement->xNbUVStages + 1)] = p_stElement->a2_d_xOptimizedVertexIndex[0][xFace];
            *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPoints[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]];
            p_xVertex += 3;
            GLI_g_lSharedCurrentFloat += 3;
            *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPointsNormals[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]];
            p_xVertex += 3;
            GLI_g_lSharedCurrentFloat += 3;
            if (hRLI && !GLI_g_lSharedColorsAreApart)
            {
                if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                    *(unsigned long *)p_xVertex = d_ulColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]] | 0xFF000000;
                else
                    *(unsigned long *)p_xVertex = d_ulColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]];
                p_xVertex++;
                GLI_g_lSharedCurrentFloat++;
            }
            for (j = 0; j < p_stElement->xNbUVStages; j++)
            {
                p_xBufferIndex[xFace * (p_stElement->xNbUVStages + 1) + j + 1] = p_stElement->a2_d_xOptimizedVertexIndex[1][xFace * p_stElement->xNbUVStages + j];
                *(ACP_tdst2DUVValues *)p_xVertex = p_stElement->d_stListOfElementUV[p_stElement->a2_d_xOptimizedVertexIndex[1][xFace * p_stElement->xNbUVStages + j]];
                p_xVertex += 2;
                GLI_g_lSharedCurrentFloat += 2;
            }
            lNbStages = p_stElement->hVisualMaterial->ulNbTextureStages ? p_stElement->hVisualMaterial->ulNbTextureStages : 1;
            for (j = 0; j < lNbStages; j++)
            {
                if (GLI_g_lSharedColorsAreApart && hRLI)
                {
                    if ((p_stElement->ulLayerMode == 3 || p_stElement->ulLayerMode == 4 || p_stElement->ulLayerMode == 6) && j < 2 && d_ulLightMapColor)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]];
                        if (hObject->d_dfVertexTransparency && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                            *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)((double)hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]] * 255.0f) << 24);
                    }
                    else
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]];
                        if (hObject->d_dfVertexTransparency && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                            *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)((double)hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]] * 255.0f) << 24);
                    }
                    a5_p_ulColor[j]++;
                }
            }
            if (hRLI)
            {
                p_xVertex[0] = 0.5f;
                p_xVertex[1] = d_xLightMapU[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]];
                p_xVertex += 2;
                GLI_g_lSharedCurrentFloat += 2;
                if (GLI_g_lSharedColorsAreApart)
                {
                    if ((p_stElement->ulLayerMode == 3 || p_stElement->ulLayerMode == 4 || p_stElement->ulLayerMode == 6) && d_ulLightMapColor)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]];
                    }
                    else
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]];
                    }
                    if (hObject->d_dfVertexTransparency && hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                        *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)((double)hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xOptimizedVertexIndex[0][xFace]] * 255.0f) << 24);
                    a5_p_ulColor[j]++;
                }
            }
            if (!hRLI)
                k = p_stElement->xNbUVStages;
            else
                k = p_stElement->xNbUVStages + 1;
            for (; k < GLI_g_lSharedNbUVSets; k++)
            {
                p_xVertex += 2;
                GLI_g_lSharedCurrentFloat += 2;
            }
            j = (short)lNbStages;
            if (hRLI)
                j = lNbStages + 1;
            for (; j < GLI_g_lSharedNbLayers; j++)
            {
                if (GLI_g_lSharedColorsAreApart && hRLI)
                    a5_p_ulColor[j]++;
            }
            if (GLI_g_lSharedColorsAreApart)
                GLI_g_lSharedCurrentColor++;
            GLI_g_ulSharedCurrentVertex++;
        }
        for (i = 0; i < p_stElement->xNbStripIndices; i++)
        {
            *p_xIndex = p_stElement->a2_d_xOptimizedFaceIndex[0][i];
            p_xIndex++;
        }
        for (i = 0; i < p_stElement->xNbListIndices * 3; i++)
        {
            *p_xIndex = p_stElement->a2_d_xOptimizedFaceIndex[1][i];
            p_xIndex++;
        }
    }
    if (hRLI && p_stElement->ulLayerMode != 6)
    {
        p_stBuffers->ulLightMapUVSet = p_stElement->xNbUVStages;
        i = -1;
        bFound = 0;
        do
        {
            i++;
            if (p_stElement->hVisualMaterial->a_stMultiMaterial[i].c_UVSource == 4)
                bFound = 1;
        } while (p_stElement->hVisualMaterial->a_stMultiMaterial[i].c_Flags & 0x40);
        if (bFound)
            p_stBuffers->ulLightMapUVSet++;
    }
    else
        p_stBuffers->ulLightMapUVSet = (unsigned long)-1;
    if (d_ulColor)
        HMU_fn_vFree((void **)&d_ulColor, 1);
    if ((p_stElement->ulLayerMode == 3 || p_stElement->ulLayerMode == 4 || p_stElement->ulLayerMode == 6) && d_ulLightMapColor)
        HMU_fn_vFree((void **)&d_ulLightMapColor, 1);
    p_stElement->p_vBuffers = (unsigned long)p_stBuffers;
    return 1;
}

/* 0x00411FD0 */
long GLI_fn_lFillSharedBuffersOfObject(ACP_tdxHandleOfObject hObject, void *p_vUnknown1, void *p_vUnknown2)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_fn_lFillSharedBuffersOfElement(hObject, p_vUnknown1, xElement, p_vUnknown2);
            break;
        }
    }
    return 1;
}

/* 0x00412020 */
long GLI_fn_lCreateBuffersOfElement(ACP_tdxHandleOfObject hObject, void *hRLI, short xElement, short *d_xIndex, long lNbPoints, unsigned char ucParam)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers *p_stBuffers;
    unsigned long *d_ulColor;
    float *d_xLightMapU;
    float *p_xVertex;
    short *p_xIndex;
    unsigned short *p_xBufferIndex;
    short *p_xPoint;
    short *p_xUV;
    short *p_xColor;
    unsigned long ulVertexFormat;
    long lVertexSize;
    long lNbVertices;
    long bUVSource;
    long bFound;
    short xNbMax, xNbVertices;
    short i, j, xFace;
    long k;

    if (p_stElement->p_vBuffers || GLI_fn_lIsParticleMaterial(p_stElement->hVisualMaterial))
        return 1;
    if (hRLI)
    {
        ulVertexFormat = 0x52;
        lVertexSize = 7;
    }
    else
    {
        ulVertexFormat = 0x12;
        lVertexSize = 6;
    }
    k = -1;
    bUVSource = 0;
    do
    {
        k++;
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[k].c_UVSource == 4)
            bUVSource = 1;
    } while (p_stElement->hVisualMaterial->a_stMultiMaterial[k].c_Flags & 0x40);
    if (bUVSource)
        p_stElement->xNbUVStages++;
    if (hRLI && ucParam)
        p_stElement->xNbUVStages++;
    if (p_stElement->hVisualMaterial->ulMultiTextureType == 2)
        ulVertexFormat |= 0x200;
    else
    {
        if (p_stElement->xNbUVStages <= 5)
            ulVertexFormat |= p_stElement->xNbUVStages << 8;
        for (i = 0; i < p_stElement->xNbUVStages; i++)
            lVertexSize += 2;
    }
    if (bUVSource)
        p_stElement->xNbUVStages--;
    if (hRLI && ucParam)
        p_stElement->xNbUVStages--;
    if (p_stElement->xNumberOfIndexsUsed == 0)
        p_stElement->xNumberOfIndexsUsed = hObject->xNbPoints;
    xNbMax = (short)GLI_fn_ulGetNumberOfVerticesOfElement(p_stElement);
    lNbVertices = xNbMax;
    d_ulColor = NULL;
    d_xLightMapU = NULL;
    p_stBuffers = (GLI_tdstElementBuffers *)HMU_fn_p_vMalloc(sizeof(GLI_tdstElementBuffers) + (p_stElement->xNbUVStages + 1) * lNbVertices * sizeof(short), 1);
    p_stBuffers->ulCoefChangeCounter = 2;
    p_xVertex = p_stBuffers->d_xVertex = SDL_calloc(lNbVertices * lVertexSize, sizeof(float));
    p_xIndex = p_stBuffers->d_xFaceIndex = SDL_calloc(p_stElement->xNbFaces * 3, sizeof(short));
    p_stBuffers->ulVertexSize = lVertexSize * sizeof(float);
    p_stBuffers->ulVertexFormat = ulVertexFormat;
    p_stBuffers->ulFlags = 0;
    p_stBuffers->lFirstVertex = 0;
    for (i = 0; i < 5; i++)
        p_stBuffers->a5_d_ulColor[i] = NULL;
    p_xBufferIndex = (unsigned short *)p_stBuffers->a_xIndex;
    p_xPoint = (short *)p_stElement->d_stListOfFacesTripled;
    p_xUV = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    if (hRLI)
    {
        d_ulColor = (unsigned long *)HMU_fn_p_vMalloc(ISI_fn_xGetNbVertexRLI(hRLI) * sizeof(unsigned long), 1);
        p_xColor = (short *)ISI_fn_dGetVertexRLI(hRLI);
        if (ucParam)
            d_xLightMapU = ISI_fn_dGetVertexRLILODLightMapU(hRLI, 0);
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
            && (!hObject->d_dfVertexTransparency || !hObject->d_dfVertexTransparency[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction]))
            ISI_fn_vColISIToRGBA32Root(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), d_xLightMapU);
        else
            ISI_fn_vColISIToRGBA32Table(d_ulColor, p_xColor, ISI_fn_xGetNbVertexRLI(hRLI), GLI_g_a512_fLightMapTable);
    }
    xNbVertices = 0;
    p_stBuffers->lNbVertices = lNbVertices;
    for (xFace = 0; xFace < p_stElement->xNbFaces * 3; xFace++)
    {
        bFound = 0;
        for (i = 0; i < xNbVertices; i++)
        {
            if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1)] == *p_xPoint)
            {
                bFound = 1;
                for (j = 0; j < p_stElement->xNbUVStages; j++)
                {
                    if (p_xBufferIndex[i * (p_stElement->xNbUVStages + 1) + j + 1] != p_xUV[j * p_stElement->xNbFaces * 3])
                        bFound = 0;
                }
                if (bFound == 1)
                {
                    *p_xIndex = i;
                    break;
                }
            }
        }
        if (!bFound)
        {
            if (xNbVertices >= xNbMax)
            {
                abort();
            }
            p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1)] = *p_xPoint;
            *p_xIndex = xNbVertices;
            *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPoints[*p_xPoint];
            p_xVertex += 3;
            *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPointsNormals[*p_xPoint];
            p_xVertex += 3;
            if (hRLI)
            {
                if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                    *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint] | 0xFF000000;
                else
                    *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint];
                p_xVertex++;
            }
            for (j = 0; j < p_stElement->xNbUVStages; j++)
            {
                p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1) + j + 1] = p_xUV[j * p_stElement->xNbFaces * 3];
                *(ACP_tdst2DUVValues *)p_xVertex = p_stElement->d_stListOfElementUV[p_xUV[j * p_stElement->xNbFaces * 3]];
                p_xVertex += 2;
            }
            if (bUVSource)
                p_xVertex += 2;
            if (p_stElement->hVisualMaterial->ulMultiTextureType != 2 && hRLI && ucParam)
            {
                p_xVertex[0] = 0.5f;
                p_xVertex[1] = d_xLightMapU[*p_xPoint];
                p_xVertex += 2;
            }
            if (p_stElement->hVisualMaterial->ulMultiTextureType == 2 && p_stElement->xNbUVStages == 1)
                p_xVertex += 2;
            xNbVertices++;
        }
        p_xIndex++;
        p_xPoint++;
        p_xUV++;
    }
    if (hRLI && ucParam)
    {
        p_stBuffers->ulLightMapUVSet = p_stElement->xNbUVStages;
        if (bUVSource)
            p_stBuffers->ulLightMapUVSet++;
    }
    else
        p_stBuffers->ulLightMapUVSet = (unsigned long)-1;
    if (d_ulColor)
        HMU_fn_vFree((void **)&d_ulColor, 1);
    p_stElement->p_vBuffers = (unsigned long)p_stBuffers;
    return 1;
}

/* 0x00412850 */
long GLI_fn_lFreeShadowBuffersOfElement(ACP_tdxHandleOfObject hObject, short xElement)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers          *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_vBuffers;

    SDL_free(p_stBuffers->d_xVertex);
    SDL_free(p_stBuffers->d_xFaceIndex);
    HMU_fn_vFree((void **)&p_stBuffers, 1);
    p_stElement->p_vBuffers = 0;
    return 1;
}

extern void GLI_vDoOpaqueTextureSelection(void);
extern unsigned char g_ucTableOfActiveLightsForChar[300];          /* 0x00847AC0 */
float GLI_g_xColorsAdded = 0.0f;                          /* 0x005C02BC */
extern void GLI_fn_vSendWorldSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor);
extern void GLI_fn_vSendPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor);
extern void GLI_fn_vSendOrthoPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ);
extern void GLI_fn_vSendWorldQuad(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, unsigned long ulColor);
extern unsigned char g_bHasTextureAnimationFinished;               /* 0x005C02DC */
extern unsigned char g_bTakeCareOfAnimationCoordination;               /* 0x005C02DD */
extern unsigned char g_bOneShotAnim;               /* 0x005C02DE */
extern float g_BaseTimeForParticleAnimation;                      /* 0x0084B590 */
GLI_tdstScreenVertex GLI_g_a_stScreenVertex[1000];   /* 0x008475A0 (names of this group not known) */
unsigned long GLI_g_ulNbScreenVertices;            /* 0x008475A4 */

/* 0x00412C40 */
void GLI_fn_vFillShadowBuffersOfElement(short xElement, ACP_tdxHandleOfObject hObject)
{
    GEO_tdstElementIndexedTriangles *p_stElement;
    GLI_tdstElementBuffers *p_stBuffers;
    GLI_tdstObjectVertex *p_stVertex;
    MTH3D_tdstVector *d_stPoint, *d_stNormal;
    ACP_tdst2DUVValues *d_stUV;
    unsigned char ucSize;
    short i, j;

    p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_vBuffers;
    ucSize = 6;
    if ((p_stBuffers->ulVertexFormat & 0xF00) <= 0x500)
        ucSize += (unsigned char)((p_stBuffers->ulVertexFormat & 0xF00) >> 7);
    d_stPoint = hObject->d_stListOfPoints;
    d_stNormal = hObject->d_stListOfPointsNormals;
    d_stUV = p_stElement->d_stListOfElementUV;
    p_stVertex = (GLI_tdstObjectVertex *)(p_stBuffers->d_xVertex + p_stBuffers->lFirstVertex * ucSize);
    for (i = 0; i < hObject->xNbPoints; i++)
    {
        p_stVertex->stPoint = *d_stPoint;
        p_stVertex->stNormal = *d_stNormal;
        for (j = 0; j < p_stElement->xNbUVStages; j++)
            p_stVertex->a_stUV[j] = *d_stUV++;
        d_stPoint++;
        d_stNormal++;
        p_stVertex = (GLI_tdstObjectVertex *)((float *)p_stVertex + ucSize);
    }
    memcpy(p_stBuffers->d_xFaceIndex, p_stElement->d_stListOfFacesTripled, p_stElement->xNbFaces * sizeof(GEO_tdstTripledIndex));
}

/* 0x00412E10 */
void GLI_fn_vUpdateBuffersOfElement(short xElement, ACP_tdxHandleOfObject hObject, char bNormals)
{
    GEO_tdstElementIndexedTriangles *p_stElement;
    GLI_tdstElementBuffers *p_stBuffers;
    GLI_tdstObjectVertex *p_stVertex;
    MTH3D_tdstVector *d_stPoint, *d_stNormal;
    short *p_xIndex;
    unsigned char ucSize;
    short i;

    p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    d_stPoint = hObject->d_stListOfPoints;
    d_stNormal = hObject->d_stListOfPointsNormals;
    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_vBuffers;
    p_xIndex = p_stBuffers->a_xIndex;
    ucSize = 6;
    if (p_stBuffers->ulVertexFormat & 0x40)
        ucSize = 7;
    if ((p_stBuffers->ulVertexFormat & 0xF00) == 0x100)
        ucSize += 2;
    else if ((p_stBuffers->ulVertexFormat & 0xF00) == 0x200)
        ucSize += 4;
    else if ((p_stBuffers->ulVertexFormat & 0xF00) == 0x300)
        ucSize += 6;
    else if ((p_stBuffers->ulVertexFormat & 0xF00) == 0x400)
        ucSize += 8;
    if (!(p_stBuffers->ulVertexFormat & 0x10))
        ucSize -= 3;
    p_stVertex = (GLI_tdstObjectVertex *)(p_stBuffers->d_xVertex + p_stBuffers->lFirstVertex * ucSize);
    i = (short)p_stBuffers->lNbVertices;
    do
    {
        p_stVertex->stPoint = d_stPoint[*p_xIndex];
        if (bNormals)
            p_stVertex->stNormal = d_stNormal[*p_xIndex];
        p_xIndex += p_stElement->xNbUVStages + 1;
        p_stVertex = (GLI_tdstObjectVertex *)((float *)p_stVertex + ucSize);
    } while (--i);
}

/* 0x00412F60 */
void GLI_fn_vResetColorsOfElement(ACP_tdxIndex xElement, ACP_tdxHandleOfObject hObject, ACP_tdxHandleToRadiosity hRLI, long lUnknown) { hObject->xNbElements = hObject->xNbElements; }
void GLI_vResetVertexColorsForIPO(IPO_tdxHandleToInstanciatedPhysicalObject hIPO)
{
    ACP_tdxHandleOfObject hObject;
    ACP_tdxHandleToRadiosity hRLI;
    GEO_tdxHandleToVisualSet hVisualSet;
    float xThreshold;
    ACP_tdxIndex xElement;

    hVisualSet = PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(hIPO));
    GLI_vGetVisualSetLOD(hVisualSet, 0, &xThreshold, &hObject);
    hRLI = IPO_fn_hGetRadiosity(hIPO);
    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_fn_vResetColorsOfElement(xElement, hObject, hRLI, 1);
            break;
        }
    }
}

/* 0x00413040 */
long GLI_fn_lSetViewMatrix(struct GLI_tdstCamera_ *p_stCam)
{
    GLI_tdstDrawMatrix stView;
    MAT_tdstTransformation *p_stMatrix = &p_stCam->stMatrix;

    GLI_vEndWorldSprites();
    stView.a4_a4_f[0][0] = -p_stMatrix->stTransformMatrix.stCol_0.xX;
    stView.a4_a4_f[1][0] = -p_stMatrix->stTransformMatrix.stCol_1.xX;
    stView.a4_a4_f[2][0] = -p_stMatrix->stTransformMatrix.stCol_2.xX;
    stView.a4_a4_f[0][1] = p_stMatrix->stTransformMatrix.stCol_0.xY;
    stView.a4_a4_f[1][1] = p_stMatrix->stTransformMatrix.stCol_1.xY;
    stView.a4_a4_f[2][1] = p_stMatrix->stTransformMatrix.stCol_2.xY;
    stView.a4_a4_f[0][2] = p_stMatrix->stTransformMatrix.stCol_0.xZ;
    stView.a4_a4_f[1][2] = p_stMatrix->stTransformMatrix.stCol_1.xZ;
    stView.a4_a4_f[2][2] = p_stMatrix->stTransformMatrix.stCol_2.xZ;
    if (!p_stCam->bCameraIsMirrored)
    {
        stView.a4_a4_f[3][0] = -p_stMatrix->stTransformMatrix.stCol_3.xX;
        GLI_g_stRenderStates.lCullMode = GLI_C_lCullCW;
    }
    else
    {
        stView.a4_a4_f[3][0] = p_stMatrix->stTransformMatrix.stCol_3.xX;
        stView.a4_a4_f[0][0] = p_stMatrix->stTransformMatrix.stCol_0.xX;
        stView.a4_a4_f[1][0] = p_stMatrix->stTransformMatrix.stCol_1.xX;
        stView.a4_a4_f[2][0] = p_stMatrix->stTransformMatrix.stCol_2.xX;
        GLI_g_stRenderStates.lCullMode = GLI_C_lCullCCW;
    }
    stView.a4_a4_f[3][1] = p_stMatrix->stTransformMatrix.stCol_3.xY;
    stView.a4_a4_f[3][2] = p_stMatrix->stTransformMatrix.stCol_3.xZ;
    stView.a4_a4_f[0][3] = stView.a4_a4_f[1][3] = stView.a4_a4_f[2][3] = 0.0f;
    stView.a4_a4_f[3][3] = 1.0f;
    MAT_fn_vInvert(&GLI_g_stInverseCameraMatrix, p_stMatrix);
    GLI_g_stRenderStates.stView = stView;
    return GLI_fn_lSetProjectionMatrix(p_stCam);
}

/* 0x004131A0 */
long GLI_fn_lSetProjectionMatrix(struct GLI_tdstCamera_ *p_stCam)
{
    GLI_tdstDrawMatrix stProjection;
    double xOffset;

    memset(&stProjection, 0, sizeof(stProjection));
    stProjection.a4_a4_f[0][0] = p_stCam->xXProjectionRatio;
    stProjection.a4_a4_f[1][1] = p_stCam->xYProjectionRatio;
    stProjection.a4_a4_f[2][2] = MTH_M_xDiv(p_stCam->xFar, MTH_M_xSub(p_stCam->xFar, p_stCam->xNear));
    stProjection.a4_a4_f[2][3] = 1.0f;
    xOffset = p_stCam->xNear;
    xOffset *= stProjection.a4_a4_f[2][2];
    xOffset = MTH_M_xNegOpt(xOffset);
    stProjection.a4_a4_f[3][2] = xOffset;
    GLI_g_stRenderStates.stProjection = stProjection;
    return 1;
}

/* 0x00413230 */
void GLI_xSetRLIForNextObjectToDraw(ISI_tdstColor *p_ListOfRLI, GEO_tdstGeometricObject *p_stObj)
{
    GLI_g_d_stRLIForNextObjectToDraw = p_ListOfRLI;
}

/* 0x00413240 */
void GLI_fn_vSetLightMapUForNextObjectToDraw(void *p_v)
{
    GLI_BIG_GLOBALS->d_xLightMapU = p_v;
}

/* 0x00413260 */
void GLI_fn_vSendElementToViewport(short xElement, long lParam2, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stCurrentViewport = p_stVpt;
    GLI_fn_vSendElement(xElement);
}

/* 0x00413280 */
void GLI_fn_vSendElement(short xElement)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GEO_tdstElementIndexedTriangles *p_stElement;

    GEO_vGetGameMaterialOfIndexedTriangles(p_stGlobals->p_stObj, xElement, (struct GMT_tdstGameMaterial_ **)&p_stGlobals->hCurrentMaterial);
    p_stElement = (GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[xElement];
    if ((~p_stGlobals->lDrawModeMask & 0x1000000) && !p_stElement->bVisibleInPortal)
        return;
    GLI_g_p_stCurrentLayer = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    if (GLI_fn_lIsParticleMaterial(GLI_BIG_GLOBALS->hCurrentMaterial))
    {
        GLI_fn_vDoMaterialSelectionForSorting();
        if (p_stGlobals->lClippingModeMask & 0x8000)
            GLI_fn_vAddElementToViewingList(p_stElement, 1);
        else
            GLI_fn_vDrawParticlesOfElement(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
    }
    else
    {
        p_stGlobals->wCurrentElement = xElement;
        if (((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulLayerMode)
            GLI_fn_vDoLayersMaterialSelection(((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulLayerMode);
        else
            GLI_vDoMaterialSelection();
        if (p_stGlobals->lClippingModeMask & 0x8000)
            GLI_fn_vAddElementToViewingList(p_stElement, 1);
        else
            GLI_fn_vDrawIndexedTriangles(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
    }
}

/* 0x00413380 */
void GLI_xSendObjectElement(long lParam2, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stBig = GLI_BIG_GLOBALS;
    struct GEO_tdstGeometricObject_ *p_stSavedObj;
    short i;

    p_stSavedObj = p_stBig->p_stObj;
    for (i = 0; i < p_stBig->p_stObj->xNbElements; i++)
    {
        switch (p_stBig->p_stObj->d_xListOfElementsTypes[i])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_fn_vSendElementToViewport(i, lParam2, p_stVpt);
            break;
        case GEO_C_xElementSprites:
        {
            GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals;
            GLI_tdstDrawSpriteList *p_stList;
            GLI_tdstDrawSprite *p_stSprite, *p_stEnd;
            GLI_tdstDrawMatrix stMatrix;
            MAT_tdstTransformation *p_stCamMatrix;
            unsigned char bFirst;
            unsigned char bFirstSend;
            long lSavedMask;
            double xScale;

            p_stGlobals = GLI_BIG_GLOBALS;
            bFirst = 1;
            bFirstSend = 1;
            p_stList = (GLI_tdstDrawSpriteList *)p_stGlobals->p_stObj->d_stListOfElements[i];
            lSavedMask = p_stGlobals->lDrawModeMask;
            p_stGlobals->lDrawModeMask &= ~0x400;
            p_stSprite = p_stList->d_stSprite;
            p_stEnd = p_stSprite + p_stList->xNbSprites;
            for (; p_stSprite != p_stEnd; p_stSprite++)
            {
                p_stGlobals->hCurrentMaterial = *p_stSprite->p_stElement->p_hMaterial;
                GLI_vDoMaterialSelection();
                if (p_stGlobals->lClippingModeMask & 0x8000)
                {
                    if (bFirstSend)
                    {
                        GLI_fn_vAddMatrixToViewingList((GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix);
                        p_stList->p_stObj = p_stGlobals->p_stObj;
                        GLI_fn_vAddElementToViewingList(p_stList, 3);
                        bFirstSend = 0;
                    }
                }
                else
                {
                    if (bFirst)
                    {
                        p_stCamMatrix = &(*(struct GLI_tdstCamera_ **)p_stGlobals->p_stVpt->p_vSpecificToXD)->stMatrix;
                        *(GLI_tdstDrawMatrix *)p_stGlobals->a4_a4_fWorldMatrix = *(GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix;
                        if (GLI_fn_bIsScaledMatrix(g_p_stCurrentMatrix))
                        {
                            xScale = MAT_fn_xGetXScale(g_p_stCurrentMatrix);
                            stMatrix.a4_a4_f[0][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                            stMatrix.a4_a4_f[0][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                            stMatrix.a4_a4_f[0][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                            stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[1][2] = 0.0f;
                            stMatrix.a4_a4_f[2][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                            stMatrix.a4_a4_f[2][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                            stMatrix.a4_a4_f[2][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                        }
                        else
                        {
                            stMatrix.a4_a4_f[0][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                            stMatrix.a4_a4_f[2][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                            stMatrix.a4_a4_f[1][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xZ;
                            stMatrix.a4_a4_f[0][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                            stMatrix.a4_a4_f[2][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                            stMatrix.a4_a4_f[1][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xZ;
                            stMatrix.a4_a4_f[0][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                            stMatrix.a4_a4_f[2][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                            stMatrix.a4_a4_f[1][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xZ;
                        }
                        stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][3] = stMatrix.a4_a4_f[2][3] = 0.0f;
                        stMatrix.a4_a4_f[3][3] = 1.0f;
                        bFirst = 0;
                    }
                    GLI_vDrawIndexedSprite(p_stGlobals->p_stVpt, p_stGlobals->p_stObj, (GEO_tdstIndexedSprite *)p_stSprite, &stMatrix);
                }
            }
            p_stGlobals->lDrawModeMask = lSavedMask;
            p_stBig->p_stObj = p_stSavedObj;
            break;
        }
        }
    }
}

/* 0x004135E0 */
void GLI_xSendObjectToViewportWithLights(struct GLD_tdstViewportAttributes_ *p_stVpt, ACP_tdxHandleOfObject hObject, long lHierachDrawMask)
{
    MAT_tdstTransformation stSavedMatrix = { 0 };
    struct GLI_tdstCamera_ **pp_stCam;

    if (hObject->xNbPoints > 5000)
        return;
    pp_stCam = (struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD;
    GLI_BIG_GLOBALS->p_stVpt = p_stVpt;
    GLI_BIG_GLOBALS->lDrawModeMask = lHierachDrawMask;
    GLI_BIG_GLOBALS->lClippingModeMask = 0;
    GLI_BIG_GLOBALS->p_stObj = hObject;
    GLI_BIG_GLOBALS->gs_st_CurrentMatrix = g_p_stCurrentMatrix;
    GLI_BIG_GLOBALS->gs_st_CameraMatrix = &(*pp_stCam)->stMatrix;
    GLI_BIG_GLOBALS->p_stCurrentCamera = *pp_stCam;
    if (GEO_bIsLookAt(hObject))
    {
        stSavedMatrix = *g_p_stCurrentMatrix;
        GEO_vTurnLookAt(hObject, p_stVpt, NULL, g_p_stCurrentMatrix);
    }
    GLI_fn_vAddMatrixToViewingList((GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix);
    GLI_g_stRenderStates.stWorld = *(GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix;
    GLI_fn_vRefreshFogParams();
    GLI_fn_vSelectLightsForObject(gs_aDEF_p_CurrentListOfLight, GLI_BIG_GLOBALS->p_stObj, gs_CurrentNumberOfLightInViewport, 0);
    GLI_xSendObjectElement(0, p_stVpt);
    GLI_fn_vComputeEdgesOfObject();
    if (GEO_bIsLookAt(hObject))
        *g_p_stCurrentMatrix = stSavedMatrix;
}

/* 0x00413720 */
void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, long lDrawModeMask, unsigned long ulSuperObjectFlag)
{
    GLI_xSendObjectToViewportWithLights(p_stVpt, p_stObj, lDrawModeMask);
}

/* 0x00413740 */
void GLI_xSendListToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GLI_tdstDrawList *p_stList = (GLI_tdstDrawList *)p_stGlobals->p_TheZListe;
    GLI_tdstDrawElement *p_stElement;
    GLI_tdstDrawMatrix *p_stMatrix;

    if (p_stList == NULL)
        return;
    p_stElement = p_stList->p_stFirstSorted;
    p_stMatrix = (GLI_tdstDrawMatrix *)1;
    p_stList->stStates.p_stCurrent = (GLI_tdstDrawState *)1;
    while (p_stElement != NULL)
    {
        p_stGlobals->lCurrentDrawMask = p_stElement->lCurrentDrawMask;
        GLI_fn_vSetZWriteByDrawMask();
        if (p_stElement->p_stState != p_stList->stStates.p_stCurrent)
        {
            p_stList->stStates.lFlags = 0;
            p_stList->stStates.p_stCurrent = p_stElement->p_stState;
        }
        p_stGlobals->p_stObj = p_stElement->p_stObj;
        HIE_g_p_stCurrentIPO = p_stElement->hIPO;
        GLI_g_d_stRLIForNextObjectToDraw = p_stElement->p_stRLI;
        if (p_stElement->hSkinMaterial)
        {
            GLI_vSetCurrentAnimatedTextureNumber(p_stElement->hSkinMaterial, p_stElement->xSkinIndex);
            GLI_vLockAnimatedTexture(p_stElement->hSkinMaterial);
        }
        if (p_stElement->stFog.stColor.xR < -9000.0f)
        {
            GLI_vFogOff();
            p_stGlobals->p_stActiveFog = NULL;
        }
        else
        {
            GLI_vFogOn();
            p_stGlobals->p_stActiveFog = &p_stElement->stFog;
        }
        switch (p_stElement->lType)
        {
        case 0x80:
            GLI_fn_vDrawWorldQuad((GLI_tdstDrawQuad *)p_stElement->p_vElement);
            break;
        case 3:
            *(GLI_tdstDrawMatrix *)p_stGlobals->a4_a4_fWorldMatrix = *p_stElement->p_stMatrix;
            GLI_fn_vDrawIndexedSprites((GLI_tdstDrawSpriteList *)p_stElement->p_vElement);
            break;
        case 1:
            GLI_BIG_GLOBALS->hCurrentMaterial = *(struct GLI_tdstMaterial_ **)p_stElement->p_vElement;
            GLI_BIG_GLOBALS->d_xLightMapU = NULL;
            GLI_vDoTransparentTextureSelection();
            if (p_stMatrix != p_stElement->p_stMatrix && p_stElement->p_stMatrix != NULL)
            {
                p_stMatrix = p_stElement->p_stMatrix;
                GLI_g_stRenderStates.stWorld = *p_stMatrix;
            }
            GLI_BIG_GLOBALS->gs_st_CurrentMatrix = &p_stElement->stMatrix;
            if (GLI_fn_lIsParticleMaterial(GLI_BIG_GLOBALS->hCurrentMaterial))
                GLI_fn_vDrawParticlesOfElement(p_stElement->p_vElement);
            else
                GLI_fn_vDrawIndexedTriangles(p_stElement->p_vElement);
            break;
        }
        p_stElement = p_stElement->p_stNext;
    }
    GLI_xClearViewingList();
}

/* 0x00413910 */
void GLI_fn_vDrawIndexedSprites(GLI_tdstDrawSpriteList *p_stList)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GLI_tdstDrawSprite *p_stSprite, *p_stEnd;
    GLI_tdstDrawMatrix stMatrix;
    MAT_tdstTransformation *p_stCamMatrix;
    unsigned char bFirst = 1;
    long lSavedMask;
    double xScale;

    p_stGlobals->p_stObj = p_stList->p_stObj;
    lSavedMask = p_stGlobals->lDrawModeMask;
    p_stGlobals->lDrawModeMask &= ~0x400;
    p_stSprite = p_stList->d_stSprite;
    p_stEnd = p_stSprite + p_stList->xNbSprites;
    for (; p_stSprite != p_stEnd; p_stSprite++)
    {
        p_stGlobals->hCurrentMaterial = *p_stSprite->p_stElement->p_hMaterial;
        GLI_fn_vBeginDrawState();
        GLI_vDoMaterialSelection();
        if (p_stGlobals->lClippingModeMask & 0x8000)
        {
            GLI_vDoTransparentTextureSelection();
            if (bFirst)
            {
                p_stCamMatrix = &(*(struct GLI_tdstCamera_ **)p_stGlobals->p_stVpt->p_vSpecificToXD)->stMatrix;
                if (GLI_fn_bIsScaledMatrix(g_p_stCurrentMatrix))
                {
                    xScale = MAT_fn_xGetXScale(g_p_stCurrentMatrix);
                    stMatrix.a4_a4_f[0][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.a4_a4_f[0][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.a4_a4_f[0][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.a4_a4_f[1][0] = stMatrix.a4_a4_f[1][1] = stMatrix.a4_a4_f[1][2] = 0.0f;
                    stMatrix.a4_a4_f[2][0] = xScale * p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.a4_a4_f[2][1] = xScale * p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.a4_a4_f[2][2] = xScale * p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                }
                else
                {
                    stMatrix.a4_a4_f[0][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xX;
                    stMatrix.a4_a4_f[2][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xY;
                    stMatrix.a4_a4_f[1][0] = p_stCamMatrix->stTransformMatrix.stCol_0.xZ;
                    stMatrix.a4_a4_f[0][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xX;
                    stMatrix.a4_a4_f[2][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xY;
                    stMatrix.a4_a4_f[1][1] = p_stCamMatrix->stTransformMatrix.stCol_1.xZ;
                    stMatrix.a4_a4_f[0][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xX;
                    stMatrix.a4_a4_f[2][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xY;
                    stMatrix.a4_a4_f[1][2] = p_stCamMatrix->stTransformMatrix.stCol_2.xZ;
                }
                stMatrix.a4_a4_f[0][3] = stMatrix.a4_a4_f[1][3] = stMatrix.a4_a4_f[2][3] = 0.0f;
                stMatrix.a4_a4_f[3][3] = 1.0f;
                bFirst = 0;
            }
            GLI_vDrawIndexedSprite(p_stGlobals->p_stVpt, p_stGlobals->p_stObj, (GEO_tdstIndexedSprite *)p_stSprite, &stMatrix);
        }
    }
    p_stGlobals->lDrawModeMask = lSavedMask;
}

/* 0x004141A0 */
void GLI_xClearViewingList(void)
{
    GLI_tdstDrawList *p_stList = GLI_DRAW_LIST;

    if (p_stList)
    {
        p_stList->stElements.lNbInBlock = 0;
        p_stList->stElements.lCurrentBlock = 0;
        p_stList->stElements.p_stCurrentBlock = &p_stList->stElements.stFirstBlock;
        p_stList->stElements.p_stCurrent = p_stList->stElements.stFirstBlock.a_stElement;
        p_stList->stMatrices.lNbInBlock = 0;
        p_stList->stMatrices.lCurrentBlock = 0;
        p_stList->stMatrices.p_stCurrentBlock = &p_stList->stMatrices.stFirstBlock;
        p_stList->stMatrices.p_stCurrent = p_stList->stMatrices.stFirstBlock.a_stMatrix - 1;
        p_stList->p_stFirstSorted = NULL;
        GLI_fn_vResetDrawStates();
        GLI_fn_vClearWorldQuads();
    }
}

/* 0x00414520 */
void GLI_fn_vBeginDrawState(void)
{
    GLI_tdstDrawStateList *p_stList = &GLI_DRAW_LIST->stStates;

    if (p_stList->lFlags & 1)
    {
        if (p_stList->lNbInBlock == GLI_C_lNbDrawStatesPerBlock)
        {
            if (p_stList->lCurrentBlock == p_stList->lNbBlocks)
            {
                p_stList->p_stCurrentBlock->p_stNext = (GLI_tdstDrawStateBlock *)HMU_fn_p_vMalloc(sizeof(GLI_tdstDrawStateBlock), 1);
                p_stList->p_stCurrentBlock->p_stNext->p_stNext = NULL;
                p_stList->lNbBlocks++;
            }
            p_stList->p_stCurrentBlock = p_stList->p_stCurrentBlock->p_stNext;
            p_stList->lNbInBlock = 0;
            p_stList->lCurrentBlock++;
            p_stList->p_stCurrent = p_stList->p_stCurrentBlock->a_stState;
        }
        else
            p_stList->p_stCurrent++;
    }
    p_stList->p_stCurrent->ucNbLights = 0;
    p_stList->p_stCurrent->ulAmbientColor = 0;
    p_stList->lFlags = 0;
    if (GLI_BIG_GLOBALS->lDrawModeMask & 8)
        p_stList->p_stCurrent->xGlobalAlpha = 1.0f;
    else
        p_stList->p_stCurrent->xGlobalAlpha = GLI_BIG_GLOBALS->xGlobalAlpha;
    p_stList->p_stCurrent->lDrawModeMask = GLI_BIG_GLOBALS->lDrawModeMask;
}

/* 0x00414630 */
void GLI_fn_vAddLightToDrawState(struct GLI_tdstLight_ *p_stLight)
{
    GLI_tdstDrawList *p_stList = GLI_DRAW_LIST;

    if (p_stList->stStates.p_stCurrent->ucNbLights < 8)
    {
        p_stList->stStates.p_stCurrent->a8_p_stLight[p_stList->stStates.p_stCurrent->ucNbLights] = p_stLight;
        p_stList->stStates.p_stCurrent->ucNbLights++;
    }
}

/* 0x00414660 */
void GLI_fn_vSetAmbientColorOfDrawState(unsigned long ulColor)
{
    GLI_DRAW_LIST->stStates.p_stCurrent->ulAmbientColor = ulColor;
}

/* 0x00414680 */
void GLI_fn_vApplyDrawState(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GLI_tdstDrawList **p_p_stList = (GLI_tdstDrawList **)&GLI_BIG_GLOBALS->p_TheZListe;
    GLI_tdstDrawState *p_stState = (*p_p_stList)->stStates.p_stCurrent;
    struct GLI_tdstLight_ *p_stLight;
    GLI_tdstDeviceLight *p_stDeviceLight;
    struct GLI_tdstLight_ **d_p_stLight;
    unsigned char i;

    GLI_BIG_GLOBALS->lDrawModeMask = p_stState->lDrawModeMask;
    GLI_BIG_GLOBALS->lCurrentDrawMask = p_stGlobals->hCurrentMaterial->ulMaterialType & p_stState->lDrawModeMask;
    if (GLI_g_d_stRLIForNextObjectToDraw == NULL && !GLI_g_ucColorsOfVertices)
    {
        if (GLI_g_ucDrawWithEdges)
        {
            GLI_g_stDeviceMaterial.stDiffuse.xR = 0.2f;
            GLI_g_stDeviceMaterial.stDiffuse.xG = 0.2f;
            GLI_g_stDeviceMaterial.stDiffuse.xB = 0.2f;
            GLI_g_stDeviceMaterial.stEmissive.xR = (double)((GLI_g_ulEdgesColor >> 16) & 0xff) * 0.0039f;
            GLI_g_stDeviceMaterial.stEmissive.xG = (double)((GLI_g_ulEdgesColor >> 8) & 0xff) * 0.0039f;
            GLI_g_stDeviceMaterial.stEmissive.xB = (double)(GLI_g_ulEdgesColor & 0xff) * 0.0039f;
        }
        else
        {
            GLI_g_stDeviceMaterial.stDiffuse.xR = p_stGlobals->hCurrentMaterial->stDiffuse.xR;
            GLI_g_stDeviceMaterial.stDiffuse.xG = p_stGlobals->hCurrentMaterial->stDiffuse.xG;
            GLI_g_stDeviceMaterial.stDiffuse.xB = p_stGlobals->hCurrentMaterial->stDiffuse.xB;
            GLI_g_stDeviceMaterial.stEmissive.xR = p_stGlobals->hCurrentMaterial->stAmbient.xR + GLI_g_xColorsAdded;
            GLI_g_stDeviceMaterial.stEmissive.xG = p_stGlobals->hCurrentMaterial->stAmbient.xG + GLI_g_xColorsAdded;
            GLI_g_stDeviceMaterial.stEmissive.xB = p_stGlobals->hCurrentMaterial->stAmbient.xB + GLI_g_xColorsAdded;
        }
    }
    else
    {
        GLI_g_stDeviceMaterial.stDiffuse.xR = 1.0f;
        GLI_g_stDeviceMaterial.stDiffuse.xG = 1.0f;
        GLI_g_stDeviceMaterial.stDiffuse.xB = 1.0f;
        GLI_g_stDeviceMaterial.stEmissive.xR = 0.0f;
        GLI_g_stDeviceMaterial.stEmissive.xG = 0.0f;
        GLI_g_stDeviceMaterial.stEmissive.xB = 0.0f;
    }
    GLI_g_stDeviceMaterial.stEmissive.xA = GLI_g_stDeviceMaterial.stDiffuse.xA = p_stState->xGlobalAlpha;
    GLI_g_stDeviceMaterial.stAmbient = GLI_g_stDeviceMaterial.stDiffuse;
    if (((*p_p_stList)->stStates.lFlags & 2) && !GLI_g_ucColorsOfVertices)
        return;
    if ((GLI_g_d_stRLIForNextObjectToDraw != NULL && p_stState->ucNbLights == 0 && p_stState->ulAmbientColor == 0) || GLI_g_ucColorsOfVertices)
    {
        GLI_g_stRenderStates.lLighting = 0;
        return;
    }
    GLI_g_stRenderStates.lLighting = 1;
    GLI_g_stRenderStates.ulAmbientColor = p_stState->ulAmbientColor;
    for (i = 0, d_p_stLight = p_stState->a8_p_stLight; i < p_stState->ucNbLights; i++, d_p_stLight++)
    {
        p_stLight = *d_p_stLight;
        p_stDeviceLight = &GLI_g_stRenderStates.a8_stLight[i];
        switch (p_stLight->lTypeOfLight)
        {
        case 3:
            p_stDeviceLight->xType = 2.0f;
            p_stDeviceLight->xCosTheta = cos((double)p_stLight->xLittleAlpha * 0.5f);
            p_stDeviceLight->xCosPhi = cos((double)p_stLight->xBigAlpha * 0.5f);
            p_stDeviceLight->xRange = p_stLight->xFar;
            p_stDeviceLight->a4_xAttenuation[0] = p_stLight->a3_xAttenuation[0];
            p_stDeviceLight->a4_xAttenuation[1] = p_stLight->a3_xAttenuation[1];
            p_stDeviceLight->a4_xAttenuation[2] = p_stLight->a3_xAttenuation[2];
            p_stDeviceLight->stDirection.xX = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xX;
            p_stDeviceLight->stDirection.xY = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xY;
            p_stDeviceLight->stDirection.xZ = -p_stLight->stMatrix.stTransformMatrix.stCol_0.xZ;
            break;
        case 2:
            p_stDeviceLight->xType = 1.0f;
            p_stDeviceLight->xRange = p_stLight->xFar;
            p_stDeviceLight->a4_xAttenuation[0] = 1.0f;
            p_stDeviceLight->a4_xAttenuation[1] = p_stLight->xFar > 0.0f ? 9.0f / p_stLight->xFar : 0.0f;
            p_stDeviceLight->a4_xAttenuation[2] = 0.0f;
            break;
        case 1:
            p_stDeviceLight->xType = 3.0f;
            p_stDeviceLight->stDirection.xX = p_stLight->stMatrix.stTransformMatrix.stCol_2.xX;
            p_stDeviceLight->stDirection.xY = p_stLight->stMatrix.stTransformMatrix.stCol_2.xY;
            p_stDeviceLight->stDirection.xZ = p_stLight->stMatrix.stTransformMatrix.stCol_2.xZ;
            break;
        }
        if (p_stLight->bIsPainting)
        {
            p_stDeviceLight->stAmbient = p_stLight->stColor;
            p_stDeviceLight->stDiffuse.xR = p_stDeviceLight->stDiffuse.xG = p_stDeviceLight->stDiffuse.xB = p_stDeviceLight->stDiffuse.xA = 1.0f;
        }
        else
        {
            memset(&p_stDeviceLight->stAmbient, 0, sizeof(p_stDeviceLight->stAmbient));
            p_stDeviceLight->stDiffuse = p_stLight->stColor;
        }
        p_stDeviceLight->stPosition = *(MTH3D_tdstVector *)&p_stLight->stMatrix.stTransformMatrix.stCol_3;
    }
    GLI_g_stRenderStates.lNbLights = p_stState->ucNbLights;
    GLI_DRAW_LIST->stStates.lFlags |= 2;
}

/* 0x00414BB0 */
void GLI_fn_vResetDrawStates(void)
{
    GLI_tdstDrawStateList *p_stList = &GLI_DRAW_LIST->stStates;

    p_stList->lFlags = 0x80;
    p_stList->lCurrentBlock = 0;
    p_stList->lNbInBlock = 0;
    p_stList->p_stCurrentBlock = &p_stList->stFirstBlock;
    p_stList->p_stCurrent = p_stList->stFirstBlock.a_stState;
}

/* 0x00414440 */
void GLI_fn_vAddMatrixToViewingList(GLI_tdstDrawMatrix *p_stMatrix)
{
    GLI_tdstDrawMatrixList *p_stList = &GLI_DRAW_LIST->stMatrices;

    if (p_stMatrix == NULL)
        p_stMatrix = &GLI_g_stIdentityMatrix;
    if (p_stList->lNbInBlock == GLI_C_lNbDrawMatricesPerBlock)
    {
        if (p_stList->lCurrentBlock == p_stList->lNbBlocks)
        {
            p_stList->p_stCurrentBlock->p_stNext = (GLI_tdstDrawMatrixBlock *)HMU_fn_p_vMalloc(sizeof(GLI_tdstDrawMatrixBlock), 1);
            p_stList->p_stCurrentBlock->p_stNext->p_stNext = NULL;
            p_stList->lNbBlocks++;
        }
        p_stList->p_stCurrentBlock = p_stList->p_stCurrentBlock->p_stNext;
        p_stList->lNbInBlock = 0;
        p_stList->lCurrentBlock++;
        p_stList->p_stCurrent = p_stList->p_stCurrentBlock->a_stMatrix;
    }
    else
        p_stList->p_stCurrent++;
    *p_stList->p_stCurrent = *p_stMatrix;
    p_stList->lNbInBlock++;
}

/* 0x00414B70 */
void GLI_fn_vKeepDrawState(void)
{
    if (!(GLI_DRAW_LIST->stStates.lFlags & 1))
    {
        GLI_DRAW_LIST->stStates.lNbInBlock++;
        GLI_DRAW_LIST->stStates.lFlags |= 1;
    }
}

extern unsigned long AGO_g_ulNbLights;                   /* 0x006152E8 */
extern long GLI_fn_lBeginNextPass(long *p_lPass, GLI_tdstElementBuffers *p_stBuffers, unsigned long ulParam);
/* 0x00413AB0 */
void GLI_fn_vDrawIndexedTriangles(void *p_vElement)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)p_vElement;
    GLI_tdstElementBuffers *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_vBuffers;
    long lPass;
    long lFirst;

    if (p_stElement->hVisualMaterial->ulMultiTextureType == 2)
        return;
    lPass = (p_stElement->ulLayerMode == 3);
    if (GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter > p_stBuffers->ulCoefChangeCounter)
    {
        p_stBuffers->ulCoefChangeCounter = GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter;
        if (HIE_g_p_stCurrentIPO)
            GLI_vResetVertexColorsForIPO(HIE_g_p_stCurrentIPO);
    }
    if ( ( (g_cSinusEffectState == 1) && !(GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lHasNotSinusEffect) ) ||
         ( (g_cSinusEffectState == 2) && (GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lHasNotSinusEffect) ) ||
         (g_cSinusEffectState == 3) )
    {
        float *p_xSinusVertex;
        unsigned char ucSinusSize;
        short i;

        GLI_fn_vUpdateBuffersOfObject(GLI_BIG_GLOBALS->p_stObj, 1);
        ucSinusSize = 6;
        if ((p_stBuffers->ulVertexFormat & 0xF00) <= 0x500)
            ucSinusSize += (unsigned char)((p_stBuffers->ulVertexFormat & 0xF00) >> 7);
        if (p_stBuffers->ulVertexFormat & 0x40)
            ucSinusSize++;
        p_xSinusVertex = p_stBuffers->d_xVertex + p_stBuffers->lFirstVertex * ucSinusSize;    /* retail: the first ones of the buffer */
        for (i = 0; i < (short)p_stBuffers->lNbVertices; i++)
        {
            GLI_vSinusEffetOn3DVertex(p_xSinusVertex);
            p_xSinusVertex += ucSinusSize;
        }
    }
    if (HIE_g_p_stCurrentIPO && (AGO_g_ulNbLights || (p_stBuffers->ulFlags & 2)))
    {
        GLI_fn_vAddAGOLightsToElement(GLI_BIG_GLOBALS->p_stObj, p_stElement, IPO_fn_hGetRadiosity(HIE_g_p_stCurrentIPO), GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency, GLI_BIG_GLOBALS->p_stObj->xNbPoints);
        p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_vBuffers;
    }
    do
    {
        lFirst = GLI_fn_lAddElement(p_stBuffers, lPass);
        if (p_stElement->xNbOptimizedVertices == 0)
            GLI_fn_vDrawElement(lFirst, p_stBuffers->d_xFaceIndex, p_stElement->xNbFaces * 3, 0);
        else
        {
            if (p_stElement->xNbStripIndices != 0)
                GLI_fn_vDrawElement(lFirst, p_stBuffers->d_xFaceIndex, p_stElement->xNbStripIndices, 1);
            if (p_stElement->xNbListIndices != 0)
                GLI_fn_vDrawElement(lFirst, p_stBuffers->d_xFaceIndex + p_stElement->xNbStripIndices, p_stElement->xNbListIndices * 3, 0);
        }
        if (p_stElement->ulLayerMode == 3 || p_stElement->ulLayerMode == 5 || p_stElement->ulLayerMode == 4)
        {
            if (p_stElement->ulLayerMode != 3 && lPass == 0)
                lPass = 1;
            GLI_M_vSetTextureStage(1, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
        }
        lPass++;
    } while (GLI_fn_lBeginNextPass(&lPass, p_stBuffers, p_stElement->ulLayerMode));
}

/* 0x00414200 */
void GLI_fn_vAddElementToViewingList(void *p_vElement, long lType)
{
    GLI_tdstDrawList *p_stList = GLI_DRAW_LIST;
    GLI_tdstDrawElement *p_stElement, *p_stPrevious, *p_stNext;

    if (p_stList->stElements.lNbInBlock == GLI_C_lNbDrawElementsPerBlock)
    {
        if (p_stList->stElements.lCurrentBlock == p_stList->stElements.lNbBlocks)
        {
            p_stList->stElements.p_stCurrentBlock->p_stNext = (GLI_tdstDrawElementBlock *)HMU_fn_p_vMalloc(sizeof(GLI_tdstDrawElementBlock), 1);
            p_stList->stElements.p_stCurrentBlock->p_stNext->p_stNext = NULL;
            p_stList->stElements.lNbBlocks++;
        }
        p_stList->stElements.p_stCurrentBlock = p_stList->stElements.p_stCurrentBlock->p_stNext;
        p_stList->stElements.lNbInBlock = 0;
        p_stList->stElements.lCurrentBlock++;
        p_stList->stElements.p_stCurrent = p_stList->stElements.p_stCurrentBlock->a_stElement;
    }
    p_stList->stElements.p_stCurrent->p_vElement = p_vElement;
    p_stList->stElements.p_stCurrent->hIPO = HIE_g_p_stCurrentIPO;
    p_stList->stElements.p_stCurrent->p_stObj = GLI_BIG_GLOBALS->p_stObj;
    p_stList->stElements.p_stCurrent->lType = lType;
    p_stList->stElements.p_stCurrent->p_stRLI = (struct ISI_tdstColor_ *)GLI_g_d_stRLIForNextObjectToDraw;
    p_stList->stElements.p_stCurrent->p_stMatrix = p_stList->stMatrices.p_stCurrent;
    p_stList->stElements.p_stCurrent->stMatrix = *GLI_BIG_GLOBALS->gs_st_CurrentMatrix;
    GLI_fn_vKeepDrawState();
    p_stList->stElements.p_stCurrent->p_stState = p_stList->stStates.p_stCurrent;
    if (GLI_BIG_GLOBALS->p_stActiveFog)
        p_stList->stElements.p_stCurrent->stFog = *GLI_BIG_GLOBALS->p_stActiveFog;
    else
        p_stList->stElements.p_stCurrent->stFog.stColor.xR = -10001.0f;
    p_stList->stElements.p_stCurrent->lCurrentDrawMask = GLI_BIG_GLOBALS->lCurrentDrawMask;
    p_stList->stElements.p_stCurrent->xSkinIndex = GLI_g_CurrentSkinIndex;
    p_stList->stElements.p_stCurrent->hSkinMaterial = GLI_g_CurrentSkinMaterial;
    p_stList->stElements.p_stCurrent->lPriority = HIE_g_lCurrentDisplayPriority;
    p_stElement = p_stList->stElements.p_stCurrent++;
    p_stList->stElements.lNbInBlock++;
    p_stNext = p_stList->p_stFirstSorted;
    if (p_stNext == NULL)
    {
        p_stElement->p_stNext = NULL;
        p_stList->p_stFirstSorted = p_stElement;
    }
    else if (p_stNext->lPriority > p_stElement->lPriority)
    {
        p_stElement->p_stNext = p_stNext;
        p_stList->p_stFirstSorted = p_stElement;
    }
    else
    {
        p_stPrevious = p_stNext;
        p_stNext = p_stNext->p_stNext;
        while (p_stNext != NULL)
        {
            if (p_stElement->lPriority < p_stNext->lPriority)
            {
                p_stElement->p_stNext = p_stNext;
                p_stPrevious->p_stNext = p_stElement;
                return;
            }
            p_stPrevious = p_stNext;
            p_stNext = p_stNext->p_stNext;
        }
        p_stElement->p_stNext = NULL;
        p_stPrevious->p_stNext = p_stElement;
    }
}

/* 0x00414BF0 */
void GLI_vSetScissors(GLD_tdstViewportAttributes *p_stVpt)
{
    GLI_fn_vSetViewport(p_stVpt->dwLeftInPixForClip, p_stVpt->dwTopInPixForClip,
        p_stVpt->dwRightInPixForClip - p_stVpt->dwLeftInPixForClip + 1, p_stVpt->dwBottomInPixForClip - p_stVpt->dwTopInPixForClip + 1);
}

/* 0x00414C50 */
long GLI_fn_lCreateShadowBuffers(ACP_tdxHandleOfObject hObject)
{
    return GLI_fn_lCreateShadowBuffersOfObject(hObject);
}

/* 0x00414C60 */
long GLI_fn_lFreeShadowBuffers(ACP_tdxHandleOfObject hObject)
{
    return GLI_fn_lFreeShadowBuffersOfObject(hObject);
}

/* 0x00414C70 */
void GLI_fn_vResetCurrentElement(void)
{
    GLI_BIG_GLOBALS->wCurrentElement = 0;
}

/* 0x004159E0 */
void GLI_fn_vSetGlobalAlpha(float xAlpha)
{
    if (xAlpha > 1.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
    else if (xAlpha < 0.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
    else
        GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha;
}

/* 0x00415A60 */
float GLI_fn_xGetGlobalAlpha(void)
{
    return GLI_BIG_GLOBALS->xGlobalAlpha;
}

long GLI_g_lSpriteMaterialUnknown68;                     /* 0x00611240 */

/* 0x00415A70 */
void GLI_fn_vDoMaterialSelectionForSorting(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    if (!(p_stGlobals->lDrawModeMask & 0x100) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
    if (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture && p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
    }
}

/* 0x00415B20 */
void GLI_vDoMaterialSelection(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    struct GLI_tdstMaterial_ *hMaterial;
    struct GLI_tdstTexture_ *hTexture;
    unsigned long ulColor;
    double xAlpha;
    float xTmp;

    if (!(p_stGlobals->lDrawModeMask & 0x100) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
    GLI_vDoOpaqueTextureSelection();
    if (p_stGlobals->lCurrentDrawMask & 8)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha == 1.0)
    {
        xAlpha = 0.5f;
        ulColor = 0xFFFFFFFF;
    }
    else
    {
        xTmp = p_stGlobals->xGlobalAlpha + 49152.0f;
        ulColor = GLI_M_ulColor(*(long *)&xTmp, (double)p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f, (double)p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f, (double)p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        xAlpha = (double)p_stGlobals->xGlobalAlpha * 0.5f;
    }
    hMaterial = p_stGlobals->hCurrentMaterial;
    if (hMaterial->a_stMultiMaterial[0].pst_Texture && (hMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x200))
        ulColor = (ulColor & 0xFF000000) | GLI_M_ulColor(0, (double)hMaterial->stAmbient.xR * 255.0f, (double)hMaterial->stAmbient.xG * 255.0f, (double)hMaterial->stAmbient.xB * 255.0f);
    p_stGlobals->ulColorInitForSprite = ulColor;
    p_stGlobals->GLI_stColorsAdd = hMaterial->stAmbient;
    p_stGlobals->GLI_stColorsMul = hMaterial->stDiffuse;
    p_stGlobals->GLI_stColorsAdd.xR += (double)p_stGlobals->GLI_aDEF_stColorsRLIA.xR * p_stGlobals->GLI_stColorsMul.xR;
    p_stGlobals->GLI_stColorsAdd.xG += (double)p_stGlobals->GLI_aDEF_stColorsRLIA.xG * p_stGlobals->GLI_stColorsMul.xG;
    p_stGlobals->GLI_stColorsAdd.xB += (double)p_stGlobals->GLI_aDEF_stColorsRLIA.xB * p_stGlobals->GLI_stColorsMul.xB;
    p_stGlobals->GLI_stColorsAdd.xA += (double)p_stGlobals->GLI_aDEF_stColorsRLIA.xA * p_stGlobals->GLI_stColorsMul.xA;
    if (p_stGlobals->lCurrentDrawMask & 8)
    {
        p_stGlobals->GLI_stColorsAdd.xA = 1.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    else if (p_stGlobals->lCurrentDrawMask & 0x4000000)
    {
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    hTexture = hMaterial->a_stMultiMaterial[0].pst_Texture;
    if (hTexture != (struct GLI_tdstTexture_ *)1 && hTexture != NULL && (hTexture->ulTextureCaps & 0x20) && (p_stGlobals->lCurrentDrawMask & 0x4000000))
    {
        p_stGlobals->GLI_stColorsAdd.xR = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xG = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xB = xAlpha;
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xR = 0.0f;
        p_stGlobals->GLI_stColorsMul.xG = 0.0f;
        p_stGlobals->GLI_stColorsMul.xB = 0.0f;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }
    p_stGlobals->GLI_stColorsAdd.xR += GLI_g_xColorsAdded;
    p_stGlobals->GLI_stColorsAdd.xG += GLI_g_xColorsAdded;
    p_stGlobals->GLI_stColorsAdd.xB += GLI_g_xColorsAdded;
    p_stGlobals->GLI_stColorsMul.xR += GLI_g_xColorsAdded;
    p_stGlobals->GLI_stColorsMul.xG += GLI_g_xColorsAdded;
    p_stGlobals->GLI_stColorsMul.xB += GLI_g_xColorsAdded;
}

/* 0x00416990 */
void GLI_fn_vSetDrawWithEdges(unsigned char bDrawWithEdges, unsigned long ulColor, float xParam)
{
    GLI_g_ucDrawWithEdges = bDrawWithEdges;
    GLI_g_ulEdgesColor = ulColor;
    GLI_g_xEdgesWidth = xParam;
}

/* 0x004169B0 */
void GLI_fn_vComputeEdgesOfObject(void)
{
    if (!GLI_g_ucDrawWithEdges)
    {
        if (GLI_BIG_GLOBALS->p_stObj->ucDrawnWithEdges)
        {
            GLI_BIG_GLOBALS->p_stObj->ucDrawnWithEdges = 0;
            if (HIE_g_p_stCurrentIPO)
                GLI_vResetVertexColorsForIPO(HIE_g_p_stCurrentIPO);
        }
    }
    else
    {
        GLI_BIG_GLOBALS->p_stObj->ucDrawnWithEdges = 1;
        if (!GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI)
            GLI_fn_vComputeEdgesOfElement();
    }
}

extern unsigned char g_bHasTextureAnimationFinished;               /* 0x005C02DC */
extern unsigned char g_bTakeCareOfAnimationCoordination;               /* 0x005C02DD */
extern unsigned char g_bOneShotAnim;               /* 0x005C02DE */
extern float g_BaseTimeForParticleAnimation;                      /* 0x0084B590 */

/* 0x00417300 */
long GLI_fn_lIsObjectIntersectWithLight(struct GLI_tdstLight_ *p_stLight)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    MTH3D_tdstVector stVector;

    if (p_stGlobals->stRadiusOfCurrentBoundingSphere == 0.0f)
        return 1;
    MTH3D_M_vCopyVector(&stVector, &p_stLight->stMatrix.stTransformMatrix.stCol_3);
    MTH3D_M_vSubVector(&stVector, &stVector, &p_stGlobals->stCenterOfCurrentBoundingSphere);
    if (MTH3D_M_xNormVector(&stVector) < (double)p_stLight->xFar + p_stGlobals->stRadiusOfCurrentBoundingSphere)
        return 1;
    return 0;
}

extern unsigned char g_bHasTextureAnimationFinished;               /* 0x005C02DC */
extern unsigned char g_bTakeCareOfAnimationCoordination;               /* 0x005C02DD */
extern unsigned char g_bOneShotAnim;               /* 0x005C02DE */
extern float g_BaseTimeForParticleAnimation;                      /* 0x0084B590 */
static __inline long GLI_fn_bLightTouchesObject(struct GLI_tdstLight_ *p_stLight)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    MTH3D_tdstVector stVector;

    if (p_stGlobals->stRadiusOfCurrentBoundingSphere == 0.0f)
        return 1;
    MTH3D_M_vSubVector(&stVector, (MTH3D_tdstVector *)&p_stLight->stMatrix.stTransformMatrix.stCol_3, &p_stGlobals->stCenterOfCurrentBoundingSphere);
    if (MTH3D_M_xNormVector(&stVector) - p_stGlobals->stRadiusOfCurrentBoundingSphere > p_stLight->xFar)
        return 0;
    return 1;
}

/* 0x004170A0 */
void GLI_fn_vSelectLightsForObject(struct GLI_tdstLight_ **d_p_stLight, ACP_tdxHandleOfObject hObject, long lNbLights, long lParam)
{
    long i;
    long bAmbient = 0;
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GEO_tdstColor *p_stColor = &p_stGlobals->GLI_aDEF_stColorsRLIA;

    MAT_fn_vApplyOnVertex(&p_stGlobals->stCenterOfCurrentBoundingSphere, (MAT_tdstTransformation *)p_stGlobals->gs_st_CurrentMatrix, &p_stGlobals->p_stObj->xBoudingSphereCenter);
    p_stGlobals->stRadiusOfCurrentBoundingSphere = POS_fn_xGetMaxScale((MAT_tdstTransformation *)p_stGlobals->gs_st_CurrentMatrix) * p_stGlobals->p_stObj->xBoudingSphereRadius;
    p_stGlobals->lClippingModeMask = 0;
    p_stColor->xR = 0.0f;
    p_stColor->xG = 0.0f;
    p_stColor->xB = 0.0f;
    p_stColor->xA = 1.0f;
    GLI_fn_vBeginDrawState();
    for (i = 0; i < lNbLights; i++, d_p_stLight++)
    {
        if ((*d_p_stLight)->b_lOnOff && (*d_p_stLight)->bValid && g_ucTableOfActiveLightsForChar[i])
        {
            switch ((*d_p_stLight)->lTypeOfLight)
            {
            case 4:
                bAmbient = 1;
                GLI_vSendObjectToAmbientLight(*d_p_stLight, hObject, p_stColor);
                break;
            case 2:
                if (GLI_fn_bLightTouchesObject(*d_p_stLight))
                    GLI_fn_vAddLightToDrawState(*d_p_stLight);
                break;
            case 1:
                GLI_fn_vAddLightToDrawState(*d_p_stLight);
                break;
            case 3:
                if (GLI_fn_lIsObjectIntersectWithLight(*d_p_stLight))
                    GLI_fn_vAddLightToDrawState(*d_p_stLight);
                break;
            }
        }
    }
    if (GLI_g_ucDrawWithEdges)
        GLI_fn_vSetAmbientColorOfDrawState(0xFFFFFFFF);
    else if (bAmbient)
        GLI_fn_vSetAmbientColorOfDrawState(GLI_M_ulColorOfBytes(0xFF, (double)(p_stColor->xR < 1.0f ? p_stColor->xR : 1.0f) * 255.0f, (double)(p_stColor->xG < 1.0f ? p_stColor->xG : 1.0f) * 255.0f, (double)(p_stColor->xB < 1.0f ? p_stColor->xB : 1.0f) * 255.0f));
}

/* 0x00417420 */
void GLI_vSetModifierIntensity(long lParam1, long lParam2)
{
    if (GLI_BIG_GLOBALS->lModifierMulIntensity != lParam1 || GLI_BIG_GLOBALS->lModifierAddIntensity != lParam2)
    {
        GLI_BIG_GLOBALS->lModifierMulIntensity = lParam1;
        GLI_g_lUnknown5AE7FC = lParam1;
        GLI_BIG_GLOBALS->lModifierAddIntensity = lParam2;
    }
}

short GLI_fn_xAddEdge(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, GEO_tdstDoubledIndex *p_stEdge);

/* 0x00417460 */
void GLI_fn_vComputeEdgesOfElement(void)
{
    ACP_tdxIndex xElement;
    unsigned long ulNbEdges = 0;
    GEO_tdstDoubledIndex *d_stEdges = (GEO_tdstDoubledIndex *)GLI_BIG_GLOBALS->GLI_aDEF_stColorsRLID;
    unsigned long i;

    for (xElement = 0; xElement < GLI_BIG_GLOBALS->p_stObj->xNbElements; xElement++)
    {
        if (GLI_BIG_GLOBALS->p_stObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[xElement];
            GEO_tdstTripledIndex *p_stFace = p_stElement->d_stListOfFacesTripled;
            GEO_tdstTripledIndex *p_stEdges;

            p_stElement->d_stListOfFacesEdges = p_stEdges = (GEO_tdstTripledIndex *)HMU_fn_p_vMalloc(p_stElement->xNbFaces * sizeof(GEO_tdstTripledIndex), 1);
            for (i = 0; i < (unsigned long)p_stElement->xNbFaces; p_stFace++, p_stEdges++, i++)
            {
                p_stEdges->a3_xIndex[0] = GLI_fn_xAddEdge(p_stFace->a3_xIndex[0], p_stFace->a3_xIndex[1], &ulNbEdges, d_stEdges);
                p_stEdges->a3_xIndex[1] = GLI_fn_xAddEdge(p_stFace->a3_xIndex[1], p_stFace->a3_xIndex[2], &ulNbEdges, d_stEdges);
                p_stEdges->a3_xIndex[2] = GLI_fn_xAddEdge(p_stFace->a3_xIndex[0], p_stFace->a3_xIndex[2], &ulNbEdges, d_stEdges);
            }
        }
    }
    GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI = (GEO_tdstDoubledIndex *)HMU_fn_p_vMalloc(ulNbEdges * sizeof(GEO_tdstDoubledIndex), 1);
    memcpy(GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI, d_stEdges, ulNbEdges * sizeof(GEO_tdstDoubledIndex));
    GLI_BIG_GLOBALS->p_stObj->xNbEdgesDI = (ACP_tdxIndex)ulNbEdges;
}

/* 0x004175A0 */
short GLI_fn_xAddEdge(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, GEO_tdstDoubledIndex *p_stEdge)
{
    unsigned long i;
    unsigned long ulNbEdges = *p_ulNbEdges;

    for (i = 0; i < ulNbEdges; p_stEdge++, i++)
    {
        if ((p_stEdge->a2_xIndex[0] == xPoint1 && p_stEdge->a2_xIndex[1] == xPoint2) || (p_stEdge->a2_xIndex[0] == xPoint2 && p_stEdge->a2_xIndex[1] == xPoint1))
            return (short)i;
    }
    p_stEdge->a2_xIndex[0] = xPoint1;
    p_stEdge->a2_xIndex[1] = xPoint2;
    (*p_ulNbEdges)++;
    return (short)ulNbEdges;
}

/* 0x00417A50 */
void GLI_fn_vReserveSpriteVertices(long lNumberOfVertices)
{
    if (((GLI_g_ulNbSpriteVertices + lNumberOfVertices) & ~3) < 4000)
    {
        if (GLI_g_hMaterialOfSpriteVertices == GLI_BIG_GLOBALS->hCurrentMaterial)
            return;
        GLI_vEndWorldSprites();
        GLI_g_hMaterialOfSpriteVertices = GLI_BIG_GLOBALS->hCurrentMaterial;
        GLI_g_p_stTextureOfSpriteVertices = GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture;
    }
    else
    {
        GLI_vEndWorldSprites();
        GLI_g_ulNbSpriteVertices = 0;
        GLI_g_ulFirstSpriteVertexToDraw = 0;
    }
}

/* 0x00417B50 */
void GLI_fn_vClearWorldQuads(void)
{
    GLI_g_lNbWorldQuads = 0;
}

/* 0x00412810 */
long GLI_fn_lFreeShadowBuffersOfObject(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_fn_lFreeShadowBuffersOfElement(hObject, xElement);
            break;
        }
    }
    return 1;
}

/* 0x004128C0 */
long GLI_fn_lCreateShadowBuffersOfObject(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_fn_lCreateShadowBuffersOfElement(hObject, xElement);
            break;
        }
    }
    return 1;
}

/* 0x00412900 */
long GLI_fn_lCreateShadowBuffersOfElement(ACP_tdxHandleOfObject hObject, short xElement)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers *p_stBuffers;
    unsigned long ulVertexFormat;
    long lVertexSize;
    short i;

    ulVertexFormat = 0x12;
    lVertexSize = 6;
    if (p_stElement->xNbUVStages <= 5)
        ulVertexFormat |= p_stElement->xNbUVStages << 8;
    for (i = 0; i < p_stElement->xNbUVStages; i++)
        lVertexSize += 2;
    p_stElement->xNumberOfIndexsUsed = hObject->xNbPoints;
    p_stBuffers = (GLI_tdstElementBuffers *)HMU_fn_p_vMalloc(sizeof(GLI_tdstElementBuffers) + (p_stElement->xNbUVStages + 1) * hObject->xNbPoints * sizeof(short), 1);
    p_stBuffers->lNbVertices = hObject->xNbPoints;
    p_stBuffers->d_xVertex = SDL_calloc(hObject->xNbPoints * lVertexSize, sizeof(float));
    p_stBuffers->d_xFaceIndex = SDL_calloc(p_stElement->xNbFaces * 3, sizeof(short));
    p_stBuffers->ulVertexFormat = ulVertexFormat;
    p_stBuffers->lFirstVertex = 0;
    p_stBuffers->ulVertexSize = lVertexSize * sizeof(float);
    p_stBuffers->ulFlags = 0;
    for (i = 0; i < 5; i++)
        p_stBuffers->a5_d_ulColor[i] = NULL;
    p_stElement->p_vBuffers = (unsigned long)p_stBuffers;
    return 1;
}

/* 0x00412AC0 */
long GLI_fn_lCreateBuffersOfObject(ACP_tdxHandleOfObject hObject, void *p_v)
{
    ACP_tdxIndex  xElement;
    short        *d_xIndex;

    d_xIndex = (short *)HMU_fn_p_vMalloc(hObject->xNbPoints * sizeof(short), 1);
    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_fn_lCreateBuffersOfElement(hObject, p_v, xElement, d_xIndex, hObject->xNbPoints, 1);
            break;
        }
    }
    HMU_fn_vFree((void **)&d_xIndex, 1);
    return 1;
}

/* 0x00412C10 */
void GLI_fn_vFreeBuffersOfObject(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_fn_vFreeBuffersOfElement(hObject, xElement);
            break;
        }
    }
}

/* 0x00412FD0 */
void GLI_fn_vFillShadowBuffersOfObject(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_fn_vFillShadowBuffersOfElement(xElement, hObject);
            break;
        }
    }
}

/* 0x00413000 */
void GLI_fn_vUpdateBuffersOfObject(ACP_tdxHandleOfObject hObject, char bNormals)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            GLI_fn_vUpdateBuffersOfElement(xElement, hObject, bNormals);
            break;
        }
    }
}

/* 0x00412B30 */
void GLI_fn_vFreeBuffersOfElement(ACP_tdxHandleOfObject hObject, short xElement)
{
    GLI_tdstElementBuffers *p_stBuffers;
    long                    i;
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];

    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_vBuffers;
    if (p_stBuffers != NULL && !GLI_fn_lIsParticleMaterial(*(ACP_tdxHandleOfMaterial *)p_stElement))
    {
        if (!p_stBuffers->lFirstVertex)
        {
            SDL_free(p_stBuffers->d_xVertex);
            for (i = 0; i < 5; i++)
                SDL_free(p_stBuffers->a5_d_ulColor[i]);
        }
        SDL_free(p_stBuffers->d_xFaceIndex);
        HMU_fn_vFree((void **)&p_stBuffers, 1);
    }
    ((GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement])->p_vBuffers = 0;
}

/* 0x00417650 */
void GLI_fn_vCreateFadeMaterial(void)
{
    GEO_tdstColor stColor;

    stColor.xA = 0.7f;
    stColor.xG = stColor.xB = stColor.xR = 0.0f;
    GLI_xCreateMaterial(&GLI_g_hFadeMaterial);
    GLI_xSetMaterialAmbientCoef(GLI_g_hFadeMaterial, &stColor);
    GLI_xSetMaterialDiffuseCoef(GLI_g_hFadeMaterial, &stColor);
    GLI_g_hFadeMaterial->a_stMultiMaterial[0].c_Operator = 3;
}

extern unsigned char g_bHasTextureAnimationFinished;               /* 0x005C02DC */
extern unsigned char g_bTakeCareOfAnimationCoordination;               /* 0x005C02DD */
extern unsigned char g_bOneShotAnim;               /* 0x005C02DE */
extern float g_BaseTimeForParticleAnimation;                      /* 0x0084B590 */

/* 0x00417B60 */
void GLI_fn_vInitSpriteVertices(void)
{
    unsigned long i;

    GLI_g_ulNbSpriteVertices = 0;
    GLI_g_ulNbScreenVertices = 0;
    GLI_g_ulFirstSpriteVertexToDraw = 0;
    for (i = 0; i < 1000; i++)
    {
        GLI_g_a_stScreenVertex[i].xZ = 0.0f;
        GLI_g_a_stScreenVertex[i].xRHW = 0.99999f;
    }
}

/* 0x00417C70 */
void GLI_fn_vDrawWorldQuad(GLI_tdstDrawQuad *p_stQuad)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long ulMaterialType;

    p_stGlobals->hCurrentMaterial = p_stQuad->hMaterial;
    ulMaterialType = p_stGlobals->hCurrentMaterial->ulMaterialType;
    p_stGlobals->hCurrentMaterial->ulMaterialType &= ~0x400;
    GLI_vDoMaterialSelection();
    GLI_fn_vBeginDrawState();
    GLI_vDoTransparentTextureSelection();
    switch (p_stQuad->cType)
    {
    case 0:
        GLI_fn_vSendWorldSprite(&p_stQuad->stPosition, p_stQuad->u.stSize.xSizeX, p_stQuad->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stQuad->ulColor);
        break;
    case 1:
        GLI_fn_vSendPlanarSprite(&p_stQuad->stPosition, p_stQuad->u.stSize.xSizeX, p_stQuad->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stQuad->ulColor);
        break;
    case 2:
        GLI_fn_vSendOrthoPlanarSprite(&p_stQuad->stPosition, p_stQuad->u.stSize.xSizeX, p_stQuad->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stQuad->ulColor, &p_stQuad->u.stSize.stAxisX, &p_stQuad->u.stSize.stAxisZ);
        break;
    case 3:
        GLI_fn_vSendWorldQuad(&p_stQuad->stPosition, &p_stQuad->u.a3_stCorner[0], &p_stQuad->u.a3_stCorner[1], &p_stQuad->u.a3_stCorner[2], p_stQuad->ulColor);
        break;
    }
    p_stGlobals->hCurrentMaterial->ulMaterialType = ulMaterialType;
}

GLI_tdstDrawQuad GLI_g_a_stWorldQuad[1024] = {0};       /* 0x00602238 */
extern unsigned long SCT_g_ulDisplayingAgos;

static __inline void GLI_fn_vAddWorldQuad(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstDrawQuad *p_stQuad;

    if (GLI_g_lNbWorldQuads == 1024)
    {
        abort();
    }
    else
    {
        p_stQuad = &GLI_g_a_stWorldQuad[GLI_g_lNbWorldQuads++];
        p_stQuad->cType = 3;
        p_stQuad->stPosition = *p_stA;
        p_stQuad->u.a3_stCorner[0] = *p_stB;
        p_stQuad->u.a3_stCorner[1] = *p_stC;
        p_stQuad->u.a3_stCorner[2] = *p_stD;
        p_stQuad->hMaterial = hMaterial;
        p_stQuad->ulColor = ulColor;
        GLI_fn_vAddElementToViewingList(p_stQuad, 0x80);
    }
}

/* 0x004184E0 */
void GLI_vDrawWorldQuadOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, struct GLI_tdstMaterial_ *hMaterial)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;

    p_stGlobals->p_stObj = NULL;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = 1.0f;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    p_stGlobals->hCurrentMaterial = hMaterial;
    p_stGlobals->lDrawModeMask = 0xFFFFFBF7;
    GLI_vDoMaterialSelection();
    if (p_stGlobals->lClippingModeMask & 0x8000)
    {
        if (SCT_g_ulDisplayingAgos == 0)
        {
            GLI_fn_vAddWorldQuad(p_stA, p_stB, p_stC, p_stD, hMaterial, p_stGlobals->ulColorInitForSprite);
        }
        else
        {
            GLI_fn_vBeginDrawState();
            GLI_vDoTransparentTextureSelection();
            GLI_fn_vSendWorldQuad(p_stA, p_stB, p_stC, p_stD, p_stGlobals->ulColorInitForSprite);
        }
    }
    else
        GLI_fn_vSendWorldQuad(p_stA, p_stB, p_stC, p_stD, p_stGlobals->ulColorInitForSprite);
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
}

/* 0x00418650 */
long GLI_vDrawWorldSpriteOpt(MTH3D_tdstVector *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority)
{
    long lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;

    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (double)ulPriority;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
        GLI_fn_vSendWorldSprite(p_stPosition, xSizeX, xSizeY, p_stVpt, 0xFFFFFFFF);
    else
        GLI_fn_vSendWorldSprite(p_stPosition, xSizeX, xSizeY, p_stVpt, 0xFFFFFFFF);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

/* 0x00418720 */
void GLI_vEndWorldSprites(void)
{
    struct GLI_tdstMaterial_ *hMaterial;

    if (GLI_g_ulNbSpriteVertices - GLI_g_ulFirstSpriteVertexToDraw)
    {
        hMaterial = GLI_BIG_GLOBALS->hCurrentMaterial;
        GLI_BIG_GLOBALS->hCurrentMaterial = GLI_g_hMaterialOfSpriteVertices;
        GLI_g_ucColorsOfVertices = 1;
        GLI_xRefreshAnimatedTexture(GLI_g_hMaterialOfSpriteVertices);
        GLI_fn_vBeginDrawState();
        GLI_fn_vDoSpriteTextureSelection();
        GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
        GLI_g_stRenderStates.stWorld = GLI_g_stIdentityMatrix;
        GLI_fn_vDrawSprites(&GLI_g_a_stSpriteVertex[GLI_g_ulFirstSpriteVertexToDraw], GLI_g_ulNbSpriteVertices - GLI_g_ulFirstSpriteVertexToDraw, 1);
        GLI_g_ucColorsOfVertices = 0;
    }
    GLI_g_ulFirstSpriteVertexToDraw = GLI_g_ulNbSpriteVertices;
}

long GLI_g_lTextureTransformIsReset = 0;                  /* 0x0061125C */
/* room for a number of sprite vertices (names of these helpers not known) */
#define GLI_M_vTestSpriteVertices(_lNb) \
    if (((GLI_g_ulNbSpriteVertices + (_lNb)) & ~3) >= 4000) \
    { \
        GLI_g_ulNbSpriteVertices = 0; \
        GLI_g_ulFirstSpriteVertexToDraw = 0; \
    }
#define GLI_M_vResetTextureTransform() \
    if (GLI_g_lTextureTransformIsReset) \
    { \
        GLI_g_a2_stTextureStage[0].lTransform = 0; \
        GLI_g_lTextureTransformIsReset = 0; \
    }
#define GLI_M_vDrawSpriteQuad() \
    GLI_fn_vDrawSprites(&GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices], 4, 1); \
    GLI_g_ulNbSpriteVertices += 4; \
    GLI_g_ulFirstSpriteVertexToDraw += 4

static __inline void GLI_fn_vTransformSpriteVertex(MTH3D_tdstVector *_p_stVertex, MTH4D_tdstMatrix *_p_stMatrix, MTH3D_tdstVector *_p_stDest)
{
    _p_stDest->xX = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xZ, _p_stMatrix->stCol_2.xX, _p_stVertex->xY, _p_stMatrix->stCol_1.xX, _p_stVertex->xX, _p_stMatrix->stCol_0.xX), _p_stMatrix->stCol_3.xX);
    _p_stDest->xY = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xZ, _p_stMatrix->stCol_2.xY, _p_stVertex->xY, _p_stMatrix->stCol_1.xY, _p_stVertex->xX, _p_stMatrix->stCol_0.xY), _p_stMatrix->stCol_3.xY);
    _p_stDest->xZ = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xZ, _p_stMatrix->stCol_2.xZ, _p_stVertex->xY, _p_stMatrix->stCol_1.xZ, _p_stVertex->xX, _p_stMatrix->stCol_0.xZ), _p_stMatrix->stCol_3.xZ);
}

/* 0x00417D70 */
void GLI_vDrawIndexedSprite(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, GEO_tdstIndexedSprite *p_stSprite, GLI_tdstDrawMatrix *p_stMatrix)
{
    MTH4D_tdstMatrix *p_stWorld = (MTH4D_tdstMatrix *)GLI_BIG_GLOBALS->a4_a4_fWorldMatrix;

    if (p_stSprite->hSprite != NULL && !(p_stSprite->hSprite->d_xSpriteDrawMode[0] & GEO_C_lSpriteDrawDisable))
    {
        GLI_vEndWorldSprites();
        GLI_vDoTransparentTextureSelection();
        GLI_M_vTestSpriteVertices(4);
        GLI_fn_vTransformSpriteVertex(&p_stObj->d_stListOfPoints[p_stSprite->xCenterPoint], p_stWorld, (MTH3D_tdstVector *)p_stMatrix->a4_a4_f[3]);
        GLI_g_stRenderStates.stWorld = *p_stMatrix;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = p_stSprite->hSprite->d_xSizeOfSprite->xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xX = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = -GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = p_stSprite->hSprite->d_xSizeOfSprite->xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xZ = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = -GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xY = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xV = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xV = 1.0f;
        if (p_stSprite->hSprite->d_xSpriteDrawMode[0] & GEO_C_lSpriteDrawMode2DScaled)
            GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = 0xFFFFFFFF;
        else
            GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
        GLI_M_vResetTextureTransform();
        GLI_M_vDrawSpriteQuad();
    }
}

/* 0x00418240 */
void GLI_fn_vDrawWorldTriangle(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial)
{
    unsigned long lSavedMask;
    long i;

    GLI_vEndWorldSprites();
    GLI_M_vTestSpriteVertices(4);
    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pVisualMaterial;
    lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask &= 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_vDoMaterialSelection();
    GLI_vDoTransparentTextureSelection();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_M_vResetTextureTransform();
    GLI_g_stRenderStates.stWorld = GLI_g_stIdentityMatrix;
    for (i = 0; i < 3; i++)
    {
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + i].stPosition.xX = c[i][0];
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + i].stPosition.xY = c[i][1];
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + i].stPosition.xZ = c[i][2];
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + i].ulColor = 0xFFFFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + i].xU = uvs[i][0];
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + i].xV = uvs[i][1];
    }
    GLI_fn_vDrawSprites(&GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices], 3, 0);
    GLI_M_vResetTextureTransform();
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    GLI_g_ulNbSpriteVertices += 3;
    GLI_g_ulFirstSpriteVertexToDraw += 3;
}

/* 0x00418820 */
void GLI_fn_vSendWorldSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor)
{
    MTH3D_tdstVector stUp;
    MTH3D_tdstVector stRight;
    unsigned long ulSpriteColor;

    ulSpriteColor = GLI_M_ulColorOfBytes((unsigned char)((double)GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f), 255, 255, 255);
    stRight.xX = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_0.xX * xSizeX;
    stRight.xY = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_0.xY * xSizeX;
    stRight.xZ = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_0.xZ * xSizeX;
    stUp.xX = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_1.xX * xSizeY;
    stUp.xY = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_1.xY * xSizeY;
    stUp.xZ = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_1.xZ * xSizeY;
    GLI_fn_vReserveSpriteVertices(4);
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = (double)p_stPosition->xX + stUp.xX + stRight.xX;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = (double)p_stPosition->xX + stRight.xX - stUp.xX;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xX = (double)p_stPosition->xX - stRight.xX + stUp.xX;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = (double)p_stPosition->xX - stRight.xX - stUp.xX;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = (double)p_stPosition->xZ + stRight.xZ - stUp.xZ;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = (double)p_stPosition->xZ - stRight.xZ - stUp.xZ;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xZ = (double)p_stPosition->xZ - stRight.xZ + stUp.xZ;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = (double)p_stPosition->xZ + stUp.xZ + stRight.xZ;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xY = (double)p_stPosition->xY - stRight.xY + stUp.xY;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = (double)stUp.xY + stRight.xY + p_stPosition->xY;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = (double)p_stPosition->xY + stRight.xY - stUp.xY;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = (double)p_stPosition->xY - stRight.xY - stUp.xY;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = ulSpriteColor;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xU = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xU = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xU = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xU = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xV = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xV = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xV = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xV = 0.0f;
    GLI_g_ulNbSpriteVertices += 4;
}

static __inline void GLI_fn_vAddPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstDrawQuad *p_stQuad;

    if (GLI_g_lNbWorldQuads == 1024)
    {
        abort();
    }
    else
    {
        p_stQuad = &GLI_g_a_stWorldQuad[GLI_g_lNbWorldQuads++];
        p_stQuad->cType = 1;
        p_stQuad->stPosition = *p_stPosition;
        p_stQuad->hMaterial = hMaterial;
        p_stQuad->u.stSize.xSizeX = xSizeX;
        p_stQuad->u.stSize.xSizeY = xSizeY;
        p_stQuad->ulColor = ulColor;
        GLI_fn_vAddElementToViewingList(p_stQuad, 0x80);
    }
}

/* 0x00418B00 */
long GLI_vDrawWorldPlanarSprite(MTH3D_tdstVector *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority)
{
    long lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;

    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (double)ulPriority;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lDrawModeMask &= 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 1;
    GLI_vDoMaterialSelection();
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddPlanarSprite(p_stPosition, xSizeX, xSizeY, hMaterial, GLI_BIG_GLOBALS->ulColorInitForSprite);
        else
        {
            GLI_fn_vBeginDrawState();
            GLI_vDoTransparentTextureSelection();
            GLI_fn_vSendPlanarSprite(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite);
        }
    }
    else
        GLI_fn_vSendPlanarSprite(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

static __inline void GLI_fn_vAddOrthoPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstDrawQuad *p_stQuad;

    if (GLI_g_lNbWorldQuads == 1024)
    {
        abort();
    }
    else
    {
        p_stQuad = &GLI_g_a_stWorldQuad[GLI_g_lNbWorldQuads++];
        p_stQuad->cType = 2;
        p_stQuad->stPosition = *p_stPosition;
        p_stQuad->hMaterial = hMaterial;
        p_stQuad->u.stSize.xSizeX = xSizeX;
        p_stQuad->u.stSize.xSizeY = xSizeY;
        p_stQuad->u.stSize.stAxisX = *p_stAxisX;
        p_stQuad->u.stSize.stAxisZ = *p_stAxisZ;
        p_stQuad->ulColor = ulColor;
        GLI_fn_vAddElementToViewingList(p_stQuad, 0x80);
    }
}

/* 0x00418C90 */
void GLI_fn_vSendPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor)
{
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_g_stRenderStates.stWorld = GLI_g_stIdentityMatrix;
    GLI_vEndWorldSprites();
    GLI_vDoTransparentTextureSelection();
    GLI_M_vTestSpriteVertices(4);
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = MTH_M_xAdd(p_stPosition->xX, xSizeX);
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xX = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = MTH_M_xSub(p_stPosition->xX, xSizeX);
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xY = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = MTH_M_xAdd(p_stPosition->xY, xSizeY);
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = MTH_M_xSub(p_stPosition->xY, xSizeY);
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xZ = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = p_stPosition->xZ;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = ulColor;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xU = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xU = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xU = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xU = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xV = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xV = 1.0f;
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

/* 0x00419030 */
long GLI_vDrawWorldOrthoPlanarSprite(MTH3D_tdstVector *p_stPosition, struct GLI_tdstMaterial_ *hMaterial, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulPriority, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ)
{
    long lSavedMask;

    g_bTakeCareOfAnimationCoordination = 1;
    g_bOneShotAnim = 1;
    g_BaseTimeForParticleAnimation = (double)ulPriority;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask &= 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_vDoMaterialSelection();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddOrthoPlanarSprite(p_stPosition, xSizeX, xSizeY, p_stAxisX, p_stAxisZ, hMaterial, GLI_BIG_GLOBALS->ulColorInitForSprite);
        else
        {
            GLI_fn_vBeginDrawState();
            GLI_vDoTransparentTextureSelection();
            GLI_fn_vSendOrthoPlanarSprite(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite, p_stAxisX, p_stAxisZ);
        }
    }
    else
        GLI_fn_vSendOrthoPlanarSprite(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite, p_stAxisX, p_stAxisZ);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

/* 0x00419210 */
void GLI_fn_vSendOrthoPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ)
{
    GLI_tdstDrawMatrix *p_stMatrix = (GLI_tdstDrawMatrix *)GLI_BIG_GLOBALS->a4_a4_fWorldMatrix;
    MTH3D_tdstVector stAxisY;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vEndWorldSprites();
    GLI_vDoTransparentTextureSelection();
    GLI_M_vTestSpriteVertices(4);
    GLI_M_vResetTextureTransform();
    MTH3D_M_vCrossProductVector(&stAxisY, p_stAxisX, p_stAxisZ);
    p_stMatrix->a4_a4_f[0][0] = p_stAxisX->xX;
    p_stMatrix->a4_a4_f[0][1] = p_stAxisX->xY;
    p_stMatrix->a4_a4_f[0][2] = p_stAxisX->xZ;
    p_stMatrix->a4_a4_f[1][0] = p_stAxisZ->xX;
    p_stMatrix->a4_a4_f[1][1] = p_stAxisZ->xY;
    p_stMatrix->a4_a4_f[1][2] = p_stAxisZ->xZ;
    p_stMatrix->a4_a4_f[2][0] = stAxisY.xX;
    p_stMatrix->a4_a4_f[2][1] = stAxisY.xY;
    p_stMatrix->a4_a4_f[2][2] = stAxisY.xZ;
    p_stMatrix->a4_a4_f[0][3] = p_stMatrix->a4_a4_f[1][3] = p_stMatrix->a4_a4_f[2][3] = 0.0f;
    p_stMatrix->a4_a4_f[3][0] = p_stPosition->xX;
    p_stMatrix->a4_a4_f[3][1] = p_stPosition->xY;
    p_stMatrix->a4_a4_f[3][2] = p_stPosition->xZ;
    p_stMatrix->a4_a4_f[3][3] = 1.0f;
    GLI_g_stRenderStates.stWorld = *p_stMatrix;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = -xSizeX;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xX = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = xSizeX;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xY = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = -xSizeY;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = xSizeY;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xZ = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = ulColor;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xU = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xU = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xU = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xU = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xV = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xV = 1.0f;
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

/* 0x00419670 */
void GLI_fn_vSendWorldQuad(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, unsigned long ulColor)
{
    GLI_vEndWorldSprites();
    GLI_vDoTransparentTextureSelection();
    GLI_M_vTestSpriteVertices(4);
    GLI_g_stRenderStates.stWorld = GLI_g_stIdentityMatrix;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition = *p_stA;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition = *p_stB;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition = *p_stC;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition = *p_stD;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = ulColor;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xU = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xU = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xU = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xU = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xV = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xV = 1.0f;
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

/* 0x00419980 */
void GLI_vDrawWorldQuadWithUVsOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, float xU0, float xV0, float xU1, float xV1, struct GLI_tdstMaterial_ *hMaterial)
{
    GLI_vEndWorldSprites();
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_fn_vBeginDrawState();
    GLI_vDoMaterialSelection();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        GLI_fn_vSetZWriteByDrawMask();
        GLI_vDoTransparentTextureSelection();
    }
    GLI_M_vTestSpriteVertices(12);
    GLI_g_stRenderStates.stWorld = GLI_g_stIdentityMatrix;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition = *p_stA;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition = *p_stB;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition = *p_stC;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition = *p_stD;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = ((unsigned long)(long)((double)GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xU = xU0;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xU = xU1;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xU = xU1;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xU = xU0;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xV = xV0;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xV = xV0;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xV = xV1;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xV = xV1;
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

/* the vertices have depth 0 until GLI_fn_vDrawSkyQuad gives them another */
#define GLI_M_vTestScreenVertices(_lNb) \
    if (GLI_g_ulNbScreenVertices + (_lNb) > 1000) \
    { \
        long lVertex; \
        for (lVertex = 0; lVertex < 1000; lVertex++) \
            GLI_g_a_stScreenVertex[lVertex].xZ = 0.0f; \
        GLI_g_ulNbScreenVertices = 0; \
    }
#define GLI_M_vDrawScreenQuad() \
    GLI_fn_vDrawScreen(&GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices], 4, 1); \
    GLI_g_ulNbScreenVertices += 4
extern unsigned char GLI_g_bTextGradient;               /* 0x006152EC */
extern unsigned char GLI_g_a3_ucTextGradientColor[3];        /* 0x0080F4B0 */

/* 0x00419D30 */
void GLI_fn_vDrawTwoWorldTriangles(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, float xU0, float xV0, float xU1, float xV1, MTH3D_tdstVector *p_stD, MTH3D_tdstVector *p_stE, MTH3D_tdstVector *p_stF, float xU2, float xV2, float xU3, float xV3, struct GLI_tdstMaterial_ *hMaterial)
{
    GLI_vEndWorldSprites();
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_fn_vBeginDrawState();
    GLI_vDoMaterialSelection();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        GLI_fn_vSetZWriteByDrawMask();
        GLI_vDoTransparentTextureSelection();
    }
    GLI_M_vTestSpriteVertices(12);
    GLI_g_stRenderStates.stWorld = GLI_g_stIdentityMatrix;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition = *p_stA;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition = *p_stB;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition = *p_stC;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition = *p_stD;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].stPosition = *p_stE;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].stPosition = *p_stF;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].ulColor = GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].ulColor = ((unsigned long)(long)((double)GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xU = xU0;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xU = xU1;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xU = xU1;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xU = xU2;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].xU = xU3;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].xU = xU3;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xV = xV0;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xV = xV0;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xV = xV1;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xV = xV2;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].xV = xV2;
    GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].xV = xV3;
    GLI_M_vResetTextureTransform();
    GLI_fn_vDrawSprites(&GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices], 6, 0);
    GLI_g_ulNbSpriteVertices += 6;
    GLI_g_ulFirstSpriteVertexToDraw += 6;
}

/* 0x0041A1B0 */
void GLI_vDraw2DSprite(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial)
{
    long lFogIsOn;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_fn_vBeginDrawState();
    GLI_vDoMaterialSelection();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        GLI_fn_vSetZWriteByDrawMask();
        GLI_vDoTransparentTextureSelection();
    }
    GLI_M_vTestScreenVertices(4);
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xX = xRight;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xX = xLeft;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xY = xTop;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xY = xBottom;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].ulColor = GLI_M_ulColorOfBytes(0xFF, (double)hMaterial->stAmbient.xR * 255.0f, (double)hMaterial->stAmbient.xG * 255.0f, (double)hMaterial->stAmbient.xB * 255.0f);
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xU = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xU = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xU = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xU = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xV = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xV = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xV = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xV = 0.0f;
    GLI_M_vResetTextureTransform();
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

/* 0x0041C6B0 */
void GLI_fn_vDrawSkyQuad(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2])
{
    GLI_M_vTestScreenVertices(4);
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].ulColor = 0xFFFFFFFF;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xX = d_a4_xCorner[0][0];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xY = d_a4_xCorner[0][1];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xX = d_a4_xCorner[1][0];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xY = d_a4_xCorner[1][1];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xX = d_a4_xCorner[2][0];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xY = d_a4_xCorner[2][1];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xX = d_a4_xCorner[3][0];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xY = d_a4_xCorner[3][1];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xZ = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xZ = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xZ = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xZ = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xU = d_a2_xUV[0][0];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xV = d_a2_xUV[0][1];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xU = d_a2_xUV[1][0];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xV = d_a2_xUV[1][1];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xU = d_a2_xUV[2][0];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xV = d_a2_xUV[2][1];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xU = d_a2_xUV[3][0];
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xV = d_a2_xUV[3][1];
    GLI_g_stRenderStates.lZWriteEnable = 0;
    GLI_M_vDrawScreenQuad();
    GLI_g_stRenderStates.lZWriteEnable = 1;
}

/* 0x0041A5D0 */
void GLI_vDraw2DSpriteWithUVWithOptimization(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial)
{
    long lFogIsOn;

    xLeft += (double)p_stVpt->iOffsetPosX;
    xTop += (double)p_stVpt->iOffsetPosY;
    xRight += (double)p_stVpt->iOffsetPosX;
    xBottom += (double)p_stVpt->iOffsetPosY;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_fn_vBeginDrawState();
    GLI_vDoMaterialSelection();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        GLI_fn_vSetZWriteByDrawMask();
        GLI_vDoTransparentTextureSelection();
    }
    GLI_M_vTestScreenVertices(4);
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xX = xRight;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xX = xLeft;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xY = xTop;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xY = xBottom;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].ulColor = GLI_M_ulColorOfBytes(0xFF, (double)hMaterial->stAmbient.xR * 255.0f, (double)hMaterial->stAmbient.xG * 255.0f, (double)hMaterial->stAmbient.xB * 255.0f);
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xU = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xU = xU1;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xU = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xU = xU0;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xV = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xV = xV1;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xV = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xV = xV0;
    GLI_M_vResetTextureTransform();
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

/* 0x0041C280 */
void GLI_fn_vDrawColoredRectangle(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    long lFogIsOn;

    GLI_M_vTestScreenVertices(4);
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].ulColor = ulColor;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xX = (double)(long)xLeft;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xY = (double)(long)xTop;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xX = (double)(long)xRight;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xY = (double)(long)xBottom;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xU = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xU = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xU = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xU = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xV = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xV = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xV = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xV = 1.0f;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    GLI_fn_vBeginDrawState();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vDoMaterialSelection();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_vDoTransparentTextureSelection();
    GLI_g_stRenderStates.lZWriteEnable = 0;
    GLI_g_stRenderStates.lZFunc = GLI_C_lDepthAlways;
    GLI_g_stRenderStates.lZTest = 0;
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    GLI_g_stRenderStates.lZWriteEnable = 1;
    GLI_g_stRenderStates.lZFunc = GLI_C_lDepthLessEqual;
    GLI_g_stRenderStates.lZTest = 1;
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

extern unsigned char GLI_g_bTextGradient;               /* 0x006152EC */
extern unsigned char GLI_g_a3_ucTextGradientColor[3];        /* 0x0080F4B0 */

extern MTH3D_tdstVector GLI_g_stQuadAxisX, GLI_g_stQuadAxisY;

/* 0x0041AA40 */
void GLI_fn_vDrawSegment(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, struct GLI_tdstMaterial_ *hMaterial, float xSize, struct GLD_tdstViewportAttributes_ *p_stVpt, float xAnimTime, long bFading, float xAlphaA, float xAlphaB)
{
    MAT_tdstTransformation stInverse;
    MTH3D_tdstVector stDelta, stAxisX, stCentre, stAxisZ;
    double xLength;
    long lSavedMask;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = xAnimTime;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    GLI_vEndWorldSprites();
    GLI_M_vTestSpriteVertices(12);
    MAT_fn_vInvert(&stInverse, &(*(struct GLI_tdstCamera_ **)p_stVpt->p_vSpecificToXD)->stMatrix);
    stDelta.xX = p_stB->xX - p_stA->xX;
    stDelta.xY = p_stB->xY - p_stA->xY;
    stDelta.xZ = p_stB->xZ - p_stA->xZ;
    stCentre.xX = p_stA->xX + (double)stDelta.xX * 0.5f;
    stCentre.xY = p_stA->xY + (double)stDelta.xY * 0.5f;
    stCentre.xZ = p_stA->xZ + (double)stDelta.xZ * 0.5f;
    xLength = MTH3D_M_xNormVector(&stDelta) * 0.5f;
    GLI_fn_vSetQuadAxisAlongVector(&stInverse, &stDelta, xSize, xLength);
    stAxisX = GLI_g_stQuadAxisX;
    stAxisZ = GLI_g_stQuadAxisY;
    g_bTakeCareOfAnimationCoordination = 1;
    g_BaseTimeForParticleAnimation = xAnimTime;
    g_bOneShotAnim = 1;
    g_bHasTextureAnimationFinished = 0;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = 0xFFFFFBF7;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = GLI_BIG_GLOBALS->lCurrentDrawMask;
    GLI_fn_vBeginDrawState();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vDoMaterialSelection();
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        GLI_fn_vSetZWriteByDrawMask();
        GLI_vDoTransparentTextureSelection();
    }
    GLI_g_stRenderStates.stWorld = GLI_g_stIdentityMatrix;
    if (bFading)
    {
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xX = (double)stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xY = (double)stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xZ = (double)stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xV = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = 0x00FFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = (double)stCentre.xX + stAxisX.xX - stAxisZ.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = (double)stCentre.xY + stAxisX.xY - stAxisZ.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = (double)stCentre.xZ + stAxisX.xZ - stAxisZ.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = 0x00FFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = stCentre.xX + stAxisX.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = stCentre.xY + stAxisX.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xV = 0.5f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = 0xFFFFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = (double)stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = (double)stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = (double)stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xV = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = 0x00FFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].stPosition.xX = stCentre.xX + stAxisX.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].stPosition.xY = stCentre.xY + stAxisX.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].xV = 0.5f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].ulColor = 0xFFFFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].stPosition.xX = stCentre.xX - stAxisX.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].stPosition.xY = stCentre.xY - stAxisX.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].xV = 0.5f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].ulColor = 0xFFFFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 6].stPosition.xX = stCentre.xX - stAxisX.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 6].stPosition.xY = stCentre.xY - stAxisX.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 6].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 6].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 6].xV = 0.5f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 6].ulColor = 0xFFFFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 7].stPosition.xX = stCentre.xX + stAxisX.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 7].stPosition.xY = stCentre.xY + stAxisX.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 7].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 7].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 7].xV = 0.5f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 7].ulColor = 0xFFFFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 8].stPosition.xX = (double)stAxisZ.xX + stAxisX.xX + stCentre.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 8].stPosition.xY = (double)stAxisZ.xY + stAxisX.xY + stCentre.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 8].stPosition.xZ = (double)stAxisZ.xZ + stAxisX.xZ + stCentre.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 8].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 8].xV = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 8].ulColor = 0x00FFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 9].stPosition.xX = stCentre.xX - stAxisX.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 9].stPosition.xY = stCentre.xY - stAxisX.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 9].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 9].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 9].xV = 0.5f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 9].ulColor = 0xFFFFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 10].stPosition.xX = (double)stAxisZ.xX + stAxisX.xX + stCentre.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 10].stPosition.xY = (double)stAxisZ.xY + stAxisX.xY + stCentre.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 10].stPosition.xZ = (double)stAxisZ.xZ + stAxisX.xZ + stCentre.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 10].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 10].xV = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 10].ulColor = 0x00FFFFFF;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 11].stPosition.xX = (double)stCentre.xX - stAxisX.xX + stAxisZ.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 11].stPosition.xY = (float)(stCentre.xY - stAxisX.xY) + stAxisZ.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 11].stPosition.xZ = (float)(stCentre.xZ - stAxisX.xZ) + stAxisZ.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 11].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 11].xV = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 11].ulColor = 0x00FFFFFF;
        GLI_fn_vDrawSprites(&GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices], 12, 0);
        GLI_g_ulNbSpriteVertices += 12;
        GLI_g_ulFirstSpriteVertexToDraw += 12;
    }
    else
    {
        xAlphaA *= (float)(1.0f / 255.0f);
        xAlphaB *= (float)(1.0f / 255.0f);
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xX = (double)stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xY = (double)stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].stPosition.xZ = (double)stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].xV = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaA * 255.0f), 255, 255, 255);
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xX = (double)stCentre.xX + stAxisX.xX - stAxisZ.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xY = (double)stCentre.xY + stAxisX.xY - stAxisZ.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].stPosition.xZ = (double)stCentre.xZ + stAxisX.xZ - stAxisZ.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].xV = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 1].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaA * 255.0f), 255, 255, 255);
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xX = (double)stAxisZ.xX + stAxisX.xX + stCentre.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xY = (double)stAxisZ.xY + stAxisX.xY + stCentre.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].stPosition.xZ = (double)stAxisZ.xZ + stAxisX.xZ + stCentre.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].xV = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 2].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaB * 255.0f), 255, 255, 255);
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xX = (double)stCentre.xX - stAxisX.xX - stAxisZ.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xY = (double)stCentre.xY - stAxisX.xY - stAxisZ.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].stPosition.xZ = (double)stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].xV = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 3].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaA * 255.0f), 255, 255, 255);
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].stPosition.xX = (double)stAxisZ.xX + stAxisX.xX + stCentre.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].stPosition.xY = (double)stAxisZ.xY + stAxisX.xY + stCentre.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].stPosition.xZ = (double)stAxisZ.xZ + stAxisX.xZ + stCentre.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].xU = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].xV = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 4].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaB * 255.0f), 255, 255, 255);
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].stPosition.xX = (double)stCentre.xX - stAxisX.xX + stAxisZ.xX;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].stPosition.xY = (float)(stCentre.xY - stAxisX.xY) + stAxisZ.xY;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].stPosition.xZ = (float)(stCentre.xZ - stAxisX.xZ) + stAxisZ.xZ;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].xU = 0.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].xV = 1.0f;
        GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices + 5].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaB * 255.0f), 255, 255, 255);
        GLI_fn_vDrawSprites(&GLI_g_a_stSpriteVertex[GLI_g_ulNbSpriteVertices], 6, 0);
        GLI_g_ulNbSpriteVertices += 6;
        GLI_g_ulFirstSpriteVertexToDraw += 6;
    }
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
}

/* 0x0041B8A0 */
void GLI_vDraw2DSpriteWithPercent(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, struct GLI_tdstMaterial_ *hMaterial)
{
    double xWidth, xHeight, xRatio;
    long lFogIsOn;

    xWidth = (double)p_stVpt->dwWidth;
    xHeight = (double)p_stVpt->dwHeight;
    xRatio = xWidth / xHeight * 0.75f;
    xRight *= 0.01f;
    xRight *= xWidth;
    xRight += (double)p_stVpt->iOffsetPosX;
    xLeft *= 0.01f;
    xLeft *= xWidth;
    xLeft += (double)p_stVpt->iOffsetPosX;
    xTop *= 0.01f;
    xTop *= xHeight;
    xTop += (double)p_stVpt->iOffsetPosY;
    xTop *= xRatio;
    xBottom *= 0.01f;
    xBottom *= xHeight;
    xBottom += (double)p_stVpt->iOffsetPosY;
    xBottom *= xRatio;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBF7;
    GLI_fn_vBeginDrawState();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vDoMaterialSelection();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_M_vTestScreenVertices(4);
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        GLI_fn_vSetZWriteByDrawMask();
        GLI_vDoTransparentTextureSelection();
    }
    if (GLI_g_bTextGradient)
    {
        unsigned long ulAlpha = (GLI_BIG_GLOBALS->ulColorInitForSprite & 0xFF000000);
        unsigned long ulColor = (((GLI_g_a3_ucTextGradientColor[0] << 8) | GLI_g_a3_ucTextGradientColor[1]) << 8) | GLI_g_a3_ucTextGradientColor[2] | ulAlpha;

        GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].ulColor = ulAlpha | 0xFFFFFF;
        GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].ulColor = ulColor;
    }
    else
        GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xX = xRight;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xX = xLeft;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xY = xTop;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xY = xBottom;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xU = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xU = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xU = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xU = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xV = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xV = 1.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xV = 0.0f;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xV = 0.0f;
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

/* 0x0041BD80 */
void GLI_vDraw2DSpriteWithPercentAndUVs(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xTop, float xRight, float xBottom, float xU0, float xU1, float xV0, float xV1, struct GLI_tdstMaterial_ *hMaterial)
{
    double xWidth, xHeight, xRatio;
    long lFogIsOn;

    xWidth = (double)p_stVpt->dwWidth;
    xHeight = (double)p_stVpt->dwHeight;
    xRatio = xWidth / xHeight * 0.75f;
    xRight *= 0.01f;
    xRight *= xWidth;
    xRight += (double)p_stVpt->iOffsetPosX;
    xLeft *= 0.01f;
    xLeft *= xWidth;
    xLeft += (double)p_stVpt->iOffsetPosX;
    xTop *= 0.01f;
    xTop *= xHeight;
    xTop += (double)p_stVpt->iOffsetPosY;
    xTop *= xRatio;
    xBottom *= 0.01f;
    xBottom *= xHeight;
    xBottom += (double)p_stVpt->iOffsetPosY;
    xBottom *= xRatio;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBF7;
    GLI_fn_vBeginDrawState();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vDoMaterialSelection();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_M_vTestScreenVertices(4);
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        GLI_fn_vSetZWriteByDrawMask();
        GLI_vDoTransparentTextureSelection();
    }
    if (GLI_g_bTextGradient)
    {
        unsigned long ulAlpha = (GLI_BIG_GLOBALS->ulColorInitForSprite & 0xFF000000);
        unsigned long ulColor = (((GLI_g_a3_ucTextGradientColor[0] << 8) | GLI_g_a3_ucTextGradientColor[1]) << 8) | GLI_g_a3_ucTextGradientColor[2] | ulAlpha;

        GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].ulColor = ulAlpha | 0xFFFFFF;
        GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].ulColor = ulColor;
    }
    else
        GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].ulColor = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xX = xRight;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xX = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xX = xLeft;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xY = xTop;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xY = GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xY = xBottom;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xU = xU0;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xU = xU1;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xU = xU1;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xU = xU0;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices].xV = 1.0f - xV0;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 1].xV = 1.0f - xV0;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 2].xV = 1.0f - xV1;
    GLI_g_a_stScreenVertex[GLI_g_ulNbScreenVertices + 3].xV = 1.0f - xV1;
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

unsigned char GLI_g_ucDepthTestIsEqual = 0;           /* 0x00611266 */
GLI_tdstDrawMatrix GLI_g_stTextureMatrix =          /* 0x005AE820 */
{
    {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }
};
/* the layer says per direction whether its texture repeats (name not known) */
#define GLI_M_vSetTextureAddress(_lStage) \
    ( \
        GLI_g_a2_stTextureStage[_lStage].lAddressU = GLI_g_p_stCurrentLayer->ulTextureProperties & 1 ? GLI_C_lAddressWrap : GLI_C_lAddressClamp, \
        GLI_g_a2_stTextureStage[_lStage].lAddressV = GLI_g_p_stCurrentLayer->ulTextureProperties & 2 ? GLI_C_lAddressWrap : GLI_C_lAddressClamp \
    )

static __inline void GLI_vSetTextureTransform(long _lStage, GLI_tdstMultiMaterial *p_stMulti)
{
    if (p_stMulti->c_UVSource < 4)
        GLI_g_a2_stTextureStage[_lStage].lCoordinate = p_stMulti->c_UVSource;
    else if (p_stMulti->c_UVSource == 4)
        GLI_g_a2_stTextureStage[_lStage].lCoordinate = GLI_C_lCameraNormal;
    if (p_stMulti->c_UVSource == 4)
    {
        GLI_g_stTextureMatrix.a4_a4_f[0][0] = 0.5f;
        GLI_g_stTextureMatrix.a4_a4_f[1][0] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[0][1] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[1][1] = -0.5f;
        GLI_g_stTextureMatrix.a4_a4_f[2][0] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[2][1] = 0.0f;
        GLI_g_stTextureMatrix.a4_a4_f[3][0] = 0.5f;
        GLI_g_stTextureMatrix.a4_a4_f[3][1] = 0.5f;
        GLI_g_a2_stTextureStage[_lStage].lTransform = 1;
        GLI_g_a2_stTextureStage[_lStage].stMatrix = GLI_g_stTextureMatrix;
    }
    else
    {
        GLI_g_stTextureMatrix.a4_a4_f[0][0] = p_stMulti->a2_fDynamicRot[0] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.a4_a4_f[1][0] = p_stMulti->a2_fDynamicRot[1] * p_stMulti->fScaleU;
        GLI_g_stTextureMatrix.a4_a4_f[0][1] = -(MTH_M_xMul(p_stMulti->a2_fDynamicRot[1], p_stMulti->fScaleV));
        GLI_g_stTextureMatrix.a4_a4_f[1][1] = MTH_M_xMul(p_stMulti->a2_fDynamicRot[0], p_stMulti->fScaleV);
        GLI_g_stTextureMatrix.a4_a4_f[2][0] = p_stMulti->a2_fDynamicTrans[0];
        GLI_g_stTextureMatrix.a4_a4_f[2][1] = p_stMulti->a2_fDynamicTrans[1];
        GLI_g_a2_stTextureStage[_lStage].lTransform = 1;
        GLI_g_a2_stTextureStage[_lStage].stMatrix = GLI_g_stTextureMatrix;
    }
}

static __inline void GLI_vSetTextureMatrix(long _lStage)
{
    GLI_g_a2_stTextureStage[_lStage].p_stTexture = (SDL_GPUTexture *)GLI_g_p_stCurrentLayer->pst_Texture->p_stSpecParam;
    GLI_vSetTextureTransform(_lStage, GLI_g_p_stCurrentLayer);
}

/* 0x0041D400 */
void GLI_vDoOpaqueTextureSelection(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    switch (g_p_stCurrentMatrix->eType)
    {
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        GLI_g_stRenderStates.lNormalizeNormals = 1;
        break;
    default:
        GLI_g_stRenderStates.lNormalizeNormals = 0;
        break;
    }
    GLI_g_p_stCurrentLayer = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_BIG_GLOBALS->lLightMapPassIsDone = NULL;
    if (GLI_g_p_stCurrentLayer->pst_Texture && GLI_g_p_stCurrentLayer->pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    p_stGlobals->xTextureDontAcceptFog = 0;
    GLI_M_vSetTextureStage(1, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    if (p_stGlobals->lAMirrorIsDetected)
        p_stGlobals->lAMirrorIsDetected = 3;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentLayer->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if ((p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && p_stGlobals->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentLayer->ulSetMaterialFunction]
            && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles && !((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wCurrentElement])->ucIsOpaque))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentLayer->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    GLI_fn_vApplyDrawState();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            GLI_vSetFogParams(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            GLI_g_stRenderStates.lFog = 1;
        }
    }
    else
    {
        GLI_g_stRenderStates.lFog = 0;
    }
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_g_stRenderStates.lCullMode = GLI_C_lCullCCW;
            }
            else
            {
                GLI_g_stRenderStates.lCullMode = GLI_C_lCullCW;
            }
        }
        else
        {
            GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_g_stRenderStates.lCullMode = GLI_C_lCullCW;
            }
            else
            {
                GLI_g_stRenderStates.lCullMode = GLI_C_lCullCCW;
            }
        }
        else
        {
            GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
        }
    }
    if (bAlpha)
    {
        switch (GLI_g_p_stCurrentLayer->c_Operator)
        {
        case 2:
            GLI_g_stRenderStates.lZWriteEnable = 1;
            if (GLI_g_p_stCurrentLayer->c_ColorOperator == 2)
            {
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            }
            else
            {
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            }
            break;
        case 0:
            GLI_g_stRenderStates.lZWriteEnable = 1;
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            break;
        case 5:
            GLI_g_stRenderStates.lZWriteEnable = 1;
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendSrcColor;
            break;
        case 1:
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendOne;
            GLI_g_stRenderStates.lFog = 0;
            break;
        case 8:
            GLI_g_stRenderStates.lZWriteEnable = 1;
            if (GLI_g_p_stCurrentLayer->c_ColorOperator == 2)
            {
                GLI_g_stRenderStates.lAlphaTest = 1;
                GLI_g_stRenderStates.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            }
            else
            {
                GLI_g_stRenderStates.lAlphaTest = 1;
                GLI_g_stRenderStates.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            }
            GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
            break;
        case 255:
            break;
        default:
            GLI_g_stRenderStates.lZWriteEnable = 1;
            break;
        }
        if (GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && !((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wCurrentElement])->ucIsOpaque && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentLayer->ulSetMaterialFunction])
        {
            GLI_g_stRenderStates.lZWriteEnable = 0;
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
        }
        GLI_M_vSetTextureAddress(0);
        GLI_g_a2_stTextureStage[0].p_stTexture = (SDL_GPUTexture *)GLI_g_p_stCurrentLayer->pst_Texture->p_stSpecParam;
        GLI_vSetTextureTransform(0, GLI_g_p_stCurrentLayer);
    }
    else
    {
        GLI_g_stRenderStates.lAlphaTest = 0;
        GLI_g_stRenderStates.lAlphaBlend = 0;
        GLI_M_vSetTextureStage(0, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
        GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
        GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                GLI_vSetFogParams(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                GLI_g_stRenderStates.lFog = 1;
            }
        }
        else
        {
            GLI_g_stRenderStates.lFog = 0;
        }
        GLI_g_a2_stTextureStage[0].p_stTexture = NULL;
    }
}

/* 0x0041E880 */
void GLI_fn_vSetZWriteByDrawMask(void)
{
    if (GLI_BIG_GLOBALS->lCurrentDrawMask & 0x8000000)
    {
        GLI_g_stRenderStates.lZWriteEnable = 0;
    }
    else
    {
        GLI_g_stRenderStates.lZWriteEnable = 1;
    }
}

/* 0x0041E8E0 */
void GLI_vDoTransparentTextureSelection(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned char ucAdditive = 0;

    GLI_g_p_stCurrentLayer = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_M_vSetTextureStage(1, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_BIG_GLOBALS->lLightMapPassIsDone = NULL;
    GLI_fn_vApplyDrawState();
    GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
    if (GLI_g_p_stCurrentLayer->c_Operator != 0xFF)
    {
        if (GLI_g_p_stCurrentLayer->pst_Texture && GLI_g_p_stCurrentLayer->pst_Texture->ucIsLoaded)
        {
            switch (GLI_g_p_stCurrentLayer->c_Operator)
            {
            case 3:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        GLI_vSetFogParams(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        GLI_g_stRenderStates.lFog = 1;
                    }
                }
                else
                {
                    GLI_g_stRenderStates.lFog = 0;
                }
                if (GLI_g_p_stCurrentLayer->c_ColorOperator == 2)
                {
                    GLI_g_stRenderStates.lAlphaTest = 0;
                    GLI_g_stRenderStates.lAlphaBlend = 1;
                    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                    GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
                    GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                }
                else
                {
                    GLI_g_stRenderStates.lAlphaTest = 0;
                    GLI_g_stRenderStates.lAlphaBlend = 1;
                    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                    GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
                    GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                }
                break;
            default:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        GLI_vSetFogParams(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        GLI_g_stRenderStates.lFog = 1;
                    }
                }
                else
                {
                    GLI_g_stRenderStates.lFog = 0;
                }
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                break;
            case 1:
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendOne;
                if (p_stGlobals->p_stLastComputedFog != p_stGlobals->p_stActiveFog || p_stGlobals->p_stActiveFog)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        GLI_vSetFogParams(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    }
                }
                GLI_g_stRenderStates.lFog = 0;
                break;
            case 0:
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
                ucAdditive = 1;
                break;
            case 5:
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendSrcColor;
                ucAdditive = 1;
                break;
            case 255:
                break;
            }
            GLI_M_vSetTextureAddress(0);
            GLI_vSetTextureMatrix(0);
            if (ucAdditive && GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentLayer->ulSetMaterialFunction])
            {
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
            }
        }
        else
        {
            if (p_stGlobals->xFogIsOn)
            {
                if (p_stGlobals->p_stActiveFog)
                {
                    GLI_vSetFogParams(p_stGlobals->p_stActiveFog);
                    p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    GLI_g_stRenderStates.lFog = 1;
                }
            }
            else
            {
                GLI_g_stRenderStates.lFog = 0;
            }
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
        }
    }
}

/* 0x0041F900 */
void GLI_fn_vDoSpriteTextureSelection(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;

    GLI_g_p_stCurrentLayer = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
    if (GLI_g_p_stCurrentLayer->pst_Texture)
    {
        GLI_M_vSetTextureAddress(0);
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                GLI_vSetFogParams(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                GLI_g_stRenderStates.lFog = 1;
            }
        }
        else
        {
            GLI_g_stRenderStates.lFog = 0;
        }
        GLI_fn_vApplyDrawState();
        switch (GLI_g_p_stCurrentLayer->c_Operator)
        {
        case 2:
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 0;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            GLI_g_stRenderStates.lZWriteEnable = 1;
            break;
        case 3:
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
            GLI_g_stRenderStates.lZWriteEnable = 0;
            break;
        case 1:
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendOne;
            GLI_g_stRenderStates.lZWriteEnable = 0;
            GLI_g_stRenderStates.lFog = 0;
            break;
        case 0:
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            break;
        case 5:
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendSrcColor;
            break;
        case 8:
            GLI_g_stRenderStates.lAlphaTest = 1;
            GLI_g_stRenderStates.lAlphaBlend = 0;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            GLI_g_stRenderStates.lZWriteEnable = 1;
            break;
        }
        GLI_vSetTextureTransform(0, GLI_g_p_stCurrentLayer);
        GLI_g_a2_stTextureStage[0].p_stTexture = (SDL_GPUTexture *)GLI_g_p_stCurrentLayer->pst_Texture->p_stSpecParam;
    }
    else
    {
        GLI_g_stRenderStates.lZWriteEnable = 1;
        GLI_g_stRenderStates.lAlphaTest = 0;
        GLI_g_stRenderStates.lAlphaBlend = 1;
        GLI_M_vSetTextureStage(0, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
        GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
        GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
        GLI_g_a2_stTextureStage[0].p_stTexture = NULL;
    }
}

#define GLI_C_lMaxObjectsInList 512
unsigned char GLI_g_ucBuffersOfFamilies;
ACP_tdxHandleOfObject GLI_g_a_hObjectsInList[GLI_C_lMaxObjectsInList];
void *GLI_g_a_hRadiositiesInList[GLI_C_lMaxObjectsInList];
void *DAT_00879C00[GLI_C_lMaxObjectsInList];
extern void **GLI_g_d_hGeometricObjects;                     /* 0x0061529C */
extern unsigned long GLI_g_ulNbGeometricObjects;              /* 0x006152A0 */
extern void **GLI_g_d_hRadiositiesOfGeometricObjects;                     /* 0x006152A4 */
extern void GLI_fn_vAddObject(ACP_tdxHandleOfObject hObject, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects);

/* 0x004205E0 */
void GLI_fn_vChooseLayerMode(GEO_tdstElementIndexedTriangles *p_stElement, float **d_dfVertexTransparency)
{
    struct GLI_tdstMaterial_ *hMaterial = p_stElement->hVisualMaterial;

    if (hMaterial->ulNbTextureStages < 2)
    {
        if ((d_dfVertexTransparency == NULL || p_stElement->ucIsOpaque || !d_dfVertexTransparency[hMaterial->a_stMultiMaterial[0].ulSetMaterialFunction]) && hMaterial->a_stMultiMaterial[0].c_Operator != 3 && hMaterial->a_stMultiMaterial[0].c_Operator != 8 && hMaterial->a_stMultiMaterial[0].pst_Texture != NULL)
        {
            p_stElement->ulLayerMode = 6;
            return;
        }
    }
    else if (d_dfVertexTransparency != NULL)
    {
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && !d_dfVertexTransparency[hMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] && hMaterial->a_stMultiMaterial[1].c_Operator == 2 && d_dfVertexTransparency[hMaterial->a_stMultiMaterial[1].ulSetMaterialFunction])
        {
            p_stElement->ulLayerMode = 3;
            return;
        }
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && !d_dfVertexTransparency[hMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] && hMaterial->a_stMultiMaterial[1].c_Operator == 3)
        {
            p_stElement->ulLayerMode = 3;
            return;
        }
    }
    else
    {
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && hMaterial->a_stMultiMaterial[1].c_Operator == 3)
        {
            p_stElement->ulLayerMode = 3;
            return;
        }
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && hMaterial->a_stMultiMaterial[1].c_Operator == 1)
        {
            p_stElement->ulLayerMode = 5;
            return;
        }
    }
    p_stElement->ulLayerMode = 0;
}

/* 0x004206E0 */
void GLI_fn_vSetLayersBlendedByAlpha(void)
{
    GLI_g_stRenderStates.lAlphaTest = 0;
    GLI_g_stRenderStates.lAlphaBlend = 0;
    GLI_g_stRenderStates.lZWriteEnable = 1;
    GLI_M_vSetTextureAddress(0);
    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_vSetTextureMatrix(0);
    GLI_g_p_stCurrentLayer++;
    GLI_M_vSetTextureAddress(1);
    GLI_M_vSetTextureStage(1, GLI_C_lOpBlendCurrentAlpha, GLI_C_lArgTexture, GLI_C_lArgCurrent, GLI_C_lOpBlendCurrentAlpha, GLI_C_lArgTexture, GLI_C_lArgCurrent);
    GLI_vSetTextureMatrix(1);
}

/* 0x00420ED0 */
void GLI_fn_vSetLayersAdded(void)
{
    GLI_g_stRenderStates.lAlphaTest = 0;
    GLI_g_stRenderStates.lAlphaBlend = 0;
    GLI_g_stRenderStates.lZWriteEnable = 1;
    GLI_M_vSetTextureAddress(0);
    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_vSetTextureMatrix(0);
    GLI_g_p_stCurrentLayer++;
    GLI_M_vSetTextureAddress(1);
    GLI_M_vSetTextureStage(1, GLI_C_lOpAdd, GLI_C_lArgCurrent, GLI_C_lArgTexture, GLI_C_lOpModulate, GLI_C_lArgCurrent, GLI_C_lArgTexture);
    GLI_vSetTextureMatrix(1);
}

/* 0x004216C0 */
void GLI_fn_vSetLayersModulated(void)
{
    GLI_g_stRenderStates.lAlphaTest = 0;
    GLI_g_stRenderStates.lAlphaBlend = 0;
    GLI_g_stRenderStates.lZWriteEnable = 1;
    GLI_M_vSetTextureAddress(0);
    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_vSetTextureMatrix(0);
    GLI_g_p_stCurrentLayer++;
    GLI_M_vSetTextureAddress(1);
    GLI_M_vSetTextureStage(1, GLI_C_lOpModulate, GLI_C_lArgCurrent, GLI_C_lArgTexture, GLI_C_lOpModulate, GLI_C_lArgCurrent, GLI_C_lArgTexture);
    GLI_vSetTextureMatrix(1);
}

/* 0x00421EA0 */
void GLI_fn_vSetLayerDoubled(void)
{
    GLI_g_stRenderStates.lAlphaTest = 0;
    GLI_g_stRenderStates.lAlphaBlend = 0;
    GLI_g_stRenderStates.lZWriteEnable = 1;
    GLI_M_vSetTextureAddress(0);
    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate2X, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate2X, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_vSetTextureMatrix(0);
    GLI_M_vSetTextureStage(1, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
}

/* 0x004223A0 */
void GLI_fn_vDoLayersTextureSelection(unsigned long ulParam)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    GLI_g_p_stCurrentLayer = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    p_stGlobals->lLightMapPassIsDone = NULL;
    if (GLI_g_p_stCurrentLayer->pst_Texture && GLI_g_p_stCurrentLayer->pst_Texture->ucIsLoaded)
        bAlpha = 1;
    else
        bAlpha = 0;
    p_stGlobals->xTextureDontAcceptFog = 0;
    if (p_stGlobals->lAMirrorIsDetected)
        p_stGlobals->lAMirrorIsDetected = 3;
    if ((bAlpha && (GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 3 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 1
        || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 0 || GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].c_Operator == 5))
        || (!(p_stGlobals->lCurrentDrawMask & 8) && p_stGlobals->xGlobalAlpha < 0.98f))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentLayer->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if ((p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && p_stGlobals->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentLayer->ulSetMaterialFunction]
            && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles && !((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wCurrentElement])->ucIsOpaque))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(GLI_g_p_stCurrentLayer->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    GLI_fn_vApplyDrawState();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            GLI_vSetFogParams(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            GLI_g_stRenderStates.lFog = 1;
        }
    }
    else
        GLI_g_stRenderStates.lFog = 0;
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_g_stRenderStates.lCullMode = GLI_C_lCullCCW;
            }
            else
            {
                GLI_g_stRenderStates.lCullMode = GLI_C_lCullCW;
            }
        }
        else
        {
            GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                GLI_g_stRenderStates.lCullMode = GLI_C_lCullCW;
            }
            else
            {
                GLI_g_stRenderStates.lCullMode = GLI_C_lCullCCW;
            }
        }
        else
        {
            GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
        }
    }
    switch (ulParam)
    {
    case 3:
        GLI_fn_vSetLayersBlendedByAlpha();
        break;
    case 5:
        GLI_fn_vSetLayersAdded();
        break;
    case 4:
        GLI_fn_vSetLayersModulated();
        break;
    case 6:
        GLI_fn_vSetLayerDoubled();
        break;
    default:
    {
        abort();
    }
    }
}

/* 0x004226A0 */
void GLI_fn_vDoLayersMaterialSelection(unsigned long ulParam)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long ulColor;
    unsigned long ulFlatMode;
    unsigned long ulBits;
    double xAlpha;
    float xTmp;
    long lR, lG, lB;

    if (!(p_stGlobals->lDrawModeMask & 0x100) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    GLI_xRefreshAnimatedTexture(p_stGlobals->hCurrentMaterial);
    GLI_fn_vDoLayersTextureSelection(ulParam);

    ulFlatMode = p_stGlobals->lCurrentDrawMask & 8;
    if (ulFlatMode != 0)
    {
        xAlpha = 1.0f;
        ulColor = 0xFFFFFFFF;
    }
    else if (p_stGlobals->xGlobalAlpha == 1.0)
    {
        xAlpha = 0.5f;
        ulColor = 0xFFFFFFFF;
    }
    else
    {
        xTmp = p_stGlobals->xGlobalAlpha + 49152.0f;
        ulBits = *(unsigned long *)&xTmp;
        lR = (long)((double)p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f);
        lG = (long)((double)p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f);
        lB = (long)((double)p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        ulColor = (((ulBits << 8) | ((unsigned long)lR & 0xff)) << 8 | ((unsigned long)lG & 0xff)) << 8 | ((unsigned long)lB & 0xff);
        xAlpha = (double)p_stGlobals->xGlobalAlpha * 0.5f;
    }

    if (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture != NULL && (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x200))
    {
        lR = (long)((double)p_stGlobals->hCurrentMaterial->stAmbient.xR * 255.0f);
        lG = (long)((double)p_stGlobals->hCurrentMaterial->stAmbient.xG * 255.0f);
        lB = (long)((double)p_stGlobals->hCurrentMaterial->stAmbient.xB * 255.0f);
        ulColor = ((((unsigned long)lG & 0xff) | (((unsigned long)lR & 0xff) << 8)) << 8) | (ulColor & 0xff000000) | ((unsigned long)lB & 0xff);
    }

    p_stGlobals->ulColorInitForSprite = ulColor;
    p_stGlobals->GLI_stColorsAdd = p_stGlobals->hCurrentMaterial->stAmbient;
    p_stGlobals->GLI_stColorsMul = p_stGlobals->hCurrentMaterial->stDiffuse;
    p_stGlobals->GLI_stColorsAdd.xR = (double)p_stGlobals->GLI_aDEF_stColorsRLIA.xR * p_stGlobals->GLI_stColorsMul.xR + p_stGlobals->GLI_stColorsAdd.xR;
    p_stGlobals->GLI_stColorsAdd.xG = (double)p_stGlobals->GLI_aDEF_stColorsRLIA.xG * p_stGlobals->GLI_stColorsMul.xG + p_stGlobals->GLI_stColorsAdd.xG;
    p_stGlobals->GLI_stColorsAdd.xB = (double)p_stGlobals->GLI_aDEF_stColorsRLIA.xB * p_stGlobals->GLI_stColorsMul.xB + p_stGlobals->GLI_stColorsAdd.xB;
    p_stGlobals->GLI_stColorsAdd.xA = (double)p_stGlobals->GLI_aDEF_stColorsRLIA.xA * p_stGlobals->GLI_stColorsMul.xA + p_stGlobals->GLI_stColorsAdd.xA;

    if (ulFlatMode != 0)
    {
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
        p_stGlobals->GLI_stColorsAdd.xA = 1.0f;
    }
    else if (p_stGlobals->lCurrentDrawMask & 0x4000000)
    {
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }

    if (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture != (struct GLI_tdstTexture_ *)1 && p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture != NULL && (p_stGlobals->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps & 0x20) && (p_stGlobals->lCurrentDrawMask & 0x4000000))
    {
        p_stGlobals->GLI_stColorsAdd.xR = xAlpha;
        p_stGlobals->GLI_stColorsMul.xR = 0.0f;
        p_stGlobals->GLI_stColorsAdd.xG = xAlpha;
        p_stGlobals->GLI_stColorsMul.xG = 0.0f;
        p_stGlobals->GLI_stColorsAdd.xB = xAlpha;
        p_stGlobals->GLI_stColorsMul.xB = 0.0f;
        p_stGlobals->GLI_stColorsAdd.xA = xAlpha;
        p_stGlobals->GLI_stColorsMul.xA = 0.0f;
    }

    p_stGlobals->GLI_stColorsAdd.xR = GLI_g_xColorsAdded + p_stGlobals->GLI_stColorsAdd.xR;
    p_stGlobals->GLI_stColorsAdd.xG = GLI_g_xColorsAdded + p_stGlobals->GLI_stColorsAdd.xG;
    p_stGlobals->GLI_stColorsAdd.xB = GLI_g_xColorsAdded + p_stGlobals->GLI_stColorsAdd.xB;
    p_stGlobals->GLI_stColorsMul.xR = GLI_g_xColorsAdded + p_stGlobals->GLI_stColorsMul.xR;
    p_stGlobals->GLI_stColorsMul.xG = GLI_g_xColorsAdded + p_stGlobals->GLI_stColorsMul.xG;
    p_stGlobals->GLI_stColorsMul.xB = GLI_g_xColorsAdded + p_stGlobals->GLI_stColorsMul.xB;
}

/* 0x00422960 */
long GLI_fn_lBeginNextPass(long *p_lPass, GLI_tdstElementBuffers *p_stBuffers, unsigned long ulParam)
{
    GEO_tdstElementIndexedTriangles *p_stElement;
    GLI_tdstMultiMaterial *p_stMulti;

    while (GLI_g_p_stCurrentLayer->c_Flags & 0x40)
    {
        if (GLI_g_p_stCurrentLayer->c_Operator == 8 && !GLI_g_ucDepthTestIsEqual)
        {
            GLI_g_stRenderStates.lZFunc = GLI_C_lDepthEqual;
            GLI_g_ucDepthTestIsEqual = 1;
        }
        GLI_g_p_stCurrentLayer++;
        if (GLI_g_p_stCurrentLayer->c_Operator != 0xFF)
        {
            GLI_M_vSetTextureAddress(0);
        }
        if (GLI_BIG_GLOBALS->xFogIsOn)
        {
            GLI_g_stRenderStates.lFog = 1;
        }
        switch (GLI_g_p_stCurrentLayer->c_Operator)
        {
        case 0xFF:
            (*p_lPass)++;
            continue;
        case 2:
            if (GLI_g_p_stCurrentLayer->c_ColorOperator == 2)
            {
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            }
            else
            {
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            }
            if (GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency[GLI_g_p_stCurrentLayer->ulSetMaterialFunction])
            {
                if (ulParam)
                {
                    GLI_g_stRenderStates.lAlphaTest = 0;
                    GLI_g_stRenderStates.lAlphaBlend = 1;
                    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                    GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
                    GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                }
                else
                {
                    GLI_g_stRenderStates.lAlphaTest = 0;
                    GLI_g_stRenderStates.lAlphaBlend = 1;
                    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                    GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
                    GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                }
            }
            break;
        case 3:
            if (GLI_g_p_stCurrentLayer->c_ColorOperator == 2)
            {
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
            }
            else
            {
                GLI_g_stRenderStates.lAlphaTest = 0;
                GLI_g_stRenderStates.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendInvSrcAlpha;
            }
            GLI_g_stRenderStates.lZWriteEnable = 0;
            break;
        case 1:
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendSrcAlpha;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendOne;
            GLI_g_stRenderStates.lFog = 0;
            break;
        case 0:
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            break;
        case 5:
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendSrcColor;
            break;
        case 8:
            if (GLI_g_p_stCurrentLayer->c_ColorOperator == 2)
            {
                GLI_g_stRenderStates.lAlphaTest = 1;
                GLI_g_stRenderStates.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            }
            else
            {
                GLI_g_stRenderStates.lAlphaTest = 1;
                GLI_g_stRenderStates.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
                GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
            }
            break;
        }
        p_stMulti = GLI_g_p_stCurrentLayer;
        if (p_stMulti->c_UVSource < 4)
            GLI_g_a2_stTextureStage[0].lCoordinate = p_stMulti->c_UVSource;
        else if (p_stMulti->c_UVSource == 4)
            GLI_g_a2_stTextureStage[0].lCoordinate = GLI_C_lCameraNormal;
        if (p_stMulti->c_UVSource == 4)
        {
            GLI_g_stTextureMatrix.a4_a4_f[0][0] = 0.5f;
            GLI_g_stTextureMatrix.a4_a4_f[1][0] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[0][1] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[1][1] = -0.5f;
            GLI_g_stTextureMatrix.a4_a4_f[2][0] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[2][1] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[3][0] = 0.5f;
            GLI_g_stTextureMatrix.a4_a4_f[3][1] = 0.5f;
            GLI_g_a2_stTextureStage[0].lTransform = 1;
            GLI_g_a2_stTextureStage[0].stMatrix = GLI_g_stTextureMatrix;
        }
        else
        {
            float *d_xRot = p_stMulti->a2_fDynamicRot;

            GLI_g_stTextureMatrix.a4_a4_f[0][0] = (d_xRot[0] * p_stMulti->fScaleU);
            GLI_g_stTextureMatrix.a4_a4_f[1][0] = ((d_xRot[1]) * (p_stMulti->fScaleU));
            GLI_g_stTextureMatrix.a4_a4_f[0][1] = -(d_xRot[1] * p_stMulti->fScaleV);
            GLI_g_stTextureMatrix.a4_a4_f[1][1] = d_xRot[0] * p_stMulti->fScaleV;
            GLI_g_stTextureMatrix.a4_a4_f[2][0] = p_stMulti->a2_fDynamicTrans[0];
            GLI_g_stTextureMatrix.a4_a4_f[2][1] = p_stMulti->a2_fDynamicTrans[1];
            GLI_g_a2_stTextureStage[0].lTransform = 1;
            GLI_g_a2_stTextureStage[0].stMatrix = GLI_g_stTextureMatrix;
        }
        GLI_g_a2_stTextureStage[0].p_stTexture = (SDL_GPUTexture *)GLI_g_p_stCurrentLayer->pst_Texture->p_stSpecParam;
        return 1;
    }
    if (GLI_BIG_GLOBALS->d_xLightMapU && !GLI_BIG_GLOBALS->lLightMapPassIsDone && GLI_g_p_stCurrentLayer->pst_Texture && GLI_BIG_GLOBALS->p_stLightMapTexture && p_stBuffers->ulLightMapUVSet != -1 && ulParam != 6)
    {
        if (GLI_g_p_stCurrentLayer->c_Operator == 8 && !GLI_g_ucDepthTestIsEqual)
        {
            GLI_g_stRenderStates.lZFunc = GLI_C_lDepthEqual;
            GLI_g_ucDepthTestIsEqual = 1;
        }
        /* not before: for what comes from the sorted list the number is that of the element drawn last */
        p_stElement = (GEO_tdstElementIndexedTriangles *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[GLI_BIG_GLOBALS->wCurrentElement];
        if (p_stElement->xNbOptimizedVertices != 0)
        {
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendSrcColor;
            GLI_g_a2_stTextureStage[0].p_stTexture = NULL;
        }
        else
        {
            GLI_g_stRenderStates.lAlphaTest = 0;
            GLI_g_stRenderStates.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendDstColor;
            GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendSrcColor;
            GLI_g_a2_stTextureStage[0].p_stTexture = (SDL_GPUTexture *)((struct GLI_tdstTexture_ *)GLI_BIG_GLOBALS->p_stLightMapTexture)->p_stSpecParam;
            GLI_g_a2_stTextureStage[0].lCoordinate = p_stBuffers->ulLightMapUVSet;
            GLI_g_stTextureMatrix.a4_a4_f[0][0] = 1.0f;
            GLI_g_stTextureMatrix.a4_a4_f[1][1] = 1.0f;
            GLI_g_stTextureMatrix.a4_a4_f[2][0] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[2][1] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[0][1] = 0.0f;
            GLI_g_stTextureMatrix.a4_a4_f[1][0] = 0.0f;
            if (!GLI_g_lTextureTransformIsReset)
            {
                GLI_g_a2_stTextureStage[0].lTransform = 0;
                GLI_g_lTextureTransformIsReset = 1;
            }
            GLI_g_a2_stTextureStage[0].stMatrix = GLI_g_stTextureMatrix;
            GLI_g_a2_stTextureStage[0].lAddressU = GLI_C_lAddressClamp;
            GLI_g_a2_stTextureStage[0].lAddressV = GLI_C_lAddressClamp;
        }
        GLI_BIG_GLOBALS->lLightMapPassIsDone = (void *)1;
        return 1;
    }
    if (GLI_g_ucDepthTestIsEqual)
    {
        GLI_g_stRenderStates.lZFunc = GLI_C_lDepthLessEqual;
        GLI_g_ucDepthTestIsEqual = 0;
    }
    return 0;
}

/* 0x0050F7E0 */
void GLI_fn_vAddObjectsOfSuperObject(HIE_tdstSuperObject *hSprObj, ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects)
{
    HIE_tdstSuperObject *hChild;

    for (hChild = hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        if (hChild->ulTypeOfLinkedObject & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror))
        {
            d_hRadiosities[*p_lNbObjects] = IPO_fn_hGetRadiosity((IPO_tdxHandleToInstanciatedPhysicalObject)HIE_fn_hGetSuperObjectObject(hChild));
            GLI_fn_vAddObject(GLI_hGetVisualSetGeometricForADistance(PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject((IPO_tdxHandleToInstanciatedPhysicalObject)HIE_fn_hGetSuperObjectObject(hChild))), 0), NULL, d_hObjects, d_pvUnknown, p_lNbObjects, lMaxObjects);
        }
        GLI_fn_vAddObjectsOfSuperObject(hChild, d_hObjects, d_hRadiosities, d_pvUnknown, p_lNbObjects, lMaxObjects);
    }
}

/* 0x0042BAC0 */
void GLI_fn_vCreateBuffersOfSectors(long lPass)
{
    HIE_tdstSuperObject *hChild;
    long lNbObjects;
    long i;

    lNbObjects = 0;
    if (SECT_hFatherSector == NULL)
        return;
    GLI_g_ucBuffersOfFamilies = 0;
    for (hChild = SECT_hFatherSector->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        GLI_fn_vAddObjectsOfSuperObject(hChild, GLI_g_a_hObjectsInList, GLI_g_a_hRadiositiesInList, DAT_00879C00, &lNbObjects, GLI_C_lMaxObjectsInList);
    if (lPass == 0)
    {
        GLI_fn_lCreateSharedBuffers(GLI_g_a_hObjectsInList, GLI_g_a_hRadiositiesInList, DAT_00879C00, lNbObjects, 0);
        for (i = 0; i < lNbObjects; i++)
        {
            if (DAT_00879C00[i] == NULL)
                GLI_fn_lFillSharedBuffersOfObject(GLI_g_a_hObjectsInList[i], GLI_g_a_hRadiositiesInList[i], DAT_00879C00[i]);
        }
    }
    else
    {
        GLI_fn_lCreateSharedBuffers(GLI_g_a_hObjectsInList, GLI_g_a_hRadiositiesInList, DAT_00879C00, lNbObjects, 1);
        for (i = 0; i < lNbObjects; i++)
        {
            if (DAT_00879C00[i] != NULL)
                GLI_fn_lFillSharedBuffersOfObject(GLI_g_a_hObjectsInList[i], GLI_g_a_hRadiositiesInList[i], DAT_00879C00[i]);
        }
    }
}

static __inline GEO_tdxHandleToVisualSet PO_fn_hGetVisualSetInlined(PO_tdxHandleToPhysicalObject _hPhysicalObject)
{
    return PO_fn_hGetVisualSet(_hPhysicalObject);
}

/* 0x0050F750 */
void GLI_fn_vAddObjectsOfFamily(struct tdstFamilyList_ *hFamily, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects)
{
    tdxHandleToObjectsTablesList hList;
    long i;

    if (hFamily == NULL)
        return;
    for (hList = hFamily->hForObjectsTablesList.hFirstElementSLk; hList != NULL; hList = hList->hNextBrotherSLk)
    {
        for (i = 0; i < hList->wNumberOfElement; i++)
        {
            if (hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_PhysicalObject || hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_Mirror)
                GLI_fn_vAddObject(GLI_hGetVisualSetGeometricForADistance(PO_fn_hGetVisualSetInlined(hList->d_stObjectsTable[i].h_Target), 0), p_vUnknown, d_hObjects, d_pvUnknown, p_lNbObjects, lMaxObjects);
        }
    }
}

/* 0x0042B910 */
void GLI_fn_vCreateBuffersOfFamilies(void *p_vUnknown)
{
    struct tdstFamilyList_ *hFamily;
    struct tdstFamilyList_ *hNextFamily;
    tdxHandleToObjectsTablesList hList;
    GEO_tdxHandleToVisualSet hVisualSet;
    GEO_tdstGeometricObject *hObject;
    MTH_tdxReal xThreshold;
    long lNbObjects;
    long i;
    long lIndex;
    unsigned long j;

    lNbObjects = 0;
    GLI_g_ucBuffersOfFamilies = 1;
    LST2_M_DynamicForEachMovingElementOf(&g_stEngineStructure.hFamilyList, hFamily, hNextFamily, lIndex)
    {
        lNbObjects = 0;
        GLI_fn_vAddObjectsOfFamily(hFamily, NULL, GLI_g_a_hObjectsInList, DAT_00879C00, &lNbObjects, GLI_C_lMaxObjectsInList);
        if ((p_vUnknown != NULL && DAT_00879C00[0] != NULL) || (p_vUnknown == NULL && DAT_00879C00[0] == NULL))
        {
            for (i = 0; i < lNbObjects; i++)
                GLI_g_a_hRadiositiesInList[i] = NULL;
            for (hList = hFamily->hForObjectsTablesList.hFirstElementSLk; hList != NULL; hList = hList->hNextBrotherSLk)
            {
                for (i = 0; i < hList->wNumberOfElement; i++)
                {
                    if (hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_PhysicalObject || hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_Mirror)
                    {
                        hVisualSet = PO_fn_hGetVisualSetInlined(hList->d_stObjectsTable[i].h_Target);
                        GLI_vGetVisualSetLOD(hVisualSet, 0, &xThreshold, &hObject);
                        for (j = 0; hObject != GLI_g_d_hGeometricObjects[j] && j < GLI_g_ulNbGeometricObjects; j++)
                            ;
                        if (j != GLI_g_ulNbGeometricObjects)
                            GLI_g_d_hRadiositiesOfGeometricObjects[j] = GLI_hGetRLI(hVisualSet, 0);
                    }
                }
            }
            GLI_fn_lCreateSharedBuffers(GLI_g_a_hObjectsInList, GLI_g_a_hRadiositiesInList, DAT_00879C00, lNbObjects, (long)DAT_00879C00[0]);
            for (i = 0; i < lNbObjects; i++)
            {
                if (p_vUnknown == DAT_00879C00[i])
                    GLI_fn_lFillSharedBuffersOfObject(GLI_g_a_hObjectsInList[i], GLI_g_a_hRadiositiesInList[i], DAT_00879C00[i]);
            }
        }
    }
}

/* 0x0050F710 */
void GLI_fn_vAddObject(ACP_tdxHandleOfObject hObject, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects)
{
    long i;

    if (hObject != NULL)
    {
        if (*p_lNbObjects == lMaxObjects)
        {
            abort();
        }
        for (i = 0; i < *p_lNbObjects; i++)
        {
            if (d_hObjects[i] == hObject)
                return;
        }
        d_hObjects[*p_lNbObjects] = hObject;
        (*p_lNbObjects)++;
    }
}

void GLI_vRemoveScissors(void)
{
}
