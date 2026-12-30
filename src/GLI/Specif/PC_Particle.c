#include "GLI.h"
#include <stddef.h>

#define GLI_C_lNbNoiseValues 2052

float *GLI_g_d_xNoise = NULL;                                   /* 0x006152F0 */

unsigned long AGO_g_ulNbLights = 0;

void *GLI_g_AnimatedTextureToUse = NULL;

unsigned char GLI_g_bTextGradient = 0;

unsigned char GLI_g_a3_ucTextGradientColor[3];

/* 0x00429680 */
void GLI_fn_vResetAGOLights(void)
{
    AGO_g_ulNbLights = 0;
}

typedef struct AGO_tdstLight_
{
    MTH3D_tdstVector stPosition;
    float            a4_xColor[4];
    float            xSqrRadius;
    float            xRadius;
} AGO_tdstLight;

AGO_tdstLight GLI_g_a12_stAGOLight[12];   /* 0x00845040 */

/* 0x00429690 */
void TestAddAGOLight(void *p_stObject, MTH3D_tdstVector *p_stPosition, float *p_fColor, float xRadius)
{
    long i;
    unsigned long n = AGO_g_ulNbLights;

    if (n < 12)
    {
        MTH3D_M_vCopyVector(&GLI_g_a12_stAGOLight[n].stPosition, p_stPosition);
        for (i = 0; i < 4; i++)
            GLI_g_a12_stAGOLight[n].a4_xColor[i] = p_fColor[i];
        GLI_g_a12_stAGOLight[n].xRadius = xRadius;
        GLI_g_a12_stAGOLight[n].xSqrRadius = xRadius * xRadius;
        AGO_g_ulNbLights++;
    }
}

#include "ISI/ISI.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "COL/Inters.h"
#include "GLI/Specif/PC_Particle.h"
#include "ISI/Specif/PC_Func.h"
#include "RAY/Specif/PC_Light.h"
#include "ERM/Specif/cpaer.h"

ISI_tdstISI    GLI_g_stAGOLightsISI;                          /* 0x0080F4D0 */
ISI_tdstISILOD GLI_g_stAGOLightsISILOD;                       /* 0x0080F4C0 */
ISI_tdstColor  GLI_g_a5000_stAGOLightsRLI[5000];        /* 0x0083B400 */
GEO_tdstColor  GLI_g_a5000_stAGOLightsSum[5000];           /* 0x00827B80 */
GEO_tdstColor  GLI_g_a5000_stAGOLightsColor[5000];        /* 0x0080F4E0 */
float          GLI_g_a5000_xAGOLightsLightMapU[5000];             /* 0x00822D60 */

