#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/SDL_Render.h"
#include "GLI/Material.h"
#include "GLI/mater_st.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"
#include "IPO/IPOFunct.h"
#include "PO/POProto.h"
#include "GLI/VisuSet.h"
#include "GLI/Texture.h"
#include "GLI/Specif/PC_DrawList.h"
#include "MTH/MTH2D.h"
#include "GEO/GeoSprit.h"
#include "GLI/matstack.h"
#include "GEO/Element.h"
#include "GLI/Camera.h"
#include "GLI/light_st.h"
#include "GAM.h"
#include "GAM/Family.h"
#include "GAM/ObjsTbls.h"
#include "GLI/watrplan.h"
#include "IPO/IPOHandl.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Object.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_Particle.h"
#include "GLI/Specif/PC_Quads.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/u_Draw.h"
#include "ISI/ISI.h"
#include "ISI/ISI_Func.h"
#include "Mat/matspscl.h"


long                     GLI_g_lUnknown611254 = 0;               /* 0x00611254 */
ISI_tdstColor           *DAT_008483A4;   /* 0x008483A4 */
extern struct GLD_tdstViewportAttributes_ *DAT_00845220;
ACP_tdxHandleOfMaterial  DAT_00847AB4;              /* 0x00847AB4 */

long FUN_00412020(ACP_tdxHandleOfObject hObject, void *p_v, short xElement, short *d_xIndex, long lNbPoints, unsigned char ucParam);
long FUN_00412900(ACP_tdxHandleOfObject hObject, short xElement);
void FUN_00412B30(ACP_tdxHandleOfObject hObject, short xElement);
void FUN_00412C40(short xElement, ACP_tdxHandleOfObject hObject);
void FUN_00412E10(short xElement, ACP_tdxHandleOfObject hObject, char bNormals);
void FUN_00413280(short xElement);
long              GLI_g_lUnknown5AE7FC = 100;            /* 0x005AE7FC */
extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */
long FUN_00412810(ACP_tdxHandleOfObject hObject);
long FUN_00412850(ACP_tdxHandleOfObject hObject, short xElement);

struct GLI_tdstMaterial_ *GLI_g_CurrentSkinMaterial;  /* 0x0084B650 */
long GLI_g_CurrentSkinIndex;                         /* 0x0084B654 */
extern long DAT_005C0248;                         /* 0x005C0248 */
void FUN_00414B70(void);
void FUN_00414BB0(void);
void FUN_00417B50(void);
long FUN_00410F50(ACP_tdxHandleOfObject hObject, ACP_tdxHandleToRadiosity hRLI, short xElement, void *p_vUnknown);
static __inline unsigned char GLI_fn_bIsScaledMatrix(MAT_tdstTransformation *p)
{
    return (unsigned char)((p->eType == 4 || p->eType == 3 || p->eType == 7 || p->eType == 6 || p->eType == 8) ? 1 : 0);
}

unsigned long *DAT_0084B620[5][2];      /* 0x0084B620 */
long DAT_0084B600;                      /* 0x0084B600 */
char DAT_005C02C4 = 0;                 /* 0x005C02C4 */
unsigned long DAT_0084B5F4;                       /* 0x0084B5F4 */
long DAT_0084B5F8;                                /* 0x0084B5F8 */
long DAT_0084B5FC;                                /* 0x0084B5FC */
unsigned long DAT_0084B608[2];                    /* 0x0084B608 */
unsigned long DAT_0084B610;                       /* 0x0084B610 */
long DAT_0084B614;                                /* 0x0084B614 */
long DAT_0084B618;                                /* 0x0084B618 */
long DAT_0084B61C;                                /* 0x0084B61C */
float *DAT_0084B648[2];                           /* 0x0084B648, the vertices all elements of a level share */
extern float GLI_g_a512_fUnknown84B720[];                /* 0x0084B720 */

/* 0x004106A0 */
unsigned long FUN_004106A0(GEO_tdstElementIndexedTriangles *p_stElement)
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
long FUN_00410840(GLI_tdstElementBuffers **d_p_stBuffers, long lNbElements)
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
long FUN_00410960(GEO_tdstGeometricObject *p_stObj)
{
    long i;

    for (i = 0; i < p_stObj->xNbElements; i++)
    {
        if (p_stObj->d_xListOfElementsTypes[i] != 1 && p_stObj->d_xListOfElementsTypes[i] != 13)
            return 0;
    }
    return 1;
}
extern struct IPO_tdstInstanciatedPhysicalObject_ *DAT_007D1168; /* 0x007D1168 */
void FUN_00414200(void *p_vElement, long lType);
extern POS_tdstCompletePosition *g_p_stCurrentMatrix;    /* 0x0084E014 */
MAT_tdstTransformation DAT_0084B5A0; /* 0x0084B5A0 */
void FUN_00414520(void);
void FUN_00414440(GLI_tdstDrawMatrix *p_stMatrix);
void GLI_vEndWorldSprites(void);
struct GLI_tdstMultiMaterial_ *DAT_008473D0; /* 0x008473D0 */
extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial; /* 0x008483A0 */
extern void FUN_00415A70(void);
extern void FUN_00415B20(void);
extern void FUN_004226A0(unsigned long ulParam);
extern void FUN_004223A0(unsigned long ulParam);
extern void FUN_00413AB0(void *p_vElement);
extern void FUN_00417C70(GLI_tdstDrawQuad *p_stQuad);
extern void FUN_0041E880(void);
extern void FUN_0041E8E0(void);
extern void FUN_00417D70(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, GEO_tdstIndexedSprite *p_stSprite, GLI_tdstDrawMatrix *p_stMatrix);
extern void FUN_004170A0(struct GLI_tdstLight_ **d_p_stLight, ACP_tdxHandleOfObject hObject, long lNbLights, long lParam);
extern void FUN_00413380(long lParam2, struct GLD_tdstViewportAttributes_ *p_stVpt);
extern void FUN_004169B0(void);
extern struct GLI_tdstLight_ *gs_aDEF_p_CurrentListOfLight[300];
extern long gs_CurrentNumberOfLightInViewport;

long FUN_004131A0(struct GLI_tdstCamera_ *p_stCam);
void FUN_00413910(GLI_tdstDrawSpriteList *p_stList);
GLI_tdstDrawMatrix DAT_005AE798 =        /* 0x005AE798 */
{
    {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    }
};
unsigned char DAT_005C02F4 = 0;               /* 0x005C02F4 */
unsigned long GLI_g_ulUnknown5AE7F0 = 0xFFFF0000;    /* 0x005AE7F0 */
float GLI_g_xUnknown5AE7F4 = 1.5f;                  /* 0x005AE7F4 */
extern void GLI_vResetVertexColorsForIPO(struct IPO_tdstInstanciatedPhysicalObject_ *hIPO);
extern void FUN_00417460(void);
extern void FUN_0041F900(void);
unsigned long DAT_008475AC;                  /* 0x008475AC */
unsigned long DAT_00611244 = 0;                 /* 0x00611244 */
GLI_tdstSpriteVertex DAT_008475A8[4000];     /* 0x008475A8 */
struct GLI_tdstMaterial_ *DAT_0061123C = NULL;         /* 0x0061123C */
unsigned char DAT_0084B658;                     /* 0x0084B658 */
struct GLI_tdstTexture_ *DAT_00611240 = NULL;                    /* 0x00611240 */
void FUN_00414200(void *p_vElement, long lType);
void FUN_00414440(GLI_tdstDrawMatrix *p_stMatrix);

/* 0x004109A0 */
extern unsigned char DAT_00879BF4;                       /* 0x00879BF4 */
void FUN_004205E0(GEO_tdstElementIndexedTriangles *p_stElement, long *d_lUnknown);

long FUN_004109A0(ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long lNbObjects, long lPass)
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

    DAT_0084B5F4 = 0x12;
    DAT_0084B61C = 6;
    if (DAT_00879BF4)
        DAT_0084B5F8 = 0;
    else
        DAT_0084B5F8 = FUN_00410840((GLI_tdstElementBuffers **)d_hObjects, lNbObjects);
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
            if (FUN_00410960(hObject))
            {
                for (j = 0; j < hObject->xNbElements; j++)
                {
                    switch (hObject->d_xListOfElementsTypes[j])
                    {
                    case GEO_C_xElementIndexedTriangles:
                        p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[j];
                        if (!FUN_00415530(p_stElement->hVisualMaterial))
                        {
                            if (hRLI)
                                FUN_004205E0(p_stElement, (long *)hObject->d_dfVertexTransparency);
                            else
                                p_stElement->ulUnknown48 = 0;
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
                            if (hRLI && p_stElement->ulUnknown48 != 6)
                                p_stElement->xNbUVStages++;
                            if (lNbUV < p_stElement->xNbUVStages)
                                lNbUV = p_stElement->xNbUVStages;
                            if (bUVSource)
                                p_stElement->xNbUVStages--;
                            if (hRLI && p_stElement->ulUnknown48 != 6)
                                p_stElement->xNbUVStages--;
                            lStages = p_stElement->hVisualMaterial->ulNbTextureStages ? p_stElement->hVisualMaterial->ulNbTextureStages : 1;
                            if (bUVSource)
                                lStages++;
                            if (hRLI && p_stElement->ulUnknown48 != 6)
                                lStages++;
                            if (lNbStages < lStages)
                                lNbStages = lStages;
                        }
                    }
                }
            }
        }
    }
    DAT_0084B5FC = lNbStages;
    DAT_0084B600 = lNbUV;
    if (lNbUV <= 4)
        DAT_0084B5F4 |= lNbUV << 8;
    lFloats = 0;
    for (k = 0; k < lNbUV; k++)
        lFloats += 2;
    if (lFloats > lMaxFloats)
        lMaxFloats = lFloats;
    if (!DAT_0084B5F8)
    {
        if (bColors)
            DAT_0084B5F4 |= 0x40;
        lMaxFloats += bColors;
        DAT_0084B61C += lMaxFloats;
    }
    else
        DAT_0084B61C += lMaxFloats;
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
                if (!FUN_00415530(p_stElement->hVisualMaterial) && p_stElement->hVisualMaterial->ulMultiTextureType != 2)
                {
                    if (p_stElement->xNumberOfIndexsUsed == 0)
                        p_stElement->xNumberOfIndexsUsed = hObject->xNbPoints;
                    ulNbVertices = p_stElement->xUnknown32 ? p_stElement->xUnknown32 : FUN_004106A0(p_stElement);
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
        DAT_0084B608[lBuffer] = a2_ulNbVertices[lBuffer];
        DAT_0084B648[lBuffer] = SDL_calloc(a2_ulNbVertices[lBuffer] * DAT_0084B61C, sizeof(float));
        if (DAT_0084B5F8)
        {
            for (lStage = 0; lStage < 5; lStage++)
                DAT_0084B620[lStage][lBuffer] = lStage < DAT_0084B5FC ? SDL_calloc(a2_ulNbVertices[lBuffer], sizeof(unsigned long)) : NULL;
        }
    }
    DAT_0084B614 = DAT_005C02C4 = DAT_0084B610 = DAT_0084B618 = 0;
    return 1;
}

/* 0x00410F50 */
long FUN_00410F50(ACP_tdxHandleOfObject hObject, ACP_tdxHandleToRadiosity hRLI, short xElement, void *p_vUnknown)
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

    if (!FUN_00410960(hObject) || p_stElement->ulUnknown2C || FUN_00415530(p_stElement->hVisualMaterial)
        || p_stElement->hVisualMaterial->ulMultiTextureType == 2)
        return 0;
    xNbMax = p_stElement->xUnknown32 == 0 ? (short)FUN_004106A0(p_stElement) : p_stElement->xUnknown32;
    if (DAT_0084B610 >= DAT_0084B608[DAT_005C02C4])
    {
        DAT_005C02C4++;
        DAT_0084B618 = 0;
        DAT_0084B614 = 0;
        DAT_0084B610 = 0;
    }
    p_xVertex = DAT_0084B648[DAT_005C02C4] + DAT_0084B618;
    if (DAT_0084B5F8)
    {
        for (i = 0; i < DAT_0084B5FC; i++)
            a5_p_ulColor[i] = DAT_0084B620[i][DAT_005C02C4] + DAT_0084B614;
    }
    lNbVertices = xNbMax;
    p_stBuffers = (GLI_tdstElementBuffers *)HMU_fn_p_vMalloc(sizeof(GLI_tdstElementBuffers) + (p_stElement->xNbUVStages + 1) * lNbVertices * sizeof(short), 1);
    p_stBuffers->ulVertexFormat = DAT_0084B5F4;
    p_stBuffers->lFirstVertex = DAT_0084B610;
    p_stBuffers->ulUnknown00 = 2;
    p_stBuffers->d_xVertex = DAT_0084B648[DAT_005C02C4];
    p_stBuffers->d_xFaceIndex = SDL_calloc(p_stElement->xUnknown32 == 0 ? p_stElement->xNbFaces * 3 : p_stElement->xNbListIndices * 3 + p_stElement->xNbStripIndices, sizeof(short));
    p_stBuffers->ulVertexSize = DAT_0084B61C * sizeof(float);
    for (i = 0; i < DAT_0084B5FC; i++)
    {
        if (DAT_0084B5F8)
            p_stBuffers->a5_d_ulColor[i] = DAT_0084B620[i][DAT_005C02C4];
        else
            p_stBuffers->a5_d_ulColor[i] = NULL;
    }
    for (i = (short)DAT_0084B5FC; i < 5; i++)
        p_stBuffers->a5_d_ulColor[i] = NULL;
    p_xIndex = p_stBuffers->d_xFaceIndex;
    p_xBufferIndex = p_stBuffers->a_xIndex;
    p_xPoint = (short *)p_stElement->d_stListOfFacesTripled;
    p_xUV = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    if (hRLI)
    {
        d_ulColor = (unsigned long *)HMU_fn_p_vMalloc(FUN_00522480(hRLI) * sizeof(unsigned long), 1);
        p_xColor = (short *)ISI_fn_dGetVertexRLI(hRLI);
        d_xLightMapU = ISI_fn_dGetVertexRLILODLightMapU(hRLI, 0);
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
            && (p_stElement->ucUnknown31 || !hObject->d_dfVertexTransparency || !((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction]))
        {
            if (p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6)
            {
                d_ulLightMapColor = (unsigned long *)HMU_fn_p_vMalloc(FUN_00522480(hRLI) * sizeof(unsigned long), 1);
                FUN_00521D30(d_ulLightMapColor, p_xColor, FUN_00522480(hRLI), d_xLightMapU);
            }
            FUN_00521C00(d_ulColor, p_xColor, FUN_00522480(hRLI), d_xLightMapU);
        }
        else
            FUN_00521EC0(d_ulColor, p_xColor, FUN_00522480(hRLI), GLI_g_a512_fUnknown84B720);
    }
    p_stBuffers->lNbVertices = lNbVertices;
    if (p_stElement->xUnknown32 == 0)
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
                DAT_0084B618 += 3;
                *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPointsNormals[*p_xPoint];
                p_xVertex += 3;
                DAT_0084B618 += 3;
                if (hRLI && !DAT_0084B5F8)
                {
                    if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                        *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint] | 0xFF000000;
                    else
                        *(unsigned long *)p_xVertex = d_ulColor[*p_xPoint];
                    p_xVertex++;
                    DAT_0084B618++;
                }
                for (l = 0; l < p_stElement->xNbUVStages; l++)
                {
                    p_xBufferIndex[xNbVertices * (p_stElement->xNbUVStages + 1) + l + 1] = p_xUV[l * p_stElement->xNbFaces * 3];
                    *(ACP_tdst2DUVValues *)p_xVertex = p_stElement->d_stListOfElementUV[p_xUV[l * p_stElement->xNbFaces * 3]];
                    p_xVertex += 2;
                    DAT_0084B618 += 2;
                }
                for (l = 0; l < (long)p_stElement->hVisualMaterial->ulNbTextureStages; l++)
                {
                    if (DAT_0084B5F8 && hRLI)
                    {
                        if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && l < 2 && d_ulLightMapColor)
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulLightMapColor[*p_xPoint];
                            if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                                *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)((double)((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        }
                        else
                        {
                            if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                            else
                                *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                            if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                                *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)((double)((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        }
                        a5_p_ulColor[l]++;
                    }
                }
                if (hRLI)
                {
                    p_xVertex[0] = 0.5f;
                    p_xVertex[1] = d_xLightMapU[*p_xPoint];
                    p_xVertex += 2;
                    DAT_0084B618 += 2;
                    if (DAT_0084B5F8)
                    {
                        if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && d_ulLightMapColor)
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
                        if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                            *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)((double)((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        a5_p_ulColor[l]++;
                    }
                }
                if (!hRLI)
                    k = p_stElement->xNbUVStages;
                else
                    k = p_stElement->xNbUVStages + 1;
                for (; k < DAT_0084B600; k++)
                {
                    p_xVertex += 2;
                    DAT_0084B618 += 2;
                }
                if (!hRLI)
                    l = (short)p_stElement->hVisualMaterial->ulNbTextureStages;
                else
                    l = (short)p_stElement->hVisualMaterial->ulNbTextureStages + 1;
                for (; l < DAT_0084B5FC; l++)
                {
                    if (DAT_0084B5F8 && hRLI)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[l] = d_ulColor[*p_xPoint] | 0xFF000000;
                        else
                            *a5_p_ulColor[l] = d_ulColor[*p_xPoint];
                        if (hObject->d_dfVertexTransparency && l < 4 && ((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction])
                            *a5_p_ulColor[l] = (*a5_p_ulColor[l] & 0xFFFFFF) | ((unsigned long)(long)((double)((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[l].ulSetMaterialFunction][*p_xPoint] * 255.0f) << 24);
                        a5_p_ulColor[l]++;
                    }
                }
                if (DAT_0084B5F8)
                    DAT_0084B614++;
                xNbVertices++;
                DAT_0084B610++;
            }
            p_xIndex++;
            p_xPoint++;
            p_xUV++;
        }
    }
    else
    {
        for (xFace = 0; xFace < p_stElement->xUnknown32; xFace++)
        {
            p_xBufferIndex[xFace * (p_stElement->xNbUVStages + 1)] = p_stElement->a2_d_xUnknown34[0][xFace];
            *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPoints[p_stElement->a2_d_xUnknown34[0][xFace]];
            p_xVertex += 3;
            DAT_0084B618 += 3;
            *(MTH3D_tdstVector *)p_xVertex = hObject->d_stListOfPointsNormals[p_stElement->a2_d_xUnknown34[0][xFace]];
            p_xVertex += 3;
            DAT_0084B618 += 3;
            if (hRLI && !DAT_0084B5F8)
            {
                if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                    *(unsigned long *)p_xVertex = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                else
                    *(unsigned long *)p_xVertex = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                p_xVertex++;
                DAT_0084B618++;
            }
            for (j = 0; j < p_stElement->xNbUVStages; j++)
            {
                p_xBufferIndex[xFace * (p_stElement->xNbUVStages + 1) + j + 1] = p_stElement->a2_d_xUnknown34[1][xFace * p_stElement->xNbUVStages + j];
                *(ACP_tdst2DUVValues *)p_xVertex = p_stElement->d_stListOfElementUV[p_stElement->a2_d_xUnknown34[1][xFace * p_stElement->xNbUVStages + j]];
                p_xVertex += 2;
                DAT_0084B618 += 2;
            }
            lNbStages = p_stElement->hVisualMaterial->ulNbTextureStages ? p_stElement->hVisualMaterial->ulNbTextureStages : 1;
            for (j = 0; j < lNbStages; j++)
            {
                if (DAT_0084B5F8 && hRLI)
                {
                    if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && j < 2 && d_ulLightMapColor)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                        if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                            *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)((double)((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xUnknown34[0][xFace]] * 255.0f) << 24);
                    }
                    else
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                        if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                            *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)((double)((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xUnknown34[0][xFace]] * 255.0f) << 24);
                    }
                    a5_p_ulColor[j]++;
                }
            }
            if (hRLI)
            {
                p_xVertex[0] = 0.5f;
                p_xVertex[1] = d_xLightMapU[p_stElement->a2_d_xUnknown34[0][xFace]];
                p_xVertex += 2;
                DAT_0084B618 += 2;
                if (DAT_0084B5F8)
                {
                    if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && d_ulLightMapColor)
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulLightMapColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                    }
                    else
                    {
                        if (p_stElement->hVisualMaterial->ulMaterialType & 0x4000000)
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]] | 0xFF000000;
                        else
                            *a5_p_ulColor[j] = d_ulColor[p_stElement->a2_d_xUnknown34[0][xFace]];
                    }
                    if (hObject->d_dfVertexTransparency && ((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction])
                        *a5_p_ulColor[j] = (*a5_p_ulColor[j] & 0xFFFFFF) | ((unsigned long)(long)((double)((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[j].ulSetMaterialFunction][p_stElement->a2_d_xUnknown34[0][xFace]] * 255.0f) << 24);
                    a5_p_ulColor[j]++;
                }
            }
            if (!hRLI)
                k = p_stElement->xNbUVStages;
            else
                k = p_stElement->xNbUVStages + 1;
            for (; k < DAT_0084B600; k++)
            {
                p_xVertex += 2;
                DAT_0084B618 += 2;
            }
            j = (short)lNbStages;
            if (hRLI)
                j = lNbStages + 1;
            for (; j < DAT_0084B5FC; j++)
            {
                if (DAT_0084B5F8 && hRLI)
                    a5_p_ulColor[j]++;
            }
            if (DAT_0084B5F8)
                DAT_0084B614++;
            DAT_0084B610++;
        }
        for (i = 0; i < p_stElement->xNbStripIndices; i++)
        {
            *p_xIndex = p_stElement->a2_d_xUnknown40[0][i];
            p_xIndex++;
        }
        for (i = 0; i < p_stElement->xNbListIndices * 3; i++)
        {
            *p_xIndex = p_stElement->a2_d_xUnknown40[1][i];
            p_xIndex++;
        }
    }
    if (hRLI && p_stElement->ulUnknown48 != 6)
    {
        p_stBuffers->ulUnknown04 = p_stElement->xNbUVStages;
        i = -1;
        bFound = 0;
        do
        {
            i++;
            if (p_stElement->hVisualMaterial->a_stMultiMaterial[i].c_UVSource == 4)
                bFound = 1;
        } while (p_stElement->hVisualMaterial->a_stMultiMaterial[i].c_Flags & 0x40);
        if (bFound)
            p_stBuffers->ulUnknown04++;
    }
    else
        p_stBuffers->ulUnknown04 = (unsigned long)-1;
    if (d_ulColor)
        HMU_fn_vFree((void **)&d_ulColor, 1);
    if ((p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 4 || p_stElement->ulUnknown48 == 6) && d_ulLightMapColor)
        HMU_fn_vFree((void **)&d_ulLightMapColor, 1);
    p_stElement->ulUnknown2C = (unsigned long)p_stBuffers;
    return 1;
}

