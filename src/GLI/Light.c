#include "GLI/light.h"

GEO_tdstColor GLI_stFogColor;
MTH_tdxReal GLI_xFogNear;
MTH_tdxReal GLI_xFogFar;
MTH_tdxReal GLI_xFogInfinite;
MTH_tdxReal GLI_xFogBlendNear;
MTH_tdxReal GLI_xFogBlendFar;
ACP_tdxBool	GLI_g_bSaveFog;
tdstFogParams	GLI_g_stSaveFog;

#include "GLI/light_st.h"

#include "GLI.h"
#include "SAI/SAI.h"
#include <math.h>
#include <string.h>

struct GLI_tdstLight_ *gs_aDEF_p_CurrentListOfLight[C_lMaxLightInViewport];
long gs_CurrentNumberOfLightInViewport;

unsigned char g_ucTableOfActiveLightsForChar[C_lMaxLightInViewport];

/* Table sqrt: MTH_fn_fSquareRootOpt (MTH/MTH_fopt.h), inlined by retail. */

void        (*GLI_PC_g_pfnBlendLightColour)(void) = NULL;
MTH3D_tdstVector GLI_PC_g_stLocalOrigin = { 0 };
float        *GLI_PC_g_pxLightColour = NULL;
float        *GLI_PC_g_pxAccumCursor = NULL;
float         GLI_PC_g_xLightFactor = 0.0f;

/* 0x00416A00 */
void GLI_vResetTableOfActiveLightsForChar(char _cValue)
{
    memset((void *)g_ucTableOfActiveLightsForChar, (int)_cValue, C_lMaxLightInViewport);
}

/* 0x00416A20 */
void GLI_vSetLightActivityForChar(int iNum, unsigned char ucState)
{
    g_ucTableOfActiveLightsForChar[iNum] = ucState;
}

/* 0x00416A30 */
unsigned char GLI_bDoesLightAffectBV(struct GLI_tdstLight_ *p_stLight, MTH3D_tdstVector *p_stCenter, MTH_tdxReal xRadius)   
{
    switch (p_stLight->lTypeOfLight)
    {
    case GLI_C_lParallelLight:
    case GLI_C_lAmbientLight:
        return TRUE;

    case GLI_C_lSphericalLight:
    case GLI_C_lHotSpotLight:
    case 7:
        {
            MTH3D_tdstVector stDist;
            MTH3D_tdstVector *p_stPos;
            MTH_tdxReal xReach;

            p_stPos = ((MTH3D_tdstVector *)&p_stLight->stMatrix.stTransformMatrix.stCol_3);
            xReach = MTH_M_xAdd(p_stLight->xFar, xRadius);
            MTH3D_M_vSubVector(&stDist, p_stCenter, p_stPos);
            return MTH_M_bLess(MTH3D_M_xSqrVector(&stDist), MTH_M_xSqr(xReach));
        }

    case GLI_C_lParallelLight_With_Limit:
        {
            MTH3D_tdstVector stDist;
            MTH3D_tdstVector *p_stPos;
            MTH_tdxReal xReach;

            p_stPos = ((MTH3D_tdstVector *)&p_stLight->stMatrix.stTransformMatrix.stCol_3);
            xReach = MTH_M_xAdd(p_stLight->xRadius, xRadius);
            MTH3D_M_vSubVector(&stDist, p_stCenter, p_stPos);
            return MTH_M_bLess(MTH3D_M_xSqrVector(&stDist), MTH_M_xSqr(xReach));
        }

    default:
        return TRUE;
    }
}

/* 0x00416B40 */
void GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt,
                                     struct GLI_tdstLight_ *p_stLight)
{
	if( gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport )
	{
		return;
	}
	gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = p_stLight;
}

/* 0x00416B60 */
void GLI_vPopLightsInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt , unsigned long lNbLightsToPop)
{
    gs_CurrentNumberOfLightInViewport -= lNbLightsToPop;
    if (gs_CurrentNumberOfLightInViewport < 0)
    {
        gs_CurrentNumberOfLightInViewport = 0;
    }
}

