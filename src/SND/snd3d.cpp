#include "SND/sndclink.hpp"
#include "SND/snd3d.h"
#include "SND/sndlog.h"
#include <string.h>

/* 0x00461690 */
int fn_lSetGetLastHandle(int bSet, int lHandle)
{
    static int s32_SoundHandle = -2;

    if (bSet)
        s32_SoundHandle = lHandle;
    return s32_SoundHandle;
}

/* 0x004616B0 */
extern "C" int SND_fn_hGetCurrentSoundHandle(void)
{
    return fn_lSetGetLastHandle(0, 0);
}

/* 0x004616C0 */
extern "C" int SND_fn_s32AddSemaphoreSound(int s32_SemaphoreId, int s32_SemaphoreSize)
{
    int s32_Answer;

    s32_Answer = -3;
    if (CSoundSemaphoreCont::mfn_roGetInstance().mfn_poAddSoundSemaphore(s32_SemaphoreId, s32_SemaphoreSize))
        s32_Answer = s32_SemaphoreId;
    return s32_Answer;
}

/* 0x00461720 */
extern "C" int SND_fn_bRemoveSemaphoreSound(int s32_SemaphoreId)
{
    int b_Answer;

    b_Answer = 0;
    if (CSoundSemaphoreCont::mfn_roGetInstance().mfn_bRemoveSoundSemaphore(s32_SemaphoreId))
        b_Answer = 1;
    return b_Answer;
}

/* 0x00461770 */
extern "C" int SND_fn_s32SendRequestSemaphoreSound(int s32_SemaphoreId, SND_tdxObjectId x_ObjectId, SND_tdxObjectId x_ChannelId, int s32_TypeId, SND_tduRefEvt u_RefEvt, int s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc)
{
    int s32_Answer = -2;
    CSoundSemaphore *po_Channel = CSoundSemaphoreCont::mfn_roGetInstance().mfn_poFindSoundSemaphore(s32_SemaphoreId);

    if (!po_Channel || po_Channel->size() != po_Channel->mu32ChannelSize)
    {
        s32_Answer = SND_fn_s32SendRequestSound(x_ObjectId, x_ChannelId, s32_TypeId, u_RefEvt, s32_Prio, pfn_Proc);
        if (po_Channel && s32_Answer != -2)
            po_Channel->mfn_bAddSoundRequest(x_ObjectId, s32_TypeId, s32_Answer);
    }
    return s32_Answer;
}

/* 0x00461810 */
extern "C" int SND_fn_s32SendRequestSound(SND_tdxObjectId x_ObjectId, SND_tdxObjectId x_ChannelId, int s32_TypeId, SND_tduRefEvt u_RefEvt, int s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc)
{
    int s32_Answer = -2;
    CEventResData *ro_EventResData = (CEventResData *)u_RefEvt.pstPtr;

    if (ro_EventResData != (CEventResData *)-1 && ro_EventResData != NULL)
    {
        switch (ro_EventResData->m_eEventType)
        {
        case 0:
        case 2:
        case 3:
        case 4:
        case 6:
        {
            static int s32_Handle = 2;
            CLinkTypeActor *po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
            CLinkActor *po_LinkActor = po_TypeActor->mfn_poAddActorInTypeActorInstance(x_ObjectId, x_ChannelId);
            CExtraEventActor *po_EventActor = po_LinkActor->mfn_poAddExtraEventActorInstance(x_ChannelId, ro_EventResData);

            if (po_EventActor->mfn_bPlay(*ro_EventResData, s32_Handle, (void (*)(int))pfn_Proc))
                s32_Answer = s32_Handle++;
            break;
        }
        case 1:
        {
            CResData *po_ResData = ro_EventResData->m_oTargetRes;
            CLinkTypeActor *po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
            CLinkActor *po_LinkActor = po_TypeActor->mfn_poGetActorFromIdInTypeActorInstance(x_ObjectId);

            if (po_LinkActor)
            {
                CExtraEventActor *po_EventActor = po_LinkActor->mfn_poGetExtraEventActorInstance(x_ChannelId, NULL);

                if (po_EventActor->mfn_bExecute(1, po_ResData->m_oId))
                    s32_Answer = 1;
            }
            break;
        }
        case 5:
            SND_fn_vKillAllObjectTypeSound(-2);
            s32_Answer = 1;
            break;
        }
    }
    fn_lSetGetLastHandle(1, s32_Answer);
    return s32_Answer;
}