/* 0x00411FD0 */
long FUN_00411FD0(ACP_tdxHandleOfObject hObject, void *p_vUnknown1, void *p_vUnknown2)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00410F50(hObject, p_vUnknown1, xElement, p_vUnknown2);
            break;
        }
    }
    return 1;
}

/* 0x00412020 */
long FUN_00412020(ACP_tdxHandleOfObject hObject, void *hRLI, short xElement, short *d_xIndex, long lNbPoints, unsigned char ucParam)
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

    if (p_stElement->ulUnknown2C || FUN_00415530(p_stElement->hVisualMaterial))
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
    xNbMax = (short)FUN_004106A0(p_stElement);
    lNbVertices = xNbMax;
    d_ulColor = NULL;
    d_xLightMapU = NULL;
    p_stBuffers = (GLI_tdstElementBuffers *)HMU_fn_p_vMalloc(sizeof(GLI_tdstElementBuffers) + (p_stElement->xNbUVStages + 1) * lNbVertices * sizeof(short), 1);
    p_stBuffers->ulUnknown00 = 2;
    p_xVertex = p_stBuffers->d_xVertex = SDL_calloc(lNbVertices * lVertexSize, sizeof(float));
    p_xIndex = p_stBuffers->d_xFaceIndex = SDL_calloc(p_stElement->xNbFaces * 3, sizeof(short));
    p_stBuffers->ulVertexSize = lVertexSize * sizeof(float);
    p_stBuffers->ulVertexFormat = ulVertexFormat;
    p_stBuffers->ulUnknown34 = 0;
    p_stBuffers->lFirstVertex = 0;
    for (i = 0; i < 5; i++)
        p_stBuffers->a5_d_ulColor[i] = NULL;
    p_xBufferIndex = (unsigned short *)p_stBuffers->a_xIndex;
    p_xPoint = (short *)p_stElement->d_stListOfFacesTripled;
    p_xUV = (short *)p_stElement->d_stListOfFacesTripledIndexUV;
    if (hRLI)
    {
        d_ulColor = (unsigned long *)HMU_fn_p_vMalloc(FUN_00522480(hRLI) * sizeof(unsigned long), 1);
        p_xColor = (short *)ISI_fn_dGetVertexRLI(hRLI);
        if (ucParam)
            d_xLightMapU = ISI_fn_dGetVertexRLILODLightMapU(hRLI, 0);
        if (p_stElement->hVisualMaterial->a_stMultiMaterial[0].c_Operator != 3
            && (!hObject->d_dfVertexTransparency || !((float **)hObject->d_dfVertexTransparency)[p_stElement->hVisualMaterial->a_stMultiMaterial[0].ulSetMaterialFunction]))
            FUN_00521C00(d_ulColor, p_xColor, FUN_00522480(hRLI), d_xLightMapU);
        else
            FUN_00521EC0(d_ulColor, p_xColor, FUN_00522480(hRLI), GLI_g_a512_fUnknown84B720);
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
        p_stBuffers->ulUnknown04 = p_stElement->xNbUVStages;
        if (bUVSource)
            p_stBuffers->ulUnknown04++;
    }
    else
        p_stBuffers->ulUnknown04 = (unsigned long)-1;
    if (d_ulColor)
        HMU_fn_vFree((void **)&d_ulColor, 1);
    p_stElement->ulUnknown2C = (unsigned long)p_stBuffers;
    return 1;
}

/* 0x00412850 */
long FUN_00412850(ACP_tdxHandleOfObject hObject, short xElement)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    GLI_tdstElementBuffers          *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;

    SDL_free(p_stBuffers->d_xVertex);
    SDL_free(p_stBuffers->d_xFaceIndex);
    HMU_fn_vFree((void **)&p_stBuffers, 1);
    p_stElement->ulUnknown2C = 0;
    return 1;
}

extern void FUN_0041D400(void);
long FUN_00417300(struct GLI_tdstLight_ *p_stLight);
extern unsigned char g_ucTableOfActiveLightsForChar[300];          /* 0x00847AC0 */
float DAT_005C02BC = 0.0f;                          /* 0x005C02BC */
extern void FUN_00418820(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor);
extern void FUN_00418C90(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor);
extern void FUN_00419210(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ);
extern void FUN_00419670(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, unsigned long ulColor);
extern unsigned char g_bHasTextureAnimationFinished;               /* 0x005C02DC */
extern unsigned char g_bTakeCareOfAnimationCoordination;               /* 0x005C02DD */
extern unsigned char g_bOneShotAnim;               /* 0x005C02DE */
extern float g_BaseTimeForParticleAnimation;                      /* 0x0084B590 */
GLI_tdstScreenVertex DAT_008475A0[1000];   /* 0x008475A0 (names of this group not known) */
unsigned long DAT_008475A4;            /* 0x008475A4 */

/* 0x00412C40 */
void FUN_00412C40(short xElement, ACP_tdxHandleOfObject hObject)
{
    GEO_tdstElementIndexedTriangles *p_stElement;
    GLI_tdstElementBuffers *p_stBuffers;
    GLI_tdstObjectVertex *p_stVertex;
    MTH3D_tdstVector *d_stPoint, *d_stNormal;
    ACP_tdst2DUVValues *d_stUV;
    unsigned char ucSize;
    short i, j;

    p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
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
void FUN_00412E10(short xElement, ACP_tdxHandleOfObject hObject, char bNormals)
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
    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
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
void FUN_00412F50(ACP_tdxIndex xElement, ACP_tdxHandleOfObject hObject, ACP_tdxHandleToRadiosity hRLI, long lUnknown) { hObject->xNbElements = hObject->xNbElements; }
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
            FUN_00412F50(xElement, hObject, hRLI, 1);
            break;
        }
    }
}

/* 0x00413040 */
long FUN_00413040(struct GLI_tdstCamera_ *p_stCam)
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
        DAT_008473A0.lCullMode = GLI_C_lCullCW;
    }
    else
    {
        stView.a4_a4_f[3][0] = p_stMatrix->stTransformMatrix.stCol_3.xX;
        stView.a4_a4_f[0][0] = p_stMatrix->stTransformMatrix.stCol_0.xX;
        stView.a4_a4_f[1][0] = p_stMatrix->stTransformMatrix.stCol_1.xX;
        stView.a4_a4_f[2][0] = p_stMatrix->stTransformMatrix.stCol_2.xX;
        DAT_008473A0.lCullMode = GLI_C_lCullCCW;
    }
    stView.a4_a4_f[3][1] = p_stMatrix->stTransformMatrix.stCol_3.xY;
    stView.a4_a4_f[3][2] = p_stMatrix->stTransformMatrix.stCol_3.xZ;
    stView.a4_a4_f[0][3] = stView.a4_a4_f[1][3] = stView.a4_a4_f[2][3] = 0.0f;
    stView.a4_a4_f[3][3] = 1.0f;
    MAT_fn_vInvert(&DAT_0084B5A0, p_stMatrix);
    DAT_008473A0.stView = stView;
    return FUN_004131A0(p_stCam);
}

/* 0x004131A0 */
long FUN_004131A0(struct GLI_tdstCamera_ *p_stCam)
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
    DAT_008473A0.stProjection = stProjection;
    return 1;
}

/* 0x00413230 */
void GLI_xSetRLIForNextObjectToDraw(ISI_tdstColor *p_ListOfRLI, GEO_tdstGeometricObject *p_stObj)
{
    DAT_008483A4 = p_ListOfRLI;
}

/* 0x00413240 */
void FUN_00413240(void *p_v)
{
    GLI_BIG_GLOBALS->pvUnknown_5A588 = p_v;
}

/* 0x00413260 */
void FUN_00413260(short xElement, long lParam2, struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    DAT_00845220 = p_stVpt;
    FUN_00413280(xElement);
}

