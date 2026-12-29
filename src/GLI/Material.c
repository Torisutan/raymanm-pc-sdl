#include "GLI/Material.h"
#include "GLI.h"
#include "GLI/mater_st.h"
#include "GLI/GLI_Defn.h"
#include "GLI/Texture.h"
#include "MTH/MTH_flt.h"
#include "GEO/GeoMem.h"

MTH_tdxReal gs_fCoefOfMultiplicationForScolledTextures;
MTH_tdxReal gs_fCoefOfMultiplicationForAnimatedTexture = MTH_C_ZERO;
unsigned long  gs_lActualRefreshNumberForScolledTextures = 0;
#define GLI_g_ulDefaultHandle70     (*(unsigned long *)&gs_fCoefOfMultiplicationForAnimatedTexture)


#include "GLI/light.h"

void __cdecl FUN_004150F0(ACP_tdxHandleOfMaterial _hMaterial, long bSwitch);
void __cdecl GLI_Material_fn_vInitMultiTexturePart(ACP_tdxHandleOfMaterial _hMaterial);

/* 0x00414C80 */
void __cdecl GLI_xCreateMaterial( ACP_tdxHandleOfMaterial *hMaterial )
{
    GEO_M_CPAMalloc( *hMaterial, struct GLI_tdstMaterial_ *, sizeof(struct GLI_tdstMaterial_), E_uwGEONotEnoughtMemory );

    (*hMaterial)->stAmbient.xR = MTH_C_ZERO;
    (*hMaterial)->stAmbient.xG = 0.1f;
    (*hMaterial)->stAmbient.xB = 0.1f;
    (*hMaterial)->stDiffuse.xR = 0.8f;
    (*hMaterial)->stDiffuse.xG = 0.8f;
    (*hMaterial)->stDiffuse.xB = 0.8f;
    (*hMaterial)->ulMaterialType = 0xFFFFFFFF;
    (*hMaterial)->ulCoefChangeCounter = 0;
    (*hMaterial)->ulMultiTextureType = 0;
    (*hMaterial)->p_stFistAnimatedTExtureNode = NULL;
    (*hMaterial)->p_stActualAnimatedTExtureNode = NULL;
    (*hMaterial)->uwNumberOfDisplayNode = 0;
    (*hMaterial)->xActualDisplayTimeSinceStartOfLastTexture = gs_fCoefOfMultiplicationForAnimatedTexture;
    (*hMaterial)->dwActualRefreshNumber = gs_lActualRefreshNumberForScolledTextures;
    GLI_vUnLockAnimatedTexture(*hMaterial);
    FUN_004150F0(*hMaterial, 1);
    GLI_Material_fn_vInitMultiTexturePart(*hMaterial);
}

/* 0x00415440 */
void GLI_Material_fn_vInitMultiTexturePart(ACP_tdxHandleOfMaterial _hVisualMat)
{
	GLI_tdstMultiMaterial *pst_MTM;
	GLI_tdstMultiMaterial *pst_LastMTM;
	unsigned long ulIndex;

	memset(_hVisualMat->a_stMultiMaterial, 0, sizeof(_hVisualMat->a_stMultiMaterial));
	pst_MTM = _hVisualMat->a_stMultiMaterial;
	pst_LastMTM = pst_MTM + 4;
	for (ulIndex = 0; pst_MTM < pst_LastMTM; pst_MTM++, ulIndex++)
	{
		pst_MTM->c_Operator = 0xff;
		pst_MTM->fScaleV = 1.0f;
		pst_MTM->fScaleU = 1.0f;
		pst_MTM->a2_fDynamicRot[0] = 1.0f;
		pst_MTM->a2_fSpeedRot2[0] = 1.0f;
		pst_MTM->a2_fSpeedRot[0] = 1.0f;
		pst_MTM->ulSetMaterialFunction = ulIndex;
	}
}

