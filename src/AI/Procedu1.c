#include <SDL3/SDL_stdinc.h>
#include "GAM/Edition.h"
#include "FON/FonPub.h"
#include "COL/COL.h"
#include <string.h>
#include "AI/Procedu1.h"
#include "AI.h"
#include "AI/Specif/PC_Procedur.h"
#include "AI/Action.h"
#include "AI/ProtProc.h"
#include "AI/AI_Struc.h"
#include "AI/DsgMem.h"
#include "GAM.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Actions/StdGame.h"
#include "GLI/Specif/PC_Globals.h"
#include "AI/ProtVar.h"
#include "GAM/GameEng.h"
#include "AI/StrIntel.h"
#include "AI/EnumType.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GAM/Actions/CollSet.h"
#include "ERM/CpaError.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "AI/DataRay2.h"
#include "AI/Procedur.h"
#include "AI/GSParam.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ToolCam.h"
#include "AI/CAM_Tool.h"
#include "GAM/TYPECAM.H"
#include "SPO.h"
#include "GAM/Actions/MSMag.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MSPrtSrc.h"
#include "GAM/effect.h"
#include "GAM/Actions/MSSound.h"
#include "SND/sndtype.h"
#include "SND/sndreal.h"
#include "GAM/HitPts.h"
#include "GAM/Caps.h"
#include "GLI/Camera.h"
#include "GLI/light.h"
#include "GAM/Micros.h"
#include "MEC/MECPfm.h"
#include "AI/WPgraphe.h"
#include "GAM/Actions/MSlight.h"
#include "AI/CAM_Tool.h"
#include "GEO/GeoObj.h"
#include "MEC/DNMSurSt.h"
#include "MEC/MECTools.h"
#include "GMT/GmtFunct.h"
#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "MTH/MTH_flt.h"
#include "AI/ActTable.h"
#include "AI/Intell.h"
#include "MEC/MecBase.h"
#include "GAM/Clock.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Def.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/PlayAnim/Anim.h"
#include "GAM/MainChar.h"
#include "GAM/Family.h"
#include "GAM/Actions/Brain.h"
#include "FIL/Specif/PC_File.h"
#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieDef.h"
#include "GAM/Actions/3dData.h"
#include "AI/AITools.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH2D.h"
#include "GEO.h"
#include "POS.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtSyst.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"
#include "AI/CFast.h"
#include "MGT/MGTProto.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"
#include "GLI/watrplan.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "MEC.h"
#include "GAM/Objinit.h"
#include "GAM/ia_dnm.h"
#include "GAM/ObjsTbls.h"
#include "GAM/ChanList.h"
#include "GAM/Actions/3dData.h"
#include "AI/ActConst.h"
#include "AI/DsgMem.h"
#include "GLI/Material.h"
#include "AGO/AGO_pub.h"
#include "GAM/GamOpt.h"
#include "AI/GSParam.h"
#include "SND/sound3D.h"
#include "GAM/Basic.h"
#include "GAM/Actions/SectInfo.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Element.h"
#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "GAM/PlayAnim.h"
#include "AI/CAM_Base.h"
#include "HIE/HieSpObj.h"
#include "RAY/Specif/PC_Light.h"
#include "SPO/HieExt.h"
#include "GAM/TextFrmt.h"
#include "MOR/MOR.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/InitRast.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/dnmdynam.h"
#include "GAM/Micros.h"
#include "SND/sndldbin.h"
#include "SND/Specif/PC_Sndldbin.h"
#include "MTH/MTH_Real.h"
#include "GAM/Specif/PC_SaveSlot.h"
#include "GLI/Memory.h"
#include "GAM/STRUCTUR/Objects.h"
#include "POS/PosPubSt.h"
#include "IPT/IPT_Str.h"
#include "COL/CollObj.h"
#include "GAM/ZdxStuff.h"
#include "GAM/GameDisp.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "IPT/IPT_Pad.h"
#include "Mat/matsp.h"
#include "Mat/matsprot.h"
#include "TXT/DisplayText.h"

extern void AI_vComputeNewRotationMatrix(MAT_tdstTransformation* hMatrix, MTH3D_tdstVector stImposedAxis, MTH3D_tdstVector stProposedAxis, unsigned short uwMode);





/* 0x004C8A80 */
tdstNodeInterpret *fn_p_stCustomBitsProc(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *hNewSuperObjPerso;
    unsigned long ulCurrentBits;
    MS_tdxHandleToStandardGame hStdGame;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    hStdGame = M_GetMSHandle(hNewSuperObjPerso,StandardGame);

    M_EvalNextParameter(&stParam);
    switch ( eProcedureId )
    {
    case eProc_ChangeOneCustomBit:
        {
            short wBit = (short)(M_GetSetParam_lValue(&stParam) - 1);
            unsigned char bSet;
            unsigned long ulMask;

            M_EvalNextParameter(&stParam);
            bSet = (M_GetSetParam_lValue(&stParam) != 0);
            if ( wBit < 32 )
            {
                ulMask = 1 << wBit;
                ulCurrentBits = fn_ulStandardGameGetCustomBits(hStdGame);
                if ( bSet )
                    ulCurrentBits |= ulMask;
                else
                    ulCurrentBits &= ~ulMask;
                fn_vStandardGameSetCustomBits(hStdGame, ulCurrentBits);
            }
            else
            {
                ulMask = 1 << (wBit - 32);
                ulCurrentBits = fn_ulStandardGameGetAICustomBits(hStdGame);
                if ( bSet )
                    ulCurrentBits |= ulMask;
                else
                    ulCurrentBits &= ~ulMask;
                fn_vStandardGameSetAICustomBits(hStdGame, ulCurrentBits);
            }
        }
        break;

    case eProc_ChangeManyCustomBits:
    case eProc_ChangeManyCustomBitsExtended:
        {
            unsigned long ulBitMask, ulNewBits;
            ulBitMask = M_GetSetParam_lValue(&stParam);
            M_EvalNextParameter(&stParam);
            ulNewBits = M_GetSetParam_lValue(&stParam);

            if ( eProcedureId == eProc_ChangeManyCustomBits )
                ulCurrentBits = fn_ulStandardGameGetCustomBits(hStdGame);
            else
                ulCurrentBits = fn_ulStandardGameGetAICustomBits(hStdGame);

            ulCurrentBits &= ~ulBitMask;
            ulCurrentBits |= ulNewBits & ulBitMask;

            if ( eProcedureId == eProc_ChangeManyCustomBits )
                fn_vStandardGameSetCustomBits(hStdGame, ulCurrentBits);
            else
                fn_vStandardGameSetAICustomBits(hStdGame, ulCurrentBits);
        }
        break;

    default:
        break;
    }
    return p_stTree;
}

/* 0x004C8BC0 */
tdstNodeInterpret* fn_p_stCustomValuesProc(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject* hNewSuperObjPerso;
    short xIndex;
    double xValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch ((int)eProcedureId) {
    case eProc_ChangeOneCustomFloat:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vStandardGameSetCustomFloatSO(hNewSuperObjPerso, xIndex, xValue = stParam.uParam.xValue);
        break;
    case eProc_ChangeOneCustomLong:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vStandardGameSetCustomLongSO(hNewSuperObjPerso, xIndex, stParam.uParam.lValue);
        break;
    case eProc_ChangeOneCustomVector: {
            MTH3D_tdstVector stTmpVec;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stTmpVec = stParam.uParam.stVectorValue;
        fn_vStandardGameSetCustomVectorSO(hNewSuperObjPerso, xIndex, &stTmpVec);
        } break;
    }
    return p_stTree;
}

/* 0x004C8CE0 */
tdstNodeInterpret* fn_p_stChangeTextDefaultColor(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    float xR;
    float xG;
    tdstGetSetParam stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xR = (double)stParam.uParam.lValue * (float)(1.0f / 255.0f);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xG = (double)stParam.uParam.lValue * (float)(1.0f / 255.0f);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    TXT_ChangeDefaultColor(xR, xG, (double)stParam.uParam.lValue * (float)(1.0f / 255.0f));
    return p_stTree;
}

/* 0x004C8D60 */
tdstNodeInterpret *fn_p_stCreateTextWithFormat(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	char *szStringFormat, *szStringDest, *szTmp;
	char szFormatedText[FON_C_ulSizeOfText];
	char szNumTmp[48];
	unsigned char ucNbParam = 0;
	unsigned char i;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	switch (eProcedureId)
	{
	case eProc_CreateTextWithParamFormat:
		ucNbParam = 1;
		break;
	case eProc_CreateTextWith2ParamsFormat:
		ucNbParam = 2;
		break;
	}
	szFormatedText[0] = 0;
	M_EvalNextParameter(&stParam);
	szStringDest = fn_szGetStringFromTextOrStringParam(&stParam);
	M_EvalNextParameter(&stParam);
	szStringFormat = fn_szGetStringFromTextOrStringParam(&stParam);
	for (i = 0; i < ucNbParam; i++)
	{
		szTmp = strstr(szStringFormat, "%");
		SDL_strlcat(szFormatedText, szStringFormat, SDL_min(sizeof(szFormatedText), strlen(szFormatedText) + (szTmp - szStringFormat) + 1));
		szStringFormat = szTmp + 2;
		M_EvalNextParameter(&stParam);
		switch (M_GetSetParam_Type(&stParam))
		{
		case E_vt_Integer:
			sprintf(szNumTmp, "%ld", M_GetSetParam_lValue(&stParam));
			SDL_strlcat(szFormatedText, szNumTmp, sizeof(szFormatedText));
			break;
		case E_vt_Float:
			sprintf(szNumTmp, "%.3f", M_GetSetParam_xValue(&stParam));
			SDL_strlcat(szFormatedText, szNumTmp, sizeof(szFormatedText));
			break;
		case E_vt_String:
		case E_vt_Text:
			SDL_strlcat(szFormatedText, fn_szGetStringFromTextOrStringParam(&stParam), sizeof(szFormatedText));
			break;
		}
	}
	strcpy(szStringDest, szFormatedText);
	return p_stTree;
}