/* 0x00413280 */
void FUN_00413280(short xElement)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GEO_tdstElementIndexedTriangles *p_stElement;

    GEO_vGetGameMaterialOfIndexedTriangles(p_stGlobals->p_stObj, xElement, (struct GMT_tdstGameMaterial_ **)&p_stGlobals->hCurrentMaterial);
    p_stElement = (GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[xElement];
    if ((~p_stGlobals->lDrawModeMask & 0x1000000) && !p_stElement->bVisibleInPortal)
        return;
    DAT_008473D0 = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    if (FUN_00415530(GLI_BIG_GLOBALS->hCurrentMaterial))
    {
        FUN_00415A70();
        if (p_stGlobals->lClippingModeMask & 0x8000)
            FUN_00414200(p_stElement, 1);
        else
            FUN_004266C0(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
    }
    else
    {
        p_stGlobals->wUnknown_5A6D0 = xElement;
        if (((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulUnknown48)
            FUN_004226A0(((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[xElement])->ulUnknown48);
        else
            FUN_00415B20();
        if (p_stGlobals->lClippingModeMask & 0x8000)
            FUN_00414200(p_stElement, 1);
        else
            FUN_00413AB0(p_stGlobals->p_stObj->d_stListOfElements[xElement]);
    }
}

/* 0x00413380 */
void FUN_00413380(long lParam2, struct GLD_tdstViewportAttributes_ *p_stVpt)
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
            FUN_00413260(i, lParam2, p_stVpt);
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
                FUN_00415B20();
                if (p_stGlobals->lClippingModeMask & 0x8000)
                {
                    if (bFirstSend)
                    {
                        FUN_00414440((GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix);
                        p_stList->p_stObj = p_stGlobals->p_stObj;
                        FUN_00414200(p_stList, 3);
                        bFirstSend = 0;
                    }
                }
                else
                {
                    if (bFirst)
                    {
                        p_stCamMatrix = &(*(struct GLI_tdstCamera_ **)p_stGlobals->p_stVpt->p_vSpecificToXD)->stMatrix;
                        *(GLI_tdstDrawMatrix *)p_stGlobals->a4_a4_fUnknown_5A668 = *(GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix;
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
                    FUN_00417D70(p_stGlobals->p_stVpt, p_stGlobals->p_stObj, (GEO_tdstIndexedSprite *)p_stSprite, &stMatrix);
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
    FUN_00414440((GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix);
    DAT_008473A0.stWorld = *(GLI_tdstDrawMatrix *)&g_p_stCurrentMatrix->stTransformMatrix;
    FUN_0041D380();
    FUN_004170A0(gs_aDEF_p_CurrentListOfLight, GLI_BIG_GLOBALS->p_stObj, gs_CurrentNumberOfLightInViewport, 0);
    FUN_00413380(0, p_stVpt);
    FUN_004169B0();
    if (GEO_bIsLookAt(hObject))
        *g_p_stCurrentMatrix = stSavedMatrix;
}

/* 0x00413720 */
void GLI_xSendObjectToViewportWithLightsFlag(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, long lDrawModeMask, unsigned long ulSuperObjectFlag)
{
    GLI_xSendObjectToViewportWithLights(p_stVpt, p_stObj, lDrawModeMask);
}

void FUN_004141A0(void);

/* 0x00413740 */
void GLI_xSendListToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GLI_tdstDrawList *p_stList = (GLI_tdstDrawList *)p_stGlobals->pvUnknown_5A664;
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
        FUN_0041E880();
        if (p_stElement->p_stState != p_stList->stStates.p_stCurrent)
        {
            p_stList->stStates.lFlags = 0;
            p_stList->stStates.p_stCurrent = p_stElement->p_stState;
        }
        p_stGlobals->p_stObj = p_stElement->p_stObj;
        DAT_007D1168 = p_stElement->hIPO;
        DAT_008483A4 = p_stElement->p_stRLI;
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
            FUN_00417C70((GLI_tdstDrawQuad *)p_stElement->p_vElement);
            break;
        case 3:
            *(GLI_tdstDrawMatrix *)p_stGlobals->a4_a4_fUnknown_5A668 = *p_stElement->p_stMatrix;
            FUN_00413910((GLI_tdstDrawSpriteList *)p_stElement->p_vElement);
            break;
        case 1:
            GLI_BIG_GLOBALS->hCurrentMaterial = *(struct GLI_tdstMaterial_ **)p_stElement->p_vElement;
            GLI_BIG_GLOBALS->pvUnknown_5A588 = NULL;
            FUN_0041E8E0();
            if (p_stMatrix != p_stElement->p_stMatrix && p_stElement->p_stMatrix != NULL)
            {
                p_stMatrix = p_stElement->p_stMatrix;
                DAT_008473A0.stWorld = *p_stMatrix;
            }
            GLI_BIG_GLOBALS->gs_st_CurrentMatrix = &p_stElement->stMatrix;
            if (FUN_00415530(GLI_BIG_GLOBALS->hCurrentMaterial))
                FUN_004266C0(p_stElement->p_vElement);
            else
                FUN_00413AB0(p_stElement->p_vElement);
            break;
        }
        p_stElement = p_stElement->p_stNext;
    }
    FUN_004141A0();
}

/* 0x00413910 */
void FUN_00413910(GLI_tdstDrawSpriteList *p_stList)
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
        FUN_00414520();
        FUN_00415B20();
        if (p_stGlobals->lClippingModeMask & 0x8000)
        {
            FUN_0041E8E0();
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
            FUN_00417D70(p_stGlobals->p_stVpt, p_stGlobals->p_stObj, (GEO_tdstIndexedSprite *)p_stSprite, &stMatrix);
        }
    }
    p_stGlobals->lDrawModeMask = lSavedMask;
}

/* 0x004141A0 */
void FUN_004141A0(void)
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
        FUN_00414BB0();
        FUN_00417B50();
    }
}

/* 0x00414520 */
void FUN_00414520(void)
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
void FUN_00414630(struct GLI_tdstLight_ *p_stLight)
{
    GLI_tdstDrawList *p_stList = GLI_DRAW_LIST;

    if (p_stList->stStates.p_stCurrent->ucNbLights < 8)
    {
        p_stList->stStates.p_stCurrent->a8_p_stLight[p_stList->stStates.p_stCurrent->ucNbLights] = p_stLight;
        p_stList->stStates.p_stCurrent->ucNbLights++;
    }
}

/* 0x00414660 */
void FUN_00414660(unsigned long ulColor)
{
    GLI_DRAW_LIST->stStates.p_stCurrent->ulAmbientColor = ulColor;
}

#include <math.h>
#include <float.h>

/* 0x00414680 */
void FUN_00414680(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GLI_tdstDrawList **p_p_stList = (GLI_tdstDrawList **)&GLI_BIG_GLOBALS->pvUnknown_5A664;
    GLI_tdstDrawState *p_stState = (*p_p_stList)->stStates.p_stCurrent;
    struct GLI_tdstLight_ *p_stLight;
    GLI_tdstDeviceLight *p_stDeviceLight;
    struct GLI_tdstLight_ **d_p_stLight;
    unsigned char i;

    GLI_BIG_GLOBALS->lDrawModeMask = p_stState->lDrawModeMask;
    GLI_BIG_GLOBALS->lCurrentDrawMask = p_stGlobals->hCurrentMaterial->ulMaterialType & p_stState->lDrawModeMask;
    if (DAT_008483A4 == NULL && !DAT_0084B658)
    {
        if (DAT_005C02F4)
        {
            DAT_008473E0.stDiffuse.xR = 0.2f;
            DAT_008473E0.stDiffuse.xG = 0.2f;
            DAT_008473E0.stDiffuse.xB = 0.2f;
            DAT_008473E0.stEmissive.xR = (double)((GLI_g_ulUnknown5AE7F0 >> 16) & 0xff) * 0.0039f;
            DAT_008473E0.stEmissive.xG = (double)((GLI_g_ulUnknown5AE7F0 >> 8) & 0xff) * 0.0039f;
            DAT_008473E0.stEmissive.xB = (double)(GLI_g_ulUnknown5AE7F0 & 0xff) * 0.0039f;
        }
        else
        {
            DAT_008473E0.stDiffuse.xR = p_stGlobals->hCurrentMaterial->stDiffuse.xR;
            DAT_008473E0.stDiffuse.xG = p_stGlobals->hCurrentMaterial->stDiffuse.xG;
            DAT_008473E0.stDiffuse.xB = p_stGlobals->hCurrentMaterial->stDiffuse.xB;
            DAT_008473E0.stEmissive.xR = p_stGlobals->hCurrentMaterial->stAmbient.xR + DAT_005C02BC;
            DAT_008473E0.stEmissive.xG = p_stGlobals->hCurrentMaterial->stAmbient.xG + DAT_005C02BC;
            DAT_008473E0.stEmissive.xB = p_stGlobals->hCurrentMaterial->stAmbient.xB + DAT_005C02BC;
        }
    }
    else
    {
        DAT_008473E0.stDiffuse.xR = 1.0f;
        DAT_008473E0.stDiffuse.xG = 1.0f;
        DAT_008473E0.stDiffuse.xB = 1.0f;
        DAT_008473E0.stEmissive.xR = 0.0f;
        DAT_008473E0.stEmissive.xG = 0.0f;
        DAT_008473E0.stEmissive.xB = 0.0f;
    }
    DAT_008473E0.stEmissive.xA = DAT_008473E0.stDiffuse.xA = p_stState->xGlobalAlpha;
    DAT_008473E0.stAmbient = DAT_008473E0.stDiffuse;
    if (((*p_p_stList)->stStates.lFlags & 2) && !DAT_0084B658)
        return;
    if ((DAT_008483A4 != NULL && p_stState->ucNbLights == 0 && p_stState->ulAmbientColor == 0) || DAT_0084B658)
    {
        DAT_008473A0.lLighting = 0;
        return;
    }
    DAT_008473A0.lLighting = 1;
    DAT_008473A0.ulAmbientColor = p_stState->ulAmbientColor;
    for (i = 0, d_p_stLight = p_stState->a8_p_stLight; i < p_stState->ucNbLights; i++, d_p_stLight++)
    {
        p_stLight = *d_p_stLight;
        p_stDeviceLight = &DAT_008473A0.a8_stLight[i];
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
    DAT_008473A0.lNbLights = p_stState->ucNbLights;
    GLI_DRAW_LIST->stStates.lFlags |= 2;
}

/* 0x00414BB0 */
void FUN_00414BB0(void)
{
    GLI_tdstDrawStateList *p_stList = &GLI_DRAW_LIST->stStates;

    p_stList->lFlags = 0x80;
    p_stList->lCurrentBlock = 0;
    p_stList->lNbInBlock = 0;
    p_stList->p_stCurrentBlock = &p_stList->stFirstBlock;
    p_stList->p_stCurrent = p_stList->stFirstBlock.a_stState;
}

/* 0x00414440 */
void FUN_00414440(GLI_tdstDrawMatrix *p_stMatrix)
{
    GLI_tdstDrawMatrixList *p_stList = &GLI_DRAW_LIST->stMatrices;

    if (p_stMatrix == NULL)
        p_stMatrix = &DAT_005AE798;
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
void FUN_00414B70(void)
{
    if (!(GLI_DRAW_LIST->stStates.lFlags & 1))
    {
        GLI_DRAW_LIST->stStates.lNbInBlock++;
        GLI_DRAW_LIST->stStates.lFlags |= 1;
    }
}

extern unsigned long AGO_g_ulNbLights;                   /* 0x006152E8 */
extern void FUN_00413000(ACP_tdxHandleOfObject hObject, char bNormals);
extern long FUN_00422960(long *p_lPass, GLI_tdstElementBuffers *p_stBuffers, unsigned long ulParam);
/* 0x00413AB0 */
void FUN_00413AB0(void *p_vElement)
{
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)p_vElement;
    GLI_tdstElementBuffers *p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
    long lPass;
    long lFirst;

    if (p_stElement->hVisualMaterial->ulMultiTextureType == 2)
        return;
    lPass = (p_stElement->ulUnknown48 == 3);
    if (GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter > p_stBuffers->ulUnknown00)
    {
        p_stBuffers->ulUnknown00 = GLI_BIG_GLOBALS->hCurrentMaterial->ulCoefChangeCounter;
        if (DAT_007D1168)
            GLI_vResetVertexColorsForIPO(DAT_007D1168);
    }
    if ( ( (g_cSinusEffectState == 1) && !(GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lHasNotSinusEffect) ) ||
         ( (g_cSinusEffectState == 2) && (GLI_BIG_GLOBALS->lDrawModeMask & GLI_C_lHasNotSinusEffect) ) ||
         (g_cSinusEffectState == 3) )
    {
        float *p_xSinusVertex;
        unsigned char ucSinusSize;
        short i;

        FUN_00413000(GLI_BIG_GLOBALS->p_stObj, 1);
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
    if (DAT_007D1168 && (AGO_g_ulNbLights || (p_stBuffers->ulUnknown34 & 2)))
    {
        FUN_00429700(GLI_BIG_GLOBALS->p_stObj, p_stElement, IPO_fn_hGetRadiosity(DAT_007D1168), (float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency, GLI_BIG_GLOBALS->p_stObj->xNbPoints);
        p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
    }
    do
    {
        lFirst = GLI_fn_lAddElement(p_stBuffers, lPass);
        if (p_stElement->xUnknown32 == 0)
            GLI_fn_vDrawElement(lFirst, p_stBuffers->d_xFaceIndex, p_stElement->xNbFaces * 3, 0);
        else
        {
            if (p_stElement->xNbStripIndices != 0)
                GLI_fn_vDrawElement(lFirst, p_stBuffers->d_xFaceIndex, p_stElement->xNbStripIndices, 1);
            if (p_stElement->xNbListIndices != 0)
                GLI_fn_vDrawElement(lFirst, p_stBuffers->d_xFaceIndex + p_stElement->xNbStripIndices, p_stElement->xNbListIndices * 3, 0);
        }
        if (p_stElement->ulUnknown48 == 3 || p_stElement->ulUnknown48 == 5 || p_stElement->ulUnknown48 == 4)
        {
            if (p_stElement->ulUnknown48 != 3 && lPass == 0)
                lPass = 1;
            GLI_M_vSetTextureStage(1, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
        }
        lPass++;
    } while (FUN_00422960(&lPass, p_stBuffers, p_stElement->ulUnknown48));
}

/* 0x00414200 */
void FUN_00414200(void *p_vElement, long lType)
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
    p_stList->stElements.p_stCurrent->hIPO = DAT_007D1168;
    p_stList->stElements.p_stCurrent->p_stObj = GLI_BIG_GLOBALS->p_stObj;
    p_stList->stElements.p_stCurrent->lType = lType;
    p_stList->stElements.p_stCurrent->p_stRLI = (struct ISI_tdstColor_ *)DAT_008483A4;
    p_stList->stElements.p_stCurrent->p_stMatrix = p_stList->stMatrices.p_stCurrent;
    p_stList->stElements.p_stCurrent->stMatrix = *GLI_BIG_GLOBALS->gs_st_CurrentMatrix;
    FUN_00414B70();
    p_stList->stElements.p_stCurrent->p_stState = p_stList->stStates.p_stCurrent;
    if (GLI_BIG_GLOBALS->p_stActiveFog)
        p_stList->stElements.p_stCurrent->stFog = *GLI_BIG_GLOBALS->p_stActiveFog;
    else
        p_stList->stElements.p_stCurrent->stFog.stColor.xR = -10001.0f;
    p_stList->stElements.p_stCurrent->lCurrentDrawMask = GLI_BIG_GLOBALS->lCurrentDrawMask;
    p_stList->stElements.p_stCurrent->xSkinIndex = GLI_g_CurrentSkinIndex;
    p_stList->stElements.p_stCurrent->hSkinMaterial = GLI_g_CurrentSkinMaterial;
    p_stList->stElements.p_stCurrent->lPriority = DAT_005C0248;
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
long FUN_00414C50(ACP_tdxHandleOfObject hObject)
{
    return FUN_004128C0(hObject);
}

/* 0x00414C60 */
long FUN_00414C60(ACP_tdxHandleOfObject hObject)
{
    return FUN_00412810(hObject);
}

/* 0x00414C70 */
void FUN_00414C70(void)
{
    GLI_BIG_GLOBALS->wUnknown_5A6D0 = 0;
}

/* 0x004159E0 */
void FUN_004159E0(float xAlpha)
{
    if (xAlpha > 1.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
    else if (xAlpha < 0.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
    else
        GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha;
}

/* 0x00415A60 */
float FUN_00415A60(void)
{
    return GLI_BIG_GLOBALS->xGlobalAlpha;
}

long GLI_g_lSpriteMaterialUnknown68;                     /* 0x00611240 */

/* 0x00415A70 */
void FUN_00415A70(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    if (!(p_stGlobals->lDrawModeMask & 0x100) || p_stGlobals->hCurrentMaterial == NULL)
        p_stGlobals->hCurrentMaterial = gs_hDefaultMaterial;
    p_stGlobals->lCurrentDrawMask = p_stGlobals->lDrawModeMask & p_stGlobals->hCurrentMaterial->ulMaterialType;
    FUN_00415150(p_stGlobals->hCurrentMaterial);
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
void FUN_00415B20(void)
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
    FUN_00415150(p_stGlobals->hCurrentMaterial);
    FUN_0041D400();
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
    p_stGlobals->GLI_stColorsAdd.xR += DAT_005C02BC;
    p_stGlobals->GLI_stColorsAdd.xG += DAT_005C02BC;
    p_stGlobals->GLI_stColorsAdd.xB += DAT_005C02BC;
    p_stGlobals->GLI_stColorsMul.xR += DAT_005C02BC;
    p_stGlobals->GLI_stColorsMul.xG += DAT_005C02BC;
    p_stGlobals->GLI_stColorsMul.xB += DAT_005C02BC;
}

/* 0x00416990 */
void FUN_00416990(unsigned char bDrawWithEdges, unsigned long ulColor, float xParam)
{
    DAT_005C02F4 = bDrawWithEdges;
    GLI_g_ulUnknown5AE7F0 = ulColor;
    GLI_g_xUnknown5AE7F4 = xParam;
}

/* 0x004169B0 */
void FUN_004169B0(void)
{
    if (!DAT_005C02F4)
    {
        if (GLI_BIG_GLOBALS->p_stObj->ucUnknown3E)
        {
            GLI_BIG_GLOBALS->p_stObj->ucUnknown3E = 0;
            if (DAT_007D1168)
                GLI_vResetVertexColorsForIPO(DAT_007D1168);
        }
    }
    else
    {
        GLI_BIG_GLOBALS->p_stObj->ucUnknown3E = 1;
        if (!GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI)
            FUN_00417460();
    }
}

long FUN_00417300(struct GLI_tdstLight_ *p_stLight);
extern unsigned char g_bHasTextureAnimationFinished;               /* 0x005C02DC */
extern unsigned char g_bTakeCareOfAnimationCoordination;               /* 0x005C02DD */
extern unsigned char g_bOneShotAnim;               /* 0x005C02DE */
extern float g_BaseTimeForParticleAnimation;                      /* 0x0084B590 */

/* 0x00417300 */
long FUN_00417300(struct GLI_tdstLight_ *p_stLight)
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

long FUN_00417300(struct GLI_tdstLight_ *p_stLight);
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
void FUN_004170A0(struct GLI_tdstLight_ **d_p_stLight, ACP_tdxHandleOfObject hObject, long lNbLights, long lParam)
{
    long i;
    long bAmbient = 0;
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    GEO_tdstColor *p_stColor = &p_stGlobals->GLI_aDEF_stColorsRLIA;

    MAT_fn_vApplyOnVertex(&p_stGlobals->stCenterOfCurrentBoundingSphere, (MAT_tdstTransformation *)p_stGlobals->gs_st_CurrentMatrix, &p_stGlobals->p_stObj->xBoudingSphereCenter);
    p_stGlobals->stRadiusOfCurrentBoundingSphere = FUN_00527EB0((MAT_tdstTransformation *)p_stGlobals->gs_st_CurrentMatrix) * p_stGlobals->p_stObj->xBoudingSphereRadius;
    p_stGlobals->lClippingModeMask = 0;
    p_stColor->xR = 0.0f;
    p_stColor->xG = 0.0f;
    p_stColor->xB = 0.0f;
    p_stColor->xA = 1.0f;
    FUN_00414520();
    for (i = 0; i < lNbLights; i++, d_p_stLight++)
    {
        if ((*d_p_stLight)->b_lOnOff && (*d_p_stLight)->bValid && g_ucTableOfActiveLightsForChar[i])
        {
            switch ((*d_p_stLight)->lTypeOfLight)
            {
            case 4:
                bAmbient = 1;
                FUN_004173C0(*d_p_stLight, hObject, p_stColor);
                break;
            case 2:
                if (GLI_fn_bLightTouchesObject(*d_p_stLight))
                    FUN_00414630(*d_p_stLight);
                break;
            case 1:
                FUN_00414630(*d_p_stLight);
                break;
            case 3:
                if (FUN_00417300(*d_p_stLight))
                    FUN_00414630(*d_p_stLight);
                break;
            }
        }
    }
    if (DAT_005C02F4)
        FUN_00414660(0xFFFFFFFF);
    else if (bAmbient)
        FUN_00414660(GLI_M_ulColorOfBytes(0xFF, (double)(p_stColor->xR < 1.0f ? p_stColor->xR : 1.0f) * 255.0f, (double)(p_stColor->xG < 1.0f ? p_stColor->xG : 1.0f) * 255.0f, (double)(p_stColor->xB < 1.0f ? p_stColor->xB : 1.0f) * 255.0f));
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

short FUN_004175A0(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, GEO_tdstDoubledIndex *p_stEdge);

/* 0x00417460 */
void FUN_00417460(void)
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
                p_stEdges->a3_xIndex[0] = FUN_004175A0(p_stFace->a3_xIndex[0], p_stFace->a3_xIndex[1], &ulNbEdges, d_stEdges);
                p_stEdges->a3_xIndex[1] = FUN_004175A0(p_stFace->a3_xIndex[1], p_stFace->a3_xIndex[2], &ulNbEdges, d_stEdges);
                p_stEdges->a3_xIndex[2] = FUN_004175A0(p_stFace->a3_xIndex[0], p_stFace->a3_xIndex[2], &ulNbEdges, d_stEdges);
            }
        }
    }
    GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI = (GEO_tdstDoubledIndex *)HMU_fn_p_vMalloc(ulNbEdges * sizeof(GEO_tdstDoubledIndex), 1);
    memcpy(GLI_BIG_GLOBALS->p_stObj->d_stListOfEdgesDI, d_stEdges, ulNbEdges * sizeof(GEO_tdstDoubledIndex));
    GLI_BIG_GLOBALS->p_stObj->xNbEdgesDI = (ACP_tdxIndex)ulNbEdges;
}

/* 0x004175A0 */
short FUN_004175A0(short xPoint1, short xPoint2, unsigned long *p_ulNbEdges, GEO_tdstDoubledIndex *p_stEdge)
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
void FUN_00417A50(long lNumberOfVertices)
{
    if (((DAT_008475AC + lNumberOfVertices) & ~3) < 4000)
    {
        if (DAT_0061123C == GLI_BIG_GLOBALS->hCurrentMaterial)
            return;
        GLI_vEndWorldSprites();
        DAT_0061123C = GLI_BIG_GLOBALS->hCurrentMaterial;
        DAT_00611240 = GLI_BIG_GLOBALS->hCurrentMaterial->a_stMultiMaterial[0].pst_Texture;
    }
    else
    {
        GLI_vEndWorldSprites();
        DAT_008475AC = 0;
        DAT_00611244 = 0;
    }
}

/* 0x00417B50 */
void FUN_00417B50(void)
{
    GLI_g_lUnknown611254 = 0;
}

/* 0x00412810 */
long FUN_00412810(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412850(hObject, xElement);
            break;
        }
    }
    return 1;
}

/* 0x004128C0 */
long FUN_004128C0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412900(hObject, xElement);
            break;
        }
    }
    return 1;
}

/* 0x00412900 */
long FUN_00412900(ACP_tdxHandleOfObject hObject, short xElement)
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
    p_stBuffers->ulUnknown34 = 0;
    for (i = 0; i < 5; i++)
        p_stBuffers->a5_d_ulColor[i] = NULL;
    p_stElement->ulUnknown2C = (unsigned long)p_stBuffers;
    return 1;
}