unsigned long DAT_005C02E4 = 0;                    /* 0x005C02E4 */
char DAT_008483C0[50][255];                   /* 0x008483C0 */

/* 0x00415740 */
void FUN_00415740(struct GLI_tdstMaterial_ *p_stMaterial)
{
    long i;
    unsigned long j;
    long bFound;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture && p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName[0] && DAT_005C02E4 < 50)
        {
            for (j = 0, bFound = 0; j < DAT_005C02E4 && !bFound; j++)
            {
                if (strcmp(DAT_008483C0[j], p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName) == 0)
                    bFound = 1;
            }
            if (!bFound)
                strcpy(DAT_008483C0[DAT_005C02E4++], p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName);
        }
    }
}

#include "GAM/PlayAnim.h"
#include "GEO.h"
#include "PO/POStruc.h"
#include "GLI/VisuS_st.h"


/* 0x00415840 */
void fn_vSetUnusedTextures(struct tdstEngineObject_ *hPerso)
{
    PO_tdstPhysicalObject *hPhysicalObject;
    tdxHandleToObjectsTablesList hObjectsTable;
    ACP_tdxHandleOfObject hObject;
    MTH_tdxReal xThreshold;
    unsigned long i;
    unsigned long j;

    hObjectsTable = hPerso->h_3dData->h_CurrentObjectsTable;
    for (i = 0; i < 1; i++)
    {
        hPhysicalObject = (PO_tdstPhysicalObject *)hObjectsTable->d_stObjectsTable[i].h_Target;
        if (hPhysicalObject != NULL)
        {
            GLI_vGetVisualSetLOD(hPhysicalObject->_hVisualSet, 0, &xThreshold, &hObject);
            for (j = 0; j < hObject->xNbElements; j++)
                FUN_00415740(((GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[j])->hVisualMaterial);
        }
    }
}

/* 0x004158A0 */
void FUN_004158A0(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xElement;
    ACP_tdxIndex xFace;
    GMT_tdxHandleToGameMaterial hMaterial;
    GEO_tdstElementIndexedTriangles *p_stElement;
    float *p_fAlpha;
    unsigned long ulFunction;
    long lStage;

    for (xElement = 0; xElement < hObject->xNbElements; xElement++)
    {
        if (hObject->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            p_stElement = (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement];
            if (hObject->d_dfVertexTransparency)
            {
                GEO_vGetGameMaterialOfIndexedTriangles(hObject, xElement, &hMaterial);
                for (lStage = 0; lStage < 1; lStage++)
                    ulFunction = ((struct GLI_tdstMaterial_ *)hMaterial)->a_stMultiMaterial[lStage].ulSetMaterialFunction;
                p_fAlpha = ((float **)hObject->d_dfVertexTransparency)[ulFunction];
                if (p_fAlpha)
                {
                    for (xFace = 0; xFace < p_stElement->xNbFaces; xFace++)
                    {
                        if (p_fAlpha[p_stElement->d_stListOfFacesTripled[xFace].a3_xIndex[0]] != 1.0
                            || p_fAlpha[p_stElement->d_stListOfFacesTripled[xFace].a3_xIndex[1]] != 1.0
                            || p_fAlpha[p_stElement->d_stListOfFacesTripled[xFace].a3_xIndex[2]] != 1.0)
                        {
                            p_stElement->ucUnknown31 = 0;
                            return;
                        }
                    }
                    p_stElement->ucUnknown31 = 1;
                }
                else
                    p_stElement->ucUnknown31 = 1;
            }
            else
                p_stElement->ucUnknown31 = 1;
        }
    }
}


#include "GLI/Specif/PC_DevInfo.h"
unsigned char g_bHasTextureAnimationFinished = 0;
unsigned char g_bTakeCareOfAnimationCoordination = 0;
unsigned char g_bOneShotAnim = 0;
float         g_BaseTimeForParticleAnimation;
struct tdstEngineObject_ *g_AlphabetCharacterPointer = NULL;

#include "GAM/PlayAnim.h"
#include "GEO.h"
#include "PO/POStruc.h"
#include "GLI/VisuS_st.h"

#include "GLI/Object.h"



/* 0x00414D20 */
void __cdecl GLI_xSetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	hMaterial->stAmbient = *p_stColor;
	hMaterial->ulCoefChangeCounter++;
}