/* 0x004C8F70 */
tdstNodeInterpret *fn_p_stStringProc(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	short wAffectedPos, wNewCharacter;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	char *pszString = NULL;
	short wStringLength = 0;

	M_EvalNextParameter(&stParam);
	if (eProcedureId != eProc_ChangeLanguage)
	{
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		if (pszString != NULL)
			wStringLength = (short)strlen(pszString);
		M_EvalNextParameter(&stParam);
	}
	wAffectedPos = (short)M_GetSetParam_lValue(&stParam);

	switch (eProcedureId)
	{
	case eProc_ChangeLanguage:
		g_stEngineStructure.ucCurrentLanguage = (unsigned char)wAffectedPos;
		GAM_fn_vWriteStringInUbiIniFile("RaymanM", "Language", g_stEngineStructure.p_stLanguageTable[g_stEngineStructure.ucCurrentLanguage].szLanguageCode);
		break;
	case eProc_StringAddChar:
	case eProc_StringReplaceChar:
		/* Rayman Arena writes at the end of the text too: the text grows, whichever of the two it is */
		if (GAM_g_eEdition == GAM_eRaymanArena && pszString != NULL && wAffectedPos == wStringLength)
			eProcedureId = eProc_StringAddChar;
		else if (wAffectedPos >= wStringLength)
			wAffectedPos = -1;
		if (wAffectedPos >= 0)
		{
			M_EvalNextParameter(&stParam);
			wNewCharacter = (short)M_GetSetParam_lValue(&stParam);
			pszString += wAffectedPos;
			if (eProcedureId == eProc_StringAddChar && wStringLength + 1 >= FON_C_ulSizeOfText)
				break;
			if (eProcedureId == eProc_StringAddChar)
				memmove(pszString + 1, pszString, wStringLength - wAffectedPos + 1);
			*pszString = (char)wNewCharacter;
		}
		break;
	case eProc_StringRemoveChar:
		if (wAffectedPos >= 0 && wAffectedPos < wStringLength)
		{
			pszString += wAffectedPos;
			memmove(pszString, pszString + 1, wStringLength - wAffectedPos);
		}
		break;
	}
	return p_stTree;
}

/* 0x004C9140 */
tdstNodeInterpret *fn_p_stRealToText(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	char *pszString;
	char cFormater[32];
	float xValue;
	long lPrecision;

	M_EvalNextParameter(&stParam);
	pszString = fn_szGetStringFromTextOrStringParam(&stParam);
	M_EvalNextParameter(&stParam);
	xValue = M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	lPrecision = M_GetSetParam_Type(&stParam) == E_vt_Float ? (long)M_GetSetParam_xValue(&stParam) : M_GetSetParam_lValue(&stParam);
	sprintf(cFormater, "%%.%ldf", lPrecision);
	snprintf(pszString, FON_C_ulSizeOfText, cFormater, xValue);
	return p_stTree;
}

/* 0x004C9370 */
tdstNodeInterpret *fn_p_stCollideReinitCommunicationProc(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	HIE_tdstSuperObject *hNewSuperObjPerso = p_SuperObjPerso;
	MS_tdxHandleToCollSet hCollSet;
	short wIndex;
	MTH3D_tdstVector stVector;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
	hCollSet = M_GetMSHandle(hNewSuperObjPerso, CollSet);
	fn_vCollSetSetColliderType(hCollSet, 0);
	fn_vCollSetSetColliderPriority(hCollSet, 0);
	for (wIndex = 0; wIndex < 2; wIndex++)
		fn_vCollSetSetColliderActor(hCollSet, wIndex, NULL);
	for (wIndex = 0; wIndex < 2; wIndex++)
	{
		MTH3D_M_vNullVector(&stVector);
		fn_vCollSetSetColliderVector(hCollSet, wIndex, &stVector);
	}
	for (wIndex = 0; wIndex < 2; wIndex++)
		fn_vCollSetSetColliderReal(hCollSet, wIndex, 0.0f);
	return p_stTree;
}

