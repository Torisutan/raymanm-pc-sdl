#include "AI.h"
#include "GAM.h"
#include "GAM/Micros.h"
#include "GAM/GamOpt.h"
#include "SND/sound3D.h"
#include "FON/fontext.h"
#include "SND/snd3d.h"
#include "SND/sndslider.h"
#include "SND/sndbank.h"

extern int g_lSoundVolumeLineAmbiance;
extern int g_lSoundVolumeLineMenu;

SND_tduRefEvt gs_uMenuEvent = {0};                  /* 0x006286E0 */
SND_tduRefEvt gs_uSavedTheme = {0};                 /* 0x006286E4 */
int gs_lThemeSaved = 0;                           /* 0x006286E8 */

/* 0x004F3230 */
tdstNodeInterpret* fn_p_stSoundProcedureSendRequest(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId e_ProcedureId;
    tdstGetSetParam st_Param;
    HIE_tdstSuperObject* h_UltraAbleObject;
    int s32_SemaphoreId;
    SND_tdxObjectId x_ObjectId;
    int s32_TypeId;
    SND_tduRefEvt u_RefEvt;

    e_ProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_SemaphoreId = -3;
    x_ObjectId = -1;
    u_RefEvt.pstPtr = st_Param.uParam.pSoundEvent;

    switch (e_ProcedureId)
    {
    case eProc_SND_SendSoundRequestSemaphore:
    case eProc_SND_SendVoiceRequestSemaphore:
    case eProc_SND_SendMusicRequestSemaphore:
    case eProc_SND_SendAmbianceRequestSemaphore:
    case eProc_SND_SendMenuSndRequestSemaphore:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        s32_SemaphoreId = st_Param.uParam.lValue;
        break;
    }

    switch (e_ProcedureId)
    {
    case eProc_SND_SendSoundRequestSemaphore:
    case eProc_SND_SendSoundRequest:
        x_ObjectId = (SND_tdxObjectId)h_UltraAbleObject;
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_SND_SendVoiceRequestSemaphore:
    case eProc_SND_SendVoiceRequest:
        x_ObjectId = (SND_tdxObjectId)h_UltraAbleObject;
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_SendMusicRequestSemaphore:
    case eProc_SND_SendMusicRequest:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_SND_SendAmbianceRequestSemaphore:
    case eProc_SND_SendAmbianceRequest:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_SND_SendMenuSndRequestSemaphore:
    case eProc_SND_SendMenuSndRequest:
        s32_TypeId = g_lSoundObjectTypeMenu;
        gs_uMenuEvent = u_RefEvt;
        break;
    default:
        s32_TypeId = -1;
        break;
    }

    SND_fn_s32SendRequestSemaphoreSound(s32_SemaphoreId, x_ObjectId, -1, s32_TypeId, u_RefEvt, 0, 0);
    return p_stTree;
}

/* 0x004F3330 */
tdstNodeInterpret* fn_p_stSoundProcedureChangeVolumeId(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId e_ProcedureId;
    tdstGetSetParam st_Param;
    SND_tdxObjectId x_ObjectId;
    int s32_TypeId;
    int s32_Volume;
    SND_tdxObjectId s32_Handle;
    HIE_tdstSuperObject* h_UltraAbleObject;

    e_ProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
    s32_Handle = (SND_tdxObjectId)h_UltraAbleObject;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_Volume = st_Param.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    x_ObjectId = st_Param.uParam.lValue;

    switch (e_ProcedureId)
    {
    case eProc_SND_ChangeVolumeIdAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        s32_Handle = -1;
        break;
    case eProc_SND_ChangeVolumeIdVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_ChangeVolumeIdMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        s32_Handle = -1;
        break;
    default:
        s32_TypeId = -1;
        s32_Handle = s32_TypeId;
        break;
    }

    SND_fn_vChangeVolumeSound(s32_Handle, s32_Volume, s32_TypeId); /* as in retail; the function is empty on PC */
    return p_stTree;
}

/* 0x004F33C0 */
tdstNodeInterpret* fn_p_stSoundProcedureStopRequest(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    int s32_TypeId;
    tdeProcedureId e_ProcedureId;

    e_ProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

    switch (e_ProcedureId)
    {
    case eProc_SND_StopMenuSnd:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_SND_StopSound:
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_SND_StopMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_SND_StopAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_SND_StopVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_SND_StopAllRequests:
        s32_TypeId = -2;
        break;
    default:
        s32_TypeId = -1;
    }

    SND_fn_vKillAllObjectTypeSound(s32_TypeId);

    return p_stTree;
}

