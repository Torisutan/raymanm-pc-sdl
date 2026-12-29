#include "cpa_std.h"
#include "ISI/ISI.h"
#include "HMU.h"
#include "ISI/Specif/PC_Func.h"


typedef struct ISI_tdstColor_
{
    short xR;
    short xG;
    short xB;
    short xA;
} ISI_tdstColor;

/* 0x00521940 */
ISI_tdstColor* ISI_fn_hCreateISILOD(void* _hISI, short _xNumISILOD, short _xNbVertexRLI)
{
    short xI;
    ISI_tdstColor* d_stColor;
    ISI_tdstISI* hISI = (ISI_tdstISI*)_hISI;

    hISI->d_stISILOD[_xNumISILOD].xNbVertexRLI = _xNbVertexRLI;
    d_stColor = (ISI_tdstColor*)HMU_fn_p_vMalloc(_xNbVertexRLI * sizeof(ISI_tdstColor), 0);
    hISI->d_stISILOD[_xNumISILOD].d_stVertexRLI = d_stColor;
    for (xI = 0; xI < _xNbVertexRLI; xI++)
    {
        d_stColor[xI].xR = 32000;
        d_stColor[xI].xG = 32000;
        d_stColor[xI].xB = 32000;
        d_stColor[xI].xA = 0;
    }
    return d_stColor;
}

/* 0x005219B0 */
float* FUN_005219b0(void* _hISI, short _xNumISILOD, short _xNbVertexRLI)
{
    short xI;
    float* d_fLightMapU;

    d_fLightMapU = (float*)HMU_fn_p_vMalloc(_xNbVertexRLI * sizeof(float), 0);
    ((ISI_tdstISI*)_hISI)->d_stISILOD[_xNumISILOD].d_fLightMapU = d_fLightMapU;
    for (xI = 0; xI < _xNbVertexRLI; xI++)
        d_fLightMapU[xI] = 0.5f;
    return d_fLightMapU;
}

/* 0x00521A00 */
void* ISI_fn_hCreateISI(short _xNbISILOD)
{
    short xI;
    ISI_tdstISI* hISI;

    hISI = (ISI_tdstISI*)HMU_fn_p_vMalloc(sizeof(ISI_tdstISI), 0);
    hISI->xNbISILOD = _xNbISILOD;
    hISI->d_stISILOD = (ISI_tdstISILOD*)HMU_fn_p_vMalloc(_xNbISILOD * sizeof(ISI_tdstISILOD), 0);
    for (xI = 0; xI < _xNbISILOD; xI++)
    {
        hISI->d_stISILOD[xI].xNbVertexRLI = 0;
        hISI->d_stISILOD[xI].d_stVertexRLI = 0;
        hISI->d_stISILOD[xI].d_fLightMapU = 0;
    }
    return hISI;
}