/* 0x00429700 */
void GLI_fn_vAddAGOLightsToElement(ACP_tdxHandleOfObject hObject, GEO_tdstElementIndexedTriangles *p_stElement, void *hRLI, float **d_p_xLightMap, short xNbVertex)
{
    ISI_tdstColor *d_stVertexRLI;
    float **d_p_xMap;
    ISI_tdstColor *p_stSource;
    GLI_tdstElementBuffers *p_stBuffers;
    MTH3D_tdstVector *p_stPoint;
    MTH3D_tdstVector *p_stNormal;
    float *p_xLightMap;
    float *p_xValue;
    short xElement;
    short xVertex;
    long i, j;
    long lNbVertex;
    unsigned long ulLight;
    long bFound;
    double xColorR, xColorG, xColorB, xColorA;
    MTH3D_tdstVector stPosition;
    double xGapX, xGapY, xGapZ;
    GEO_tdstColor *p_stColor;
    double xSqrRadius, xDot, xIntensity, xAlpha;
    float xInvSqrRadius, xSqrDist;

    if (hRLI == NULL)
        return;
    d_stVertexRLI = ISI_fn_dGetVertexRLILOD(hRLI, 0);
    if (d_stVertexRLI == NULL)
        return;
    xElement = 0;
    while (hObject->d_stListOfElements[xElement] != p_stElement)
        xElement++;
    p_stBuffers = (GLI_tdstElementBuffers *)p_stElement->p_vBuffers;
    p_stPoint = hObject->d_stListOfPoints;
    p_stNormal = hObject->d_stListOfPointsNormals;
    if (p_stNormal == NULL || p_stPoint == NULL || p_stBuffers == NULL)
        return;
    bFound = 0;
    for (ulLight = 0; ulLight < AGO_g_ulNbLights && !bFound; ulLight++)
    {
        if (INT_fn_bIntersectSphereWithSphere(&GLI_g_a12_stAGOLight[ulLight].stPosition, GLI_g_a12_stAGOLight[ulLight].xRadius, &hObject->xBoudingSphereCenter, MTH_M_xMul(hObject->xBoudingSphereRadius, 1.0)))
            bFound = 1;
    }
    if (!bFound)
    {
        if (p_stBuffers->ulFlags & 2)
        {
            FUN_00402EA0(xElement, hObject, hRLI, 0);
            p_stBuffers->ulFlags &= ~2;
        }
        return;
    }
    GLI_g_stAGOLightsISI.xNbISILOD = 1;
    GLI_g_stAGOLightsISI.d_stISILOD = &GLI_g_stAGOLightsISILOD;
    GLI_g_stAGOLightsISILOD.d_fLightMapU = GLI_g_a5000_xAGOLightsLightMapU;
    GLI_g_stAGOLightsISILOD.d_stVertexRLI = GLI_g_a5000_stAGOLightsRLI;
    GLI_g_stAGOLightsISILOD.xNbVertexRLI = xNbVertex;
    p_stBuffers->ulFlags |= 2;
    lNbVertex = xNbVertex;
    p_stColor = GLI_g_a5000_stAGOLightsSum;
    p_stSource = d_stVertexRLI;
    for (i = lNbVertex; i; i--)
    {
        p_stColor->xR = (double)(unsigned short)p_stSource->xRed;
        p_stColor->xG = (double)(unsigned short)p_stSource->xGreen;
        p_stColor->xB = (double)(unsigned short)p_stSource->xBlue;
        p_stColor->xA = (double)(unsigned short)p_stSource->xAlpha;
        p_stColor++;
        p_stSource++;
    }
    p_xLightMap = NULL;
    if (d_p_xLightMap)
    {
        for (d_p_xMap = d_p_xLightMap, i = 2; i; i--, d_p_xMap++)
        {
            p_xValue = *d_p_xMap;
            if (p_xValue)
            {
                p_xLightMap = p_xValue;
                for (xVertex = 0; xVertex < xNbVertex; xVertex++)
                    p_xValue[xVertex] = 0.0f;
            }
        }
    }
    for (ulLight = 0; ulLight < AGO_g_ulNbLights; ulLight++)
    {
        MTH3D_tdstVector *p_stP = p_stPoint;
        MTH3D_tdstVector *p_stN = p_stNormal;
        float *p_xMap = p_xLightMap;

        xSqrRadius = GLI_g_a12_stAGOLight[ulLight].xSqrRadius;
        xInvSqrRadius = 1.0f / xSqrRadius;
        xColorR = GLI_g_a12_stAGOLight[ulLight].a4_xColor[0];
        xColorG = GLI_g_a12_stAGOLight[ulLight].a4_xColor[1];
        xColorB = GLI_g_a12_stAGOLight[ulLight].a4_xColor[2];
        xColorA = GLI_g_a12_stAGOLight[ulLight].a4_xColor[3];
        stPosition.xX = GLI_g_a12_stAGOLight[ulLight].stPosition.xX;
        stPosition.xY = GLI_g_a12_stAGOLight[ulLight].stPosition.xY;
        stPosition.xZ = GLI_g_a12_stAGOLight[ulLight].stPosition.xZ;
        p_stColor = GLI_g_a5000_stAGOLightsSum;
        for (xVertex = xNbVertex; xVertex; xVertex--)
        {
            xGapX = (double)stPosition.xX - p_stP->xX;
            xGapY = (double)stPosition.xY - p_stP->xY;
            xGapZ = (double)stPosition.xZ - p_stP->xZ;
            xSqrDist = xGapZ * xGapZ + xGapY * xGapY + xGapX * xGapX;
            if (xSqrDist < xSqrRadius)
            {
                if ((xDot = MTH_M_xAdd3(MTH_M_xMul(xGapZ, p_stN->xZ), MTH_M_xMul(xGapY, p_stN->xY), MTH_M_xMul(xGapX, p_stN->xX))) > 0.0f)
                {
                    xIntensity = (1.0 / xSqrDist - xInvSqrRadius) * xDot * xDot;
                    p_stColor->xR += xColorR * xIntensity;
                    p_stColor->xG += xColorG * xIntensity;
                    p_stColor->xB += xColorB * xIntensity;
                    xAlpha = xColorA * xIntensity;
                    p_stColor->xA += xAlpha;
                    if (p_xMap)
                        *p_xMap += xAlpha * (float)(2.0f / 255.0f);
                }
            }
            p_stP++;
            p_stN++;
            p_stColor++;
            if (p_xMap)
                p_xMap++;
        }
    }
    for (i = lNbVertex - 1; i != 0; i--)
    {
        GLI_g_a5000_stAGOLightsRLI[i].xRed = (short)GLI_g_a5000_stAGOLightsSum[i].xR;
        GLI_g_a5000_stAGOLightsRLI[i].xGreen = (short)GLI_g_a5000_stAGOLightsSum[i].xG;
        GLI_g_a5000_stAGOLightsRLI[i].xBlue = (short)GLI_g_a5000_stAGOLightsSum[i].xB;
        GLI_g_a5000_stAGOLightsRLI[i].xAlpha = (short)GLI_g_a5000_stAGOLightsSum[i].xA;
    }
    GLI_g_a5000_stAGOLightsRLI[0].xRed = (short)GLI_g_a5000_stAGOLightsSum[0].xR;
    GLI_g_a5000_stAGOLightsRLI[0].xGreen = (short)GLI_g_a5000_stAGOLightsSum[0].xG;
    GLI_g_a5000_stAGOLightsRLI[0].xBlue = (short)GLI_g_a5000_stAGOLightsSum[0].xB;
    GLI_g_a5000_stAGOLightsRLI[0].xAlpha = (short)GLI_g_a5000_stAGOLightsSum[0].xA;
    ISI_ColISIToGEO(&GLI_g_a5000_stAGOLightsColor[0].xR, (short *)GLI_g_a5000_stAGOLightsRLI, lNbVertex);
    RAY_fn_vComputeLightMapU(GLI_g_a5000_stAGOLightsColor, (float *)GLI_g_stAGOLightsISILOD.d_fLightMapU, xNbVertex);
    if (d_p_xLightMap)
    {
        for (i = 0; i < 2; i++)
        {
            p_xValue = d_p_xLightMap[i];
            if (p_xValue)
            {
                for (j = 0; j < lNbVertex; j++)
                {
                    if (*p_xValue > 1.0f)
                        *p_xValue = 1.0f;
                    else if (*p_xValue < 0.0f)
                        *p_xValue = 0.0f;
                    p_xValue++;
                }
            }
        }
    }
    FUN_00402EA0(xElement, hObject, &GLI_g_stAGOLightsISI, 1);
}