/* 0x00414D50 */
void __cdecl GLI_xGetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stAmbient;
}


/* 0x00414D80 */
void __cdecl GLI_xSetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	hMaterial->stColor = *p_stColor;
	hMaterial->ulCoefChangeCounter++;
}

/* 0x00414DB0 */
void __cdecl GLI_xGetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stColor;
}


/* 0x00414DE0 */
void __cdecl GLI_xSetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	hMaterial->stDiffuse = *p_stColor;
	hMaterial->ulCoefChangeCounter++;
}

/* 0x00414E10 */
void __cdecl GLI_xGetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stDiffuse;
}


/* 0x00414E40 */
void __cdecl GLI_xGetMaterialType( ACP_tdxHandleOfMaterial hMaterial, unsigned long *xMType )
{
	*xMType = hMaterial->ulMaterialType;
}

/* 0x00414E50 */
void __cdecl GLI_xSetMaterialType( ACP_tdxHandleOfMaterial hMaterial, unsigned long xMType )
{
	hMaterial->ulMaterialType = xMType;
}

/* 0x00414E60 */
void __cdecl GLI_vSetMaterialAsChromed ( ACP_tdxHandleOfMaterial hMaterial , long bChromed )
{
    if (bChromed != 0) {
        hMaterial->ulMaterialType &= (GLI_C_lAllIsEnable - GLI_C_lIsNotChromed);
    } else {
        hMaterial->ulMaterialType |= GLI_C_lIsNotChromed;
    }
}


/* 0x00414E80 */
void __cdecl GLI_xSetMaterialTexture( ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_ *p_stTexture )
{
	hMaterial->a_stMultiMaterial[0].pst_Texture = p_stTexture;
	hMaterial->a_stMultiMaterial[0].c_UVSource = 0;
	hMaterial->a_stMultiMaterial[0].c_ColorOperator = 2;
	if (p_stTexture)
	{
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x40)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 8;
			return;
		}
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x20)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 1;
			return;
		}
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x80)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 0;
			return;
		}
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x100)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 5;
			return;
		}
		if (p_stTexture->ulTextureCaps & 8)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 3;
			return;
		}
		if (p_stTexture->ulTextureCaps & 0x200)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 3;
			return;
		}
	}
	hMaterial->a_stMultiMaterial[0].c_Operator = 2;
}

/* 0x00414EE0 */
void __cdecl GLI_xSetMaterialTextureScrollingCoef( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed )
{
	double dUSpeed, dVSpeed;

	dUSpeed = fUSpeed;
	if ((double)dUSpeed != MTH_C_ZERO)
	{
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = (double)dUSpeed;
		hMaterial->a_stMultiMaterial[0].c_Flags |= 2;
	}
	else
	{
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = (double)dUSpeed;
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~2;
		hMaterial->a_stMultiMaterial[0].c_Flags |= 0x10;
	}
	dVSpeed = fVSpeed;
	if ((double)dVSpeed != MTH_C_ZERO)
	{
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] = (double)dVSpeed;
		hMaterial->a_stMultiMaterial[0].c_Flags |= 4;
	}
	else
	{
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] = (double)dVSpeed;
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~4;
		hMaterial->a_stMultiMaterial[0].c_Flags |= 0x10;
	}
}

/* 0x00414F30 */
void __cdecl GLI_xSetMaterialTextureDecalage( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed )
{
	if (bSwitch)
	{
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = hMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[0] = fUSpeed;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] = hMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[1] = fVSpeed;
		if ((fUSpeed != MTH_C_ZERO) || (fVSpeed != MTH_C_ZERO))
			hMaterial->a_stMultiMaterial[0].c_Flags |= 0x10;
	}
}