/* 0x00412AC0 */
long FUN_00412AC0(ACP_tdxHandleOfObject hObject, void *p_v)
{
    ACP_tdxIndex  xElement;
    short        *d_xIndex;

    d_xIndex = (short *)HMU_fn_p_vMalloc(hObject->xNbPoints * sizeof(short), 1);
    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412020(hObject, p_v, xElement, d_xIndex, hObject->xNbPoints, 1);
            break;
        }
    }
    HMU_fn_vFree((void **)&d_xIndex, 1);
    return 1;
}

/* 0x00412C10 */
void FUN_00412C10(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412B30(hObject, xElement);
            break;
        }
    }
}


/* 0x00412FD0 */
void FUN_00412FD0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412C40(xElement, hObject);
            break;
        }
    }
}

/* 0x00413000 */
void FUN_00413000(ACP_tdxHandleOfObject hObject, char bNormals)
{
    ACP_tdxIndex xElement;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        switch (hObject->d_xListOfElementsTypes[xElement])
        {
        case GEO_C_xElementIndexedTriangles:
            FUN_00412E10(xElement, hObject, bNormals);
            break;
        }
    }
}

/* 0x00412B30 */
void FUN_00412B30(ACP_tdxHandleOfObject hObject, short xElement)
{
    GLI_tdstElementBuffers *p_stBuffers;
    long                    i;
    GEO_tdstElementIndexedTriangles *p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];

    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->ulUnknown2C;
    if (p_stBuffers != NULL && !FUN_00415530(*(ACP_tdxHandleOfMaterial *)p_stElement))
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
    ((GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement])->ulUnknown2C = 0;
}

/* 0x00417650 */
void FUN_00417650(void)
{
    GEO_tdstColor stColor;

    stColor.xA = 0.7f;
    stColor.xG = stColor.xB = stColor.xR = 0.0f;
    GLI_xCreateMaterial(&DAT_00847AB4);
    GLI_xSetMaterialAmbientCoef(DAT_00847AB4, &stColor);
    GLI_xSetMaterialDiffuseCoef(DAT_00847AB4, &stColor);
    DAT_00847AB4->a_stMultiMaterial[0].c_Operator = 3;
}

long FUN_00417300(struct GLI_tdstLight_ *p_stLight);
extern unsigned char g_bHasTextureAnimationFinished;               /* 0x005C02DC */
extern unsigned char g_bTakeCareOfAnimationCoordination;               /* 0x005C02DD */
extern unsigned char g_bOneShotAnim;               /* 0x005C02DE */
extern float g_BaseTimeForParticleAnimation;                      /* 0x0084B590 */

/* 0x00417B60 */
void FUN_00417B60(void)
{
    unsigned long i;

    DAT_008475AC = 0;
    DAT_008475A4 = 0;
    DAT_00611244 = 0;
    for (i = 0; i < 1000; i++)
    {
        DAT_008475A0[i].xZ = 0.0f;
        DAT_008475A0[i].xRHW = 0.99999f;
    }
}

/* 0x00417C70 */
void FUN_00417C70(GLI_tdstDrawQuad *p_stQuad)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned long ulMaterialType;

    p_stGlobals->hCurrentMaterial = p_stQuad->hMaterial;
    ulMaterialType = p_stGlobals->hCurrentMaterial->ulMaterialType;
    p_stGlobals->hCurrentMaterial->ulMaterialType &= ~0x400;
    FUN_00415B20();
    FUN_00414520();
    FUN_0041E8E0();
    switch (p_stQuad->cType)
    {
    case 0:
        FUN_00418820(&p_stQuad->stPosition, p_stQuad->u.stSize.xSizeX, p_stQuad->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stQuad->ulColor);
        break;
    case 1:
        FUN_00418C90(&p_stQuad->stPosition, p_stQuad->u.stSize.xSizeX, p_stQuad->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stQuad->ulColor);
        break;
    case 2:
        FUN_00419210(&p_stQuad->stPosition, p_stQuad->u.stSize.xSizeX, p_stQuad->u.stSize.xSizeY, p_stGlobals->p_stVpt, p_stQuad->ulColor, &p_stQuad->u.stSize.stAxisX, &p_stQuad->u.stSize.stAxisZ);
        break;
    case 3:
        FUN_00419670(&p_stQuad->stPosition, &p_stQuad->u.a3_stCorner[0], &p_stQuad->u.a3_stCorner[1], &p_stQuad->u.a3_stCorner[2], p_stQuad->ulColor);
        break;
    }
    p_stGlobals->hCurrentMaterial->ulMaterialType = ulMaterialType;
}

GLI_tdstDrawQuad DAT_00602238[1024] = {0};       /* 0x00602238 */
extern unsigned long SCT_g_ulDisplayingAgos;

static __inline void GLI_fn_vAddWorldQuad(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstDrawQuad *p_stQuad;

    if (GLI_g_lUnknown611254 == 1024)
    {
        abort();
    }
    else
    {
        p_stQuad = &DAT_00602238[GLI_g_lUnknown611254++];
        p_stQuad->cType = 3;
        p_stQuad->stPosition = *p_stA;
        p_stQuad->u.a3_stCorner[0] = *p_stB;
        p_stQuad->u.a3_stCorner[1] = *p_stC;
        p_stQuad->u.a3_stCorner[2] = *p_stD;
        p_stQuad->hMaterial = hMaterial;
        p_stQuad->ulColor = ulColor;
        FUN_00414200(p_stQuad, 0x80);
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
    FUN_00415B20();
    if (p_stGlobals->lClippingModeMask & 0x8000)
    {
        if (SCT_g_ulDisplayingAgos == 0)
        {
            GLI_fn_vAddWorldQuad(p_stA, p_stB, p_stC, p_stD, hMaterial, p_stGlobals->ulColorInitForSprite);
        }
        else
        {
            FUN_00414520();
            FUN_0041E8E0();
            FUN_00419670(p_stA, p_stB, p_stC, p_stD, p_stGlobals->ulColorInitForSprite);
        }
    }
    else
        FUN_00419670(p_stA, p_stB, p_stC, p_stD, p_stGlobals->ulColorInitForSprite);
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
        FUN_00418820(p_stPosition, xSizeX, xSizeY, p_stVpt, 0xFFFFFFFF);
    else
        FUN_00418820(p_stPosition, xSizeX, xSizeY, p_stVpt, 0xFFFFFFFF);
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

    if (DAT_008475AC - DAT_00611244)
    {
        hMaterial = GLI_BIG_GLOBALS->hCurrentMaterial;
        GLI_BIG_GLOBALS->hCurrentMaterial = DAT_0061123C;
        DAT_0084B658 = 1;
        FUN_00415150(DAT_0061123C);
        FUN_00414520();
        FUN_0041F900();
        GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
        DAT_008473A0.stWorld = DAT_005AE798;
        GLI_fn_vDrawSprites(&DAT_008475A8[DAT_00611244], DAT_008475AC - DAT_00611244, 1);
        DAT_0084B658 = 0;
    }
    DAT_00611244 = DAT_008475AC;
}

extern void GLI_vEndWorldSprites(void);
long DAT_0061125C = 0;                  /* 0x0061125C */
/* room for a number of sprite vertices (names of these helpers not known) */
#define GLI_M_vTestSpriteVertices(_lNb) \
    if (((DAT_008475AC + (_lNb)) & ~3) >= 4000) \
    { \
        DAT_008475AC = 0; \
        DAT_00611244 = 0; \
    }
#define GLI_M_vResetTextureTransform() \
    if (DAT_0061125C) \
    { \
        DAT_00847440[0].lTransform = 0; \
        DAT_0061125C = 0; \
    }
#define GLI_M_vDrawSpriteQuad() \
    GLI_fn_vDrawSprites(&DAT_008475A8[DAT_008475AC], 4, 1); \
    DAT_008475AC += 4; \
    DAT_00611244 += 4

static __inline void GLI_fn_vTransformVertexUnknownInlined(MTH3D_tdstVector *_p_stVertex, MTH4D_tdstMatrix *_p_stMatrix, MTH3D_tdstVector *_p_stDest)
{
    _p_stDest->xX = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xZ, _p_stMatrix->stCol_2.xX, _p_stVertex->xY, _p_stMatrix->stCol_1.xX, _p_stVertex->xX, _p_stMatrix->stCol_0.xX), _p_stMatrix->stCol_3.xX);
    _p_stDest->xY = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xZ, _p_stMatrix->stCol_2.xY, _p_stVertex->xY, _p_stMatrix->stCol_1.xY, _p_stVertex->xX, _p_stMatrix->stCol_0.xY), _p_stMatrix->stCol_3.xY);
    _p_stDest->xZ = MTH_M_xAdd(MTH_M_xMulAddMulAddMul(_p_stVertex->xZ, _p_stMatrix->stCol_2.xZ, _p_stVertex->xY, _p_stMatrix->stCol_1.xZ, _p_stVertex->xX, _p_stMatrix->stCol_0.xZ), _p_stMatrix->stCol_3.xZ);
}