/* 0x00416B80 */
void GLI_vClearListOfLightInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    gs_CurrentNumberOfLightInViewport = 0;
}

/* 0x00416BC0 */
void GLI_xCreateLight(struct GLI_tdstLight_ **h_stLight, long lTypeOfThis)
{
    *h_stLight = (struct GLI_tdstLight_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstLight_), 0);
    if (*h_stLight != NULL)
    {
        (*h_stLight)->lTypeOfLight = (short)lTypeOfThis;
        MAT_fn_vSetIdentity(&(*h_stLight)->stMatrix);
        (*h_stLight)->b_lOnOff = 1;
        (*h_stLight)->stColor.xR = 0.8f;
        (*h_stLight)->stColor.xG = 0.8f;
        (*h_stLight)->stColor.xB = 0.8f;
        (*h_stLight)->stColor.xA = 0.8f;
        (*h_stLight)->bValid = 1;
        (*h_stLight)->bIsPainting = 0;
        GLI_vSetObjectLighted(*h_stLight, 3);
        (*h_stLight)->stBackgroundColor.xR = 0.0f;
        (*h_stLight)->stBackgroundColor.xG = 0.0f;
        (*h_stLight)->stBackgroundColor.xB = 0.0f;
        (*h_stLight)->stBackgroundColor.xA = 0.0f;
        (*h_stLight)->a3_xAttenuation[0] = 1.0f;
        (*h_stLight)->a3_xAttenuation[2] = 0.0f;
        (*h_stLight)->a3_xAttenuation[1] = 0.0f;
    }
}

/* 0x00416C80 */
void GLI_vCopyLight(struct GLI_tdstLight_ *p_stLightDst, struct GLI_tdstLight_ *p_stLightSrc)
{
    memcpy(p_stLightDst, p_stLightSrc, sizeof(struct GLI_tdstLight_));
}

/* 0x00416E60 */
void GLI_xSetLightState(struct GLI_tdstLight_* p_stLight, long lOnOff)
{
    p_stLight->b_lOnOff = (lOnOff != 0);
}

/* 0x00416E70 */
void GLI_xGetLightState(struct GLI_tdstLight_ *p_stLight, long *pb_lOnOff)
{
    *pb_lOnOff = (p_stLight->b_lOnOff != 0);
}

/* 0x00416E90 */
void GLI_xSetLightColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
    p_stLight->stColor = *p_stColor;
}

/* 0x00416EC0 */
void GLI_xGetLightColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
    *p_stColor = p_stLight->stColor;
}

/* 0x00416EF0 */
void GLI_xSetLightMatrix(struct GLI_tdstLight_ *p_stLight, struct MAT_tdstTransformation_ *p_stMatrix)
{
    p_stLight->stMatrix = *p_stMatrix;
}

/* 0x00416B90 */
void GLI_xSetViewportLightsOnOff(unsigned char bOnOff)
{
    long i;

    for (i = 0; i < gs_CurrentNumberOfLightInViewport; i++)
    {
        gs_aDEF_p_CurrentListOfLight[i]->bValid = bOnOff;
    }
}

/* 0x00416CA0 */
void GLI_vStoreLightForInit(struct GLI_tdstLight_ *p_stLight, SAI_tdeFlags eUserFlags)
{
    SAI_fn_bInsertCharInTable(&p_stLight->b_lOnOff, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xFar, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xNear, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xLittleAlpha, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xBigAlpha, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->stColor.xR, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->stColor.xG, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->stColor.xB, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->stColor.xA, eUserFlags);
    SAI_fn_bInsertCharInTable(&p_stLight->ucObjectLighted, eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xInter_Min_Pos, sizeof(MTH3D_tdstVector), eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xInter_Max_Pos, sizeof(MTH3D_tdstVector), eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xExter_Min_Pos, sizeof(MTH3D_tdstVector), eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xExter_Max_Pos, sizeof(MTH3D_tdstVector), eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xIntensity_Min, eUserFlags);
    SAI_fn_bInsertFloatInTable(&p_stLight->xIntensity_Max, eUserFlags);
}