/* 0x00414FD0 */
void __cdecl GLI_xSetMaterialTextureScrollingOnOff( ACP_tdxHandleOfMaterial hMaterial,long bSwitch)
{
	if (bSwitch
	    && MTH_M_bEqual(hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0], MTH_C_ZERO)
	    && MTH_M_bEqual(hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1], MTH_C_ZERO))
		return;
	switch (bSwitch)
	{
	case 0:
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~0x16;
		break;
	case 1:
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~0x10;
		break;
	case 2:
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~6;
		break;
	}
}

/* 0x00415020 */
long __cdecl GLI_lGetMaterialNumberOfAnimatedTexture( ACP_tdxHandleOfMaterial hMaterial )
{
	return hMaterial->uwNumberOfDisplayNode;
}

/* 0x00415030 */
long __cdecl GLI_lGetCurrentAnimatedTextureNumber( ACP_tdxHandleOfMaterial hMaterial )
{
	GLI_tdstAnimatedTextureNode *p_Node;
	long lNumber = 1;

	p_Node = hMaterial->p_stFistAnimatedTExtureNode;
	while (p_Node != hMaterial->p_stActualAnimatedTExtureNode)
	{
		lNumber ++;
		p_Node = p_Node->p_stNextDisplayNode ;
	}
	if (p_Node == hMaterial->p_stActualAnimatedTExtureNode)
		return lNumber;
	else
		return 0;
}

/* 0x004150D0 */
void __cdecl GLI_vLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial)
{
	_hMaterial->uwFlags |= 1;
}

/* 0x004150E0 */
void __cdecl GLI_vUnLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial)
{
	_hMaterial->uwFlags &= ~1;
}

/* 0x004150F0 */
void __cdecl FUN_004150F0(ACP_tdxHandleOfMaterial _hMaterial, long bSwitch)
{
	if (bSwitch)
		_hMaterial->uwFlags |= 2;
	else
		_hMaterial->uwFlags &= ~2;
}

/* 0x00415110 */
unsigned long __cdecl FUN_00415110(ACP_tdxHandleOfMaterial _hMaterial)
{
	return _hMaterial->uwFlags;
}

/* 0x00414F90 */
void __cdecl GLI_xGetMaterialTextureScrollingCoef(ACP_tdxHandleOfMaterial hMaterial, long lNumberOfTexture, long * p_bSwitch, MTH_tdxReal * p_fUSpeed, MTH_tdxReal * p_fVSpeed)
{
    *p_fUSpeed = hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0];
    *p_fVSpeed = hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1];
    if (hMaterial->a_stMultiMaterial[0].c_Flags & 6)
    {
        *p_bSwitch = 1;
    }
    else
    {
        if (hMaterial->a_stMultiMaterial[0].c_Flags & 0x10)
        {
            *p_bSwitch = 2;
        }
        else
        {
            *p_bSwitch = 0;
        }
    }
}

/* 0x00415120 */
void __cdecl GLI_vRefreshAllCyclingTextures(MTH_tdxReal fCoef)
{
    gs_fCoefOfMultiplicationForScolledTextures  = fCoef;
    gs_fCoefOfMultiplicationForAnimatedTexture  = gs_fCoefOfMultiplicationForAnimatedTexture + fCoef;
    gs_lActualRefreshNumberForScolledTextures = gs_lActualRefreshNumberForScolledTextures + 1;
}

extern float g_AGO_AnimTimeScale;                        /* 0x0079CCC8 */