/* 0x00429B90 */
void GLI_fn_vInitNoise(void)
{
    long i;

    GLI_g_d_xNoise = (float *)HMU_fn_p_vMalloc(GLI_C_lNbNoiseValues * sizeof(float), 1);
    for (i = 0; i < GLI_C_lNbNoiseValues; i++)
        GLI_g_d_xNoise[i] = (double)RND_fn_iRand() * (float)(10.0f / 32767.0f) - 5.0f;
}

/* 0x00429BE0 */
long GLI_fn_lGetNoiseIndex(float xA, float xB)
{
    return (long)(((double)xA * 1.5f + (double)xB * 3.0f) * 1024.0f) & 0x7FF;
}

/* 0x00429C10 */
unsigned char GLI_fn_ucIsBetween(float xValue, float *p_xA, float *p_xB)
{
    if (xValue == *p_xA && xValue == *p_xB)
        return 0;
    if ((xValue >= *p_xA && xValue <= *p_xB) || (xValue >= *p_xB && xValue <= *p_xA))
        return 1;
    return 0;
}

/* 0x00429C70 */
double GLI_fn_xAbs(float xValue)
{
    if (xValue < 0.0f)
        return -xValue;
    return xValue;
}

/* 0x00429C90 */
long GLI_fn_lIsSamePoint(MTH3D_tdstVector *p_stA, MTH3D_tdstVector *p_stB)
{
    if (GLI_fn_xAbs(p_stA->xX - p_stB->xX) < 0.0000001f && GLI_fn_xAbs(p_stA->xY - p_stB->xY) < 0.0000001f && GLI_fn_xAbs(p_stA->xZ - p_stB->xZ) < 0.0000001f)
        return 1;
    return 0;
}