/* 0x004F3470 */
tdstNodeInterpret *fn_p_stSoundProcedurePause(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    int s32_TypeId;
    tdstGetSetParam stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    M_EvalNextParameter(&stParam);

    switch (eProcedureId)
    {
    case eProc_PauseSound:
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_PauseVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_PauseMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_PauseAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_PauseMenuSound:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_PauseAllRequests:
        s32_TypeId = -2;
        break;
    default:
        s32_TypeId = -1;
    }

    SND_fn_vPauseAllObjectTypeSound(s32_TypeId);
    return p_stTree;
}

/* 0x004F3560 */
tdstNodeInterpret *fn_p_stSoundProcedureResume(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    int s32_TypeId;
    tdstGetSetParam stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    M_EvalNextParameter(&stParam);

    switch (eProcedureId)
    {
    case eProc_ResumeSound:
        s32_TypeId = g_lSoundObjectTypeAnim;
        break;
    case eProc_ResumeVoice:
        s32_TypeId = g_lSoundObjectTypeVoice;
        break;
    case eProc_ResumeMusic:
        s32_TypeId = g_lSoundObjectTypeMusic;
        break;
    case eProc_ResumeAmbiance:
        s32_TypeId = g_lSoundObjectTypeAmbiance;
        break;
    case eProc_ResumeMenuSound:
        s32_TypeId = g_lSoundObjectTypeMenu;
        break;
    case eProc_ResumeAllRequests:
        s32_TypeId = -2;
        break;
    default:
        s32_TypeId = -1;
    }

    SND_fn_vResumeAllObjectTypeSound(s32_TypeId);
    return p_stTree;
}

/* 0x004F3650 */
tdstNodeInterpret* fn_p_stSoundProcedure(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    HIE_tdstSuperObject* h_MechaCharacter;
    struct tdstEngineObject_* pst_Object;
    int s32_SemaphoreId;
    char* pch_BankName;
    HIE_tdstSuperObject* h_UltraAbleObject;
    tdstGetSetParam st_Param;
    tdeProcedureId e_ProcedureId;

    e_ProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);

    switch (e_ProcedureId)
    {
    case eProc_SND_KillSemaphore:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        SND_fn_bRemoveSemaphoreSound(st_Param.uParam.lValue);
        break;
    case eProc_SND_SaveCurrentTheme:
    case eProc_SND_RestoreLastTheme:
        if (e_ProcedureId == eProc_SND_SaveCurrentTheme)
            gs_lThemeSaved = 1;
        else if (gs_lThemeSaved != 0 && gs_uSavedTheme.pstPtr != NULL)
        {
            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, gs_uSavedTheme, 0, 0);
            gs_uSavedTheme.pstPtr = NULL;
            gs_lThemeSaved = 0;
        }
        break;
    case eProc_SND_LoadBank:
    case eProc_SND_UnloadBank:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        pch_BankName = FON_fn_szGetTextPointerForHandle(st_Param.uParam.lValue);
        if (e_ProcedureId == eProc_SND_LoadBank)
            SND_fn_bLoadBank(pch_BankName);
        else if (e_ProcedureId == eProc_SND_UnloadBank)
            SND_fn_bUnloadBank(pch_BankName);
        break;
    case eProc_SND_SetSemaphoreCapacity:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        s32_SemaphoreId = st_Param.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        SND_fn_s32AddSemaphoreSound(s32_SemaphoreId, st_Param.uParam.lValue);
        break;
    case eProc_SND_SetMicroActivation:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        pst_Object = h_UltraAbleObject->hLinkedObject.p_stCharacter;
        fn_vMicroSetActivationFlag(pst_Object, pst_Object->h_Micro, st_Param.uParam.ucValue);
        break;
    case eProc_SND_SetMechaSoundCharacter:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
        h_MechaCharacter = fn_h_StandardGameGetSuperObject(st_Param.uParam.p_stEngObjValue->h_StandardGame);
        pst_Object = h_UltraAbleObject->hLinkedObject.p_stCharacter;
        if (pst_Object->h_MSSound != NULL)
            fn_vMSSoundSetMechaCharacter(pst_Object->h_MSSound, h_MechaCharacter);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }

    return p_stTree;
}