/* 0x00417D70 */
void FUN_00417D70(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GEO_tdstGeometricObject_ *p_stObj, GEO_tdstIndexedSprite *p_stSprite, GLI_tdstDrawMatrix *p_stMatrix)
{
    MTH4D_tdstMatrix *p_stWorld = (MTH4D_tdstMatrix *)GLI_BIG_GLOBALS->a4_a4_fUnknown_5A668;

    if (p_stSprite->hSprite != NULL && !(p_stSprite->hSprite->d_xSpriteDrawMode[0] & GEO_C_lSpriteDrawDisable))
    {
        GLI_vEndWorldSprites();
        FUN_0041E8E0();
        GLI_M_vTestSpriteVertices(4);
        GLI_fn_vTransformVertexUnknownInlined(&p_stObj->d_stListOfPoints[p_stSprite->xCenterPoint], p_stWorld, (MTH3D_tdstVector *)p_stMatrix->a4_a4_f[3]);
        DAT_008473A0.stWorld = *p_stMatrix;
        DAT_008475A8[DAT_008475AC + 1].stPosition.xX = DAT_008475A8[DAT_008475AC + 2].stPosition.xX = p_stSprite->hSprite->d_xSizeOfSprite->xX;
        DAT_008475A8[DAT_008475AC].stPosition.xX = DAT_008475A8[DAT_008475AC + 3].stPosition.xX = -DAT_008475A8[DAT_008475AC + 1].stPosition.xX;
        DAT_008475A8[DAT_008475AC + 2].stPosition.xZ = DAT_008475A8[DAT_008475AC + 3].stPosition.xZ = p_stSprite->hSprite->d_xSizeOfSprite->xY;
        DAT_008475A8[DAT_008475AC].stPosition.xZ = DAT_008475A8[DAT_008475AC + 1].stPosition.xZ = -DAT_008475A8[DAT_008475AC + 2].stPosition.xZ;
        DAT_008475A8[DAT_008475AC].stPosition.xY = DAT_008475A8[DAT_008475AC + 1].stPosition.xY = DAT_008475A8[DAT_008475AC + 2].stPosition.xY = DAT_008475A8[DAT_008475AC + 3].stPosition.xY = 0.0f;
        DAT_008475A8[DAT_008475AC].ulColor = DAT_008475A8[DAT_008475AC + 1].ulColor = DAT_008475A8[DAT_008475AC + 2].ulColor = DAT_008475A8[DAT_008475AC + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
        DAT_008475A8[DAT_008475AC].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 1].xU = 0.0f;
        DAT_008475A8[DAT_008475AC + 2].xU = 0.0f;
        DAT_008475A8[DAT_008475AC + 3].xU = 1.0f;
        DAT_008475A8[DAT_008475AC].xV = 0.0f;
        DAT_008475A8[DAT_008475AC + 1].xV = 0.0f;
        DAT_008475A8[DAT_008475AC + 2].xV = 1.0f;
        DAT_008475A8[DAT_008475AC + 3].xV = 1.0f;
        if (p_stSprite->hSprite->d_xSpriteDrawMode[0] & GEO_C_lSpriteDrawMode2DScaled)
            DAT_008475A8[DAT_008475AC].ulColor = DAT_008475A8[DAT_008475AC + 1].ulColor = DAT_008475A8[DAT_008475AC + 2].ulColor = DAT_008475A8[DAT_008475AC + 3].ulColor = 0xFFFFFFFF;
        else
            DAT_008475A8[DAT_008475AC].ulColor = DAT_008475A8[DAT_008475AC + 1].ulColor = DAT_008475A8[DAT_008475AC + 2].ulColor = DAT_008475A8[DAT_008475AC + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
        GLI_M_vResetTextureTransform();
        GLI_M_vDrawSpriteQuad();
    }
}

/* 0x00418240 */
void FUN_00418240(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial)
{
    unsigned long lSavedMask;
    long i;

    GLI_vEndWorldSprites();
    GLI_M_vTestSpriteVertices(4);
    GLI_BIG_GLOBALS->hCurrentMaterial = (struct GLI_tdstMaterial_ *)pVisualMaterial;
    lSavedMask = GLI_BIG_GLOBALS->lDrawModeMask;
    GLI_BIG_GLOBALS->lDrawModeMask &= 0xFFFFFBF7;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask;
    FUN_00415B20();
    FUN_0041E8E0();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_M_vResetTextureTransform();
    DAT_008473A0.stWorld = DAT_005AE798;
    for (i = 0; i < 3; i++)
    {
        DAT_008475A8[DAT_008475AC + i].stPosition.xX = c[i][0];
        DAT_008475A8[DAT_008475AC + i].stPosition.xY = c[i][1];
        DAT_008475A8[DAT_008475AC + i].stPosition.xZ = c[i][2];
        DAT_008475A8[DAT_008475AC + i].ulColor = 0xFFFFFFFF;
        DAT_008475A8[DAT_008475AC + i].xU = uvs[i][0];
        DAT_008475A8[DAT_008475AC + i].xV = uvs[i][1];
    }
    GLI_fn_vDrawSprites(&DAT_008475A8[DAT_008475AC], 3, 0);
    GLI_M_vResetTextureTransform();
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    DAT_008475AC += 3;
    DAT_00611244 += 3;
}

/* 0x00418820 */
void FUN_00418820(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor)
{
    MTH3D_tdstVector stUp;
    MTH3D_tdstVector stRight;
    unsigned long ulSpriteColor;

    ulSpriteColor = GLI_M_ulColorOfBytes((unsigned char)((double)GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f), 255, 255, 255);
    stRight.xX = DAT_0084B5A0.stTransformMatrix.stCol_0.xX * xSizeX;
    stRight.xY = DAT_0084B5A0.stTransformMatrix.stCol_0.xY * xSizeX;
    stRight.xZ = DAT_0084B5A0.stTransformMatrix.stCol_0.xZ * xSizeX;
    stUp.xX = DAT_0084B5A0.stTransformMatrix.stCol_1.xX * xSizeY;
    stUp.xY = DAT_0084B5A0.stTransformMatrix.stCol_1.xY * xSizeY;
    stUp.xZ = DAT_0084B5A0.stTransformMatrix.stCol_1.xZ * xSizeY;
    FUN_00417A50(4);
    DAT_008475A8[DAT_008475AC + 1].stPosition.xX = (double)p_stPosition->xX + stUp.xX + stRight.xX;
    DAT_008475A8[DAT_008475AC + 2].stPosition.xX = (double)p_stPosition->xX + stRight.xX - stUp.xX;
    DAT_008475A8[DAT_008475AC].stPosition.xX = (double)p_stPosition->xX - stRight.xX + stUp.xX;
    DAT_008475A8[DAT_008475AC + 3].stPosition.xX = (double)p_stPosition->xX - stRight.xX - stUp.xX;
    DAT_008475A8[DAT_008475AC + 2].stPosition.xZ = (double)p_stPosition->xZ + stRight.xZ - stUp.xZ;
    DAT_008475A8[DAT_008475AC + 3].stPosition.xZ = (double)p_stPosition->xZ - stRight.xZ - stUp.xZ;
    DAT_008475A8[DAT_008475AC].stPosition.xZ = (double)p_stPosition->xZ - stRight.xZ + stUp.xZ;
    DAT_008475A8[DAT_008475AC + 1].stPosition.xZ = (double)p_stPosition->xZ + stUp.xZ + stRight.xZ;
    DAT_008475A8[DAT_008475AC].stPosition.xY = (double)p_stPosition->xY - stRight.xY + stUp.xY;
    DAT_008475A8[DAT_008475AC + 1].stPosition.xY = (double)stUp.xY + stRight.xY + p_stPosition->xY;
    DAT_008475A8[DAT_008475AC + 2].stPosition.xY = (double)p_stPosition->xY + stRight.xY - stUp.xY;
    DAT_008475A8[DAT_008475AC + 3].stPosition.xY = (double)p_stPosition->xY - stRight.xY - stUp.xY;
    DAT_008475A8[DAT_008475AC].ulColor = DAT_008475A8[DAT_008475AC + 1].ulColor = DAT_008475A8[DAT_008475AC + 2].ulColor = DAT_008475A8[DAT_008475AC + 3].ulColor = ulSpriteColor;
    DAT_008475A8[DAT_008475AC].xU = 0.0f;
    DAT_008475A8[DAT_008475AC + 1].xU = 1.0f;
    DAT_008475A8[DAT_008475AC + 2].xU = 1.0f;
    DAT_008475A8[DAT_008475AC + 3].xU = 0.0f;
    DAT_008475A8[DAT_008475AC].xV = 1.0f;
    DAT_008475A8[DAT_008475AC + 1].xV = 1.0f;
    DAT_008475A8[DAT_008475AC + 2].xV = 0.0f;
    DAT_008475A8[DAT_008475AC + 3].xV = 0.0f;
    DAT_008475AC += 4;
}

static __inline void GLI_fn_vAddPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstDrawQuad *p_stQuad;

    if (GLI_g_lUnknown611254 == 1024)
    {
        abort();
    }
    else
    {
        p_stQuad = &DAT_00602238[GLI_g_lUnknown611254++];
        p_stQuad->cType = 1;
        p_stQuad->stPosition = *p_stPosition;
        p_stQuad->hMaterial = hMaterial;
        p_stQuad->u.stSize.xSizeX = xSizeX;
        p_stQuad->u.stSize.xSizeY = xSizeY;
        p_stQuad->ulColor = ulColor;
        FUN_00414200(p_stQuad, 0x80);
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
    FUN_00415B20();
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddPlanarSprite(p_stPosition, xSizeX, xSizeY, hMaterial, GLI_BIG_GLOBALS->ulColorInitForSprite);
        else
        {
            FUN_00414520();
            FUN_0041E8E0();
            FUN_00418C90(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite);
        }
    }
    else
        FUN_00418C90(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

static __inline void GLI_fn_vAddOrthoPlanarSprite(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    GLI_tdstDrawQuad *p_stQuad;

    if (GLI_g_lUnknown611254 == 1024)
    {
        abort();
    }
    else
    {
        p_stQuad = &DAT_00602238[GLI_g_lUnknown611254++];
        p_stQuad->cType = 2;
        p_stQuad->stPosition = *p_stPosition;
        p_stQuad->hMaterial = hMaterial;
        p_stQuad->u.stSize.xSizeX = xSizeX;
        p_stQuad->u.stSize.xSizeY = xSizeY;
        p_stQuad->u.stSize.stAxisX = *p_stAxisX;
        p_stQuad->u.stSize.stAxisZ = *p_stAxisZ;
        p_stQuad->ulColor = ulColor;
        FUN_00414200(p_stQuad, 0x80);
    }
}

/* 0x00418C90 */
void FUN_00418C90(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor)
{
    GLI_BIG_GLOBALS->p_stObj = NULL;
    DAT_008473A0.stWorld = DAT_005AE798;
    GLI_vEndWorldSprites();
    FUN_0041E8E0();
    GLI_M_vTestSpriteVertices(4);
    DAT_008475A8[DAT_008475AC + 1].stPosition.xX = DAT_008475A8[DAT_008475AC + 2].stPosition.xX = MTH_M_xAdd(p_stPosition->xX, xSizeX);
    DAT_008475A8[DAT_008475AC].stPosition.xX = DAT_008475A8[DAT_008475AC + 3].stPosition.xX = MTH_M_xSub(p_stPosition->xX, xSizeX);
    DAT_008475A8[DAT_008475AC].stPosition.xY = DAT_008475A8[DAT_008475AC + 1].stPosition.xY = MTH_M_xAdd(p_stPosition->xY, xSizeY);
    DAT_008475A8[DAT_008475AC + 2].stPosition.xY = DAT_008475A8[DAT_008475AC + 3].stPosition.xY = MTH_M_xSub(p_stPosition->xY, xSizeY);
    DAT_008475A8[DAT_008475AC].stPosition.xZ = DAT_008475A8[DAT_008475AC + 1].stPosition.xZ = DAT_008475A8[DAT_008475AC + 2].stPosition.xZ = DAT_008475A8[DAT_008475AC + 3].stPosition.xZ = p_stPosition->xZ;
    DAT_008475A8[DAT_008475AC].ulColor = DAT_008475A8[DAT_008475AC + 1].ulColor = DAT_008475A8[DAT_008475AC + 2].ulColor = DAT_008475A8[DAT_008475AC + 3].ulColor = ulColor;
    DAT_008475A8[DAT_008475AC].xU = 1.0f;
    DAT_008475A8[DAT_008475AC + 1].xU = 0.0f;
    DAT_008475A8[DAT_008475AC + 2].xU = 0.0f;
    DAT_008475A8[DAT_008475AC + 3].xU = 1.0f;
    DAT_008475A8[DAT_008475AC].xV = 0.0f;
    DAT_008475A8[DAT_008475AC + 1].xV = 0.0f;
    DAT_008475A8[DAT_008475AC + 2].xV = 1.0f;
    DAT_008475A8[DAT_008475AC + 3].xV = 1.0f;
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
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        if (SCT_g_ulDisplayingAgos == 0)
            GLI_fn_vAddOrthoPlanarSprite(p_stPosition, xSizeX, xSizeY, p_stAxisX, p_stAxisZ, hMaterial, GLI_BIG_GLOBALS->ulColorInitForSprite);
        else
        {
            FUN_00414520();
            FUN_0041E8E0();
            FUN_00419210(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite, p_stAxisX, p_stAxisZ);
        }
    }
    else
        FUN_00419210(p_stPosition, xSizeX, xSizeY, p_stVpt, GLI_BIG_GLOBALS->ulColorInitForSprite, p_stAxisX, p_stAxisZ);
    GLI_BIG_GLOBALS->xWaterPlaneDistance = 0;
    GLI_BIG_GLOBALS->lDrawModeMask = lSavedMask;
    g_bTakeCareOfAnimationCoordination = 0;
    g_bOneShotAnim = 0;
    return g_bHasTextureAnimationFinished;
}

/* 0x00419210 */
void FUN_00419210(MTH3D_tdstVector *p_stPosition, float xSizeX, float xSizeY, struct GLD_tdstViewportAttributes_ *p_stVpt, unsigned long ulColor, MTH3D_tdstVector *p_stAxisX, MTH3D_tdstVector *p_stAxisZ)
{
    GLI_tdstDrawMatrix *p_stMatrix = (GLI_tdstDrawMatrix *)GLI_BIG_GLOBALS->a4_a4_fUnknown_5A668;
    MTH3D_tdstVector stAxisY;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_vEndWorldSprites();
    FUN_0041E8E0();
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
    DAT_008473A0.stWorld = *p_stMatrix;
    DAT_008475A8[DAT_008475AC + 1].stPosition.xX = DAT_008475A8[DAT_008475AC + 2].stPosition.xX = -xSizeX;
    DAT_008475A8[DAT_008475AC].stPosition.xX = DAT_008475A8[DAT_008475AC + 3].stPosition.xX = xSizeX;
    DAT_008475A8[DAT_008475AC].stPosition.xY = DAT_008475A8[DAT_008475AC + 1].stPosition.xY = -xSizeY;
    DAT_008475A8[DAT_008475AC + 2].stPosition.xY = DAT_008475A8[DAT_008475AC + 3].stPosition.xY = xSizeY;
    DAT_008475A8[DAT_008475AC].stPosition.xZ = DAT_008475A8[DAT_008475AC + 1].stPosition.xZ = 0.0f;
    DAT_008475A8[DAT_008475AC + 2].stPosition.xZ = DAT_008475A8[DAT_008475AC + 3].stPosition.xZ = 0.0f;
    DAT_008475A8[DAT_008475AC].ulColor = DAT_008475A8[DAT_008475AC + 1].ulColor = DAT_008475A8[DAT_008475AC + 2].ulColor = DAT_008475A8[DAT_008475AC + 3].ulColor = ulColor;
    DAT_008475A8[DAT_008475AC].xU = 1.0f;
    DAT_008475A8[DAT_008475AC + 1].xU = 0.0f;
    DAT_008475A8[DAT_008475AC + 2].xU = 0.0f;
    DAT_008475A8[DAT_008475AC + 3].xU = 1.0f;
    DAT_008475A8[DAT_008475AC].xV = 0.0f;
    DAT_008475A8[DAT_008475AC + 1].xV = 0.0f;
    DAT_008475A8[DAT_008475AC + 2].xV = 1.0f;
    DAT_008475A8[DAT_008475AC + 3].xV = 1.0f;
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

/* 0x00419670 */
void FUN_00419670(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, unsigned long ulColor)
{
    GLI_vEndWorldSprites();
    FUN_0041E8E0();
    GLI_M_vTestSpriteVertices(4);
    DAT_008473A0.stWorld = DAT_005AE798;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    DAT_008475A8[DAT_008475AC].stPosition = *p_stA;
    DAT_008475A8[DAT_008475AC + 1].stPosition = *p_stB;
    DAT_008475A8[DAT_008475AC + 2].stPosition = *p_stC;
    DAT_008475A8[DAT_008475AC + 3].stPosition = *p_stD;
    DAT_008475A8[DAT_008475AC].ulColor = DAT_008475A8[DAT_008475AC + 1].ulColor = DAT_008475A8[DAT_008475AC + 2].ulColor = DAT_008475A8[DAT_008475AC + 3].ulColor = ulColor;
    DAT_008475A8[DAT_008475AC].xU = 1.0f;
    DAT_008475A8[DAT_008475AC + 1].xU = 0.0f;
    DAT_008475A8[DAT_008475AC + 2].xU = 0.0f;
    DAT_008475A8[DAT_008475AC + 3].xU = 1.0f;
    DAT_008475A8[DAT_008475AC].xV = 0.0f;
    DAT_008475A8[DAT_008475AC + 1].xV = 0.0f;
    DAT_008475A8[DAT_008475AC + 2].xV = 1.0f;
    DAT_008475A8[DAT_008475AC + 3].xV = 1.0f;
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

/* 0x00419980 */
void GLI_vDrawWorldQuadWithUVsOpt(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, MTH3D_tdstVector *p_stD, float xU0, float xV0, float xU1, float xV1, struct GLI_tdstMaterial_ *hMaterial)
{
    GLI_vEndWorldSprites();
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    FUN_00414520();
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    GLI_M_vTestSpriteVertices(12);
    DAT_008473A0.stWorld = DAT_005AE798;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    DAT_008475A8[DAT_008475AC].stPosition = *p_stA;
    DAT_008475A8[DAT_008475AC + 1].stPosition = *p_stB;
    DAT_008475A8[DAT_008475AC + 2].stPosition = *p_stC;
    DAT_008475A8[DAT_008475AC + 3].stPosition = *p_stD;
    DAT_008475A8[DAT_008475AC].ulColor = DAT_008475A8[DAT_008475AC + 1].ulColor = DAT_008475A8[DAT_008475AC + 2].ulColor = DAT_008475A8[DAT_008475AC + 3].ulColor = ((unsigned long)(long)((double)GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    DAT_008475A8[DAT_008475AC].xU = xU0;
    DAT_008475A8[DAT_008475AC + 1].xU = xU1;
    DAT_008475A8[DAT_008475AC + 2].xU = xU1;
    DAT_008475A8[DAT_008475AC + 3].xU = xU0;
    DAT_008475A8[DAT_008475AC].xV = xV0;
    DAT_008475A8[DAT_008475AC + 1].xV = xV0;
    DAT_008475A8[DAT_008475AC + 2].xV = xV1;
    DAT_008475A8[DAT_008475AC + 3].xV = xV1;
    GLI_M_vResetTextureTransform();
    GLI_M_vDrawSpriteQuad();
}

/* the vertices have depth 0 until FUN_0041C6B0 gives them another */
#define GLI_M_vTestScreenVertices(_lNb) \
    if (DAT_008475A4 + (_lNb) > 1000) \
    { \
        long lVertex; \
        for (lVertex = 0; lVertex < 1000; lVertex++) \
            DAT_008475A0[lVertex].xZ = 0.0f; \
        DAT_008475A4 = 0; \
    }
#define GLI_M_vDrawScreenQuad() \
    GLI_fn_vDrawScreen(&DAT_008475A0[DAT_008475A4], 4, 1); \
    DAT_008475A4 += 4
extern unsigned char GLI_g_bUnknown6152EC;               /* 0x006152EC */
extern unsigned char GLI_g_a3_ucUnknown80F4B0[3];        /* 0x0080F4B0 */

/* 0x00419D30 */
void FUN_00419D30(struct GLD_tdstViewportAttributes_ *p_stVpt, MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, MTH3D_tdstVector *p_stC, float xU0, float xV0, float xU1, float xV1, MTH3D_tdstVector *p_stD, MTH3D_tdstVector *p_stE, MTH3D_tdstVector *p_stF, float xU2, float xV2, float xU3, float xV3, struct GLI_tdstMaterial_ *hMaterial)
{
    GLI_vEndWorldSprites();
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    FUN_00414520();
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    GLI_M_vTestSpriteVertices(12);
    DAT_008473A0.stWorld = DAT_005AE798;
    GLI_BIG_GLOBALS->p_stObj = NULL;
    DAT_008475A8[DAT_008475AC].stPosition = *p_stA;
    DAT_008475A8[DAT_008475AC + 1].stPosition = *p_stB;
    DAT_008475A8[DAT_008475AC + 2].stPosition = *p_stC;
    DAT_008475A8[DAT_008475AC + 3].stPosition = *p_stD;
    DAT_008475A8[DAT_008475AC + 4].stPosition = *p_stE;
    DAT_008475A8[DAT_008475AC + 5].stPosition = *p_stF;
    DAT_008475A8[DAT_008475AC].ulColor = DAT_008475A8[DAT_008475AC + 1].ulColor = DAT_008475A8[DAT_008475AC + 2].ulColor = DAT_008475A8[DAT_008475AC + 3].ulColor = DAT_008475A8[DAT_008475AC + 4].ulColor = DAT_008475A8[DAT_008475AC + 5].ulColor = ((unsigned long)(long)((double)GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f) << 24) | 0xFFFFFF;
    DAT_008475A8[DAT_008475AC].xU = xU0;
    DAT_008475A8[DAT_008475AC + 1].xU = xU1;
    DAT_008475A8[DAT_008475AC + 2].xU = xU1;
    DAT_008475A8[DAT_008475AC + 3].xU = xU2;
    DAT_008475A8[DAT_008475AC + 4].xU = xU3;
    DAT_008475A8[DAT_008475AC + 5].xU = xU3;
    DAT_008475A8[DAT_008475AC].xV = xV0;
    DAT_008475A8[DAT_008475AC + 1].xV = xV0;
    DAT_008475A8[DAT_008475AC + 2].xV = xV1;
    DAT_008475A8[DAT_008475AC + 3].xV = xV2;
    DAT_008475A8[DAT_008475AC + 4].xV = xV2;
    DAT_008475A8[DAT_008475AC + 5].xV = xV3;
    GLI_M_vResetTextureTransform();
    GLI_fn_vDrawSprites(&DAT_008475A8[DAT_008475AC], 6, 0);
    DAT_008475AC += 6;
    DAT_00611244 += 6;
}

/* 0x0041A1B0 */
void GLI_vDraw2DSprite(struct GLD_tdstViewportAttributes_ *p_stVpt, float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial)
{
    long lFogIsOn;

    GLI_BIG_GLOBALS->p_stObj = NULL;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    FUN_00414520();
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    GLI_M_vTestScreenVertices(4);
    DAT_008475A0[DAT_008475A4 + 1].xX = DAT_008475A0[DAT_008475A4 + 2].xX = xRight;
    DAT_008475A0[DAT_008475A4].xX = DAT_008475A0[DAT_008475A4 + 3].xX = xLeft;
    DAT_008475A0[DAT_008475A4].xY = DAT_008475A0[DAT_008475A4 + 1].xY = xTop;
    DAT_008475A0[DAT_008475A4 + 2].xY = DAT_008475A0[DAT_008475A4 + 3].xY = xBottom;
    DAT_008475A0[DAT_008475A4].ulColor = DAT_008475A0[DAT_008475A4 + 1].ulColor = DAT_008475A0[DAT_008475A4 + 2].ulColor = DAT_008475A0[DAT_008475A4 + 3].ulColor = GLI_M_ulColorOfBytes(0xFF, (double)hMaterial->stAmbient.xR * 255.0f, (double)hMaterial->stAmbient.xG * 255.0f, (double)hMaterial->stAmbient.xB * 255.0f);
    DAT_008475A0[DAT_008475A4].xU = 0.0f;
    DAT_008475A0[DAT_008475A4 + 1].xU = 1.0f;
    DAT_008475A0[DAT_008475A4 + 2].xU = 1.0f;
    DAT_008475A0[DAT_008475A4 + 3].xU = 0.0f;
    DAT_008475A0[DAT_008475A4].xV = 1.0f;
    DAT_008475A0[DAT_008475A4 + 1].xV = 1.0f;
    DAT_008475A0[DAT_008475A4 + 2].xV = 0.0f;
    DAT_008475A0[DAT_008475A4 + 3].xV = 0.0f;
    GLI_M_vResetTextureTransform();
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

/* 0x0041C6B0 */
void FUN_0041C6B0(float (*d_a4_xCorner)[4], float (*d_a2_xUV)[2])
{
    GLI_M_vTestScreenVertices(4);
    GLI_BIG_GLOBALS->p_stObj = NULL;
    DAT_008475A0[DAT_008475A4].ulColor = DAT_008475A0[DAT_008475A4 + 1].ulColor = DAT_008475A0[DAT_008475A4 + 2].ulColor = DAT_008475A0[DAT_008475A4 + 3].ulColor = 0xFFFFFFFF;
    DAT_008475A0[DAT_008475A4].xX = d_a4_xCorner[0][0];
    DAT_008475A0[DAT_008475A4].xY = d_a4_xCorner[0][1];
    DAT_008475A0[DAT_008475A4 + 1].xX = d_a4_xCorner[1][0];
    DAT_008475A0[DAT_008475A4 + 1].xY = d_a4_xCorner[1][1];
    DAT_008475A0[DAT_008475A4 + 2].xX = d_a4_xCorner[2][0];
    DAT_008475A0[DAT_008475A4 + 2].xY = d_a4_xCorner[2][1];
    DAT_008475A0[DAT_008475A4 + 3].xX = d_a4_xCorner[3][0];
    DAT_008475A0[DAT_008475A4 + 3].xY = d_a4_xCorner[3][1];
    DAT_008475A0[DAT_008475A4].xZ = DAT_008475A0[DAT_008475A4 + 1].xZ = DAT_008475A0[DAT_008475A4 + 2].xZ = DAT_008475A0[DAT_008475A4 + 3].xZ = 1.0f;
    DAT_008475A0[DAT_008475A4 + 2].xU = d_a2_xUV[0][0];
    DAT_008475A0[DAT_008475A4 + 2].xV = d_a2_xUV[0][1];
    DAT_008475A0[DAT_008475A4 + 3].xU = d_a2_xUV[1][0];
    DAT_008475A0[DAT_008475A4 + 3].xV = d_a2_xUV[1][1];
    DAT_008475A0[DAT_008475A4].xU = d_a2_xUV[2][0];
    DAT_008475A0[DAT_008475A4].xV = d_a2_xUV[2][1];
    DAT_008475A0[DAT_008475A4 + 1].xU = d_a2_xUV[3][0];
    DAT_008475A0[DAT_008475A4 + 1].xV = d_a2_xUV[3][1];
    DAT_008473A0.lZWriteEnable = 0;
    GLI_M_vDrawScreenQuad();
    DAT_008473A0.lZWriteEnable = 1;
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
    FUN_00414520();
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    GLI_M_vTestScreenVertices(4);
    DAT_008475A0[DAT_008475A4 + 1].xX = DAT_008475A0[DAT_008475A4 + 2].xX = xRight;
    DAT_008475A0[DAT_008475A4].xX = DAT_008475A0[DAT_008475A4 + 3].xX = xLeft;
    DAT_008475A0[DAT_008475A4].xY = DAT_008475A0[DAT_008475A4 + 1].xY = xTop;
    DAT_008475A0[DAT_008475A4 + 2].xY = DAT_008475A0[DAT_008475A4 + 3].xY = xBottom;
    DAT_008475A0[DAT_008475A4].ulColor = DAT_008475A0[DAT_008475A4 + 1].ulColor = DAT_008475A0[DAT_008475A4 + 2].ulColor = DAT_008475A0[DAT_008475A4 + 3].ulColor = GLI_M_ulColorOfBytes(0xFF, (double)hMaterial->stAmbient.xR * 255.0f, (double)hMaterial->stAmbient.xG * 255.0f, (double)hMaterial->stAmbient.xB * 255.0f);
    DAT_008475A0[DAT_008475A4].xU = DAT_008475A0[DAT_008475A4 + 3].xU = xU1;
    DAT_008475A0[DAT_008475A4 + 1].xU = DAT_008475A0[DAT_008475A4 + 2].xU = xU0;
    DAT_008475A0[DAT_008475A4].xV = DAT_008475A0[DAT_008475A4 + 1].xV = xV1;
    DAT_008475A0[DAT_008475A4 + 2].xV = DAT_008475A0[DAT_008475A4 + 3].xV = xV0;
    GLI_M_vResetTextureTransform();
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

/* 0x0041C280 */
void FUN_0041C280(float xLeft, float xRight, float xTop, float xBottom, struct GLI_tdstMaterial_ *hMaterial, unsigned long ulColor)
{
    long lFogIsOn;

    GLI_M_vTestScreenVertices(4);
    DAT_008475A0[DAT_008475A4].ulColor = DAT_008475A0[DAT_008475A4 + 1].ulColor = DAT_008475A0[DAT_008475A4 + 2].ulColor = DAT_008475A0[DAT_008475A4 + 3].ulColor = ulColor;
    DAT_008475A0[DAT_008475A4].xX = DAT_008475A0[DAT_008475A4 + 3].xX = (double)(long)xLeft;
    DAT_008475A0[DAT_008475A4].xY = DAT_008475A0[DAT_008475A4 + 1].xY = (double)(long)xTop;
    DAT_008475A0[DAT_008475A4 + 1].xX = DAT_008475A0[DAT_008475A4 + 2].xX = (double)(long)xRight;
    DAT_008475A0[DAT_008475A4 + 2].xY = DAT_008475A0[DAT_008475A4 + 3].xY = (double)(long)xBottom;
    DAT_008475A0[DAT_008475A4].xU = 1.0f;
    DAT_008475A0[DAT_008475A4 + 1].xU = 0.0f;
    DAT_008475A0[DAT_008475A4 + 2].xU = 0.0f;
    DAT_008475A0[DAT_008475A4 + 3].xU = 1.0f;
    DAT_008475A0[DAT_008475A4].xV = 0.0f;
    DAT_008475A0[DAT_008475A4 + 1].xV = 0.0f;
    DAT_008475A0[DAT_008475A4 + 2].xV = 1.0f;
    DAT_008475A0[DAT_008475A4 + 3].xV = 1.0f;
    GLI_BIG_GLOBALS->hCurrentMaterial = hMaterial;
    GLI_BIG_GLOBALS->lCurrentDrawMask = GLI_BIG_GLOBALS->lDrawModeMask = GLI_BIG_GLOBALS->hCurrentMaterial->ulMaterialType = 0xFFFFFBFF;
    FUN_00414520();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    FUN_0041E8E0();
    DAT_008473A0.lZWriteEnable = 0;
    DAT_008473A0.lZFunc = GLI_C_lDepthAlways;
    DAT_008473A0.lZTest = 0;
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    DAT_008473A0.lZWriteEnable = 1;
    DAT_008473A0.lZFunc = GLI_C_lDepthLessEqual;
    DAT_008473A0.lZTest = 1;
    if (lFogIsOn == 1)
        GLI_vFogOn();
}

extern unsigned char GLI_g_bUnknown6152EC;               /* 0x006152EC */
extern unsigned char GLI_g_a3_ucUnknown80F4B0[3];        /* 0x0080F4B0 */

extern MTH3D_tdstVector DAT_00845210, DAT_00845200;

/* 0x0041AA40 */
void FUN_0041AA40(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB, struct GLI_tdstMaterial_ *hMaterial, float xSize, struct GLD_tdstViewportAttributes_ *p_stVpt, float xAnimTime, long bFading, float xAlphaA, float xAlphaB)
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
    FUN_004276E0(&stInverse, &stDelta, xSize, xLength);
    stAxisX = DAT_00845210;
    stAxisZ = DAT_00845200;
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
    FUN_00414520();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00415B20();
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    DAT_008473A0.stWorld = DAT_005AE798;
    if (bFading)
    {
        DAT_008475A8[DAT_008475AC].stPosition.xX = (double)stCentre.xX - stAxisX.xX - stAxisZ.xX;
        DAT_008475A8[DAT_008475AC].stPosition.xY = (double)stCentre.xY - stAxisX.xY - stAxisZ.xY;
        DAT_008475A8[DAT_008475AC].stPosition.xZ = (double)stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        DAT_008475A8[DAT_008475AC].xU = 0.0f;
        DAT_008475A8[DAT_008475AC].xV = 0.0f;
        DAT_008475A8[DAT_008475AC].ulColor = 0x00FFFFFF;
        DAT_008475A8[DAT_008475AC + 1].stPosition.xX = (double)stCentre.xX + stAxisX.xX - stAxisZ.xX;
        DAT_008475A8[DAT_008475AC + 1].stPosition.xY = (double)stCentre.xY + stAxisX.xY - stAxisZ.xY;
        DAT_008475A8[DAT_008475AC + 1].stPosition.xZ = (double)stCentre.xZ + stAxisX.xZ - stAxisZ.xZ;
        DAT_008475A8[DAT_008475AC + 1].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 1].xV = 0.0f;
        DAT_008475A8[DAT_008475AC + 1].ulColor = 0x00FFFFFF;
        DAT_008475A8[DAT_008475AC + 2].stPosition.xX = stCentre.xX + stAxisX.xX;
        DAT_008475A8[DAT_008475AC + 2].stPosition.xY = stCentre.xY + stAxisX.xY;
        DAT_008475A8[DAT_008475AC + 2].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        DAT_008475A8[DAT_008475AC + 2].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 2].xV = 0.5f;
        DAT_008475A8[DAT_008475AC + 2].ulColor = 0xFFFFFFFF;
        DAT_008475A8[DAT_008475AC + 3].stPosition.xX = (double)stCentre.xX - stAxisX.xX - stAxisZ.xX;
        DAT_008475A8[DAT_008475AC + 3].stPosition.xY = (double)stCentre.xY - stAxisX.xY - stAxisZ.xY;
        DAT_008475A8[DAT_008475AC + 3].stPosition.xZ = (double)stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        DAT_008475A8[DAT_008475AC + 3].xU = 0.0f;
        DAT_008475A8[DAT_008475AC + 3].xV = 0.0f;
        DAT_008475A8[DAT_008475AC + 3].ulColor = 0x00FFFFFF;
        DAT_008475A8[DAT_008475AC + 4].stPosition.xX = stCentre.xX + stAxisX.xX;
        DAT_008475A8[DAT_008475AC + 4].stPosition.xY = stCentre.xY + stAxisX.xY;
        DAT_008475A8[DAT_008475AC + 4].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        DAT_008475A8[DAT_008475AC + 4].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 4].xV = 0.5f;
        DAT_008475A8[DAT_008475AC + 4].ulColor = 0xFFFFFFFF;
        DAT_008475A8[DAT_008475AC + 5].stPosition.xX = stCentre.xX - stAxisX.xX;
        DAT_008475A8[DAT_008475AC + 5].stPosition.xY = stCentre.xY - stAxisX.xY;
        DAT_008475A8[DAT_008475AC + 5].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        DAT_008475A8[DAT_008475AC + 5].xU = 0.0f;
        DAT_008475A8[DAT_008475AC + 5].xV = 0.5f;
        DAT_008475A8[DAT_008475AC + 5].ulColor = 0xFFFFFFFF;
        DAT_008475A8[DAT_008475AC + 6].stPosition.xX = stCentre.xX - stAxisX.xX;
        DAT_008475A8[DAT_008475AC + 6].stPosition.xY = stCentre.xY - stAxisX.xY;
        DAT_008475A8[DAT_008475AC + 6].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        DAT_008475A8[DAT_008475AC + 6].xU = 0.0f;
        DAT_008475A8[DAT_008475AC + 6].xV = 0.5f;
        DAT_008475A8[DAT_008475AC + 6].ulColor = 0xFFFFFFFF;
        DAT_008475A8[DAT_008475AC + 7].stPosition.xX = stCentre.xX + stAxisX.xX;
        DAT_008475A8[DAT_008475AC + 7].stPosition.xY = stCentre.xY + stAxisX.xY;
        DAT_008475A8[DAT_008475AC + 7].stPosition.xZ = stCentre.xZ + stAxisX.xZ;
        DAT_008475A8[DAT_008475AC + 7].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 7].xV = 0.5f;
        DAT_008475A8[DAT_008475AC + 7].ulColor = 0xFFFFFFFF;
        DAT_008475A8[DAT_008475AC + 8].stPosition.xX = (double)stAxisZ.xX + stAxisX.xX + stCentre.xX;
        DAT_008475A8[DAT_008475AC + 8].stPosition.xY = (double)stAxisZ.xY + stAxisX.xY + stCentre.xY;
        DAT_008475A8[DAT_008475AC + 8].stPosition.xZ = (double)stAxisZ.xZ + stAxisX.xZ + stCentre.xZ;
        DAT_008475A8[DAT_008475AC + 8].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 8].xV = 1.0f;
        DAT_008475A8[DAT_008475AC + 8].ulColor = 0x00FFFFFF;
        DAT_008475A8[DAT_008475AC + 9].stPosition.xX = stCentre.xX - stAxisX.xX;
        DAT_008475A8[DAT_008475AC + 9].stPosition.xY = stCentre.xY - stAxisX.xY;
        DAT_008475A8[DAT_008475AC + 9].stPosition.xZ = stCentre.xZ - stAxisX.xZ;
        DAT_008475A8[DAT_008475AC + 9].xU = 0.0f;
        DAT_008475A8[DAT_008475AC + 9].xV = 0.5f;
        DAT_008475A8[DAT_008475AC + 9].ulColor = 0xFFFFFFFF;
        DAT_008475A8[DAT_008475AC + 10].stPosition.xX = (double)stAxisZ.xX + stAxisX.xX + stCentre.xX;
        DAT_008475A8[DAT_008475AC + 10].stPosition.xY = (double)stAxisZ.xY + stAxisX.xY + stCentre.xY;
        DAT_008475A8[DAT_008475AC + 10].stPosition.xZ = (double)stAxisZ.xZ + stAxisX.xZ + stCentre.xZ;
        DAT_008475A8[DAT_008475AC + 10].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 10].xV = 1.0f;
        DAT_008475A8[DAT_008475AC + 10].ulColor = 0x00FFFFFF;
        DAT_008475A8[DAT_008475AC + 11].stPosition.xX = (double)stCentre.xX - stAxisX.xX + stAxisZ.xX;
        DAT_008475A8[DAT_008475AC + 11].stPosition.xY = (float)(stCentre.xY - stAxisX.xY) + stAxisZ.xY;
        DAT_008475A8[DAT_008475AC + 11].stPosition.xZ = (float)(stCentre.xZ - stAxisX.xZ) + stAxisZ.xZ;
        DAT_008475A8[DAT_008475AC + 11].xU = 0.0f;
        DAT_008475A8[DAT_008475AC + 11].xV = 1.0f;
        DAT_008475A8[DAT_008475AC + 11].ulColor = 0x00FFFFFF;
        GLI_fn_vDrawSprites(&DAT_008475A8[DAT_008475AC], 12, 0);
        DAT_008475AC += 12;
        DAT_00611244 += 12;
    }
    else
    {
        xAlphaA *= (float)(1.0f / 255.0f);
        xAlphaB *= (float)(1.0f / 255.0f);
        DAT_008475A8[DAT_008475AC].stPosition.xX = (double)stCentre.xX - stAxisX.xX - stAxisZ.xX;
        DAT_008475A8[DAT_008475AC].stPosition.xY = (double)stCentre.xY - stAxisX.xY - stAxisZ.xY;
        DAT_008475A8[DAT_008475AC].stPosition.xZ = (double)stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        DAT_008475A8[DAT_008475AC].xU = 0.0f;
        DAT_008475A8[DAT_008475AC].xV = 0.0f;
        DAT_008475A8[DAT_008475AC].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaA * 255.0f), 255, 255, 255);
        DAT_008475A8[DAT_008475AC + 1].stPosition.xX = (double)stCentre.xX + stAxisX.xX - stAxisZ.xX;
        DAT_008475A8[DAT_008475AC + 1].stPosition.xY = (double)stCentre.xY + stAxisX.xY - stAxisZ.xY;
        DAT_008475A8[DAT_008475AC + 1].stPosition.xZ = (double)stCentre.xZ + stAxisX.xZ - stAxisZ.xZ;
        DAT_008475A8[DAT_008475AC + 1].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 1].xV = 0.0f;
        DAT_008475A8[DAT_008475AC + 1].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaA * 255.0f), 255, 255, 255);
        DAT_008475A8[DAT_008475AC + 2].stPosition.xX = (double)stAxisZ.xX + stAxisX.xX + stCentre.xX;
        DAT_008475A8[DAT_008475AC + 2].stPosition.xY = (double)stAxisZ.xY + stAxisX.xY + stCentre.xY;
        DAT_008475A8[DAT_008475AC + 2].stPosition.xZ = (double)stAxisZ.xZ + stAxisX.xZ + stCentre.xZ;
        DAT_008475A8[DAT_008475AC + 2].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 2].xV = 1.0f;
        DAT_008475A8[DAT_008475AC + 2].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaB * 255.0f), 255, 255, 255);
        DAT_008475A8[DAT_008475AC + 3].stPosition.xX = (double)stCentre.xX - stAxisX.xX - stAxisZ.xX;
        DAT_008475A8[DAT_008475AC + 3].stPosition.xY = (double)stCentre.xY - stAxisX.xY - stAxisZ.xY;
        DAT_008475A8[DAT_008475AC + 3].stPosition.xZ = (double)stCentre.xZ - stAxisX.xZ - stAxisZ.xZ;
        DAT_008475A8[DAT_008475AC + 3].xU = 0.0f;
        DAT_008475A8[DAT_008475AC + 3].xV = 0.0f;
        DAT_008475A8[DAT_008475AC + 3].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaA * 255.0f), 255, 255, 255);
        DAT_008475A8[DAT_008475AC + 4].stPosition.xX = (double)stAxisZ.xX + stAxisX.xX + stCentre.xX;
        DAT_008475A8[DAT_008475AC + 4].stPosition.xY = (double)stAxisZ.xY + stAxisX.xY + stCentre.xY;
        DAT_008475A8[DAT_008475AC + 4].stPosition.xZ = (double)stAxisZ.xZ + stAxisX.xZ + stCentre.xZ;
        DAT_008475A8[DAT_008475AC + 4].xU = 1.0f;
        DAT_008475A8[DAT_008475AC + 4].xV = 1.0f;
        DAT_008475A8[DAT_008475AC + 4].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaB * 255.0f), 255, 255, 255);
        DAT_008475A8[DAT_008475AC + 5].stPosition.xX = (double)stCentre.xX - stAxisX.xX + stAxisZ.xX;
        DAT_008475A8[DAT_008475AC + 5].stPosition.xY = (float)(stCentre.xY - stAxisX.xY) + stAxisZ.xY;
        DAT_008475A8[DAT_008475AC + 5].stPosition.xZ = (float)(stCentre.xZ - stAxisX.xZ) + stAxisZ.xZ;
        DAT_008475A8[DAT_008475AC + 5].xU = 0.0f;
        DAT_008475A8[DAT_008475AC + 5].xV = 1.0f;
        DAT_008475A8[DAT_008475AC + 5].ulColor = GLI_M_ulColorOfBytes((unsigned char)(long)((double)xAlphaB * 255.0f), 255, 255, 255);
        GLI_fn_vDrawSprites(&DAT_008475A8[DAT_008475AC], 6, 0);
        DAT_008475AC += 6;
        DAT_00611244 += 6;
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
    FUN_00414520();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_M_vTestScreenVertices(4);
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    if (GLI_g_bUnknown6152EC)
    {
        unsigned long ulAlpha = (GLI_BIG_GLOBALS->ulColorInitForSprite & 0xFF000000);
        unsigned long ulColor = (((GLI_g_a3_ucUnknown80F4B0[0] << 8) | GLI_g_a3_ucUnknown80F4B0[1]) << 8) | GLI_g_a3_ucUnknown80F4B0[2] | ulAlpha;

        DAT_008475A0[DAT_008475A4].ulColor = DAT_008475A0[DAT_008475A4 + 1].ulColor = ulAlpha | 0xFFFFFF;
        DAT_008475A0[DAT_008475A4 + 2].ulColor = DAT_008475A0[DAT_008475A4 + 3].ulColor = ulColor;
    }
    else
        DAT_008475A0[DAT_008475A4].ulColor = DAT_008475A0[DAT_008475A4 + 1].ulColor = DAT_008475A0[DAT_008475A4 + 2].ulColor = DAT_008475A0[DAT_008475A4 + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
    DAT_008475A0[DAT_008475A4 + 1].xX = DAT_008475A0[DAT_008475A4 + 2].xX = xRight;
    DAT_008475A0[DAT_008475A4].xX = DAT_008475A0[DAT_008475A4 + 3].xX = xLeft;
    DAT_008475A0[DAT_008475A4].xY = DAT_008475A0[DAT_008475A4 + 1].xY = xTop;
    DAT_008475A0[DAT_008475A4 + 2].xY = DAT_008475A0[DAT_008475A4 + 3].xY = xBottom;
    DAT_008475A0[DAT_008475A4].xU = 0.0f;
    DAT_008475A0[DAT_008475A4 + 1].xU = 1.0f;
    DAT_008475A0[DAT_008475A4 + 2].xU = 1.0f;
    DAT_008475A0[DAT_008475A4 + 3].xU = 0.0f;
    DAT_008475A0[DAT_008475A4].xV = 1.0f;
    DAT_008475A0[DAT_008475A4 + 1].xV = 1.0f;
    DAT_008475A0[DAT_008475A4 + 2].xV = 0.0f;
    DAT_008475A0[DAT_008475A4 + 3].xV = 0.0f;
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
    FUN_00414520();
    GLI_BIG_GLOBALS->p_stObj = NULL;
    FUN_00415B20();
    GLI_BIG_GLOBALS->xTextureDontAcceptFog = 1;
    GLI_M_vTestScreenVertices(4);
    if (GLI_BIG_GLOBALS->lClippingModeMask & 0x8000)
    {
        FUN_0041E880();
        FUN_0041E8E0();
    }
    if (GLI_g_bUnknown6152EC)
    {
        unsigned long ulAlpha = (GLI_BIG_GLOBALS->ulColorInitForSprite & 0xFF000000);
        unsigned long ulColor = (((GLI_g_a3_ucUnknown80F4B0[0] << 8) | GLI_g_a3_ucUnknown80F4B0[1]) << 8) | GLI_g_a3_ucUnknown80F4B0[2] | ulAlpha;

        DAT_008475A0[DAT_008475A4].ulColor = DAT_008475A0[DAT_008475A4 + 1].ulColor = ulAlpha | 0xFFFFFF;
        DAT_008475A0[DAT_008475A4 + 2].ulColor = DAT_008475A0[DAT_008475A4 + 3].ulColor = ulColor;
    }
    else
        DAT_008475A0[DAT_008475A4].ulColor = DAT_008475A0[DAT_008475A4 + 1].ulColor = DAT_008475A0[DAT_008475A4 + 2].ulColor = DAT_008475A0[DAT_008475A4 + 3].ulColor = GLI_BIG_GLOBALS->ulColorInitForSprite;
    DAT_008475A0[DAT_008475A4 + 1].xX = DAT_008475A0[DAT_008475A4 + 2].xX = xRight;
    DAT_008475A0[DAT_008475A4].xX = DAT_008475A0[DAT_008475A4 + 3].xX = xLeft;
    DAT_008475A0[DAT_008475A4].xY = DAT_008475A0[DAT_008475A4 + 1].xY = xTop;
    DAT_008475A0[DAT_008475A4 + 2].xY = DAT_008475A0[DAT_008475A4 + 3].xY = xBottom;
    DAT_008475A0[DAT_008475A4].xU = xU0;
    DAT_008475A0[DAT_008475A4 + 1].xU = xU1;
    DAT_008475A0[DAT_008475A4 + 2].xU = xU1;
    DAT_008475A0[DAT_008475A4 + 3].xU = xU0;
    DAT_008475A0[DAT_008475A4].xV = 1.0f - xV0;
    DAT_008475A0[DAT_008475A4 + 1].xV = 1.0f - xV0;
    DAT_008475A0[DAT_008475A4 + 2].xV = 1.0f - xV1;
    DAT_008475A0[DAT_008475A4 + 3].xV = 1.0f - xV1;
    lFogIsOn = GLI_BIG_GLOBALS->xFogIsOn;
    GLI_vFogOff();
    GLI_M_vDrawScreenQuad();
    if (lFogIsOn == 1)
        GLI_vFogOn();
}