/* 0x00429D00 */
void GLI_fn_vMarkDoubleParticles(GLI_tdstParticle *d_stParticle, unsigned long ulNbParticles)
{
    unsigned long i, j;

    for (i = 0; i < ulNbParticles; i++)
    {
        if (d_stParticle[i].ucState == 1)
        {
            for (j = i + 1; j < ulNbParticles; j++)
            {
                if (d_stParticle[j].ucState == 1 && GLI_fn_lIsSamePoint(&d_stParticle[j].stPosition, &d_stParticle[i].stPosition))
                    d_stParticle[j].ucState = 2;
            }
        }
    }
}

typedef struct GLI_tdstClipVertex_
{
    float a4_xPoint[4];
    float a4_xColor[4];
    float xU;
    float xV;
} GLI_tdstClipVertex;

float GLI_g_xNoiseAmplitude = 0;

void GLI_fn_vCutSegment(GLI_tdstNoiseVertex *p_stOut, GLI_tdstClipVertex *p_stA, GLI_tdstClipVertex *p_stB, float xV);
void GLI_fn_vCutEdge(GLI_tdstClipTriangle *p_stTri, GLI_tdstClipVertex *p_stOut, long lEdge, float xV);

static __inline double fn_xGetFirstStep(float xMin, float xStep, float xInvStep)
{
    double x = (double)(long)((double)xMin * xInvStep) * xStep;

    return (x < xMin) ? x + xStep : x;
}

static __inline double fn_xGetLastStep(double xStart, float xMax, float xStep)
{
    double x = xStart;

    while (x + xStep <= xMax)
        x += xStep;
    return x + (double)xStep * 0.5f;
}