/* 0x004C9460 */
tdstNodeInterpret* fn_p_st3DProc_ForReorientation(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
	tdstGetSetParam stParam;
	tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
	HIE_tdstSuperObject* hNewSuperObjPerso = p_SuperObjPerso;
	HIE_tdstSuperObject* hChannelSuperObject = NULL;
	HIE_tdstSuperObject* hCharSO;
	unsigned char uwChannel = C_ucUnknownChannel;
	unsigned char uwSecondaryMode;
	MTH3D_tdstVector stImposedAxis, stProposedAxis, stGlobalTranslation, stInducedTranslation;
	unsigned char bTranslationChanged = 0;
	unsigned char bGlobalVectors = 1;
	MTH3D_tdstVector stTmp;
	HIE_tdstSuperObject* hChild;
	MAT_tdstTransformation* hMatrix;

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
	hCharSO = hNewSuperObjPerso;
	switch (eProcedureId)
	{
	case eProc_SetFullModuleOrientationWithOffset:
	case eProc_SetFullModuleOrientation:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		uwChannel = M_GetSetParam_ucValue(&stParam);
		if (uwChannel == C_ucUnknownChannel)
			return fn_p_stSwapNextParameter(p_stTree);
		hChannelSuperObject = (uwChannel <= M_GetMSHandle(hNewSuperObjPerso, 3dData)->ulNumberOfChannels) ? fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso, 3dData)->hArrayOfChannels, uwChannel) : NULL;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		bGlobalVectors = M_GetSetParam_ucValue(&stParam);
		bTranslationChanged |= (eProcedureId == eProc_SetFullModuleOrientationWithOffset);
	case eProc_SetFullPersoOrientation:
	case eProc_SetFullPersoOrientationWithOffset:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stImposedAxis = M_GetSetParam_stVectorValue(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stProposedAxis = M_GetSetParam_stVectorValue(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		uwSecondaryMode = M_GetSetParam_ucValue(&stParam);
		bTranslationChanged |= (eProcedureId == eProc_SetFullPersoOrientationWithOffset);
		if (bTranslationChanged)
		{
			p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
			stGlobalTranslation = M_GetSetParam_stVectorValue(&stParam);
		}
		break;
	default:
		return p_stTree;
	}
	HIE_fn_vUpdateGlobalMatrix(hNewSuperObjPerso);
	if (uwChannel != C_ucUnknownChannel)
	{
		if (!bGlobalVectors)
		{
			hMatrix = hNewSuperObjPerso->hGlobalMatrix;
			MAT_fn_vApplyOnVector(&stImposedAxis, hMatrix, &stImposedAxis);
			MAT_fn_vApplyOnVector(&stProposedAxis, hMatrix, &stProposedAxis);
		}
		if (hChannelSuperObject)
			hNewSuperObjPerso = hChannelSuperObject;
	}
	hMatrix = hNewSuperObjPerso->hGlobalMatrix;
	if (bTranslationChanged)
		MAT_fn_vApplyOnVector(&stInducedTranslation, hMatrix, &stGlobalTranslation);
	AI_vComputeNewRotationMatrix(hMatrix, stImposedAxis, stProposedAxis, uwSecondaryMode);
	if (bTranslationChanged)
	{
		MAT_fn_vApplyOnVector(&stTmp, hMatrix, &stGlobalTranslation);
		MTH3D_M_vSubVector(&stInducedTranslation, &stInducedTranslation, &stTmp);
		POS_fn_vGetTranslationVector(hMatrix, &stGlobalTranslation);
		MTH3D_M_vAddVector(&stGlobalTranslation, &stGlobalTranslation, &stInducedTranslation);
		POS_fn_vSetTranslationVector(hMatrix, &stGlobalTranslation);
	}
	fn_vUpdateSuperObjectAfter3DChanges(hNewSuperObjPerso, hMatrix, bTranslationChanged ? &stGlobalTranslation : NULL, (ACP_tdxBool)(uwChannel == C_ucUnknownChannel));
	for (hChild = hNewSuperObjPerso->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
		HIE_fn_vInvalidateHierarchy(hChild);
	if (uwChannel != C_ucUnknownChannel)
		fn_v3dDataSetAnimMatrixHasChanged(M_GetMSHandle(hCharSO, 3dData));
	return p_stTree;
}

/* 0x004C9840 */
void AI_vComputeNewRotationMatrix(MAT_tdstTransformation* hMatrix, MTH3D_tdstVector stImposedAxis, MTH3D_tdstVector stProposedAxis, unsigned short uwMode)
{
	MTH3D_tdstVector stI, stJ, stK, stTmp;

	MAT_fn_vGetRotationVectors(hMatrix, &stI, &stJ, &stK);
	if ( MTH3D_M_bIsNullVector(&stImposedAxis) )
	{
		switch ( uwMode )
		{
		default:
			break;
		case 0:
		case 1:
			stImposedAxis = stJ;
			break;
		case 2:
		case 3:
			stImposedAxis = stK;
			break;
		case 4:
		case 5:
			stImposedAxis = stI;
			break;
		}
	}
	else
	{
		MTH3D_M_vNormalizeVector(&stImposedAxis, &stImposedAxis);
		if  ( (uwMode == 0) || (uwMode == 1) )
		{
			MTH3D_M_vNegVector(&stImposedAxis, &stImposedAxis);
		}
	}
	if ( MTH3D_M_bIsNullVector(&stProposedAxis) )
	{
		switch ( uwMode )
		{
		default:
			break;
		case 0:
		case 4:
			stProposedAxis = stK;
			break;
		case 1:
		case 3:
			stProposedAxis = stI;
			break;
		case 2:
		case 5:
			stProposedAxis = stJ;
			break;
		}
	}
	else
	{
		MTH3D_M_vNormalizeVector(&stProposedAxis, &stProposedAxis);
		if  ( (uwMode == 2) || (uwMode == 5) )
		{
			MTH3D_M_vNegVector(&stProposedAxis, &stProposedAxis);
		}
	}
	switch ( uwMode )
	{
	case 5:
	default:
		MTH3D_M_vCrossProductVector(&stTmp, &stImposedAxis, &stProposedAxis);
		if ( !MTH3D_M_bIsNullVector(&stTmp) )
		{
			MTH3D_M_vNormalizeVector(&stK, &stTmp);
		}
		MTH3D_M_vCrossProductVector(&stJ, &stK, &stImposedAxis);
		break;
	case 4:
		MTH3D_M_vCrossProductVector(&stTmp, &stProposedAxis, &stImposedAxis);
		if ( !MTH3D_M_bIsNullVector(&stTmp) )
		{
			MTH3D_M_vNormalizeVector(&stJ, &stTmp);
		}
		MTH3D_M_vCrossProductVector(&stK, &stImposedAxis, &stJ);
		break;
	case 3:
		MTH3D_M_vCrossProductVector(&stTmp, &stImposedAxis, &stProposedAxis);
		if ( !MTH3D_M_bIsNullVector(&stTmp) )
		{
			MTH3D_M_vNormalizeVector(&stJ, &stTmp);
		}
		MTH3D_M_vCrossProductVector(&stI, &stJ, &stImposedAxis);
		break;
	case 2:
		MTH3D_M_vCrossProductVector(&stTmp, &stProposedAxis, &stImposedAxis);
		if ( !MTH3D_M_bIsNullVector(&stTmp) )
		{
			MTH3D_M_vNormalizeVector(&stI, &stTmp);
		}
		MTH3D_M_vCrossProductVector(&stJ, &stImposedAxis, &stI);
		break;
	case 1:
		MTH3D_M_vCrossProductVector(&stTmp, &stProposedAxis, &stImposedAxis);
		if ( !MTH3D_M_bIsNullVector(&stTmp) )
		{
			MTH3D_M_vNormalizeVector(&stK, &stTmp);
		}
		MTH3D_M_vCrossProductVector(&stI, &stImposedAxis, &stK);
		break;
	case 0:
		MTH3D_M_vCrossProductVector(&stTmp, &stImposedAxis, &stProposedAxis);
		if ( !MTH3D_M_bIsNullVector(&stTmp) )
		{
			MTH3D_M_vNormalizeVector(&stI, &stTmp);
		}
		MTH3D_M_vCrossProductVector(&stK, &stI, &stImposedAxis);
		break;
	}
	if ( uwMode < 2 )
	{
		MAT_fn_vSetRotationVectors(hMatrix, &stI, &stImposedAxis, &stK);
	}
	else if ( uwMode < 4 )
	{
		MAT_fn_vSetRotationVectors(hMatrix, &stI, &stJ, &stImposedAxis);
	}
	else
	{
		MAT_fn_vSetRotationVectors(hMatrix, &stImposedAxis, &stJ, &stK);
	}
}


/* 0x004CABD0 */
tdstNodeInterpret *fn_p_st3DProc(
    HIE_tdxHandleToSuperObject p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
	HIE_tdxHandleToSuperObject hNewSuperObjPerso = p_SuperObjPerso, hChannelSuperObject = NULL, hCharSO = p_SuperObjPerso;
	MAT_tdstTransformation stPersoToWorldMatrix, *hGLobalMovedMatrix;
	MTH3D_tdstVector stPositionToReach = { 0.0f, 0.0f, 0.0f }, stTempVector, stGlobalTranslation;
	ACP_tdxBool bGlobalAxis, bTranslationChanged = 0, bScaleChanged = 0;
	unsigned char ucChannel = C_ucUnknownChannel;
	MTH_tdxReal xAngle = MTH_C_ZERO;
	MS_tdxHandleToDynam hDynam;
	HIE_tdstSuperObject *hChild;
	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);
	hCharSO = hNewSuperObjPerso;
	hDynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
	M_EvalNextParameter(&stParam);
	switch ( eProcedureId )
	{
	case eProc_RotateModuleAroundVectorWithOffset:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break; 
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_RotatePersoAroundVectorWithOffset:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		M_EvalNextParameter(&stParam);
		xAngle = M_ReturnParam_xValue(&stParam);
		xAngle = MTH_M_xNeg(MTH_M_xDegToRad(xAngle));
		M_EvalNextParameter(&stParam);
		stGlobalTranslation = M_GetSetParam_stVectorValue(&stParam);
		bGlobalAxis = 1;
		bTranslationChanged = 1;
		break;
	case eProc_RotateModuleAroundVector:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break; 
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_RotatePersoAroundVector:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		M_EvalNextParameter(&stParam);
		xAngle = M_ReturnParam_xValue(&stParam);
		xAngle = -MTH_M_xDegToRad(xAngle);
		bGlobalAxis = 1;
		break;
	case eProc_SetPersoAtModulePosition:
		{
			p_SuperObjPerso	= M_GetSetParam_p_stSupObjValue(&stParam);
			if ( p_SuperObjPerso == hNewSuperObjPerso )
			{
				return fn_p_stSwapNextParameter(p_stTree);
				break; 
			}
			M_EvalNextParameter(&stParam);
			ucChannel = M_GetSetParam_lModuleValue(&stParam);
			if ( ucChannel == C_ucUnknownChannel )
			{
				return fn_p_stSwapNextParameter(p_stTree);
				break; 
			}
			hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(p_SuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
			if ( !hChannelSuperObject )
			{
				return fn_p_stSwapNextParameter(p_stTree);
				break; 
			}
			ucChannel = C_ucUnknownChannel;
			bTranslationChanged = 1;
			bGlobalAxis = 1;
		}
		break;
	case eProc_ZoomModule:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break; 
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_ZoomPerso:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		bGlobalAxis = 1;
		break;
	case eProc_RotateModuleAroundXwithOffset:
	case eProc_RotateModuleAroundYwithOffset:
	case eProc_RotateModuleAroundZwithOffset:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break; 
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_RotatePersoAroundXwithOffset:
	case eProc_RotatePersoAroundYwithOffset:
	case eProc_RotatePersoAroundZwithOffset:
		xAngle = M_ReturnParam_xValue(&stParam);
		xAngle = MTH_M_xDegToRad(xAngle);
		M_EvalNextParameter(&stParam);
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		bTranslationChanged = 1;
		bGlobalAxis = 1;
		break;
	case eProc_RotateModuleAroundX:
	case eProc_RotateModuleAroundY:
	case eProc_RotateModuleAroundZ:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break; 
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_RotatePersoAroundX:
	case eProc_RotatePersoAroundY:
	case eProc_RotatePersoAroundZ:
		xAngle = M_ReturnParam_xValue(&stParam);
		if ((eProcedureId == eProc_RotateModuleAroundX) || (eProcedureId == eProc_RotateModuleAroundY) || (eProcedureId == eProc_RotateModuleAroundZ))
		{
			if (MTH_M_bIsNullWithEpsilon(xAngle, 1.0f))
				return p_stTree;
		}
		xAngle = MTH_M_xDegToRad(xAngle);
		bGlobalAxis = 1;
		break;
	case eProc_SetPersoAbsolutePosition:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		bTranslationChanged = 1;
		bGlobalAxis = 1;
		break;
	case eProc_ChangePersoSightingWithOffset:
	case eProc_ChangePersoAnySighting:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		if ( eProcedureId == eProc_ChangePersoSightingWithOffset )
		{
			M_EvalNextParameter(&stParam);
			stGlobalTranslation = M_GetSetParam_stVectorValue(&stParam);
			bTranslationChanged = 1;
		}
		bGlobalAxis = 1;
		break;
	case eProc_RelativeMovePerso:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		M_EvalNextParameter(&stParam);
		bGlobalAxis = M_GetSetParam_lValue(&stParam);
		bTranslationChanged = 1;
		break;
	case eProc_ChangeModuleSightingWithOffset:
	case eProc_ChangeModuleSighting:
	case eProc_RelativeMoveModule:
	case eProc_SetModuleAbsolutePosition:
		{
			stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
			M_EvalNextParameter(&stParam);
			ucChannel = M_GetSetParam_lModuleValue(&stParam);
			if ( ucChannel == C_ucUnknownChannel )
			{
				return fn_p_stSwapNextParameter(p_stTree);
				break; 
			}
			hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
			M_EvalNextParameter(&stParam);
			bGlobalAxis = M_GetSetParam_lValue(&stParam);
			if ( eProcedureId == eProc_ChangeModuleSightingWithOffset )
			{
				M_EvalNextParameter(&stParam);
				stGlobalTranslation = M_GetSetParam_stVectorValue(&stParam);
				bTranslationChanged = 1;
			}
		}
		break;
	default:
		return p_stTree;
		break; 
	}
	if ( ucChannel != C_ucUnknownChannel )
	{
		if ( !hChannelSuperObject )
			return p_stTree;
		hNewSuperObjPerso = hChannelSuperObject;
	}
	HIE_fn_vUpdateGlobalMatrix(hNewSuperObjPerso);
	hGLobalMovedMatrix = hNewSuperObjPerso->hGlobalMatrix;
	if ( !bGlobalAxis )
	{
		stPersoToWorldMatrix = *hGLobalMovedMatrix;
	}
	switch ( eProcedureId )
	{
	default:
		break;
		case eProc_RotateModuleAroundVectorWithOffset:
		case eProc_RotatePersoAroundVectorWithOffset:
			MAT_fn_vApplyOnVector(&stTempVector, hGLobalMovedMatrix, &stGlobalTranslation);
		case eProc_RotateModuleAroundVector:
		case eProc_RotatePersoAroundVector:

				MTH3D_M_vNormalizeVector(&stPositionToReach, &stPositionToReach);
			MAT_fn_vRotateAroundAxisNoTranslation(hGLobalMovedMatrix, &stPositionToReach, xAngle);
			if ( bTranslationChanged ) 
			{
				MAT_fn_vApplyOnVector(&stPositionToReach, hGLobalMovedMatrix, &stGlobalTranslation);
				MTH3D_M_vSubVector(&stPositionToReach, &stTempVector, &stPositionToReach);
				goto label_RelativeMovePerso;
			}
			goto label_UpdateRelativeMatrix;
		case eProc_SetPersoAtModulePosition:
			*hGLobalMovedMatrix = *hChannelSuperObject->hGlobalMatrix;
			goto label_UpdateRelativeMatrix;
		case eProc_ZoomPerso:
			bScaleChanged = 1;
		case eProc_ZoomModule:
			if ( HIE_fn_SO_bHasNoTransformationMatrix(hNewSuperObjPerso) )
			{
				return p_stTree;
				break; 
			}
			if ( HIE_fn_SO_bHasZoomInsteadOfScale(hNewSuperObjPerso) )
			{
				MTH3D_M_vSetYofVector(&stPositionToReach, MTH3D_M_xGetXofVector(&stPositionToReach));
				MTH3D_M_vSetZofVector(&stPositionToReach, MTH3D_M_xGetXofVector(&stPositionToReach));
			}
			if ( (ucChannel != C_ucUnknownChannel) || !hDynam )
			{
				MTH3D_tdstVector stScale;
				stScale = stPositionToReach;
				MAT_fn_vSetScale(hGLobalMovedMatrix, &stScale);
			}
			goto label_UpdateRelativeMatrix;
		case eProc_RotateModuleAroundXwithOffset:
		case eProc_RotateModuleAroundYwithOffset:
		case eProc_RotateModuleAroundZwithOffset:
		case eProc_RotatePersoAroundXwithOffset:
		case eProc_RotatePersoAroundYwithOffset:
		case eProc_RotatePersoAroundZwithOffset:
			MAT_fn_vApplyOnVector(&stTempVector, hGLobalMovedMatrix, &stPositionToReach);
		case eProc_RotateModuleAroundX:
		case eProc_RotateModuleAroundY:
		case eProc_RotateModuleAroundZ:
		case eProc_RotatePersoAroundX:
		case eProc_RotatePersoAroundY:
		case eProc_RotatePersoAroundZ:
			{
				MTH3D_tdstVector stV1, stV2, stV3;
				double xDummy = MTH_M_xCos(xAngle);
				xAngle = MTH_M_xSin(xAngle);
				switch ( eProcedureId )
				{
				case eProc_RotateModuleAroundXwithOffset:
				case eProc_RotatePersoAroundXwithOffset:
				case eProc_RotateModuleAroundX:
				case eProc_RotatePersoAroundX:
					MTH3D_M_vSetVectorElements(&stV1, MTH_C_ONE, MTH_C_ZERO, MTH_C_ZERO);
					MTH3D_M_vSetVectorElements(&stV2, MTH_C_ZERO, xDummy, xAngle);
					MTH3D_M_vSetVectorElements(&stV3, MTH_C_ZERO, -xAngle, xDummy);
					break;
				case eProc_RotateModuleAroundY:
				case eProc_RotatePersoAroundY:
				case eProc_RotateModuleAroundYwithOffset:
				case eProc_RotatePersoAroundYwithOffset:
					MTH3D_M_vSetVectorElements(&stV1, xDummy, MTH_C_ZERO, xAngle);
					MTH3D_M_vSetVectorElements(&stV2, MTH_C_ZERO, MTH_C_ONE, MTH_C_ZERO);
					MTH3D_M_vSetVectorElements(&stV3, -xAngle, MTH_C_ZERO, xDummy);
					break;
				case eProc_RotateModuleAroundZ:
				case eProc_RotatePersoAroundZ:
				case eProc_RotateModuleAroundZwithOffset:
				case eProc_RotatePersoAroundZwithOffset:
					MTH3D_M_vSetVectorElements(&stV1, xDummy, xAngle, MTH_C_ZERO);
					MTH3D_M_vSetVectorElements(&stV2, -xAngle, xDummy, MTH_C_ZERO);
					MTH3D_M_vSetVectorElements(&stV3, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
					break;
				default:
					break;
				}
				MAT_fn_vRotateVector(&stV1, hGLobalMovedMatrix, &stV1);
				MAT_fn_vRotateVector(&stV2, hGLobalMovedMatrix, &stV2);
				MAT_fn_vRotateVector(&stV3, hGLobalMovedMatrix, &stV3);
				MAT_fn_vSetRotationVectors(hGLobalMovedMatrix, &stV1, &stV2, &stV3);
				if ( bTranslationChanged ) 
				{
					MAT_fn_vApplyOnVector(&stPositionToReach, hGLobalMovedMatrix, &stPositionToReach);
					MTH3D_M_vSubVector(&stPositionToReach, &stTempVector, &stPositionToReach);
					goto label_RelativeMovePerso;
				}
			}
			goto label_UpdateRelativeMatrix;
		case eProc_ChangePersoSightingWithOffset:
		case eProc_ChangeModuleSightingWithOffset:
			MAT_fn_vApplyOnVector(&M_GetSetParam_stVertexValue(&stParam), hGLobalMovedMatrix, &stGlobalTranslation);
		case eProc_ChangePersoAnySighting:
		case eProc_ChangeModuleSighting:
			{
				MTH3D_tdstVector stI, stJ, stK;
				unsigned char b_ucKisUp;
				MAT_fn_vGetRotationVectors(hGLobalMovedMatrix, &stI, &stTempVector, &stK);
				if ( MTH3D_M_bIsNullVector(&stPositionToReach) )
					stJ = stTempVector;
				else
				{
					MTH3D_M_vNegVector(&stPositionToReach, &stPositionToReach);
					if ( !bGlobalAxis )
						MAT_fn_vApplyOnVector(&stPositionToReach, &stPersoToWorldMatrix, &stPositionToReach);
					MTH3D_M_vNormalizeVector(&stJ, &stPositionToReach);
				}
				if (MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(&stJ), MTH_M_xConstFloatToReal(0.001f)) &&
					MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(&stJ), MTH_M_xConstFloatToReal(0.001f)))
				{
					if (MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(&stTempVector), MTH_M_xConstFloatToReal(0.001f)) &&
						MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(&stTempVector), MTH_M_xConstFloatToReal(0.001f)))
						stTempVector = stK;
				}
				else
				{
					MTH3D_M_vSetVectorElements(&stTempVector, MTH_M_xNeg(MTH3D_M_xGetXofVector(&stJ)), MTH_M_xNeg(MTH3D_M_xGetYofVector(&stJ)), MTH_M_xAdd(MTH3D_M_xGetZofVector(&stJ), 2.0f));
				}
				b_ucKisUp = MTH_M_bGreater(MTH_M_xSign(MTH3D_M_xGetZofVector(&stK)), MTH_C_ZERO);
				MTH3D_M_vCrossProductVector(&stI, &stTempVector, &stJ);
				MTH3D_M_vSetZofVector(&stI, MTH_C_ZERO)
				MTH3D_M_vCrossProductVector(&stK, &stI, &stJ);
				if ( MTH_M_bGreater(MTH_M_xSign(MTH3D_M_xGetZofVector(&stK)), MTH_C_ZERO) != b_ucKisUp )
					MTH3D_M_vNegVector(&stK, &stK);
				MTH3D_M_vCrossProductVector(&stI, &stJ, &stK);
				MTH3D_M_vNormalizeVector(&stI, &stI);
				MTH3D_M_vNormalizeVector(&stK, &stK);
				MAT_fn_vSetRotationVectors(hGLobalMovedMatrix, &stI, &stJ, &stK);
				if ( bTranslationChanged ) 
				{
					MAT_fn_vApplyOnVector(&stGlobalTranslation, hGLobalMovedMatrix, &stGlobalTranslation);
					MTH3D_M_vSubVector(&stPositionToReach, &M_GetSetParam_stVertexValue(&stParam), &stGlobalTranslation);
					goto label_RelativeMovePerso;
				}
			}
			goto label_UpdateRelativeMatrix;
		case eProc_RelativeMoveModule:
		case eProc_RelativeMovePerso:
