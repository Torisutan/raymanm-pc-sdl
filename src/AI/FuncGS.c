#include "AI.h"
#include "GAM/Family.h"
#include "GAM/Actions/3dData.h"
#include "FON/fontext.h"
#include "NET/netonline.h"
#include "NET/netsession.h"
#include "SND/snd3d.h"
#include <stdlib.h>

extern int fn_lNetGetNothing(HIE_tdstSuperObject *hPerso);
extern int g_lSoundObjectTypeAnim, g_lSoundObjectTypeVoice, g_lSoundObjectTypeMenu, g_lSoundObjectTypeMusic, g_lSoundObjectTypeAmbiance;

/* 0x00500830 */
tdstNodeInterpret *fn_p_stNetSessionFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	switch (eFuncId)
	{
	case eFunc_NetGetClientID:
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetClientID());
		break;

	case eFunc_NetGetPlayerID:
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetPlayerID());
		break;

	case eFunc_NetGetCurrentTime:
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetCurrentTime());
		break;

	case eFunc_NetGetNumberOfOnlineSessions:
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetNumberOfOnlineSessions());
		break;

	case eFunc_NetGetSessionState:
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetSessionState());
		break;

	case eFunc_NetGetAveragePing:
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetAveragePing());
		break;

	case eFunc_NetGetPlayerName:
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_String(p_stValue, NET_fn_szGetPlayerName(M_GetSetParam_lValue(&stParam)));
		break;

	case eFunc_NetGetPlayerValue: /* Rayman Arena, 0x005206B1 */
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetPlayerValue(M_GetSetParam_lValue(&stParam)));
		break;

	case eFunc_NetGetNumberOfPlayers: /* Rayman Arena, 0x005206EC */
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetNumberOfPlayers());
		break;

	case eFunc_NetGetServiceState: /* Rayman Arena, 0x005207FB: whether Ubi's game service has joined a game; it never answers */
		M_Full_GetSetParam_Integer(p_stValue, -1);
		break;

	case eFunc_NetGetResultsState: /* Rayman Arena, 0x00520814 */
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetResultsState());
		break;

	case eFunc_NetGetMaxPlayers:
		M_Full_GetSetParam_Integer(p_stValue, (char)NET_fn_lGetMaxPlayers());
		break;

	case eFunc_NetGetMode:
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetMode());
		break;

	case eFunc_NetGetNumberOfGames:
		if (NET_fn_lGetMode() == 3)
		{
			M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetNumberOfGames());
		}
		else
		{
			M_Full_GetSetParam_Integer(p_stValue, 0);
		}
		break;

	case eFunc_NetGetReceiveRate:
		M_Full_GetSetParam_Float(p_stValue, NET_fn_fGetReceiveRate());
		break;

	case eFunc_NetGetRepeatedPercent:
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_cGetRepeatedPercent());
		break;

	case eFunc_NetGetSendRate:
		M_Full_GetSetParam_Float(p_stValue, NET_fn_fGetSendRate());
		break;

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		break;
	}

	return p_stTree;
}