/* 0x00522190 */
void* ISI_hComputeBlendRLI(void* hRLI1, void* hRLI2, short xNumISILOD, float xPercent)
{
    void* hReturnRad;
    ISI_tdstISI *hBlendISI, *hISI1, *hISI2;
    short xI, xNbVertex;
    ISI_tdstColor *p_stBlendTabCol, *p_stTabCol1, *p_stTabCol2;
    float *p_stBlendTabU, *p_stTabU1, *p_stTabU2;
    float xPercentComplement;

    hISI1 = (ISI_tdstISI*)hRLI1;
    hISI2 = (ISI_tdstISI*)hRLI2;

    hBlendISI = (ISI_tdstISI*)ISI_fn_hCreateISI(hISI1->xNbISILOD);
    hReturnRad = hBlendISI;

    xNbVertex = hISI1->d_stISILOD[xNumISILOD].xNbVertexRLI;
    hBlendISI->d_stISILOD[xNumISILOD].xNbVertexRLI = hISI1->d_stISILOD[xNumISILOD].xNbVertexRLI;
    p_stBlendTabCol = (ISI_tdstColor*)HMU_fn_p_vMalloc(xNbVertex * sizeof(ISI_tdstColor), 0);
    hBlendISI->d_stISILOD[xNumISILOD].d_stVertexRLI = p_stBlendTabCol;

    p_stTabCol1 = hISI1->d_stISILOD[xNumISILOD].d_stVertexRLI;
    p_stTabCol2 = hISI2->d_stISILOD[xNumISILOD].d_stVertexRLI;

    p_stBlendTabU = (float*)HMU_fn_p_vMalloc(xNbVertex * sizeof(float), 0);
    hBlendISI->d_stISILOD[xNumISILOD].d_fLightMapU = p_stBlendTabU;
    p_stTabU1 = hISI1->d_stISILOD[xNumISILOD].d_fLightMapU;
    p_stTabU2 = hISI2->d_stISILOD[xNumISILOD].d_fLightMapU;

    xPercentComplement = 1.0f - xPercent;
    for (xI = 0; xI < xNbVertex; xI++)
    {
        p_stBlendTabCol[xI].xR = (short)((double)p_stTabCol1[xI].xR * xPercentComplement + (double)p_stTabCol2[xI].xR * xPercent);
        p_stBlendTabCol[xI].xG = (short)((double)p_stTabCol1[xI].xG * xPercentComplement + (double)p_stTabCol2[xI].xG * xPercent);
        p_stBlendTabCol[xI].xB = (short)((double)p_stTabCol1[xI].xB * xPercentComplement + (double)p_stTabCol2[xI].xB * xPercent);
        p_stBlendTabCol[xI].xA = (short)((double)p_stTabCol1[xI].xA * xPercentComplement + (double)p_stTabCol2[xI].xA * xPercent);
        p_stBlendTabU[xI] = (double)p_stTabU1[xI] * xPercentComplement + (double)p_stTabU2[xI] * xPercent;
    }
    return hReturnRad;
}

/* 0x005223A0 */
void ISI_fn_vFreeISI(void* _hISI)
{
    short xI;
    ISI_tdstISI* hCpyISI;
    hCpyISI = (ISI_tdstISI*)_hISI;
    for (xI = 0; xI < hCpyISI->xNbISILOD; xI++) {
        if (hCpyISI->d_stISILOD[xI].d_stVertexRLI != 0) {
            HMU_fn_vFree((void**)&hCpyISI->d_stISILOD[xI].d_stVertexRLI, 0);
        }
        if (hCpyISI->d_stISILOD[xI].d_fLightMapU != 0) {
            HMU_fn_vFree((void**)&hCpyISI->d_stISILOD[xI].d_fLightMapU, 0);
        }
    }
    HMU_fn_vFree((void**)&hCpyISI->d_stISILOD, 0);
    HMU_fn_vFree((void**)&hCpyISI, 0);
}

/* 0x00522420 */
short ISI_fn_xGetNbVertexRLILOD(void* _hISI, short _xNumISILOD)
{
    ISI_tdstISI* hISI;

    hISI = (ISI_tdstISI*)_hISI;
    return hISI->d_stISILOD[_xNumISILOD].xNbVertexRLI;
}

/* 0x00522440 */
struct ISI_tdstColor_* ISI_fn_dGetVertexRLILOD(void* _hISI, short _xNumISILOD)
{
    return ((ISI_tdstISI*)_hISI)->d_stISILOD[_xNumISILOD].d_stVertexRLI;
}

/* 0x00522460 */
float *ISI_fn_dGetVertexRLILODLightMapU(void* _hISI, short _xNumISILOD)
{
    return ((ISI_tdstISI*)_hISI)->d_stISILOD[_xNumISILOD].d_fLightMapU;
}

/* 0x00522480 */
short FUN_00522480(void* _hISI)
{
    return ((ISI_tdstISI*)_hISI)->d_stISILOD->xNbVertexRLI;
}

/* 0x00522490 */
struct ISI_tdstColor_* ISI_fn_dGetVertexRLI(void* _hISI)
{
    return ((ISI_tdstISI*)_hISI)->d_stISILOD->d_stVertexRLI;
}
