#ifndef RAYMAN2_GAM_MSLIGHT_H
#define RAYMAN2_GAM_MSLIGHT_H

#if defined(D_MSLight_StructureDefine)
struct tdstMSLight_
{
    unsigned char    bLocalLight;
    unsigned char    bOnlyLocalLight;
    unsigned char    bGiroPhare;
    unsigned char    bPulsing;
    MTH3D_tdstVector stOffsetVect;
    MTH3D_tdstVector stAngle;
    MTH_tdxReal      xStepGiro;
    MTH_tdxReal      xStepPulse;
    MTH_tdxReal      xMaxRangePulse;
    MTH_tdxReal      xGiroAngle;
    struct GLI_tdstLight_ *p_stLight;
    void            *p_stVisuLight;
    void            *hLightInSector;
    unsigned char    ucNbRLIUse;
    unsigned char    ucFirstRLI;
    unsigned char    ucSecondRLI;
    MTH_tdxReal      ucBlendPercent;
};
#endif

typedef struct tdstMSLight_ * MS_tdxHandleToMSLight;

void fn_vMSLightSetRLIParameter(MS_tdxHandleToMSLight hMSLight, long lNbRLI, long lIndex1, long lIndex2, long lPercent);

#include "SCT/Sector.h"
#include "GAM/InitEnum.h"
struct tdstEngineObject_;
extern unsigned long fn_ulLightSizeOf();
extern void fn_vLightAlloc(struct tdstEngineObject_ *p_stObject);
extern MS_tdxHandleToMSLight fn_h_LightRealAlloc();
extern void fn_vLightFree(struct tdstEngineObject_ *p_stObject);
extern void fn_vLightInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern void fn_vLightDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern void fn_vLightCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc);
extern unsigned char fn_ucMSLightGetOnOff(MS_tdxHandleToMSLight h_MSLight);

void fn_vMSLightSetOnOff(MS_tdxHandleToMSLight h_MSLight, unsigned char bOnOff);
extern void fn_vMSCreateLightWithType(MS_tdxHandleToMSLight h_MSLight,long lTypeOfLight);

void fn_vMSLightSetTypeOfLight(MS_tdxHandleToMSLight h_MSLight, long lTypeOfLight);

void fn_vMSLightSetLittleAlpha(MS_tdxHandleToMSLight h_MSLight, float xAlpha);

void fn_vMSLightSetBigAlpha(MS_tdxHandleToMSLight h_MSLight, float xAlpha);

void fn_vMSLightSetColorRGBA(MS_tdxHandleToMSLight h_MSLight, float xR, float xG, float xB, float xA);
struct GLI_tdstLight_;
extern struct GLI_tdstLight_ **fn_pp_stMSLightGetLight(MS_tdxHandleToMSLight h_MSLight);
extern struct GLI_tdstLight_ *fn_p_stMSLightGetLight(MS_tdxHandleToMSLight h_MSLight);
extern void fn_vMSLightSetLight(MS_tdxHandleToMSLight h_MSLight,struct GLI_tdstLight_ *p_stLight);

void fn_vMSLightSetNearFar(MS_tdxHandleToMSLight h_MSLight, float xNear, float xFar);

void fn_vMSLightSetGiroPhare(MS_tdxHandleToMSLight h_MSLight, unsigned char bOnOff, float xStep);
extern unsigned char fn_bMSLightGetGiroPhare(MS_tdxHandleToMSLight h_MSLight);
extern void fn_vMSLightSetGiroAngle(MS_tdxHandleToMSLight h_MSLight,MTH_tdxReal xAngle);

void fn_vMSLightSetPulse(MS_tdxHandleToMSLight h_MSLight, unsigned char bOnOff, float xStep, float xMaxRange);
extern unsigned char fn_bMSLightGetPulse(MS_tdxHandleToMSLight h_MSLight);
extern void fn_vMSLightSetOffset(MS_tdxHandleToMSLight h_MSLight,MTH_tdxReal xX,MTH_tdxReal xY,MTH_tdxReal xZ);
extern MTH_tdxReal fn_xMSLightGetOffsetX(MS_tdxHandleToMSLight h_MSLight);
extern SECT_tdxHandleOfElementLstDNMLights fn_hMSLightGetLightNodeInSector(MS_tdxHandleToMSLight _hMSLight);
extern void fn_vMSLightSetLightNodeInSector(MS_tdxHandleToMSLight _hMSLight,SECT_tdxHandleOfElementLstDNMLights _hLightNode);
extern unsigned char fn_bMSLightGetLocalLight(MS_tdxHandleToMSLight h_MSLight);
extern void fn_vMSLightSetLocalLight(MS_tdxHandleToMSLight h_MSLight,unsigned char ucLocalLight);
extern unsigned char fn_bMSLightGetOnlyLocalLight(MS_tdxHandleToMSLight h_MSLight);
extern void fn_vMSLightSetOnlyLocalLight(MS_tdxHandleToMSLight h_MSLight,unsigned char ucOnlyLocalLight);
struct HIE_tdstSuperObject_;
extern MTH_tdxReal fn_xComputeAngleOfPerso(struct HIE_tdstSuperObject_ *p_SuperObjPerso);

void fn_vUpdateLight(struct HIE_tdstSuperObject_ *hSupObject);
extern struct GEO_tdstGeometricObject_ *fn_pCreateSphere(MTH_tdxReal x,MTH_tdxReal y,MTH_tdxReal z,MTH_tdxReal xRadius);
extern struct GEO_tdstGeometricObject_ *fn_pCreateCone(MTH_tdxReal x,MTH_tdxReal y,MTH_tdxReal z,MTH_tdxReal xRadius);
void fn_vLightInitValueSAI(MS_tdxHandleToMSLight _hMSLight);
void fn_vLightFreeInitValueSAI(MS_tdxHandleToMSLight _hMSLight);

extern unsigned char fn_ucGetNumberOfRLIFromCharacter (struct HIE_tdstSuperObject_ *hSprObj, unsigned char *p_ucIndex1, unsigned char *p_ucIndex2, MTH_tdxReal *p_xPercent) ;

#endif