unsigned char DAT_00611266 = 0;           /* 0x00611266 */
GLI_tdstDrawMatrix DAT_005AE820 =          /* 0x005AE820 */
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
        DAT_00847440[_lStage].lAddressU = DAT_008473D0->ulTextureProperties & 1 ? GLI_C_lAddressWrap : GLI_C_lAddressClamp, \
        DAT_00847440[_lStage].lAddressV = DAT_008473D0->ulTextureProperties & 2 ? GLI_C_lAddressWrap : GLI_C_lAddressClamp \
    )

static __inline void GLI_vSetTextureTransform(long _lStage, GLI_tdstMultiMaterial *p_stMulti)
{
    if (p_stMulti->c_UVSource < 4)
        DAT_00847440[_lStage].lCoordinate = p_stMulti->c_UVSource;
    else if (p_stMulti->c_UVSource == 4)
        DAT_00847440[_lStage].lCoordinate = GLI_C_lCameraNormal;
    if (p_stMulti->c_UVSource == 4)
    {
        DAT_005AE820.a4_a4_f[0][0] = 0.5f;
        DAT_005AE820.a4_a4_f[1][0] = 0.0f;
        DAT_005AE820.a4_a4_f[0][1] = 0.0f;
        DAT_005AE820.a4_a4_f[1][1] = -0.5f;
        DAT_005AE820.a4_a4_f[2][0] = 0.0f;
        DAT_005AE820.a4_a4_f[2][1] = 0.0f;
        DAT_005AE820.a4_a4_f[3][0] = 0.5f;
        DAT_005AE820.a4_a4_f[3][1] = 0.5f;
        DAT_00847440[_lStage].lTransform = 1;
        DAT_00847440[_lStage].stMatrix = DAT_005AE820;
    }
    else
    {
        DAT_005AE820.a4_a4_f[0][0] = p_stMulti->a2_fDynamicRot[0] * p_stMulti->fScaleU;
        DAT_005AE820.a4_a4_f[1][0] = p_stMulti->a2_fDynamicRot[1] * p_stMulti->fScaleU;
        DAT_005AE820.a4_a4_f[0][1] = -(MTH_M_xMul(p_stMulti->a2_fDynamicRot[1], p_stMulti->fScaleV));
        DAT_005AE820.a4_a4_f[1][1] = MTH_M_xMul(p_stMulti->a2_fDynamicRot[0], p_stMulti->fScaleV);
        DAT_005AE820.a4_a4_f[2][0] = p_stMulti->a2_fDynamicTrans[0];
        DAT_005AE820.a4_a4_f[2][1] = p_stMulti->a2_fDynamicTrans[1];
        DAT_00847440[_lStage].lTransform = 1;
        DAT_00847440[_lStage].stMatrix = DAT_005AE820;
    }
}

