#include "AI.h"
#include "GAM/Micros.h"
#include "SND/snd3d.h"
#include "SND/sndslider.h"

extern int g_lSoundVolumeLineMenu;
extern int g_lSoundVolumeLineAmbiance;

/* 0x005005A0 */
tdstNodeInterpret* fn_p_stOptionGetHandle(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    (void)p_SuperObjPerso;
    *(int*)p_stValue = SND_fn_hGetCurrentSoundHandle();
    p_stValue->eType = 6;
    return p_stTree;
}

/* 0x00500660 */
tdstNodeInterpret* fn_p_stOptionGetTypeVolume(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    int s32_LineId;
    tdeFuncId eFuncId;

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    switch (eFuncId)
    {
        case eFunc_SND_GetMenuSndVolume:
            s32_LineId = g_lSoundVolumeLineMenu;
            break;
        case eFunc_SND_GetMusicVolume:
            s32_LineId = g_lSoundVolumeLineMusic;
            break;
        case eFunc_SND_GetSoundVolume:
            s32_LineId = g_lSoundVolumeLineSound;
            break;
        case eFunc_SND_GetVoiceVolume:
            s32_LineId = g_lSoundVolumeLineVoices;
            break;
        case eFunc_SND_GetAmbianceVolume:
            s32_LineId = g_lSoundVolumeLineAmbiance;
            break;
        default:
            s32_LineId = -1;
            break;
    }

    p_stValue->uParam.lValue = SND_fn_s32GetVolumeLineSound(s32_LineId); p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

/* 0x005006D0 */
tdstNodeInterpret* fn_p_stIsSoundPlaying(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    SND_tduRefEvt u_RefEvt;
    int bIsPlaying;
    tdstGetSetParam st_Param;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &st_Param);
    u_RefEvt.Id = st_Param.uParam.ulValue;

    bIsPlaying = SND_fn_bIsSoundPlaying(u_RefEvt);

    p_stValue->uParam.lValue = (unsigned char)bIsPlaying;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