label_RelativeMovePerso:
			if ( !bGlobalAxis )
				MAT_fn_vApplyOnVector(&stPositionToReach, &stPersoToWorldMatrix, &stPositionToReach);
			POS_fn_vGetTranslationVector(hGLobalMovedMatrix, &stTempVector);
			MTH3D_M_vAddVector(&stPositionToReach, &stPositionToReach, &stTempVector);
			goto label_SetPersoAbsolutePosition;
		case eProc_SetModuleAbsolutePosition:
			if (!bGlobalAxis)
				MAT_fn_vApplyOnVertex(&stPositionToReach, &stPersoToWorldMatrix, &stPositionToReach);
		case eProc_SetPersoAbsolutePosition:
label_SetPersoAbsolutePosition:
			POS_fn_vGetTranslationVector(hGLobalMovedMatrix, &stGlobalTranslation);
			POS_fn_vSetTranslationVector(hGLobalMovedMatrix, &stPositionToReach);
			if
				(
				( (eProcedureId == eProc_SetPersoAbsolutePosition) || (eProcedureId == eProc_RelativeMovePerso) )
				&& hDynam
				)
				MEC_vImposeTranslation(fn_p_stDynamGetDynamics(hDynam),&stPositionToReach);
label_UpdateRelativeMatrix:
		HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
		for (hChild = hNewSuperObjPerso->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
			HIE_fn_vInvalidateHierarchy(hChild);
		if ( ( ucChannel == C_ucUnknownChannel ) && hDynam )
		{
			if ( bScaleChanged )
			{
				struct DNM_stDynamics * pstDynamic = fn_p_stDynamGetDynamics ( hDynam ) ;
				if ( pstDynamic )
				{
						DNM_M_vDynamicsSetScale (
							pstDynamic ,
							MTH3D_M_xGetXofVector ( & stPositionToReach ) ,
							MTH3D_M_xGetYofVector ( & stPositionToReach ) ,
							MTH3D_M_xGetZofVector ( & stPositionToReach)
						);
					DNM_M_vDynamicsSetChangeScale ( pstDynamic , TRUE ) ;
				}
			}
			MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hGLobalMovedMatrix);
		}
	}
	if (ucChannel != C_ucUnknownChannel)
	{
		fn_v3dDataSetAnimMatrixHasChanged(M_GetMSHandle(hCharSO,3dData));
	}
	return p_stTree;
}

/* 0x004CBF00 */
tdstNodeInterpret *fn_p_stOptionChangerProc(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	char *p_szString;
	IPT_tdxHandleToEntryElement hElement;
	unsigned char ucWhichTest;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	switch (eProcedureId)
	{
	case eProc_CurrentKeyValue:
		p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
		M_EvalNextParameter(&stParam);
		strcpy(p_szString, IPT_fn_szGetStringOf((IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam)));
		break;
	case eProc_ChangeKeyValue:
		hElement = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		ucWhichTest = M_GetSetParam_ucValue(&stParam);
		IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
		while (!IPT_fn_bChangeIPTValue(hElement, ucWhichTest))
			IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
		break;
	case eProc_ResetKeyValueToDefault:
		IPT_fn_vResetIPTValueToDefault((IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam));
		break;
	case eProc_ConfigureKey:
		hElement = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		IPT_fn_bModifyIPTAction(hElement, (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam));
		break;
	case eProc_OptionChangeActionKey:
		IPT_fn_bChangeIPTValue((IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam), 1);
		break;
	case eProc_OptionChangeDetailsValue:
		fn_vChangeDetailsValue(M_GetSetParam_lValue(&stParam));
		break;
	}
	return p_stTree;
}