/* 0x00415150 */
void FUN_00415150(ACP_tdxHandleOfMaterial hMaterial)
{
    GLI_tdstMultiMaterial *p_stStage;
    unsigned long ulSavedMaterialType;
    unsigned long ulNbSteps;
    double xCos;
    float xSin, xTmp;
    double xDisplayTime;
    unsigned char c_Flags;

    if (hMaterial->dwActualRefreshNumber != gs_lActualRefreshNumberForScolledTextures)
    {
        p_stStage = hMaterial->a_stMultiMaterial - 1;
        do
        {
            c_Flags = (++p_stStage)->c_Flags;
            if (c_Flags & 2)
                p_stStage->a2_fDynamicTrans[0] += (double)gs_fCoefOfMultiplicationForScolledTextures * p_stStage->a2_fSpeedTrans[0];
            if (c_Flags & 4)
                p_stStage->a2_fDynamicTrans[1] += (double)gs_fCoefOfMultiplicationForScolledTextures * p_stStage->a2_fSpeedTrans[1];
            if (c_Flags & 8)
            {
                ulNbSteps = (long)((double)gs_fCoefOfMultiplicationForScolledTextures + 0.5f);
                switch (ulNbSteps)
                {
                    default:
                        xCos = 1.0f;
                        xSin = 0.0f;
                        while (ulNbSteps >= 2)
                        {
                            float xC = p_stStage->a2_fSpeedRot2[0];
                            float xS = p_stStage->a2_fSpeedRot2[1];

                            xTmp = xC * xCos - (double)xS * xSin;
                            xSin = (double)xC * xSin + xS * xCos;
                            xCos = xTmp;
                            ulNbSteps -= 2;
                        }
                        while (ulNbSteps >= 1)
                        {
                            float xC = p_stStage->a2_fSpeedRot[0];
                            float xS = p_stStage->a2_fSpeedRot[1];
                            float xT = xC * xCos - (double)xS * xSin;
                            xSin = (double)xC * xSin + xS * xCos;
                            xCos = xT;
                            ulNbSteps -= 1;
                        }
                        break;
                    case 2:
                        xCos = p_stStage->a2_fSpeedRot2[0];
                        xSin = p_stStage->a2_fSpeedRot2[1];
                        break;
                    case 1:
                        xCos = p_stStage->a2_fSpeedRot[0];
                        xSin = p_stStage->a2_fSpeedRot[1];
                        break;
                }
                xTmp = xCos * p_stStage->a2_fDynamicRot[0] - (double)xSin * p_stStage->a2_fDynamicRot[1];
                p_stStage->a2_fDynamicRot[1] = (double)xSin * p_stStage->a2_fDynamicRot[0] + xCos * p_stStage->a2_fDynamicRot[1];
                p_stStage->a2_fDynamicRot[0] = xTmp;
            }
        } while (c_Flags & 0x40);

        if (hMaterial->a_stMultiMaterial[0].pst_Texture && hMaterial->uwNumberOfDisplayNode > 1 && !(hMaterial->uwFlags & 1))
        {
            g_bHasTextureAnimationFinished = 0;
            if (g_bTakeCareOfAnimationCoordination)
            {
                hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stFistAnimatedTExtureNode;
                xDisplayTime = (double)hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * GLI_g_stCaps.xRefreshRate * g_AGO_AnimTimeScale;
                while ((double)gs_fCoefOfMultiplicationForAnimatedTexture - g_BaseTimeForParticleAnimation > xDisplayTime)
                {
                    g_BaseTimeForParticleAnimation += xDisplayTime;
                    if (hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode)
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode;
                    else
                    {
                        if (g_bOneShotAnim)
                        {
                            g_bHasTextureAnimationFinished = 1;
                            break;
                        }
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stFistAnimatedTExtureNode;
                    }
                    xDisplayTime = (double)hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * GLI_g_stCaps.xRefreshRate * g_AGO_AnimTimeScale * 0.75f;
                }
            }
            else if (MTH_M_bGreaterZero(hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime))
            {
                xDisplayTime = (double)hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * GLI_g_stCaps.xRefreshRate;
                while ((double)gs_fCoefOfMultiplicationForAnimatedTexture - hMaterial->xActualDisplayTimeSinceStartOfLastTexture > xDisplayTime)
                {
                    hMaterial->xActualDisplayTimeSinceStartOfLastTexture += xDisplayTime;
                    if (hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode)
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode;
                    else
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stFistAnimatedTExtureNode;
                    xDisplayTime = (double)hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * GLI_g_stCaps.xRefreshRate;
                }
            }
            GLI_xGetMaterialType(hMaterial, &ulSavedMaterialType);
            GLI_xSetMaterialTexture(hMaterial, hMaterial->p_stActualAnimatedTExtureNode->p_stTexture);
            GLI_xSetMaterialType(hMaterial, ulSavedMaterialType);
        }
    }
    if (!g_bTakeCareOfAnimationCoordination)
        hMaterial->dwActualRefreshNumber = gs_lActualRefreshNumberForScolledTextures;
}