static __inline void GLI_vSetTextureMatrix(long _lStage)
{
    DAT_00847440[_lStage].p_stTexture = (SDL_GPUTexture *)DAT_008473D0->pst_Texture->p_stSpecParam;
    GLI_vSetTextureTransform(_lStage, DAT_008473D0);
}

/* 0x0041D400 */
void FUN_0041D400(void)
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
        DAT_008473A0.lNormalizeNormals = 1;
        break;
    default:
        DAT_008473A0.lNormalizeNormals = 0;
        break;
    }
    DAT_008473D0 = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_BIG_GLOBALS->pvUnknown_5A590 = NULL;
    if (DAT_008473D0->pst_Texture && DAT_008473D0->pst_Texture->ucIsLoaded)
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
        if (bAlpha && !(DAT_008473D0->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if ((p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && ((void **)p_stGlobals->p_stObj->d_dfVertexTransparency)[DAT_008473D0->ulSetMaterialFunction]
            && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles && !((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wUnknown_5A6D0])->ucUnknown31))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(DAT_008473D0->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    FUN_00414680();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            FUN_0041D0D0(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            DAT_008473A0.lFog = 1;
        }
    }
    else
    {
        DAT_008473A0.lFog = 0;
    }
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                DAT_008473A0.lCullMode = GLI_C_lCullCCW;
            }
            else
            {
                DAT_008473A0.lCullMode = GLI_C_lCullCW;
            }
        }
        else
        {
            DAT_008473A0.lCullMode = GLI_C_lCullNone;
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                DAT_008473A0.lCullMode = GLI_C_lCullCW;
            }
            else
            {
                DAT_008473A0.lCullMode = GLI_C_lCullCCW;
            }
        }
        else
        {
            DAT_008473A0.lCullMode = GLI_C_lCullNone;
        }
    }
    if (bAlpha)
    {
        switch (DAT_008473D0->c_Operator)
        {
        case 2:
            DAT_008473A0.lZWriteEnable = 1;
            if (DAT_008473D0->c_ColorOperator == 2)
            {
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
                DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            }
            else
            {
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
                DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            }
            break;
        case 0:
            DAT_008473A0.lZWriteEnable = 1;
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
            DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            break;
        case 5:
            DAT_008473A0.lZWriteEnable = 1;
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
            DAT_008473A0.lDstBlend = GLI_C_lBlendSrcColor;
            break;
        case 1:
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
            DAT_008473A0.lDstBlend = GLI_C_lBlendOne;
            DAT_008473A0.lFog = 0;
            break;
        case 8:
            DAT_008473A0.lZWriteEnable = 1;
            if (DAT_008473D0->c_ColorOperator == 2)
            {
                DAT_008473A0.lAlphaTest = 1;
                DAT_008473A0.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
                DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            }
            else
            {
                DAT_008473A0.lAlphaTest = 1;
                DAT_008473A0.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
                DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            }
            DAT_008473A0.lCullMode = GLI_C_lCullNone;
            break;
        case 255:
            break;
        default:
            DAT_008473A0.lZWriteEnable = 1;
            break;
        }
        if (GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && !((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wUnknown_5A6D0])->ucUnknown31 && ((float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency)[DAT_008473D0->ulSetMaterialFunction])
        {
            DAT_008473A0.lZWriteEnable = 0;
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
            DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
        }
        GLI_M_vSetTextureAddress(0);
        DAT_00847440[0].p_stTexture = (SDL_GPUTexture *)DAT_008473D0->pst_Texture->p_stSpecParam;
        GLI_vSetTextureTransform(0, DAT_008473D0);
    }
    else
    {
        DAT_008473A0.lAlphaTest = 0;
        DAT_008473A0.lAlphaBlend = 0;
        GLI_M_vSetTextureStage(0, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
        DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
        DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                DAT_008473A0.lFog = 1;
            }
        }
        else
        {
            DAT_008473A0.lFog = 0;
        }
        DAT_00847440[0].p_stTexture = NULL;
    }
}

/* 0x0041E880 */
void FUN_0041E880(void)
{
    if (GLI_BIG_GLOBALS->lCurrentDrawMask & 0x8000000)
    {
        DAT_008473A0.lZWriteEnable = 0;
    }
    else
    {
        DAT_008473A0.lZWriteEnable = 1;
    }
}

/* 0x0041E8E0 */
void FUN_0041E8E0(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    unsigned char ucAdditive = 0;

    DAT_008473D0 = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    GLI_M_vSetTextureStage(1, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_BIG_GLOBALS->pvUnknown_5A590 = NULL;
    FUN_00414680();
    DAT_008473A0.lCullMode = GLI_C_lCullNone;
    if (DAT_008473D0->c_Operator != 0xFF)
    {
        if (DAT_008473D0->pst_Texture && DAT_008473D0->pst_Texture->ucIsLoaded)
        {
            switch (DAT_008473D0->c_Operator)
            {
            case 3:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        DAT_008473A0.lFog = 1;
                    }
                }
                else
                {
                    DAT_008473A0.lFog = 0;
                }
                if (DAT_008473D0->c_ColorOperator == 2)
                {
                    DAT_008473A0.lAlphaTest = 0;
                    DAT_008473A0.lAlphaBlend = 1;
                    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                    DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
                    DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                }
                else
                {
                    DAT_008473A0.lAlphaTest = 0;
                    DAT_008473A0.lAlphaBlend = 1;
                    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                    DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
                    DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                }
                break;
            default:
                if (p_stGlobals->xFogIsOn)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                        DAT_008473A0.lFog = 1;
                    }
                }
                else
                {
                    DAT_008473A0.lFog = 0;
                }
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
                DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                break;
            case 1:
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
                DAT_008473A0.lDstBlend = GLI_C_lBlendOne;
                if (p_stGlobals->p_stLastComputedFog != p_stGlobals->p_stActiveFog || p_stGlobals->p_stActiveFog)
                {
                    if (p_stGlobals->p_stActiveFog)
                    {
                        FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                        p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    }
                }
                DAT_008473A0.lFog = 0;
                break;
            case 0:
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
                DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
                ucAdditive = 1;
                break;
            case 5:
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
                DAT_008473A0.lDstBlend = GLI_C_lBlendSrcColor;
                ucAdditive = 1;
                break;
            case 255:
                break;
            }
            GLI_M_vSetTextureAddress(0);
            GLI_vSetTextureMatrix(0);
            if (ucAdditive && GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && ((float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency)[DAT_008473D0->ulSetMaterialFunction])
            {
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
                DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
            }
        }
        else
        {
            if (p_stGlobals->xFogIsOn)
            {
                if (p_stGlobals->p_stActiveFog)
                {
                    FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                    p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                    DAT_008473A0.lFog = 1;
                }
            }
            else
            {
                DAT_008473A0.lFog = 0;
            }
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
            DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
        }
    }
}

/* 0x0041F900 */
void FUN_0041F900(void)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;

    DAT_008473D0 = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    DAT_008473A0.lCullMode = GLI_C_lCullNone;
    if (DAT_008473D0->pst_Texture)
    {
        GLI_M_vSetTextureAddress(0);
        if (p_stGlobals->xFogIsOn)
        {
            if (p_stGlobals->p_stActiveFog)
            {
                FUN_0041D0D0(p_stGlobals->p_stActiveFog);
                p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
                DAT_008473A0.lFog = 1;
            }
        }
        else
        {
            DAT_008473A0.lFog = 0;
        }
        FUN_00414680();
        switch (DAT_008473D0->c_Operator)
        {
        case 2:
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 0;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
            DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            DAT_008473A0.lZWriteEnable = 1;
            break;
        case 3:
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
            DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
            DAT_008473A0.lZWriteEnable = 0;
            break;
        case 1:
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
            DAT_008473A0.lDstBlend = GLI_C_lBlendOne;
            DAT_008473A0.lZWriteEnable = 0;
            DAT_008473A0.lFog = 0;
            break;
        case 0:
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
            DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            break;
        case 5:
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
            DAT_008473A0.lDstBlend = GLI_C_lBlendSrcColor;
            break;
        case 8:
            DAT_008473A0.lAlphaTest = 1;
            DAT_008473A0.lAlphaBlend = 0;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
            DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            DAT_008473A0.lZWriteEnable = 1;
            break;
        }
        GLI_vSetTextureTransform(0, DAT_008473D0);
        DAT_00847440[0].p_stTexture = (SDL_GPUTexture *)DAT_008473D0->pst_Texture->p_stSpecParam;
    }
    else
    {
        DAT_008473A0.lZWriteEnable = 1;
        DAT_008473A0.lAlphaTest = 0;
        DAT_008473A0.lAlphaBlend = 1;
        GLI_M_vSetTextureStage(0, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
        DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
        DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
        DAT_00847440[0].p_stTexture = NULL;
    }
}

#define GLI_C_lMaxObjectsInList 512
unsigned char DAT_00879BF4;
ACP_tdxHandleOfObject DAT_0087AC00[GLI_C_lMaxObjectsInList];
void *DAT_0087A400[GLI_C_lMaxObjectsInList];
void *DAT_00879C00[GLI_C_lMaxObjectsInList];
#include "SPO.h"
#include "HIE/HieSpObj.h"
extern HIE_tdstSuperObject *SECT_hFatherSector;
extern void **GLI_g_d_vUnknown61529C;                     /* 0x0061529C */
extern unsigned long GLI_g_ulNbUnknown6152A0;              /* 0x006152A0 */
extern void **GLI_g_d_vUnknown6152A4;                     /* 0x006152A4 */
extern void FUN_0050F710(ACP_tdxHandleOfObject hObject, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects);
extern long FUN_004109A0(ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long lNbObjects, long lPass);

/* 0x004205E0 */
void FUN_004205E0(GEO_tdstElementIndexedTriangles *p_stElement, long *d_lUnknown)
{
    struct GLI_tdstMaterial_ *hMaterial = p_stElement->hVisualMaterial;

    if (hMaterial->ulNbTextureStages < 2)
    {
        if ((d_lUnknown == NULL || p_stElement->ucUnknown31 || !d_lUnknown[hMaterial->a_stMultiMaterial[0].ulSetMaterialFunction]) && hMaterial->a_stMultiMaterial[0].c_Operator != 3 && hMaterial->a_stMultiMaterial[0].c_Operator != 8 && hMaterial->a_stMultiMaterial[0].pst_Texture != NULL)
        {
            p_stElement->ulUnknown48 = 6;
            return;
        }
    }
    else if (d_lUnknown != NULL)
    {
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && !d_lUnknown[hMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] && hMaterial->a_stMultiMaterial[1].c_Operator == 2 && d_lUnknown[hMaterial->a_stMultiMaterial[1].ulSetMaterialFunction])
        {
            p_stElement->ulUnknown48 = 3;
            return;
        }
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && !d_lUnknown[hMaterial->a_stMultiMaterial[0].ulSetMaterialFunction] && hMaterial->a_stMultiMaterial[1].c_Operator == 3)
        {
            p_stElement->ulUnknown48 = 3;
            return;
        }
    }
    else
    {
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && hMaterial->a_stMultiMaterial[1].c_Operator == 3)
        {
            p_stElement->ulUnknown48 = 3;
            return;
        }
        if (hMaterial->a_stMultiMaterial[0].c_Operator == 2 && hMaterial->a_stMultiMaterial[1].c_Operator == 1)
        {
            p_stElement->ulUnknown48 = 5;
            return;
        }
    }
    p_stElement->ulUnknown48 = 0;
}

/* 0x004206E0 */
void FUN_004206E0(void)
{
    DAT_008473A0.lAlphaTest = 0;
    DAT_008473A0.lAlphaBlend = 0;
    DAT_008473A0.lZWriteEnable = 1;
    GLI_M_vSetTextureAddress(0);
    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_vSetTextureMatrix(0);
    DAT_008473D0++;
    GLI_M_vSetTextureAddress(1);
    GLI_M_vSetTextureStage(1, GLI_C_lOpBlendCurrentAlpha, GLI_C_lArgTexture, GLI_C_lArgCurrent, GLI_C_lOpBlendCurrentAlpha, GLI_C_lArgTexture, GLI_C_lArgCurrent);
    GLI_vSetTextureMatrix(1);
}

/* 0x00420ED0 */
void FUN_00420ED0(void)
{
    DAT_008473A0.lAlphaTest = 0;
    DAT_008473A0.lAlphaBlend = 0;
    DAT_008473A0.lZWriteEnable = 1;
    GLI_M_vSetTextureAddress(0);
    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_vSetTextureMatrix(0);
    DAT_008473D0++;
    GLI_M_vSetTextureAddress(1);
    GLI_M_vSetTextureStage(1, GLI_C_lOpAdd, GLI_C_lArgCurrent, GLI_C_lArgTexture, GLI_C_lOpModulate, GLI_C_lArgCurrent, GLI_C_lArgTexture);
    GLI_vSetTextureMatrix(1);
}