/* 0x004CC360 */
tdstNodeInterpret* fn_p_stChangeGameMaterialZDx(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    HIE_tdstSuperObject* hPerso;
    int lZoneNumber;
    tdeProcedureId eProcedureId;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPerso = fn_h_StandardGameGetSuperObject(((tdstEngineObject*)stParam.uParam.lValue)->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch (eProcedureId) {
    case eProc_ChangeGameMaterialZDE:
        fn_hGetGeometricZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x28, 0);
        break;
    }
    return p_stTree;
}

/* 0x004CDCB0 */
tdstNodeInterpret* fn_SPO_p_stChangeFlag(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;
    HIE_tdstSuperObject* hSPO;
    HIE_tdstSuperObject* hSuperObject;
    int lFlag;
    int lSet;
    unsigned int ulFlags;
    unsigned int ulMask;
    tdeProcedureId eProcedureId;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    hSPO = (HIE_tdstSuperObject*)stValue.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lFlag = stValue.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lSet = stValue.uParam.lValue;
    switch (eProcedureId) {
    case eProc_SPO_ChangeFlagRecursively:
        hSuperObject = hSPO->hFirstElementDyn;
        if (hSuperObject) {
            ulMask = 1 << lFlag;
            do {
                ulFlags = hSuperObject->ulFlags;
                if (lSet)
                    ulFlags |= ulMask;
                else
                    ulFlags &= ~ulMask;
                hSuperObject->ulFlags = ulFlags;
                hSuperObject = hSuperObject->hNextBrotherDyn;
            } while (hSuperObject);
        }
    case eProc_SPO_ChangeFlag:
        ulFlags = hSPO->ulFlags;
        ulMask = 1 << lFlag;
        if (lSet)
            ulFlags |= ulMask;
        else
            ulFlags &= ~ulMask;
        hSPO->ulFlags = ulFlags;
        break;
    default:
        break;
    }
    return p_stTree;
}


unsigned char AI_g_ucLastMarioPadUsed = 0;

extern long AI_PAD_lCurXValue, AI_PAD_lCurYValue;
#include "GAM/Input.h"