/* 0x00416D80 */
void GLI_vRemoveLightForInit(struct GLI_tdstLight_ *p_stLight, SAI_tdeFlags eUserFlags)
{
    SAI_fn_bRemoveValueFromTable(&p_stLight->b_lOnOff, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xFar, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xNear, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xLittleAlpha, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xBigAlpha, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xR, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xG, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xB, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xA, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->ucObjectLighted, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xInter_Min_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xInter_Max_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xExter_Min_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xExter_Max_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xIntensity_Min, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xIntensity_Max, eUserFlags);
}

/* 0x00416F10 */
void GLI_vSetLightNearFar(struct GLI_tdstLight_ *p_stLight, MTH_tdxReal xNear, MTH_tdxReal xFar)
{
    p_stLight->xNear = xNear;
    p_stLight->xFar = xFar;
    if (p_stLight->lTypeOfLight == 2)
    {
        p_stLight->a3_xAttenuation[0] = 1.0f;
        if (xFar > 0.0f)
            p_stLight->a3_xAttenuation[2] = 40.0f / ((double)xFar * xFar);
        else
            p_stLight->a3_xAttenuation[2] = 10000.0f;
        p_stLight->a3_xAttenuation[1] = ((double)xFar - xNear) * p_stLight->a3_xAttenuation[2];
    }
}

/* 0x00416F80 */
void GLI_vGetLightNearFar(struct GLI_tdstLight_* p_stLight, float* p_xNear, float* p_xFar)
{
    *p_xNear = p_stLight->xNear;
    *p_xFar = p_stLight->xFar;
}

/* 0x00416FA0 */
void GLI_vSetLightAlphas(struct GLI_tdstLight_ *p_stLight, MTH_tdxReal xLittleAlpha, MTH_tdxReal xBigAlpha)
{
    p_stLight->xLittleAlpha = xLittleAlpha;
    p_stLight->xBigAlpha = xBigAlpha;
    p_stLight->xLittleTangent = tan((double)xLittleAlpha * 0.5f);
    p_stLight->xBigTangent = tan((double)xBigAlpha    * 0.5f);
}

/* 0x00416FE0 */
void GLI_vGetLightAlphas(struct GLI_tdstLight_* p_stLight, float* p_xLittleAlpha, float* p_xBigAlpha)
{
    *p_xLittleAlpha = p_stLight->xLittleAlpha;
    *p_xBigAlpha = p_stLight->xBigAlpha;
}

/* 0x00417000 */
short GLI_lGetLightType(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->lTypeOfLight;
}

/* 0x00417020 */
void GLI_xGetLightBackgroundColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
    *p_stColor = p_stLight->stBackgroundColor;
}

/* 0x00417050 */
unsigned char GLI_ucGetObjectLighted(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->ucObjectLighted;
}

/* 0x00417060 */
void GLI_vSetObjectLighted(struct GLI_tdstLight_ *p_stLight, unsigned char ucObjectLighted)
{
    p_stLight->ucObjectLighted = ucObjectLighted;
}

/* 0x00417070 */
float GLI_fn_xFogGetInfinite(struct GLI_tdstLight_* p_stLight)
{
    return p_stLight->xLittleAlpha;
}

/* 0x00417080 */
float GLI_fn_xFogGetBlendNear(struct GLI_tdstLight_* p_stLight)
{
    return p_stLight->xBigAlpha;
}

/* 0x00417090 */
MTH_tdxReal GLI_fn_xFogGetBlendFar(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->xIntensity_Min;
}

/* 0x00417010 */
void GLI_vSetLightType(struct GLI_tdstLight_* p_stLight, long lNewType)
{
    p_stLight->lTypeOfLight = (unsigned short)lNewType;
}