/* 0x00500AD0 */
tdstNodeInterpret *fn_p_stNetLanFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_NetCreateGame)
	{
		int hText1, hText2;

		M_EvalNextParameter(&stParam);
		hText1 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		hText2 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lCreateGame(FON_fn_szGetTextPointerForHandle(hText1), FON_fn_szGetTextPointerForHandle(hText2), M_GetSetParam_lValue(&stParam)));
		return p_stTree;
	}
	if (eFuncId == eFunc_NetJoinGame)
	{
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lJoinGame(M_GetSetParam_lValue(&stParam)));
		return p_stTree;
	}
	if (eFuncId == eFunc_NetGetGameParameter)
	{
		static char szText[256]; /* read after the return */
		int l1;

		M_EvalNextParameter(&stParam);
		l1 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		if (NET_fn_lGetGameParameter(l1, FON_fn_szGetTextPointerForHandle(M_GetSetParam_lValue(&stParam)), szText))
		{
			M_Full_GetSetParam_String(p_stValue, szText);
		}
		else
		{
			M_Full_GetSetParam_String(p_stValue, "");
		}
		return p_stTree;
	}
	if (eFuncId == eFunc_NetGetGameParameterNumber) /* Rayman Arena, 0x00520950 */
	{
		char szText[256];
		int l1;

		M_EvalNextParameter(&stParam);
		l1 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		if (!NET_fn_lGetGameParameter(l1, FON_fn_szGetTextPointerForHandle(M_GetSetParam_lValue(&stParam)), szText))
			szText[0] = 0;
		M_Full_GetSetParam_Integer(p_stValue, atoi(szText));
		return p_stTree;
	}
	if (eFuncId == eFunc_NetStopAnnouncingGame)
	{
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lStopAnnouncingGame());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x005005C0 */
tdstNodeInterpret *fn_p_stSNDGetSoundHandleStateFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	int lType;
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	switch (eFuncId)
	{
	case eFunc_SND_GetAnimHandleState:
		lType = g_lSoundObjectTypeAnim;
		break;
	case eFunc_SND_GetVoiceHandleState:
		lType = g_lSoundObjectTypeVoice;
		break;
	case eFunc_SND_GetMusicHandleState:
		lType = g_lSoundObjectTypeMusic;
		break;
	case eFunc_SND_GetAmbianceHandleState:
		lType = g_lSoundObjectTypeAmbiance;
		break;
	case eFunc_SND_GetMenuHandleState:
		lType = g_lSoundObjectTypeMenu;
		break;
	default:
		lType = -1;
		break;
	}
	M_EvalNextParameter(&stParam);
	M_Full_GetSetParam_Integer(p_stValue, SND_fn_s32GetSoundHandleState((SND_tdxObjectId)p_SuperObjPerso, lType, M_GetSetParam_lValue(&stParam)));
	return p_stTree;
}

/* 0x00500720 */
tdstNodeInterpret *fn_p_stNetPersoFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	switch (eFuncId)
	{
	case eFunc_NetGetPersoRole:
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetPersoRole(hNewSuperObjPerso));
		return p_stTree;

	case eFunc_NetGetCreationTime:
		M_Full_GetSetParam_Integer(p_stValue, NET_fn_lGetCreationTime(hNewSuperObjPerso));
		return p_stTree;

	case eFunc_ActGetAlwaysGenerator:
		{
			HIE_tdstSuperObject *hGenerator;
			int lIndex;

			lIndex = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType - C_AlwaysObjectType;
			hGenerator = lIndex >= 0 ? g_stAlways.d_hAlwaysGenerator[lIndex] : NULL;
			M_Full_GetSetParam_Perso(p_stValue, hGenerator);
			return p_stTree;
		}

	case eFunc_NetGetNothing:
		M_Full_GetSetParam_Integer(p_stValue, fn_lNetGetNothing(hNewSuperObjPerso));
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x00500A50 */
tdstNodeInterpret *fn_p_stACTGetStateNumberFunction(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	if (eFuncId == eFunc_ACT_GetStateNumber)
	{
		int lNumber = 0;
		MS_tdxHandleTo3dData h_3dData = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData;
		tdxHandleToState hCurrentState = h_3dData->h_CurrentState;
		tdxHandleToState hState = LST2_M_StaticGetFirstElement(&h_3dData->h_Family->hForStateArray);

		while (hState != NULL && hState != hCurrentState)
		{
			hState = LST2_M_StaticGetNextElement(hState);
			lNumber++;
		}
		M_Full_GetSetParam_Integer(p_stValue, lNumber);
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

/* 0x0040FB40 */
int fn_lNetGetNothing(HIE_tdstSuperObject *hPerso)
{
    return 0;
}