/* 0x004CE880 */
tdstNodeInterpret *fn_p_stReadAnalogJoystickMario(
    HIE_tdxHandleToSuperObject p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam             stParam;                    
    enum tdeProcedureId_        eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    HIE_tdxHandleToSuperObject  hCamera;                    
    double                 xAnalogForce = MTH_C_ZERO;
    MTH_tdxReal                 xTrueAnalogForce;           
    MTH_tdxReal                 xOldAnalogForce;   
    MTH_tdxReal                 xAngleRotation = MTH_C_ZERO;    
    MTH_tdxReal                 xCenterValue;               
    MTH_tdxReal                 xMinimumAngle;              
    MTH_tdxReal                 xRotationSpeed;             
    double                 xTmp;                       
    MTH_tdxReal                 xJoystickInertia;           
    double                      xDt;                        
    MTH3D_tdstVector            stJoyVector;                
    MTH3D_tdstVector            stSightVector;              
    MTH3D_tdstVector            stTmpV0, stTmpV1, stTmpV2; 
    int                         iXValue, iYValue;   
    int                         iDt, iDeltaFrame;
    int                         iRotationAsked, iMovementPlane, iComputeStrafeSector;
    unsigned char                        bWithKeyboard = 0;
    double                      xKeyboardInertia;                     
    MTH_tdxReal                 xKeyXValue = MTH_C_ZERO, xKeyYValue = MTH_C_ZERO;
    static MTH_tdxReal s_xPrevKeyXValue[16];	
    static MTH_tdxReal s_xPrevKeyYValue[16];
    MS_tdxHandleToCineinfo      hCineinfo;
    unsigned char               ucPadNumber;
    IPT_tdstEntryElement        *hJoystickAxeX, *hJoystickAxeY;
    IPT_tdstEntryElement        *hKeyUp, *hKeyDown, *hKeyLeft, *hKeyRight, *hKeySpeedUp;
    unsigned char               bCancelKeyboardInertia;
    signed char                 cJoystickXmin, cJoystickXmax, cJoystickYmin, cJoystickYmax;
    signed char                 cJoystickXcenter, cJoystickYcenter;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    GAM_fn_vCheckIfDebugCamera(&hCamera);
    hCineinfo = M_GetMSHandle(hCamera, Cineinfo);
    M_EvalNextParameter(&stParam);
    ucPadNumber = (unsigned char)MTH_M_xRealToLong(M_ReturnParam_xValue(&stParam));
    AI_g_ucLastMarioPadUsed = ucPadNumber;
    if (ucPadNumber > 15)
        ucPadNumber = 0;
    IPT_fn_vGetJoystickAxesForPadNumber(ucPadNumber, &hJoystickAxeX, &hJoystickAxeY);
    IPT_fn_vGetKeyboardAxesForPadNumber(ucPadNumber, &hKeyLeft, &hKeyRight, &hKeyUp, &hKeyDown, &hKeySpeedUp);
    IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
    IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
    IPT_fn_vGetCenterForPadNumber(ucPadNumber, &cJoystickXcenter, &cJoystickYcenter);
    bCancelKeyboardInertia = IPT_fn_bGetKeyboardCancelInertiaForPadNumber(ucPadNumber);
    M_EvalNextParameter(&stParam);
    xCenterValue = M_ReturnParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    xMinimumAngle = MTH_M_xDegToRad(M_ReturnParam_xValue(&stParam)); 
    M_EvalNextParameter(&stParam);
    xRotationSpeed = M_ReturnParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    xJoystickInertia = M_ReturnParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    iMovementPlane = M_ReturnParam_lValue(&stParam);
    M_EvalNextParameter(&stParam);
    iRotationAsked = M_GetSetParam_lValue(&stParam);
    M_EvalNextParameter(&stParam);
    iComputeStrafeSector = M_GetSetParam_lValue(&stParam);
    if (iMovementPlane)   
    {
        iDt = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        iDeltaFrame = MTH_M_xRealToLong(
            MTH_M_xAdd(
                MTH_M_xDiv(
                    MTH_M_xLongToReal(iDt),
                    MTH_M_xMul(M_xGetFrameLength(g_stEngineStructure.stEngineTimer), MTH_M_xLongToReal(1000))
                ),
                MTH_C_Inv2
            )
        );
        if (hKeyUp    && IPT_fn_bIsValidated(hKeyUp))    { bWithKeyboard = 1; xKeyYValue = -100.0f; }
        if (hKeyDown  && IPT_fn_bIsValidated(hKeyDown))  { bWithKeyboard = 1; xKeyYValue += 100.0f; }
        if (hKeyRight && IPT_fn_bIsValidated(hKeyRight)) 
        {
            bWithKeyboard = 1;
            if (CAM_fn_bGetMirrorFlag(hCineinfo))
                xKeyXValue = -100.0f;
            else
                xKeyXValue = 100.0f;
        }
        if (hKeyLeft  && IPT_fn_bIsValidated(hKeyLeft))  
        {
            bWithKeyboard = 1;
            if (CAM_fn_bGetMirrorFlag(hCineinfo))
                xKeyXValue += 100.0f;
            else
                xKeyXValue -= 100.0f;
        }
        if (bWithKeyboard)   
        {
            if (hKeySpeedUp && IPT_fn_bIsValidated(hKeySpeedUp))
            {
                xKeyboardInertia = 0.95f;
                xKeyXValue *= 0.5f;                            
                xKeyYValue *= 0.5f;
            }
            else
                xKeyboardInertia = 0.6f;                            
            if (xKeyXValue != 0.0f && xKeyYValue != 0.0f)           
            {
                xKeyXValue *= 0.70710677f;
                xKeyYValue *= 0.70710677f;
            }
            if (!bCancelKeyboardInertia)
            {
                switch (iDeltaFrame)
                {
                case 1:
                    xTmp = xKeyboardInertia;
                    break;
                case 2:
                    xTmp = MTH_M_xMul(xKeyboardInertia, xKeyboardInertia);
                    break;
                case 3:
                    xTmp = MTH_M_xMul(MTH_M_xMul(xKeyboardInertia, xKeyboardInertia), xKeyboardInertia);
                    break;
                default:
                    xTmp = MTH_M_xMul(xKeyboardInertia, xKeyboardInertia);
                    xTmp = MTH_M_xMul(xTmp, xTmp);
                    break;
                }
                xKeyXValue = MTH_M_xAdd(MTH_M_xMul(MTH_M_xSub(s_xPrevKeyXValue[ucPadNumber], xKeyXValue), xTmp), xKeyXValue);
                xKeyYValue = MTH_M_xAdd(MTH_M_xMul(MTH_M_xSub(s_xPrevKeyYValue[ucPadNumber], xKeyYValue), xTmp), xKeyYValue);
            }
            iXValue = (int)xKeyXValue;
            iYValue = (int)xKeyYValue;
        }
        else
        {
            if (hJoystickAxeX)
                iXValue = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeX));
            else
                iXValue = 0;
            if (hJoystickAxeY)
                iYValue = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeY));
            else
                iYValue = 0;
            if (CAM_fn_bGetMirrorFlag(hCineinfo))
                iXValue = -iXValue;
        }
        s_xPrevKeyXValue[ucPadNumber] = xKeyXValue;
        s_xPrevKeyYValue[ucPadNumber] = xKeyYValue;
        if (iMovementPlane == 2)
        {
            xRotationSpeed = MTH_C_ZERO;
            iRotationAsked = 0;
        }
        if (!bWithKeyboard)
        {
            double xSquare;
            if ( (short) iYValue > cJoystickYmax )
                cJoystickYmax = (signed char) iYValue;
            else if ( (short) iYValue < cJoystickYmin )
                cJoystickYmin = (signed char) iYValue;
            if ( (short) iXValue > cJoystickXmax)      cJoystickXmax = (signed char)iXValue;
            else if ( (short) iXValue < cJoystickXmin ) cJoystickXmin = (signed char)iXValue;
            IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
            IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
            iXValue -= cJoystickXcenter;
            iYValue -= cJoystickYcenter;
            if (iXValue > 0)      iXValue = (iXValue * 100)  / ((int)cJoystickXmax - cJoystickXcenter);
            else if (iXValue < 0) iXValue = (iXValue * -100) / ((int)cJoystickXmin - cJoystickXcenter);
            if (iYValue > 0)      iYValue = (iYValue * 100)  / ((int)cJoystickYmax - cJoystickYcenter);
            else if (iYValue < 0) iYValue = (iYValue * -100) / ((int)cJoystickYmin - cJoystickYcenter);
            AI_PAD_lCurXValue = iXValue;
            AI_PAD_lCurYValue = iYValue;
            if (a_lCheatCodeVariable[CHEAT_CODE_RANDOM_PAD]) (*a_p_fnCheatCodeFonction[CHEAT_CODE_RANDOM_PAD])();
            if (a_lCheatCodeVariable[CHEAT_CODE_INVERT_PAD]) (*a_p_fnCheatCodeFonction[CHEAT_CODE_INVERT_PAD])();
            if (AI_PAD_lCurXValue != iXValue) iXValue = AI_PAD_lCurXValue;
            if (AI_PAD_lCurYValue != iYValue) iYValue = AI_PAD_lCurYValue;
            xSquare = MTH_M_xLongToReal(iXValue * iXValue + iYValue * iYValue);
            if (MTH_M_bGreater(xSquare, MTH_M_xLongToReal(8100)))
            {
                xSquare = MTH_M_xSqrt(xSquare);
                iXValue = MTH_M_xRealToLong(MTH_M_xDiv(MTH_M_xLongToReal(iXValue * 100), xSquare));
                iYValue = MTH_M_xRealToLong(MTH_M_xDiv(MTH_M_xLongToReal(iYValue * 100), xSquare));
            }
        }
        stJoyVector.xX = MTH_M_xLongToReal(-iXValue);
        if ( iMovementPlane == 2 ) 
        {
            stJoyVector.xY = MTH_C_ZERO;
            stJoyVector.xZ = MTH_M_xLongToReal(-iYValue);
        }
        else 
        {
            stJoyVector.xY = MTH_M_xLongToReal(iYValue);
            stJoyVector.xZ = MTH_C_ZERO;
        }
        xTrueAnalogForce = MTH3D_M_xNormVector(&stJoyVector);
        xOldAnalogForce = IPT_fn_xGetAnalogForceForPadNumber(ucPadNumber);
        if ( MTH_M_bLessEqual(xTrueAnalogForce, xCenterValue) )
        {
            xTrueAnalogForce = MTH_C_ZERO;
            iRotationAsked = 0;
            stJoyVector.xX = stJoyVector.xY = stJoyVector.xZ = MTH_C_ZERO;
        }
        if ( MTH_M_bGreaterZero(xJoystickInertia) )
        {
            switch (iDeltaFrame)
            {
            case 1:
                xTmp = xJoystickInertia;
                break;
            case 2:
                xTmp = MTH_M_xMul(xJoystickInertia, xJoystickInertia);
                break;
            case 3:
                xTmp = MTH_M_xMul(MTH_M_xMul(xJoystickInertia, xJoystickInertia), xJoystickInertia);
                break;
            default:
                xTmp = MTH_M_xMul(xJoystickInertia, xJoystickInertia);
                xTmp = MTH_M_xMul(xTmp, xTmp);
                break;
            }
            xAnalogForce = MTH_M_xAdd(MTH_M_xMul(MTH_M_xSub(xOldAnalogForce, xTrueAnalogForce), xTmp), xTrueAnalogForce);
            if ( MTH_M_bGreater(MTH_M_xSub(xAnalogForce, xTrueAnalogForce), xCenterValue) )
            {
                iRotationAsked = 0;
                stJoyVector.xX = stJoyVector.xY = stJoyVector.xZ = MTH_C_ZERO;
            }
        }
        else
            xAnalogForce = xTrueAnalogForce;
        if ( MTH_M_bGreaterEqual(xAnalogForce, xCenterValue) )
        {
            if (iMovementPlane == 2)
            {
                MTH3D_tdstVector stV1, stV2;
                MTH_tdxReal xDotX, xDotZ;
                double xScaleZ; /* retail: not rounded, as the X of the normalized vector */
                MTH3D_tdstVector stCamV0, stCamV1, stCamV2;
                if ( ! MTH3D_M_bIsNullVector(&stJoyVector) )
                {
                    xTmp = MTH3D_M_xInvNormVector(&stJoyVector);
                    stJoyVector.xX = MTH_M_xMul(MTH_M_xMul(stJoyVector.xX, xTmp), (float)xAnalogForce);
                    stJoyVector.xY = MTH_M_xMul(stJoyVector.xY, xTmp);
                    stJoyVector.xY = MTH_M_xMul(stJoyVector.xY, (float)xAnalogForce);
                    stJoyVector.xZ = MTH_M_xMul(stJoyVector.xZ, xTmp);
                    stJoyVector.xZ = MTH_M_xMul(stJoyVector.xZ, (float)xAnalogForce);
                }
                MAT_fn_vGetRotationVectors(p_SuperObjPerso->hGlobalMatrix, &stTmpV0, &stTmpV1, &stTmpV2);
                MAT_fn_vGetRotationVectors(hCamera->hGlobalMatrix, &stCamV0, &stCamV1, &stCamV2);
                xDotX = MTH3D_M_xDotProductVector(&stTmpV0, &stCamV0);
                xDotX = MTH_M_xMul(
                    MTH_M_xSign(xDotX),
                    MTH_M_xMin(
                        MTH_C_ONE,
                        MTH_M_xMul(
                            MTH_M_xFloatToReal(1.5f),
                            MTH_M_xDoubleToReal(pow(
                                MTH_M_xRealToDouble(MTH_M_xAbs(xDotX)),
                                0.3   
                            )
                        )
                    )
                ));
                xDotZ = MTH3D_M_xDotProductVector(&stTmpV2, &stCamV2);
                xScaleZ = MTH_M_xMul(
                    MTH_M_xSign(xDotZ),
                    MTH_M_xMin(
                        MTH_C_ONE,
                        MTH_M_xMul(
                            MTH_M_xFloatToReal(1.5f),
                            MTH_M_xDoubleToReal(pow(
                                MTH_M_xRealToDouble(MTH_M_xAbs(xDotZ)),
                                0.3   
                            )
                        )
                    )
                ));
                MTH3D_M_vMulScalarVector(&stV1, MTH_M_xMul(xDotX, stJoyVector.xX), &stTmpV0);
                MTH3D_M_vMulScalarVector(&stV2, MTH_M_xMul(xScaleZ, stJoyVector.xZ), &stTmpV2);
                MTH3D_M_vAddVector(&stJoyVector, &stV1, &stV2);
                xAngleRotation = MTH_C_ZERO ;
            }
            else
            {
                MTH3D_tdstVector stI, stJ, stK = { MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE };
                MTH3D_tdstMatrix stSystem;
                ACP_tdxBool bVectorToTargetIsNull;
                POS_fn_vGetTranslationVector(hCamera->hGlobalMatrix, &stI);
                POS_fn_vGetTranslationVector(p_SuperObjPerso->hGlobalMatrix, &stJ);
                MTH3D_M_vSubVector(&stJ, &stI, &stJ);
                if (MTH3D_M_bIsNullVector(&stJ))
                {
                    bVectorToTargetIsNull = TRUE;
                }
                else
                {
                    bVectorToTargetIsNull = FALSE;
                    MTH3D_M_vNormalizeVector(&stJ, &stJ);
                }
                if (bVectorToTargetIsNull || (iYValue < 0) || MTH_M_bGreater(MTH_M_xAbs(stJ.xZ), MTH_M_xFloatToReal(0.8f)))
                {
                    MAT_fn_vGetRotationVectorBaseJ(hCamera->hGlobalMatrix, &stJ);
                    stJ.xZ = MTH_C_ZERO;
                    if (MTH3D_M_bIsNullVector(&stJ))
                    {
                        MAT_fn_vGetRotationVectorBaseK(hCamera->hGlobalMatrix, &stJ);
                        stJ.xZ = MTH_C_ZERO;
                    }
                    MTH3D_M_vNormalizeVector(&stJ, &stJ);
                    MTH3D_M_vCrossProductVector(&stI, &stJ, &stK);
                    MTH3D_M_vSetVectorsInMatrix(&stSystem, &stI, &stJ, &stK);
                    MTH3D_M_vMulMatrixVector(&stJoyVector, &stSystem, &stJoyVector);
                }
                else
                {
                    stJ.xZ = MTH_C_ZERO;
                    if (MTH3D_M_bIsNullVector(&stJ))
                    {
                        MAT_fn_vGetRotationVectorBaseK(hCamera->hGlobalMatrix, &stJ);
                        stJ.xZ = MTH_C_ZERO;
                        if (MTH3D_M_bIsNullVector(&stJ)) 
                        {
                            goto fin;
                        }
                    }
                    MTH3D_M_vNormalizeVector(&stJ, &stJ);
                    MTH3D_M_vCrossProductVector(&stI, &stJ, &stK);
                    MTH3D_M_vSetVectorsInMatrix(&stSystem, &stI, &stJ, &stK);
                    MTH3D_M_vMulMatrixVector(&stJoyVector, &stSystem, &stJoyVector);
                }
                if (MTH3D_M_bIsNullVector(&stJoyVector)) 
                {
                    goto fin;
                }
                MTH3D_M_vNormalizeVector(&stJoyVector, &stJoyVector);
                MAT_fn_vGetRotationVectorBaseJ(p_SuperObjPerso->hGlobalMatrix, &stTmpV1);
                MTH3D_M_vNegVector(&stSightVector, &stTmpV1);      
                stSightVector.xZ = MTH_C_ZERO;                     
                if (MTH3D_M_bIsNullVector(&stSightVector))
                {
                    goto fin;
                }
                MTH3D_M_vNormalizeVector(&stSightVector, &stSightVector);
                xTmp = (float)(MTH3D_M_xDotProductVector(&stSightVector, &stJoyVector));
                if (MTH_M_bGreater(xTmp, MTH_C_ONE))
                    xTmp = MTH_C_ONE;
                else if (MTH_M_bLess(xTmp, MTH_C_MinusONE))
                    xTmp = MTH_C_MinusONE;
                xAngleRotation = MTH_M_xACos(xTmp);
                xTmp = MTH_M_xSub(MTH_M_xMul(stSightVector.xX, stJoyVector.xY), MTH_M_xMul(stSightVector.xY, stJoyVector.xX));
                if (MTH_M_bLessZero(xTmp))
                    xAngleRotation = MTH_M_xNeg(xAngleRotation);
                MTH3D_M_vMulScalarVector(&stJoyVector, (float)xAnalogForce, &stJoyVector);
                if ( iRotationAsked && MTH_M_bDifferentZero(xRotationSpeed) )
                {
                    MTH_tdxReal xDynamicRotation;
                    xDt = MTH_M_xMul(MTH_M_xLongToReal(iDt), MTH_M_xConstFloatToReal(0.0001f));
                    xDynamicRotation = MTH_M_xMul4(xDt, xRotationSpeed, xAngleRotation, (float)xAnalogForce);
                    if ( MTH_M_bGreater(MTH_M_xAbs(xDynamicRotation), MTH_M_xAbs(xAngleRotation)) )
                        xDynamicRotation = xAngleRotation;
                    if ( MTH_M_bLessEqual(MTH_M_xAbs(xDynamicRotation), xMinimumAngle) )
                    {
                        xDynamicRotation = MTH_C_ZERO;
                    }
                    else
                    {
                        if (MTH_M_bDifferentZero(xTrueAnalogForce))
                        {
                            if ( iRotationAsked == 1 )
                            {
                                MS_tdxHandleToDynam hDynam = M_GetMSHandle(p_SuperObjPerso,Dynam);
                                MAT_tdstTransformation *hGlobalMatrix = p_SuperObjPerso->hGlobalMatrix;
                                if ( hGlobalMatrix )
                                {
                                    MAT_tdstTransformation stTransform;
                                    MAT_fn_vSetZRotation(&stTransform, xDynamicRotation);
                                    MAT_fn_vComposeWithoutTranslation(hGlobalMatrix, &stTransform, hGlobalMatrix);
                                    HIE_fn_vComputeNewRelativeMatrix(p_SuperObjPerso);
                                    if ( hDynam )
                                    {
                                        MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hGlobalMatrix);
                                    }
                                }
                            }
                        }
                    }
                }
                xAngleRotation = MTH_M_xRadToDeg(xAngleRotation);
            }
            if ( iComputeStrafeSector )
            {
                if (iMovementPlane == 2)   
                {
                    if ( iXValue > iYValue ) 
                    {
                        if ( iXValue > -iYValue ) 
                            iComputeStrafeSector = 2;
                        else
                            iComputeStrafeSector = 1;
                    }
                    else 
                    {
                        if ( iXValue > -iYValue ) 
                            iComputeStrafeSector = 3;
                        else
                            iComputeStrafeSector = 4;
                    }
                }
                else                       
                {
                    double xAbsAngle = MTH_M_xAbs(xAngleRotation);
                    if ( MTH_M_bLessEqual(xAbsAngle, MTH_M_xConstFloatToReal(45.0f)) ) 
                    {
                        iComputeStrafeSector = 1;
                    }
                    else if ( MTH_M_bGreaterEqual(xAbsAngle, MTH_M_xConstFloatToReal(135.0f)) ) 
                    {
                        iComputeStrafeSector = 3;
                    }
                    else if ( MTH_M_bGreaterZero(xAngleRotation) ) 
                    {
                        iComputeStrafeSector = 4;
                    }
                    else
                    {
                        iComputeStrafeSector = 2;
                    }
                }
            }
        }
        else   
        {
            iXValue = 0;
            iYValue = 0;
            stJoyVector.xX = stJoyVector.xY = stJoyVector.xZ = MTH_C_ZERO;
            xAngleRotation = MTH_C_ZERO;
            iComputeStrafeSector = 0;
        }
    }
    else   
    {
        iXValue = 0;
        iYValue = 0;
        stJoyVector.xX = stJoyVector.xY = stJoyVector.xZ = MTH_C_ZERO;
        xAnalogForce = MTH_C_ZERO;
        xTrueAnalogForce = MTH_C_ZERO;
        xAngleRotation = MTH_C_ZERO;
        iComputeStrafeSector = 0;
    }