/* 0x00461930 */
extern "C" int SND_fn_bReaffectChannelSound(SND_tdxObjectId x_ObjectId, SND_tdxObjectId x_ChannelId, int s32_TypeId, SND_tdxObjectId x_NewChannelId)
{
    int b_Answer = 0;
    CLinkTypeActor *po_Type = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);

    if (po_Type)
    {
        CLinkActor *po_LinkActor = po_Type->mfn_poGetActorFromIdInTypeActorInstance(x_ObjectId);

        if (po_LinkActor)
        {
            CExtraEventActor *po_EventActor = po_LinkActor->mfn_poGetExtraEventActorInstance(x_ChannelId, NULL);

            if (po_EventActor)
            {
                po_EventActor->mxACPChannelId = x_NewChannelId;
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}

/* 0x00461980 */
extern "C" int SND_fn_s32GetSoundHandleState(SND_tdxObjectId x_ObjectId, int s32_TypeId, int s32_HandleId)
{
    int s32_Answer = -1;

    if (s32_HandleId != -2)
    {
        CLinkTypeActor *po_TypeActor;

        s32_Answer = 3;
        po_TypeActor = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
        if (po_TypeActor)
        {
            CLinkActor *po_LinkActor = po_TypeActor->mfn_poGetActorFromIdInTypeActorInstance(x_ObjectId);

            if (po_LinkActor)
            {
                usnd::sstring o_Name;
                CExtraEventActor *po_EventActor = po_LinkActor->mfn_poGetExtraEventActorInstance(-1, NULL);

                if (po_EventActor && fn_bMakeVolumeVarName(s32_HandleId, o_Name))
                {
                    CActorProgramContext &ro_Context = po_EventActor->mpoActorObj->f_roGetProgramContext();
                    usnd::slist_class<CResObj *> o_ResObjs;

                    ro_Context.fv_vGetRunningObjsByName(o_Name, o_ResObjs);
                    if (!o_ResObjs.empty())
                    {
                        int s32_Playing;
                        CBoolRefParam o_BoolRef(&s32_Playing);

                        o_ResObjs.front()->fv_vExecCmd(4, &o_BoolRef);
                        s32_Answer = s32_Playing ? 0 : 2;
                    }
                }
            }
        }
    }
    return s32_Answer;
}

/* 0x00461A70 */
extern "C" int SND_fn_bIsSoundPlaying(SND_tduRefEvt u_RefEvt)
{
    unsigned char b_Answer = 0;
    CEventResData *ro_EventResData = (CEventResData *)u_RefEvt.pstPtr;

    if (ro_EventResData != (CEventResData *)-1 && ro_EventResData != NULL)
    {
        CResData *po_ResData = ro_EventResData->m_oTargetRes;

        if (po_ResData)
        {
            CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
            CLinkTypeActorCont::iterator it_Type;

            for (it_Type = ro_TypeActorCont.begin(); it_Type != ro_TypeActorCont.end(); it_Type++)
            {
                CLinkTypeActor *po_Type = (*it_Type).second;
                CLinkTypeActor::iterator it_Actor;

                for (it_Actor = po_Type->begin(); it_Actor != po_Type->end(); it_Actor++)
                {
                    CLinkActor *poActor = (*it_Actor).second;
                    CLinkActor::iterator it;

                    for (it = poActor->begin(); it != poActor->end(); it++)
                    {
                        usnd::slist_class<CResObj *> o_ResObjs;
                        usnd::slist<CResObj *>::iterator it_Obj;

                        (*it)->mpoActorObj->f_roGetProgramContext().fv_uiGetAllRunningObjs(o_ResObjs);
                        for (it_Obj = o_ResObjs.begin(); it_Obj != o_ResObjs.end(); it_Obj++)
                        {
                            CResObj *po_ResObj = *it_Obj;

                            if (po_ResData->m_oId == po_ResObj->f_roGetResData().m_oId)
                            {
                                CBoolRefParam o_BoolRef;

                                po_ResObj->fv_vExecCmd(4, &o_BoolRef);
                                b_Answer = o_BoolRef.f_bGetValue();
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return b_Answer;
}

/* 0x00461BE0 */
extern "C" void SND_fn_vStopSoundFromHandle(int s32_HandleId)
{
    usnd::sstring o_Name;
    CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
    unsigned char bSearch = fn_bMakeVolumeVarName(s32_HandleId, o_Name);
    CLinkTypeActorCont::iterator it_Type;

    for (it_Type = ro_TypeActorCont.begin(); bSearch && it_Type != ro_TypeActorCont.end(); it_Type++)
    {
        CLinkTypeActor *po_Type = (*it_Type).second;
        CLinkTypeActor::iterator it_Actor;

        for (it_Actor = po_Type->begin(); bSearch && it_Actor != po_Type->end(); it_Actor++)
        {
            CLinkActor *poActor = (*it_Actor).second;
            CLinkActor::iterator it;

            for (it = poActor->begin(); bSearch && it != poActor->end(); it++)
            {
                usnd::slist_class<CResObj *> o_ResObjs;

                (*it)->mpoActorObj->f_roGetProgramContext().fv_vGetRunningObjsByName(o_Name, o_ResObjs);
                if (o_ResObjs.size())
                {
                    o_ResObjs.front()->fv_vExecCmd(1, NULL);
                    bSearch = 0;
                }
            }
        }
    }
}

/* 0x00461D00 */
extern "C" void SND_fn_vPauseSoundFromHandle(int s32_HandleId)
{
    usnd::sstring o_Name;
    CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
    unsigned char bSearch = fn_bMakeVolumeVarName(s32_HandleId, o_Name);
    CLinkTypeActorCont::iterator it_Type;

    for (it_Type = ro_TypeActorCont.begin(); bSearch && it_Type != ro_TypeActorCont.end(); it_Type++)
    {
        CLinkTypeActor *po_Type = (*it_Type).second;
        CLinkTypeActor::iterator it_Actor;

        for (it_Actor = po_Type->begin(); bSearch && it_Actor != po_Type->end(); it_Actor++)
        {
            CLinkActor *poActor = (*it_Actor).second;
            CLinkActor::iterator it;

            for (it = poActor->begin(); bSearch && it != poActor->end(); it++)
            {
                usnd::slist_class<CResObj *> o_ResObjs;

                (*it)->mpoActorObj->f_roGetProgramContext().fv_vGetRunningObjsByName(o_Name, o_ResObjs);
                if (o_ResObjs.size())
                {
                    o_ResObjs.front()->fv_vExecCmd(2, NULL);
                    bSearch = 0;
                }
            }
        }
    }
}

/* 0x00461E20 */
extern "C" void SND_fn_vResumeSoundFromHandle(int s32_HandleId)
{
    usnd::sstring o_Name;
    CLinkTypeActorCont &ro_TypeActorCont = CLinkTypeActorCont::mfn_roGetInstance();
    unsigned char bSearch = fn_bMakeVolumeVarName(s32_HandleId, o_Name);
    CLinkTypeActorCont::iterator it_Type;

    for (it_Type = ro_TypeActorCont.begin(); bSearch && it_Type != ro_TypeActorCont.end(); it_Type++)
    {
        CLinkTypeActor *po_Type = (*it_Type).second;
        CLinkTypeActor::iterator it_Actor;

        for (it_Actor = po_Type->begin(); bSearch && it_Actor != po_Type->end(); it_Actor++)
        {
            CLinkActor *poActor = (*it_Actor).second;
            CLinkActor::iterator it;

            for (it = poActor->begin(); bSearch && it != poActor->end(); it++)
            {
                usnd::slist_class<CResObj *> o_ResObjs;

                (*it)->mpoActorObj->f_roGetProgramContext().fv_vGetRunningObjsByName(o_Name, o_ResObjs);
                if (o_ResObjs.size())
                {
                    o_ResObjs.front()->fv_vExecCmd(3, NULL);
                    bSearch = 0;
                }
            }
        }
    }
}

/* 0x00461F40 */
extern "C" void SND_fn_vSynchroSound(void)
{
    CLinkCallbackResObjCont::mfn_roGetInstance().mfn_bSynchroCallbackInstance();
    CLinkMicroCont::mfn_roGetInstance().mfn_bSynchroMicroInstance();
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bSynchroniseTypes();
    CSoundSemaphoreCont::mfn_roGetInstance().mfn_bSynchroSoundSemaphore();
}

/* 0x00461FE0 */
extern "C" SndReal SND_fn_rGetPosSound(int handle)
{
    return -1;
}

static int gs_lNearestMicro = 1;

/* 0x00461FF0 */
extern "C" void SND_fn_vSetNearestMicro(int lValue)
{
    gs_lNearestMicro = lValue;
}

/* 0x00462000 */
extern "C" int SND_fn_bGetNearestMicro(void)
{
    return gs_lNearestMicro;
}

/* 0x00462010 */
extern "C" void SND_fn_vGetTargetLabelSound(char *name, int nb_char)
{
    strncpy(name, "SNDHARMONX", nb_char);
}

/* 0x00462030 */
extern "C" void SND_fn_vDisplayError(unsigned short uwErrNum, char *message)
{
    SND_fn_vWriteErrorInLog(message, __FILE__, __LINE__);
}

extern "C" void SND_fn_vSetDopplerFactorSound(SndReal factor)
{
}

extern "C" void SND_fn_vChangeVolumeSound(SND_tdxObjectId indice, int type, int lNewVolume)
{
}

extern "C" void SND_fn_vSetStereoSound(SndBool active)
{
}

extern "C" void SND_fn_vSetReverseStereoSound(SndBool active)
{
}

extern "C" void SND_PrintUsedStaticMemory(void)
{
}

extern "C" SndBool SND_fn_bGetStereoSound(void)
{
    return 1;
}

extern "C" SndBool SND_fn_bIsMusicPlayingSound(void)
{
    return 0;
}

extern "C" SndBool SND_fn_bGetReverseStereoSound(void)
{
    return 0;
}

extern "C" SND_tdstBlockEvent *SND_fn_pstGetLastEventForObjectTypeSound(int type)
{
    return 0;
}