/* 0x004216C0 */
void FUN_004216C0(void)
{
    DAT_008473A0.lAlphaTest = 0;
    DAT_008473A0.lAlphaBlend = 0;
    DAT_008473A0.lZWriteEnable = 1;
    GLI_M_vSetTextureAddress(0);
    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_vSetTextureMatrix(0);
    DAT_008473D0++;
    GLI_M_vSetTextureAddress(1);
    GLI_M_vSetTextureStage(1, GLI_C_lOpModulate, GLI_C_lArgCurrent, GLI_C_lArgTexture, GLI_C_lOpModulate, GLI_C_lArgCurrent, GLI_C_lArgTexture);
    GLI_vSetTextureMatrix(1);
}

/* 0x00421EA0 */
void FUN_00421EA0(void)
{
    DAT_008473A0.lAlphaTest = 0;
    DAT_008473A0.lAlphaBlend = 0;
    DAT_008473A0.lZWriteEnable = 1;
    GLI_M_vSetTextureAddress(0);
    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate2X, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate2X, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
    GLI_vSetTextureMatrix(0);
    GLI_M_vSetTextureStage(1, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
}


/* 0x004223A0 */
void FUN_004223A0(unsigned long ulParam)
{
    GLI_tdstInternalGlobalValuesFor3dEngine *p_stGlobals = GLI_BIG_GLOBALS;
    long bAlpha;

    DAT_008473D0 = p_stGlobals->hCurrentMaterial->a_stMultiMaterial;
    p_stGlobals->pvUnknown_5A590 = NULL;
    if (DAT_008473D0->pst_Texture && DAT_008473D0->pst_Texture->ucIsLoaded)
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
        if (bAlpha && !(DAT_008473D0->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    if ((p_stGlobals->p_stObj && p_stGlobals->p_stObj->d_dfVertexTransparency && ((void **)p_stGlobals->p_stObj->d_dfVertexTransparency)[DAT_008473D0->ulSetMaterialFunction]
            && p_stGlobals->p_stObj->d_xListOfElementsTypes[0] == GEO_C_xElementIndexedTriangles && !((GEO_tdstElementIndexedTriangles *)p_stGlobals->p_stObj->d_stListOfElements[p_stGlobals->wUnknown_5A6D0])->ucUnknown31))
    {
        p_stGlobals->lClippingModeMask |= 0x8000;
        if (bAlpha && !(DAT_008473D0->pst_Texture->ulTextureCaps & 8))
            p_stGlobals->xTextureDontAcceptFog = 1;
        return;
    }
    FUN_00414680();
    p_stGlobals->lClippingModeMask &= ~0x8000;
    if (p_stGlobals->xFogIsOn)
    {
        if (p_stGlobals->p_stActiveFog)
        {
            FUN_0041D0D0(p_stGlobals->p_stActiveFog);
            p_stGlobals->p_stLastComputedFog = p_stGlobals->p_stActiveFog;
            DAT_008473A0.lFog = 1;
        }
    }
    else
        DAT_008473A0.lFog = 0;
    if (p_stGlobals->p_stCurrentCamera != NULL && p_stGlobals->p_stCurrentCamera->bCameraIsMirrored)
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                DAT_008473A0.lCullMode = GLI_C_lCullCCW;
            }
            else
            {
                DAT_008473A0.lCullMode = GLI_C_lCullCW;
            }
        }
        else
        {
            DAT_008473A0.lCullMode = GLI_C_lCullNone;
        }
    }
    else
    {
        if (p_stGlobals->lCurrentDrawMask & 0x400)
        {
            if ((p_stGlobals->lDrawModeMask & 0x2000000) ? (p_stGlobals->lCurrentDrawMask & 0x80000) : !(p_stGlobals->lCurrentDrawMask & 0x80000))
            {
                DAT_008473A0.lCullMode = GLI_C_lCullCW;
            }
            else
            {
                DAT_008473A0.lCullMode = GLI_C_lCullCCW;
            }
        }
        else
        {
            DAT_008473A0.lCullMode = GLI_C_lCullNone;
        }
    }
    switch (ulParam)
    {
    case 3:
        FUN_004206E0();
        break;
    case 5:
        FUN_00420ED0();
        break;
    case 4:
        FUN_004216C0();
        break;
    case 6:
        FUN_00421EA0();
        break;
    default:
    {
        abort();
    }
    }
}

/* 0x004226A0 */
void FUN_004226A0(unsigned long ulParam)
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
    FUN_00415150(p_stGlobals->hCurrentMaterial);
    FUN_004223A0(ulParam);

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

    p_stGlobals->GLI_stColorsAdd.xR = DAT_005C02BC + p_stGlobals->GLI_stColorsAdd.xR;
    p_stGlobals->GLI_stColorsAdd.xG = DAT_005C02BC + p_stGlobals->GLI_stColorsAdd.xG;
    p_stGlobals->GLI_stColorsAdd.xB = DAT_005C02BC + p_stGlobals->GLI_stColorsAdd.xB;
    p_stGlobals->GLI_stColorsMul.xR = DAT_005C02BC + p_stGlobals->GLI_stColorsMul.xR;
    p_stGlobals->GLI_stColorsMul.xG = DAT_005C02BC + p_stGlobals->GLI_stColorsMul.xG;
    p_stGlobals->GLI_stColorsMul.xB = DAT_005C02BC + p_stGlobals->GLI_stColorsMul.xB;
}

/* 0x00422960 */
long FUN_00422960(long *p_lPass, GLI_tdstElementBuffers *p_stBuffers, unsigned long ulParam)
{
    GEO_tdstElementIndexedTriangles *p_stElement;
    GLI_tdstMultiMaterial *p_stMulti;

    p_stElement = (GEO_tdstElementIndexedTriangles *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[GLI_BIG_GLOBALS->wUnknown_5A6D0];
    while (DAT_008473D0->c_Flags & 0x40)
    {
        if (DAT_008473D0->c_Operator == 8 && !DAT_00611266)
        {
            DAT_008473A0.lZFunc = GLI_C_lDepthEqual;
            DAT_00611266 = 1;
        }
        DAT_008473D0++;
        if (DAT_008473D0->c_Operator != 0xFF)
        {
            GLI_M_vSetTextureAddress(0);
        }
        if (GLI_BIG_GLOBALS->xFogIsOn)
        {
            DAT_008473A0.lFog = 1;
        }
        switch (DAT_008473D0->c_Operator)
        {
        case 0xFF:
            (*p_lPass)++;
            p_stElement = (GEO_tdstElementIndexedTriangles *)GLI_BIG_GLOBALS->p_stObj->d_stListOfElements[GLI_BIG_GLOBALS->wUnknown_5A6D0];
            continue;
        case 2:
            if (DAT_008473D0->c_ColorOperator == 2)
            {
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
                DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            }
            else
            {
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
                DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            }
            if (GLI_BIG_GLOBALS->p_stObj && GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency && ((float **)GLI_BIG_GLOBALS->p_stObj->d_dfVertexTransparency)[DAT_008473D0->ulSetMaterialFunction])
            {
                if (ulParam)
                {
                    DAT_008473A0.lAlphaTest = 0;
                    DAT_008473A0.lAlphaBlend = 1;
                    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                    DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
                    DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                }
                else
                {
                    DAT_008473A0.lAlphaTest = 0;
                    DAT_008473A0.lAlphaBlend = 1;
                    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                    DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
                    DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
                }
            }
            break;
        case 3:
            if (DAT_008473D0->c_ColorOperator == 2)
            {
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
                DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
            }
            else
            {
                DAT_008473A0.lAlphaTest = 0;
                DAT_008473A0.lAlphaBlend = 1;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
                DAT_008473A0.lDstBlend = GLI_C_lBlendInvSrcAlpha;
            }
            DAT_008473A0.lZWriteEnable = 0;
            break;
        case 1:
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendSrcAlpha;
            DAT_008473A0.lDstBlend = GLI_C_lBlendOne;
            DAT_008473A0.lFog = 0;
            break;
        case 0:
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
            DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            break;
        case 5:
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
            DAT_008473A0.lDstBlend = GLI_C_lBlendSrcColor;
            break;
        case 8:
            if (DAT_008473D0->c_ColorOperator == 2)
            {
                DAT_008473A0.lAlphaTest = 1;
                DAT_008473A0.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
                DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            }
            else
            {
                DAT_008473A0.lAlphaTest = 1;
                DAT_008473A0.lAlphaBlend = 0;
                GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
                DAT_008473A0.lSrcBlend = GLI_C_lBlendOne;
                DAT_008473A0.lDstBlend = GLI_C_lBlendZero;
            }
            break;
        }
        p_stMulti = DAT_008473D0;
        if (p_stMulti->c_UVSource < 4)
            DAT_00847440[0].lCoordinate = p_stMulti->c_UVSource;
        else if (p_stMulti->c_UVSource == 4)
            DAT_00847440[0].lCoordinate = GLI_C_lCameraNormal;
        if (p_stMulti->c_UVSource == 4)
        {
            DAT_005AE820.a4_a4_f[0][0] = 0.5f;
            DAT_005AE820.a4_a4_f[1][0] = 0.0f;
            DAT_005AE820.a4_a4_f[0][1] = 0.0f;
            DAT_005AE820.a4_a4_f[1][1] = -0.5f;
            DAT_005AE820.a4_a4_f[2][0] = 0.0f;
            DAT_005AE820.a4_a4_f[2][1] = 0.0f;
            DAT_005AE820.a4_a4_f[3][0] = 0.5f;
            DAT_005AE820.a4_a4_f[3][1] = 0.5f;
            DAT_00847440[0].lTransform = 1;
            DAT_00847440[0].stMatrix = DAT_005AE820;
        }
        else
        {
            float *d_xRot = p_stMulti->a2_fDynamicRot;

            DAT_005AE820.a4_a4_f[0][0] = (d_xRot[0] * p_stMulti->fScaleU);
            DAT_005AE820.a4_a4_f[1][0] = ((d_xRot[1]) * (p_stMulti->fScaleU));
            DAT_005AE820.a4_a4_f[0][1] = -(d_xRot[1] * p_stMulti->fScaleV);
            DAT_005AE820.a4_a4_f[1][1] = d_xRot[0] * p_stMulti->fScaleV;
            DAT_005AE820.a4_a4_f[2][0] = p_stMulti->a2_fDynamicTrans[0];
            DAT_005AE820.a4_a4_f[2][1] = p_stMulti->a2_fDynamicTrans[1];
            DAT_00847440[0].lTransform = 1;
            DAT_00847440[0].stMatrix = DAT_005AE820;
        }
        DAT_00847440[0].p_stTexture = (SDL_GPUTexture *)DAT_008473D0->pst_Texture->p_stSpecParam;
        return 1;
    }
    if (GLI_BIG_GLOBALS->pvUnknown_5A588 && !GLI_BIG_GLOBALS->pvUnknown_5A590 && DAT_008473D0->pst_Texture && GLI_BIG_GLOBALS->pvUnknown_5A58C && p_stBuffers->ulUnknown04 != -1 && ulParam != 6)
    {
        if (DAT_008473D0->c_Operator == 8 && !DAT_00611266)
        {
            DAT_008473A0.lZFunc = GLI_C_lDepthEqual;
            DAT_00611266 = 1;
        }
        if (p_stElement->xUnknown32 != 0)
        {
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg2, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
            DAT_008473A0.lDstBlend = GLI_C_lBlendSrcColor;
            DAT_00847440[0].p_stTexture = NULL;
        }
        else
        {
            DAT_008473A0.lAlphaTest = 0;
            DAT_008473A0.lAlphaBlend = 1;
            GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse);
            DAT_008473A0.lSrcBlend = GLI_C_lBlendDstColor;
            DAT_008473A0.lDstBlend = GLI_C_lBlendSrcColor;
            DAT_00847440[0].p_stTexture = (SDL_GPUTexture *)((struct GLI_tdstTexture_ *)GLI_BIG_GLOBALS->pvUnknown_5A58C)->p_stSpecParam;
            DAT_00847440[0].lCoordinate = p_stBuffers->ulUnknown04;
            DAT_005AE820.a4_a4_f[0][0] = 1.0f;
            DAT_005AE820.a4_a4_f[1][1] = 1.0f;
            DAT_005AE820.a4_a4_f[2][0] = 0.0f;
            DAT_005AE820.a4_a4_f[2][1] = 0.0f;
            DAT_005AE820.a4_a4_f[0][1] = 0.0f;
            DAT_005AE820.a4_a4_f[1][0] = 0.0f;
            if (!DAT_0061125C)
            {
                DAT_00847440[0].lTransform = 0;
                DAT_0061125C = 1;
            }
            DAT_00847440[0].stMatrix = DAT_005AE820;
            DAT_00847440[0].lAddressU = GLI_C_lAddressClamp;
            DAT_00847440[0].lAddressV = GLI_C_lAddressClamp;
        }
        GLI_BIG_GLOBALS->pvUnknown_5A590 = (void *)1;
        return 1;
    }
    if (DAT_00611266)
    {
        DAT_008473A0.lZFunc = GLI_C_lDepthLessEqual;
        DAT_00611266 = 0;
    }
    return 0;
}

/* 0x0050F7E0 */
void FUN_0050F7E0(HIE_tdstSuperObject *hSprObj, ACP_tdxHandleOfObject *d_hObjects, void **d_hRadiosities, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects)
{
    HIE_tdstSuperObject *hChild;

    for (hChild = hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        if (hChild->ulTypeOfLinkedObject & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror))
        {
            d_hRadiosities[*p_lNbObjects] = IPO_fn_hGetRadiosity((IPO_tdxHandleToInstanciatedPhysicalObject)HIE_fn_hGetSuperObjectObject(hChild));
            FUN_0050F710(GLI_hGetVisualSetGeometricForADistance(PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject((IPO_tdxHandleToInstanciatedPhysicalObject)HIE_fn_hGetSuperObjectObject(hChild))), 0), NULL, d_hObjects, d_pvUnknown, p_lNbObjects, lMaxObjects);
        }
        FUN_0050F7E0(hChild, d_hObjects, d_hRadiosities, d_pvUnknown, p_lNbObjects, lMaxObjects);
    }
}

/* 0x0042BAC0 */
void FUN_0042BAC0(long lPass)
{
    HIE_tdstSuperObject *hChild;
    long lNbObjects;
    long i;

    lNbObjects = 0;
    if (SECT_hFatherSector == NULL)
        return;
    DAT_00879BF4 = 0;
    for (hChild = SECT_hFatherSector->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        FUN_0050F7E0(hChild, DAT_0087AC00, DAT_0087A400, DAT_00879C00, &lNbObjects, GLI_C_lMaxObjectsInList);
    if (lPass == 0)
    {
        FUN_004109A0(DAT_0087AC00, DAT_0087A400, DAT_00879C00, lNbObjects, 0);
        for (i = 0; i < lNbObjects; i++)
        {
            if (DAT_00879C00[i] == NULL)
                FUN_00411FD0(DAT_0087AC00[i], DAT_0087A400[i], DAT_00879C00[i]);
        }
    }
    else
    {
        FUN_004109A0(DAT_0087AC00, DAT_0087A400, DAT_00879C00, lNbObjects, 1);
        for (i = 0; i < lNbObjects; i++)
        {
            if (DAT_00879C00[i] != NULL)
                FUN_00411FD0(DAT_0087AC00[i], DAT_0087A400[i], DAT_00879C00[i]);
        }
    }
}

static __inline GEO_tdxHandleToVisualSet PO_fn_hGetVisualSetInlined(PO_tdxHandleToPhysicalObject _hPhysicalObject)
{
    return PO_fn_hGetVisualSet(_hPhysicalObject);
}

/* 0x0050F750 */
void FUN_0050F750(struct tdstFamilyList_ *hFamily, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects)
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
                FUN_0050F710(GLI_hGetVisualSetGeometricForADistance(PO_fn_hGetVisualSetInlined(hList->d_stObjectsTable[i].h_Target), 0), p_vUnknown, d_hObjects, d_pvUnknown, p_lNbObjects, lMaxObjects);
        }
    }
}

/* 0x0042B910 */
void FUN_0042B910(void *p_vUnknown)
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
    DAT_00879BF4 = 1;
    LST2_M_DynamicForEachMovingElementOf(&g_stEngineStructure.hFamilyList, hFamily, hNextFamily, lIndex)
    {
        lNbObjects = 0;
        FUN_0050F750(hFamily, NULL, DAT_0087AC00, DAT_00879C00, &lNbObjects, GLI_C_lMaxObjectsInList);
        if ((p_vUnknown != NULL && DAT_00879C00[0] != NULL) || (p_vUnknown == NULL && DAT_00879C00[0] == NULL))
        {
            for (i = 0; i < lNbObjects; i++)
                DAT_0087A400[i] = NULL;
            for (hList = hFamily->hForObjectsTablesList.hFirstElementSLk; hList != NULL; hList = hList->hNextBrotherSLk)
            {
                for (i = 0; i < hList->wNumberOfElement; i++)
                {
                    if (hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_PhysicalObject || hList->d_stObjectsTable[i].wTypeOfTarget == C_wTdO_Mirror)
                    {
                        hVisualSet = PO_fn_hGetVisualSetInlined(hList->d_stObjectsTable[i].h_Target);
                        GLI_vGetVisualSetLOD(hVisualSet, 0, &xThreshold, &hObject);
                        for (j = 0; hObject != GLI_g_d_vUnknown61529C[j] && j < GLI_g_ulNbUnknown6152A0; j++)
                            ;
                        if (j != GLI_g_ulNbUnknown6152A0)
                            GLI_g_d_vUnknown6152A4[j] = GLI_hGetRLI(hVisualSet, 0);
                    }
                }
            }
            FUN_004109A0(DAT_0087AC00, DAT_0087A400, DAT_00879C00, lNbObjects, (long)DAT_00879C00[0]);
            for (i = 0; i < lNbObjects; i++)
            {
                if (p_vUnknown == DAT_00879C00[i])
                    FUN_00411FD0(DAT_0087AC00[i], DAT_0087A400[i], DAT_00879C00[i]);
            }
        }
    }
}

/* 0x0050F710 */
void FUN_0050F710(ACP_tdxHandleOfObject hObject, void *p_vUnknown, ACP_tdxHandleOfObject *d_hObjects, void **d_pvUnknown, long *p_lNbObjects, long lMaxObjects)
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