fin:
    IPT_fn_vSetAllOutputValueForPadNumber(ucPadNumber, &stJoyVector, (short)iXValue, (short)iYValue, (float)xAnalogForce, xTrueAnalogForce, xAngleRotation, iComputeStrafeSector);
    return p_stTree;
}

/* 0x004D0050 */
tdstNodeInterpret *fn_p_stSetAnalogJoystickAxes(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
	unsigned char ucPadNumber;
	signed char cJoystickXmin, cJoystickXmax, cJoystickYmin, cJoystickYmax, cJoystickXcenter, cJoystickYcenter;

	switch (eProcedureId)
	{
	case eProc_CancelKeyboardInertia:
		M_EvalNextParameter(&stParam);
			ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam));
			if (ucPadNumber > 15)
				ucPadNumber = 0;
		IPT_fn_vSetKeyboardCancelInertiaForPadNumber(ucPadNumber, 1);
		break;
	case eProc_GetPadCalibration:
		{
			AI_tdstMind *p_stMind;
			unsigned char ucVarId;
			unsigned short uwCenter;
			unsigned long ulBounds;

			M_EvalNextParameter(&stParam);
			ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam));
			if (ucPadNumber > 15)
				ucPadNumber = 0;
			IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
			IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
			IPT_fn_vGetCenterForPadNumber(ucPadNumber, &cJoystickXcenter, &cJoystickYcenter);
			M_vEvalNextVarId(p_stMind, ucVarId);
			uwCenter = ((unsigned short)cJoystickYcenter << 8) + (unsigned short)cJoystickXcenter;
			M_Full_GetSetParam_Integer(&stParam, uwCenter);
			ucVarId = fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
			M_vEvalNextVarId(p_stMind, ucVarId);
			ulBounds = cJoystickXmin + (cJoystickXmax << 8) + (cJoystickYmin << 16) + (cJoystickYmax << 24);
			M_Full_GetSetParam_Integer(&stParam, ulBounds);
			ucVarId = fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
		}
		break;
	case eProc_SetPadCalibration:
		{
			unsigned long ulBounds;
			unsigned short uwCenter;

			M_EvalNextParameter(&stParam);
			ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam));
			if (ucPadNumber > 15)
				ucPadNumber = 0;
			M_EvalNextParameter(&stParam);
			uwCenter = (unsigned short)M_GetSetParam_ulValue(&stParam);
			cJoystickXcenter = uwCenter & 0xFF;
			cJoystickYcenter = uwCenter >> 8;
			M_EvalNextParameter(&stParam);
			ulBounds = M_GetSetParam_ulValue(&stParam);
			cJoystickXmin = ulBounds & 0xFF;
			if (cJoystickXmin == 0)
				cJoystickXmin = -50;
			cJoystickXmax = (ulBounds >> 8) & 0xFF;
			if (cJoystickXmax == 0)
				cJoystickXmax = 50;
			cJoystickYmin = (ulBounds >> 16) & 0xFF;
			if (cJoystickYmin == 0)
				cJoystickYmin = -50;
			cJoystickYmax = (ulBounds >> 24) & 0xFF;
			if (cJoystickYmax == 0)
				cJoystickYmax = 50;
			if (cJoystickXcenter <= cJoystickXmin)
				cJoystickXcenter = cJoystickXmin + 1;
			if (cJoystickXcenter >= cJoystickXmax)
				cJoystickXcenter = cJoystickXmax - 1;
			if (cJoystickYcenter <= cJoystickYmin)
				cJoystickYcenter = cJoystickYmin + 1;
			if (cJoystickYcenter >= cJoystickYmax)
				cJoystickYcenter = cJoystickYmax - 1;
			IPT_fn_vSetCenterForPadNumber(ucPadNumber, cJoystickXcenter, cJoystickYcenter);
			IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
			IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
		}
		break;
	case eProc_SetAnalogJoystickAxes:
		{
			IPT_tdxHandleToEntryElement hJoystickAxeX, hJoystickAxeY;

			M_EvalNextParameter(&stParam);
			ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam));
			if (ucPadNumber > 15)
				ucPadNumber = 0;
			M_EvalNextParameter(&stParam);
			hJoystickAxeX = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			hJoystickAxeY = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
			IPT_fn_vSetJoystickAxesForPadNumber(ucPadNumber, hJoystickAxeX, hJoystickAxeY);
		}
		break;
	default:
		break;
	}
	return p_stTree;
}

/* 0x004D03E0 */
tdstNodeInterpret* fn_p_stInitKeyBoardDirections(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    unsigned char ucPadNumber;
    IPT_tdstEntryElement* hKeyUp;
    IPT_tdstEntryElement* hKeyDown;
    IPT_tdstEntryElement* hKeyLeft;
    IPT_tdstEntryElement* hKeyRight;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (double)stParam.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyUp = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyDown = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyLeft = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyRight = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyboardAxesForPadNumber(ucPadNumber, hKeyLeft, hKeyRight, hKeyUp, hKeyDown, (IPT_tdstEntryElement*)stParam.uParam.lValue);
    return p_stTree;
}

/* 0x004D04A0 */
tdstNodeInterpret* fn_p_stInitKeyBoardPadButton(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    unsigned char ucPadNumber;
    unsigned char ucButtonNumber;
    IPT_tdstEntryElement* hPadButton;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (double)stParam.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucButtonNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (double)stParam.uParam.lValue);
    if (ucButtonNumber > 16) ucButtonNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPadButton = (IPT_tdstEntryElement*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyAndPadButtonForPadNumber(ucPadNumber, ucButtonNumber, hPadButton, (IPT_tdstEntryElement *)stParam.uParam.lValue);
    return p_stTree;
}

/* 0x004D0560 */
tdstNodeInterpret *fn_p_stSetCenterPosition(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	unsigned char ucPadNumber;
	IPT_tdstEntryElement *hJoystickAxeX, *hJoystickAxeY;
	signed char cJoystickXmin, cJoystickXmax, cJoystickYmin, cJoystickYmax;
	long lX, lY;

	M_EvalNextParameter(&stParam);
	ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam));
	if (ucPadNumber > 15)
		ucPadNumber = 0;
	IPT_fn_vGetJoystickAxesForPadNumber(ucPadNumber, &hJoystickAxeX, &hJoystickAxeY);
	IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
	IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
	lX = hJoystickAxeX != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeX) : 0;
	lY = hJoystickAxeY != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeY) : 0;
	if ((signed char)lX >= cJoystickXmax)
		cJoystickXmax = (signed char)lX + 1;
	if ((signed char)lX <= cJoystickXmin)
		cJoystickXmin = (signed char)lX - 1;
	if ((signed char)lY >= cJoystickYmax)
		cJoystickYmax = (signed char)lY + 1;
	if ((signed char)lY <= cJoystickYmin)
		cJoystickYmin = (signed char)lY - 1;
	IPT_fn_vSetCenterForPadNumber(ucPadNumber, (signed char)lX, (signed char)lY);
	IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
	IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
	return p_stTree;
}