/* 0x004F3860 */
tdstNodeInterpret* fn_p_stSoundProcedureChangeVolume(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    int s32_LineId;
    int s32_Volume;
    HIE_tdstSuperObject* h_UltraAbleObject;
    tdstGetSetParam st_Param;
    tdeProcedureId e_ProcedureId;

    e_ProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(e_ProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_Volume = st_Param.uParam.lValue;

    switch (e_ProcedureId)
    {
    case eProc_ChangeVolumeSound:
        s32_LineId = g_lSoundVolumeLineSound;
        break;
    case eProc_ChangeVolumeVoice:
        s32_LineId = g_lSoundVolumeLineVoices;
        break;
    case eProc_ChangeVolumeMusic:
        s32_LineId = g_lSoundVolumeLineMusic;
        break;
    case eProc_ChangeVolumeAmbiance:
        s32_LineId = g_lSoundVolumeLineAmbiance;
        break;
    case eProc_ChangeVolumeMenuSnd:
        s32_LineId = g_lSoundVolumeLineMenu;
        break;
    default:
        s32_LineId = -1;
    }

    SND_fn_vSetVolumeLineSound(s32_LineId, s32_Volume);
    return p_stTree;
}

/* 0x004F3900 */
tdstNodeInterpret* fn_p_stSoundProcedureSetVolume(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam st_Param;
    int s32_Volume;
    tdeProcedureId e_ProcedureId;

    e_ProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    s32_Volume = st_Param.uParam.lValue;

    switch (e_ProcedureId)
    {
    case eProc_SetVolumeSound:
        GAM_fn_vSetVolumeSound(s32_Volume);
        break;
    case eProc_SetVolumeVoice:
        GAM_fn_vSetVolumeVoice(s32_Volume);
        break;
    case eProc_SetVolumeMusic:
        GAM_fn_vSetVolumeMusic(s32_Volume);
        break;
    case eProc_SetVolumeAmbiance:
        GAM_fn_vSetVolumeAmbiance(s32_Volume);
        break;
    case eProc_SetVolumeMenuSnd:
        GAM_fn_vSetVolumeMenu(s32_Volume);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
    }

    return p_stTree;
}

/* 0x004F3A80 */
tdstNodeInterpret* fn_p_stSetRollOffDistances(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    RollOffParam st_RollOff;
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;
    float xSatur;
    double xBackGround;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xSatur = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (double)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xBackGround = (stParam.eType == E_vt_Float) ? stParam.uParam.xValue : (double)stParam.uParam.lValue;

    st_RollOff.rDistSatur = (int)(65536.0 * xSatur);
    st_RollOff.rDistBackGround = (int)(65536.0f * xBackGround);

    switch (eProcedureId)
    {
    case eProc_SetRollOffDistances:
    {
        MS_tdxHandleToMSSound h_MSSound;
        HIE_tdstSuperObject* h_UltraAbleObject;

        fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
        h_MSSound = h_UltraAbleObject->hLinkedObject.p_stCharacter->h_MSSound;
        if (h_MSSound != NULL)
        {
            fn_vMSSoundSetSaturationDistance(h_MSSound, st_RollOff.rDistSatur);
            fn_vMSSoundSetBackGroundDistance(h_MSSound, st_RollOff.rDistBackGround);
        }
        break;
    }
    case eProc_SetDefaultRollOffDistances:
        SND_fn_vSetDefaultRollOff(&st_RollOff);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }

    return p_stTree;
}

/* 0x004F3B90 */
tdstNodeInterpret* fn_p_stSaveCurrentSoundRequest(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    SND_tduRefEvt u_RefEvt;
    SND_tdstBlockEvent* pst_BlockEvent;
    tdeProcedureId eProcedureId;
    int s32_Index;
    tdstGetSetParam stParam;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    s32_Index = stParam.uParam.lValue;

    switch (eProcedureId)
    {
    case eProc_SaveCurrentRequest:
        pst_BlockEvent = SND_fn_pstGetLastEventForObjectTypeSound(g_lSoundObjectTypeMusic);
        GAM_fn_vSaveBlockEventSlotMemory(pst_BlockEvent, s32_Index);
        break;
    case eProc_RestoreRequest:
        u_RefEvt.pstPtr = GAM_p_stGetBlockEventSlotMemory(s32_Index);
        SND_fn_s32SendRequestSemaphoreSound(-3, -1, -1, g_lSoundObjectTypeMusic, u_RefEvt, 0, 0);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }

    return p_stTree;
}