/* 0x00415490 */
struct GLI_tdstTexture_ *__cdecl FUN_00415490(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex)
{
	return _hVisualMat->a_stMultiMaterial[_lIndex].pst_Texture;
}

/* 0x004154A0 */
long __cdecl GLI_Material_fn_lSetTextureOp(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex, long _lTextureOp)
{
	if (_lIndex >= 0 && _lIndex < 4)
	{
		_hVisualMat->a_stMultiMaterial[_lIndex].c_Operator = (unsigned char)_lTextureOp;
		return 1;
	}
	return 0;
}

/* 0x004154D0 */
long __cdecl FUN_004154D0(ACP_tdxHandleOfMaterial _hMaterial)
{
	if (_hMaterial && (FUN_00415110(_hMaterial) & 0xC) == 0xC)
		return 1;
	return 0;
}

/* 0x00415500 */
long __cdecl FUN_00415500(ACP_tdxHandleOfMaterial _hMaterial)
{
	if (_hMaterial && (FUN_00415110(_hMaterial) & 0x14) == 0x14)
		return 1;
	return 0;
}

/* 0x00415530 */
long __cdecl FUN_00415530(ACP_tdxHandleOfMaterial _hMaterial)
{
	if (_hMaterial && (FUN_00415110(_hMaterial) & 4))
		return 1;
	return 0;
}

/* 0x00415550 */
unsigned long __cdecl FUN_00415550(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex)
{
	return _hVisualMat->a_stMultiMaterial[_lIndex].c_Operator;
}