/* 0x00429D60 */
unsigned long GLI_fn_ulFillTriangleWithParticles(GLI_tdstNoiseVertex *d_stOut, unsigned long ulMaxNb, GLI_tdstClipTriangle *p_stTri, float xStepU, float xStepV, float xNoise)
{
    GLI_tdstClipVertex stVertexA, stVertexB;
    GLI_tdstClipVertex *p_stFirst, *p_stLast;
    double xEdge0X, xEdge0Y, xEdge0Z, xEdge1Z, xCrossZ;     /* retail never rounds these */
    float xEdge1X, xEdge1Y, xCrossX, xCrossY;
    MTH4D_tdstVector stNormal;
    double xLength, xMinU, xMinV, xU, xV;
    float xMaxU, xMaxV;
    float xInvU, xInvV;
    double xOldMaxU, xOldMinV, xOldMaxV;
    float xOldMinU;
    unsigned long ulNb;
    long i, lNbEdges;
    char a3_cEdge[3];
    unsigned char bNewStrip;

    xInvU = 1.0f / xStepU;
    xInvV = 1.0f / xStepV;
    ulNb = 0;
    bNewStrip = 1;
    if (!GLI_g_d_xNoise)
        GLI_fn_vInitNoise();
    xEdge0X = (double)p_stTri->a3_a4_xPoint[1][0] - p_stTri->a3_a4_xPoint[0][0];
    xEdge0Y = (double)p_stTri->a3_a4_xPoint[1][1] - p_stTri->a3_a4_xPoint[0][1];
    xEdge0Z = (double)p_stTri->a3_a4_xPoint[1][2] - p_stTri->a3_a4_xPoint[0][2];
    xEdge1X = p_stTri->a3_a4_xPoint[2][0] - p_stTri->a3_a4_xPoint[1][0];
    xEdge1Y = p_stTri->a3_a4_xPoint[2][1] - p_stTri->a3_a4_xPoint[1][1];
    xEdge1Z = (double)p_stTri->a3_a4_xPoint[2][2] - p_stTri->a3_a4_xPoint[1][2];
    xCrossX = xEdge0Y * xEdge1Z - xEdge0Z * xEdge1Y;
    xCrossY = xEdge0Z * xEdge1X - xEdge0X * xEdge1Z;
    xCrossZ = xEdge0X * xEdge1Y - xEdge0Y * xEdge1X;
    xLength = xCrossZ * xCrossZ + (double)xCrossY * xCrossY + (double)xCrossX * xCrossX;
    if (xLength == 0.0f)
        return 0;
    xLength = 1.0f / sqrt(xLength);
    stNormal.xX = xCrossX * xLength;
    stNormal.xY = xCrossY * xLength;
    stNormal.xZ = xCrossZ * xLength;
    GLI_g_xNoiseAmplitude = xNoise;
    xMinU = p_stTri->a3_stUV[0].xU;
    xMaxU = p_stTri->a3_stUV[0].xU;
    for (i = 1; i < 3; i++)
    {
        if (xMinU > p_stTri->a3_stUV[i].xU)
            xMinU = p_stTri->a3_stUV[i].xU;
        if (p_stTri->a3_stUV[i].xU > xMaxU)
            xMaxU = p_stTri->a3_stUV[i].xU;
    }
    xOldMinU = xMinU;
    xOldMaxU = xMaxU;
    xMinU = (double)(long)(xMinU * xInvU) * xStepU;     /* fn_xGetFirstStep, but retail compares the rounded value here */
    if ((float)xMinU < xOldMinU)
        xMinU += xStepU;
    xMaxU = fn_xGetLastStep(xMinU, xMaxU, xStepU);
    if (xMinU > xOldMaxU || xMaxU < xOldMinU)
        return 0;
    for (xU = xMinU; xU <= xMaxU && ulNb < ulMaxNb; xU = (double)(float)xU + xStepU)
    {
        lNbEdges = 0;
        if (GLI_fn_ucIsBetween(xU, &p_stTri->a3_stUV[0].xU, &p_stTri->a3_stUV[1].xU))
            a3_cEdge[lNbEdges++] = 0;
        if (GLI_fn_ucIsBetween(xU, &p_stTri->a3_stUV[1].xU, &p_stTri->a3_stUV[2].xU))
            a3_cEdge[lNbEdges++] = 1;
        if (GLI_fn_ucIsBetween(xU, &p_stTri->a3_stUV[2].xU, &p_stTri->a3_stUV[0].xU))
            a3_cEdge[lNbEdges++] = 2;
        if (lNbEdges == 3)
            continue;
        if (lNbEdges == 2)
        {
            GLI_fn_vCutEdge(p_stTri, &stVertexA, a3_cEdge[0], xU);
            GLI_fn_vCutEdge(p_stTri, &stVertexB, a3_cEdge[1], xU);
            if (stVertexA.xV < stVertexB.xV)
            {
                p_stFirst = &stVertexA;
                p_stLast = &stVertexB;
            }
            else
            {
                p_stFirst = &stVertexB;
                p_stLast = &stVertexA;
            }
            xMinV = p_stFirst->xV;
            xOldMinV = xMinV;
            xMaxV = p_stLast->xV;
            xOldMaxV = xMaxV;
            xMinV = fn_xGetFirstStep(xMinV, xStepV, xInvV);
            xMaxV = fn_xGetLastStep(xMinV, xMaxV, xStepV);
            if (xMinV <= xOldMaxV && xMaxV >= xOldMinV)
            {
                for (xV = xMinV; xV <= xMaxV && ulNb < ulMaxNb; xV = (double)(float)xV + xStepV)
                {
                    d_stOut[ulNb].bNewStrip = bNewStrip;
                    d_stOut[ulNb].stNormal.xX = stNormal.xX;
                    d_stOut[ulNb].stNormal.xY = stNormal.xY;
                    d_stOut[ulNb].stNormal.xZ = stNormal.xZ;
                    bNewStrip = 0;
                    GLI_fn_vCutSegment(&d_stOut[ulNb++], p_stFirst, p_stLast, xV);
                }
            }
        }
    }
    return ulNb;
}