/* 0x004D0680 */
tdstNodeInterpret *fn_p_stSetMaximalValues(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	unsigned char ucPadNumber;
	IPT_tdstEntryElement *hJoystickAxeX, *hJoystickAxeY;
	signed char cJoystickXmin, cJoystickXmax, cJoystickYmin, cJoystickYmax;
	long lX, lY;

	M_EvalNextParameter(&stParam);
	ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam));
	if (ucPadNumber > 15)
		ucPadNumber = 0;
	IPT_fn_vGetJoystickAxesForPadNumber(ucPadNumber, &hJoystickAxeX, &hJoystickAxeY);
	IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
	IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
	lX = hJoystickAxeX != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeX) : 0;
	lY = hJoystickAxeY != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeY) : 0;
	if ((short)lY > cJoystickYmax)
		cJoystickYmax = (signed char)lY;
	else if ((short)lY < cJoystickYmin)
		cJoystickYmin = (signed char)lY;
	if ((short)lX > cJoystickXmax)
		cJoystickXmax = (signed char)lX;
	else if ((short)lX < cJoystickXmin)
		cJoystickXmin = (signed char)lX;
	IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
	IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
	return p_stTree;
}

/* 0x004D07A0 */
tdstNodeInterpret* fn_p_st_InputProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    IPT_tdstEntryElement* IPT_xHandle;
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    switch (eProcedureId) {
    case eProc_PAD2_SetLongDescValue:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_xHandle = (IPT_tdstEntryElement*)stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vSetUniqueValueForHandle(IPT_xHandle, stParam.uParam.lValue);
        break;
    }
    return p_stTree;
}

/* 0x004D07F0 */
tdstNodeInterpret *fn_p_st_PAD2_Procedure(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	unsigned char ucPadNumber;
	MTH3D_tdstVector stVector;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	MTH3D_M_vNullVector(&stVector);
	M_EvalNextParameter(&stParam);
	ucPadNumber = M_GetSetParam_ucValue(&stParam);
	if (ucPadNumber > 15)
		ucPadNumber = 0;

	switch (eProcedureId)
	{
	case eProc_PAD2_SetGlobalVector:
		stVector = M_GetSetParam_stVertexValue(&stParam);
		IPT_fn_vSetGlobalVectorForPadNumber(ucPadNumber, &stVector);
		break;
	case eProc_PAD2_SetHorizontalAxis:
		IPT_fn_vSetHAxisForPadNumber(ucPadNumber, (short)M_GetSetParam_lValue(&stParam));
		break;
	case eProc_PAD2_SetVerticalAxis:
		IPT_fn_vSetVAxisForPadNumber(ucPadNumber, (short)M_GetSetParam_lValue(&stParam));
		break;
	case eProc_PAD2_SetAnalogForce:
		IPT_fn_vSetAnalogForceForPadNumber(ucPadNumber, (M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam)));
		break;
	case eProc_PAD2_SetTrueAnalogForce:
		IPT_fn_vSetTrueAnalogForceForPadNumber(ucPadNumber, (M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam)));
		break;
	case eProc_PAD2_SetRotationAngle:
		IPT_fn_vSetRotationAngleForPadNumber(ucPadNumber, (M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam)));
		break;
	case eProc_PAD2_SetPadSector:
		IPT_fn_vSetSectorForPadNumber(ucPadNumber, M_GetSetParam_lValue(&stParam));
		break;
	}
	return p_stTree;
}

/* 0x004D0CE0 */
tdstNodeInterpret* fn_p_stTemporalChangeSighting(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject* hNewSuperObjPerso;
	MTH3D_tdstVector stVect;
	MTH3D_tdstVector stXvect;
	MTH3D_tdstVector stYvect;
	MTH3D_tdstVector stZvect;
	MTH3D_tdstVector stTmpV1;
	MTH_tdxReal xValue;
	MTH_tdxReal xScalar;
	double xTmp;
	MS_tdxHandleToDynam hDynam;
	unsigned long ulCurrentBits;
	MAT_tdstTransformation* hMatrix;
	MTH3D_tdstVector stTmpV0;
	MTH3D_tdstVector stT;
	tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
	hMatrix = hNewSuperObjPerso->hGlobalMatrix;
	hDynam = M_GetMSHandle(hNewSuperObjPerso, Dynam);
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	stVect = M_GetSetParam_stVectorValue(&stParam);
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	xValue = M_GetSetParam_xValue(&stParam);
	MAT_fn_vGetRotationVectorBaseJ(hMatrix, &stTmpV1);
	MTH3D_M_vNegVector(&stTmpV0, &stTmpV1);
	MTH3D_M_vSetBaseKVector(&stZvect);
	xValue = 1.0f - xValue;
	if (MTH_M_bEqualZero(xValue))
		xScalar = xValue;
	else
	{
		switch (MTH_M_xRealToLong((double)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / ((double)g_stEngineStructure.stEngineTimer.xFrameLength * 1000.0f) + 0.5f))
		{
		case 1:
			xScalar = xValue;
			break;
		case 2:
			xScalar = xValue * xValue;
			break;
		case 3:
			xScalar = (double)xValue * xValue * xValue;
			break;
		case 4:
			xTmp = (double)xValue * xValue;
			xScalar = xTmp * xTmp;
			break;
		case 5:
			xTmp = (double)xValue * xValue;
			xScalar = xTmp * xTmp * xValue;
			break;
		default:
			xTmp = (double)xValue * xValue * xValue;
			xScalar = xTmp * xTmp;
			break;
		}
	}
	MTH3D_M_vSubVector(&stT, &stTmpV0, &stVect);
	MTH3D_M_vMulScalarVector(&stT, xScalar, &stT);
	MTH3D_M_vAddVector(&stYvect, &stT, &stVect);
	stYvect.xZ = 0.0f;
	MTH3D_M_vQuickNormalizeVector(&stYvect, &stYvect);
	stXvect.xZ = 0.0f;
	stXvect.xY = stYvect.xX;
	stYvect.xX = MTH_M_xNeg(stYvect.xX);
	stYvect.xY = MTH_M_xNeg(stYvect.xY);
	stXvect.xX = stYvect.xY;
	MAT_fn_vSetRotationVectors(hMatrix, &stXvect, &stYvect, &stZvect);
	HIE_fn_vValidateGlobalMatrix(hNewSuperObjPerso);
	HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
	if (hNewSuperObjPerso->ulTypeOfLinkedObject != 2 || (((ulCurrentBits = fn_ulStandardGameGetCustomBitsSO(hNewSuperObjPerso)) & GAM_C_CustBitNeedModuleMatrices) && (!hDynam || (ulCurrentBits & GAM_C_CustBitNoMechanic))))
		HIE_fn_vRefreshHierarchy(hNewSuperObjPerso);
	if (hDynam)
		MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hMatrix);
	return p_stTree;
}

/* 0x004D1060 */
tdstNodeInterpret* fn_p_stSHWSetShadowMode(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;
    tdstNodeInterpret* p_stResult;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    switch (eProcedureId) {
    case eProc_SetModifierModeNormal:
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    case eProc_SetModifierModeLight:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    case eProc_SetModifierModeRGB:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x27, 0);
        return p_stTree;
    }
    return p_stResult;
}

/* 0x004D1100 */
tdstNodeInterpret *fn_p_stSetAnalogJoystickAxes2(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	unsigned char ucPadNumber;
	IPT_tdxHandleToEntryElement hJoystickAxeX, hJoystickAxeY, hJoystickAxeZ;

	M_EvalNextParameter(&stParam);
	ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (double)M_GetSetParam_lValue(&stParam));
	if (ucPadNumber > 15)
		ucPadNumber = 0;
	M_EvalNextParameter(&stParam);
	hJoystickAxeX = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	hJoystickAxeY = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	hJoystickAxeZ = (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	IPT_fn_vSetJoystickAxesForPadNumber2(ucPadNumber, hJoystickAxeX, hJoystickAxeY, hJoystickAxeZ, (IPT_tdxHandleToEntryElement)M_GetSetParam_lValue(&stParam));
	return p_stTree;
}

/* 0x004D5420 */
tdstNodeInterpret *fn_p_stTurnPersoProcedure(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam    stParam;
    void                 *h_Dynam;
    void                 *p_stDynamic;
    HIE_tdstSuperObject  *p_stAimedObject;
    MTH3D_tdstVector      stVertexDirection, stVertex1;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    HIE_tdstSuperObject  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    p_stAimedObject = M_GetSetParam_p_stSupObjValue(&stParam);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
    if (h_Dynam)
    {
        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamic)
        {
            POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stVertex1);

            switch (eProcedureId)
            {
            case eProc_DeltaTurnPerso:
            {
                double xDZ;
                MTH_tdxReal xDX, xDY;

                M_EvalNextParameter(&stParam);
                xDX = M_ReturnParam_xValue(&stParam);

                M_EvalNextParameter(&stParam);
                xDY = M_ReturnParam_xValue(&stParam);

                M_EvalNextParameter(&stParam);
                xDZ = M_ReturnParam_xValue(&stParam);

                MTH3D_M_vSetVectorElements(&stVertexDirection, xDX, xDY, xDZ);
                MAT_fn_vApplyOnVertex(&stVertexDirection,
                    HIE_fn_hGetSuperObjectGlobalMatrix(p_stAimedObject), &stVertexDirection);
            }
            break;

            case eProc_TurnPerso:
                POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(p_stAimedObject), &stVertexDirection);
                break;

            default:
                return p_stTree;
            }

            MTH3D_M_vSubVector(&stVertexDirection, &stVertexDirection, &stVertex1);
            MEC_vTurnAbsolute(p_stDynamic, &stVertexDirection);
        }
    }

    return p_stTree;
}