/* 0x00415570 */
void FUN_00415570(struct GLI_tdstMaterial_ *p_stMaterial)
{
    long i;
    GLI_tdstMultiMaterial *p_stStage;
    double fSpeedU, fAngle;
    MTH_tdxReal fSin;
    double dSpeedU, dSpeedV;
    unsigned long ulU, ulV, ulR;

    p_stStage = p_stMaterial->a_stMultiMaterial;
    for (i = 0; i < 4; i++, p_stStage++)
    {
        fSpeedU = p_stStage->a2_fSpeedTrans[0];
        ulU = (unsigned long)p_stStage->a2_fDynamicTrans[0];
        dSpeedV = p_stStage->a2_fSpeedTrans[1];
        ulV = (unsigned long)p_stStage->a2_fDynamicTrans[1];
        ulR = (unsigned long)p_stStage->a2_fSpeedRot[0];
        fAngle = p_stStage->a2_fSpeedRot[1];
        p_stStage->a2_fSpeedTrans[0] = 0.0f;
        p_stStage->a2_fDynamicTrans[0] = 0.0f;
        p_stStage->a2_fSpeedTrans[1] = 0.0f;
        p_stStage->a2_fDynamicTrans[1] = 0.0f;
        p_stStage->a2_fSpeedRot[0] = 1.0f;
        p_stStage->a2_fSpeedRot[1] = 0.0f;
        dSpeedU = fSpeedU;
        if ((double)dSpeedU != 0.0f)
        {
            if ((double)ulU != 0.0f)
            {
                dSpeedU = (double)dSpeedU / GLI_g_stCaps.xRefreshRate * 0.001f;
                p_stStage->a2_fSpeedTrans[0] = p_stStage->a2_fDynamicTrans[0] = dSpeedU;
                p_stStage->c_Flags |= 2;
            }
            else
            {
                p_stStage->c_Flags |= 0x10;
                p_stStage->a2_fSpeedTrans[0] = p_stStage->a2_fDynamicTrans[0] = dSpeedU;
            }
        }
        if ((double)dSpeedV != 0.0f)
        {
            if ((double)ulV != 0.0f)
            {
                dSpeedV = (double)dSpeedV / GLI_g_stCaps.xRefreshRate * 0.001f;
                p_stStage->a2_fSpeedTrans[1] = p_stStage->a2_fDynamicTrans[1] = dSpeedV;
                p_stStage->c_Flags |= 4;
            }
            else
            {
                p_stStage->c_Flags |= 0x10;
                p_stStage->a2_fSpeedTrans[1] = p_stStage->a2_fDynamicTrans[1] = dSpeedV;
            }
        }
        if (fAngle != 0.0f)
        {
            fAngle *= 3.14159265f;
            p_stStage->a2_fSpeedRot[1] = fSin = sin(fAngle);
            if (fSin != 0.0f)
            {
                if ((double)ulR != 0.0f)
                {
                    fAngle = fAngle / GLI_g_stCaps.xRefreshRate * 0.001f;
                    p_stStage->a2_fDynamicRot[0] = 1.0f;
                    p_stStage->a2_fDynamicRot[1] = 0.0f;
                    p_stStage->c_Flags |= 8;
                    p_stStage->a2_fSpeedRot[0] = cos(fAngle);
                    p_stStage->a2_fSpeedRot[1] = sin(fAngle);
                    fAngle += fAngle;
                    p_stStage->a2_fSpeedRot2[0] = cos(fAngle);
                    p_stStage->a2_fSpeedRot2[1] = sin(fAngle);
                }
                else
                {
                    p_stStage->a2_fDynamicRot[0] = p_stStage->a2_fSpeedRot[0] = cos(fAngle);
                    p_stStage->a2_fDynamicRot[1] = fSin;
                    p_stStage->c_Flags |= 0x10;
                }
            }
        }
        if (!(p_stStage->c_Flags & 0x40))
            break;
    }
}

/* 0x00415060 */
void __cdecl GLI_vSetCurrentAnimatedTextureNumber(ACP_tdxHandleOfMaterial hMaterial, long lTextureNumber)
{
    GLI_tdstAnimatedTextureNode *p_Node;
    long lNumber = 1;

    p_Node = hMaterial->p_stFistAnimatedTExtureNode;
    while (p_Node && lNumber != lTextureNumber)
    {
        lNumber++;
        p_Node = p_Node->p_stNextDisplayNode;
    }
    hMaterial->p_stActualAnimatedTExtureNode = p_Node ? p_Node : hMaterial->p_stFistAnimatedTExtureNode;
    GLI_xGetMaterialType(hMaterial, &lNumber);
    GLI_xSetMaterialTexture(hMaterial, hMaterial->p_stActualAnimatedTExtureNode->p_stTexture);
    GLI_xSetMaterialType(hMaterial, lNumber);
}

void __cdecl GLI_xGetMaterialSpecularCoef(ACP_tdxHandleOfMaterial hMaterial, long *p_lSpecularExponent, struct GEO_tdstColor_ *p_stColor)
{
}

void __cdecl GLI_xSetMaterialSpecularCoef(ACP_tdxHandleOfMaterial hMaterial, long lSpecularExponent, struct GEO_tdstColor_ *p_stColor)
{
}