/* 0x004173C0 */
void GLI_vSendObjectToAmbientLight(struct GLI_tdstLight_ *p_stLight, void *p_vUnused, GEO_tdstColor *p_stColor)
{
    switch (p_stLight->ucIsAlpha)
    {
    case 1:
        p_stColor->xA += p_stLight->stColor.xA;
        break;
    case 0:
        p_stColor->xA += p_stLight->stColor.xA;
    case 2:
        p_stColor->xR += p_stLight->stColor.xR;
        p_stColor->xG += p_stLight->stColor.xG;
        p_stColor->xB += p_stLight->stColor.xB;
        break;
    }
}

struct GLI_tdstLight_ GLI_g_stIndividualParallelLight;

struct GLI_tdstLight_ GLI_g_stIndividualAmbientLight;

/* 0x004176E0 */
void GLI_fn_vAddIndividualLighting(struct GLD_tdstViewportAttributes_ *_p_stVpt, MTH3D_tdstVector *_p_stAmbientColor, MTH3D_tdstVector *_p_stDirection, MTH3D_tdstVector *_p_stColor)
{

    GLI_g_stIndividualAmbientLight.lTypeOfLight = GLI_C_lAmbientLight;
    MAT_fn_vSetIdentity(&GLI_g_stIndividualAmbientLight.stMatrix);
    GLI_g_stIndividualAmbientLight.b_lOnOff = 1;
    GLI_g_stIndividualAmbientLight.stColor.xR = _p_stAmbientColor->xX;
    GLI_g_stIndividualAmbientLight.stColor.xG = _p_stAmbientColor->xY;
    GLI_g_stIndividualAmbientLight.stColor.xB = _p_stAmbientColor->xZ;
    GLI_g_stIndividualAmbientLight.stColor.xA = 0.0f;
    GLI_g_stIndividualAmbientLight.stZBuffer.p_xZBufferMap = NULL;
    GLI_g_stIndividualAmbientLight.bValid = 1;
    GLI_g_stIndividualAmbientLight.bIsPainting = 0;
    GLI_g_stIndividualAmbientLight.bCreatesShadows = 0;
    GLI_vSetObjectLighted(&GLI_g_stIndividualAmbientLight, 2);
    if (gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport)
        return;
    gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = &GLI_g_stIndividualAmbientLight;
    GLI_g_stIndividualParallelLight.lTypeOfLight = GLI_C_lParallelLight;
    MAT_fn_vSetIdentity(&GLI_g_stIndividualParallelLight.stMatrix);
    GLI_g_stIndividualParallelLight.stMatrix.stTransformMatrix.stCol_2.xX = _p_stDirection->xX;
    GLI_g_stIndividualParallelLight.stMatrix.stTransformMatrix.stCol_2.xY = _p_stDirection->xY;
    GLI_g_stIndividualParallelLight.stMatrix.stTransformMatrix.stCol_2.xZ = _p_stDirection->xZ;
    GLI_g_stIndividualParallelLight.b_lOnOff = 1;
    GLI_g_stIndividualParallelLight.stColor.xR = _p_stColor->xX;
    GLI_g_stIndividualParallelLight.stColor.xG = _p_stColor->xY;
    GLI_g_stIndividualParallelLight.stColor.xB = _p_stColor->xZ;
    GLI_g_stIndividualParallelLight.stColor.xA = 0.0f;
    GLI_g_stIndividualParallelLight.stZBuffer.p_xZBufferMap = NULL;
    GLI_g_stIndividualParallelLight.bValid = 1;
    GLI_g_stIndividualParallelLight.bIsPainting = 0;
    GLI_g_stIndividualParallelLight.bCreatesShadows = 0;
    GLI_vSetObjectLighted(&GLI_g_stIndividualParallelLight, 2);
    if (gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport)
        return;
    gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = &GLI_g_stIndividualParallelLight;
}

MTH_tdxReal GLI_fn_xFogGetNear(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->xNear;
}

MTH_tdxReal GLI_fn_xFogGetFar(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->xFar;
}