/* 0x0042A1C0 */
void GLI_fn_vCutSegment(GLI_tdstNoiseVertex *p_stOut, GLI_tdstClipVertex *p_stA, GLI_tdstClipVertex *p_stB, float xV)
{
    long i;
    long lIndex;
    double xDelta;
    float xT, xInv;

    xDelta = (double)p_stB->xV - p_stA->xV;
    if (xDelta != 0.0f) xT = ((double)xV - p_stA->xV) / xDelta; else xT = 1.0f;
    xInv = 1.0f - xT;
    lIndex = GLI_fn_lGetNoiseIndex(p_stA->xU, xV);
    if (GLI_fn_xAbs(xInv) < 0.0000001f || GLI_fn_xAbs(xT) < 0.0000001f) p_stOut->ucState = 1; else p_stOut->ucState = 0;
    for (i = 0; i < 4; i++)
    {
        p_stOut->a4_xPoint[i] = (double)p_stA->a4_xPoint[i] * xInv + (double)GLI_g_xNoiseAmplitude * GLI_g_d_xNoise[lIndex + i] + (double)p_stB->a4_xPoint[i] * xT;
        p_stOut->a4_xColor[i] = (double)p_stA->a4_xColor[i] * xInv + (double)p_stB->a4_xColor[i] * xT;
    }
}

/* 0x0042A2D0 */
void GLI_fn_vCutEdge(GLI_tdstClipTriangle *p_stTri, GLI_tdstClipVertex *p_stOut, long lEdge, float xV)
{
    unsigned long i;
    long lA, lB;
    double xT, xInv;

    if (lEdge == 0)
    {
        lA = 0;
        lB = 1;
    }
    else if (lEdge == 1)
    {
        lA = 1;
        lB = 2;
    }
    else if (lEdge == 2)
    {
        lA = 2;
        lB = 0;
    }
    else
    {
        lA = 0;
        lB = 1;
    }
    xT = ((double)xV - p_stTri->a3_stUV[lA].xU) / ((double)p_stTri->a3_stUV[lB].xU - p_stTri->a3_stUV[lA].xU);
    xInv = 1.0f - xT;
    for (i = 0; i < 4; i++)
    {
        p_stOut->a4_xPoint[i] = p_stTri->a3_a4_xPoint[lA][i] * xInv + p_stTri->a3_a4_xPoint[lB][i] * xT;
        p_stOut->a4_xColor[i] = p_stTri->a3_a4_xColor[lA][i] * xInv + p_stTri->a3_a4_xColor[lB][i] * xT;
    }
    p_stOut->xU = xV;
    p_stOut->xV = p_stTri->a3_stUV[lA].xV * xInv + p_stTri->a3_stUV[lB].xV * xT;
}

extern MAT_tdstTransformation GLI_g_stInverseCameraMatrix;
MTH4D_tdstVector GLI_g_stCameraAxisX;
MTH4D_tdstVector GLI_g_stCameraAxisY;

/* 0x00541210 */
void GLI_vPrepareDisplayingAGOs(GLD_tdstViewportAttributes *_p_stViewport)
{
    MAT_fn_vInvert(&GLI_g_stInverseCameraMatrix, &(*(struct GLI_tdstCamera_ **)_p_stViewport->p_vSpecificToXD)->stMatrix);
    GLI_g_stCameraAxisX.xX = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_0.xX;
    GLI_g_stCameraAxisX.xY = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_0.xY;
    GLI_g_stCameraAxisX.xZ = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_0.xZ;
    GLI_g_stCameraAxisY.xX = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_1.xX;
    GLI_g_stCameraAxisY.xY = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_1.xY;
    GLI_g_stCameraAxisY.xZ = GLI_g_stInverseCameraMatrix.stTransformMatrix.stCol_1.xZ;
    GLI_g_stCameraAxisY.xW = 0.0f;
    GLI_g_stCameraAxisX.xW = 0.0f;
}
