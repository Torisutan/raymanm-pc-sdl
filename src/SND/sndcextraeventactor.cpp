#include "SND/sndceventactormap.hpp"

extern unsigned char fn_bCanBePlayed(const CResData &ro_ResData, CActorProgramContext &ro_Context);

#include "SND/sndcobjectvartypes.hpp"
#include <math.h>
#include <string.h>

/* 0x00466EE0 */
CExtraEventActor::CExtraEventActor(CActorObj *po_ActorObj, CLinkTypeActor *po_ActorType, int s32_ACPObjectId, int s32_ACPChannelId, int e_ExtraCoeff,
    float f_CoeffA, float f_CoeffB, float f_CoeffC, float f_CoeffD)
    : mpoActorObj(po_ActorObj), mpoVolumeModifier(NULL), mpoPitchModifier(NULL), mpoActorType(po_ActorType), ms32ACPObjectId(s32_ACPObjectId),
      ms32ACPChannelId(s32_ACPChannelId), meExtraCoeff(e_ExtraCoeff), mfCoeffA(f_CoeffA), mfCoeffB(f_CoeffB), mfCoeffC(f_CoeffC), mfCoeffD(f_CoeffD)
{
    mbWaitForKill = 0;
    mbAllSoundPaused = 0;
    ms32RefreshChannel = 0;
    CSndVarType &ro_FloatType = CFloatVarType::fs_roGetInst();

    mpoVolumeModifier = (TTypedVar<float> *)ro_FloatType.fv_poCreateVar(sstring("Vol"), NULL);
    mpoPitchModifier = (TTypedVar<float> *)ro_FloatType.fv_poCreateVar(sstring("Pitch"), NULL);

    CVarAccess &ro_Vars = *mpoActorObj->f_roGetProgramContext().f_poGetVarAccess08();
    static const sstring o_CurrentPart("oCurrentPart");
    static const sstring o_Wave("Wave");
    static const sstring o_TransitionMode("iTransitionMode");
    static const sstring o_ThemeCount("iThemeCount");
    static const sstring o_SwitchMaterial("iSwitchMaterial");
    static const sstring o_ThemePlaying("bThemePlaying");

    CVar *po_CurrentPart = ro_Vars.fv_poCreateVar(o_CurrentPart, CObjectVarTypes::fs_roGetInst().f_roGetObjectVarType(o_Wave), NULL);
    CVar *po_TransitionMode = ro_Vars.fv_poCreateVar(o_TransitionMode, CIntVarType::fs_roGetInst(), NULL);
    TTypedVar<int> *po_ThemeCount = (TTypedVar<int> *)ro_Vars.fv_poCreateVar(o_ThemeCount, CIntVarType::fs_roGetInst(), NULL);
    TTypedVar<int> *po_SwitchMaterial = (TTypedVar<int> *)ro_Vars.fv_poCreateVar(o_SwitchMaterial, CIntVarType::fs_roGetInst(), NULL);
    TTypedVar<bool> *po_ThemePlaying = (TTypedVar<bool> *)ro_Vars.fv_poCreateVar(o_ThemePlaying, CBoolVarType::fs_roGetInst(), NULL);

    po_ThemeCount->f_vSetValue(0);
    po_SwitchMaterial->f_vSetValue(0);
    po_SwitchMaterial->f_vAddNotifTarget(fn_roGetEventVarNotifTarget());
    po_ThemePlaying->f_vSetValue(false);
    fn_roGetEventActorMap().f_ucAddEvent(po_SwitchMaterial, this);

    mpoActorObj->m_oVolModifier.fv_vAddModifier(mpoActorType->mroVolumeModifier, 1.0f);
    if (meExtraCoeff)
    {
        mpoActorObj->m_oVolModifier.fv_vAddModifier(*mpoVolumeModifier, 1.0f);
        mpoActorObj->m_oPitchModifier.fv_vAddModifier(*mpoPitchModifier, 1.0f);
    }

    char ch_Info[1024];

    if (!mpoActorType->mstIActor.pfnInfo(ms32ACPObjectId, ms32ACPChannelId, ch_Info, 1023))
        strcpy(ch_Info, "No Info");
    po_ActorObj->f_vSetInfo(sstring(ch_Info));
    if (ms32ACPObjectId != -1)
    {
        mpoActorType->mstIActor.pfnRollOff(ms32ACPObjectId, ms32ACPChannelId, &mstRollOff);
        mstRollOff.rDistSatur--;
        mstRollOff.rDistBackGround--;
        mfn_bApplyAllParams(1);
    }
    else
        SND_fn_vGetDefaultRollOff(&mstRollOff);
}

/* 0x00467560 */
CExtraEventActor::~CExtraEventActor()
{
    CEventActorMap &ro_Actors = fn_roGetEventActorMap();
    CEventActorMap::iterator it;

    for (it = ro_Actors.begin(); it != ro_Actors.end(); it++)
    {
        if ((*it).second == this)
        {
            ro_Actors.erase(it);
            break;
        }
    }
    delete mpoVolumeModifier;
    delete mpoPitchModifier;
    delete mpoActorObj;
}

/* 0x004675F0 */
CRolloffParam fn_oConvertRollOff(const RollOffParam &ro_RollOff)
{
    float f_Saturation = (double)ro_RollOff.rDistSatur / 65536.0f;
    float f_Stabilisation = (double)ro_RollOff.rDistBackGround / 65536.0f;

    float f_Volume;
    if (f_Stabilisation < (double)f_Saturation * 8.0f)
        f_Volume = int2dB(0);
    else
    {
        f_Stabilisation = f_Saturation * 8.0f;
        f_Volume = int2dB(0);
    }
    return CRolloffParam(f_Saturation, f_Stabilisation, f_Volume);
}

/* 0x00467660 */
unsigned char CExtraEventActor::mfn_bApplyRollOff(void)
{
    unsigned char bNoObject = ms32ACPObjectId == -1;
    RollOffParam stRollOff;

    if (!bNoObject && mpoActorType->mstIActor.pfnRollOff(ms32ACPObjectId, ms32ACPChannelId, &stRollOff))
    {
        if (stRollOff.rDistBackGround != mstRollOff.rDistBackGround || stRollOff.rDistSatur != mstRollOff.rDistSatur)
        {
            CRolloffParam o_RollOff = fn_oConvertRollOff(stRollOff);

            mpoActorObj->fv_vExecCmd(0x44C, &o_RollOff);
            mstRollOff.rDistBackGround = stRollOff.rDistBackGround;
            mstRollOff.rDistSatur = stRollOff.rDistSatur;
        }
        bNoObject = 1;
    }
    return bNoObject;
}

/* 0x004676F0 */
unsigned char CExtraEventActor::mfn_bApplySectorActivation(void)
{
    CLinkMicroCont::iterator it;
    unsigned char b_Answer = 1;

    if (ms32ACPObjectId != -1)
    {
        b_Answer = 0;
        for (it = CLinkMicroCont::mfn_roGetInstance().begin(); !b_Answer && it != CLinkMicroCont::mfn_roGetInstance().end(); ++it)
        {
            int s32_MicroId = (*it).first;

            b_Answer |= mpoActorType->mstIActor.pfnMicroLink(ms32ACPObjectId, ms32ACPChannelId, s32_MicroId) != 0;
        }

        if (!b_Answer && !mbAllSoundPaused)
        {
            mpoActorObj->fv_vExecCmd(2, NULL);
            mbAllSoundPaused = 1;
        }
        else if (b_Answer && mbAllSoundPaused)
        {
            mpoActorObj->fv_vExecCmd(3, NULL);
            mbAllSoundPaused = 0;
        }
    }
    return b_Answer;
}

/* 0x004677B0 */
unsigned char CExtraEventActor::mfn_bApplyAllParams(unsigned char bForce)
{
    unsigned char b_Answer = 1;
    CActorProgramContext &ro_Context = mpoActorObj->f_roGetProgramContext();

    if (ms32RefreshChannel == 0)
    {
        unsigned char bApply;

        ms32RefreshChannel = 0;
        b_Answer = ms32ACPObjectId == -1;
        bApply = ro_Context.fv_bAreThereRunningObjs() || bForce;
        if (!b_Answer && bApply && !mbWaitForKill)
        {
            mbWaitForKill = !mfn_bApplyPositionAndVelocity();
            mbWaitForKill = !mfn_bApplyRollOff() && mbWaitForKill ? 1 : 0;
            if (mbWaitForKill)
                mpoActorObj->fv_vExecCmd(1, NULL);
            mfn_bApplySectorActivation();
            b_Answer = 1;
        }
        if (bApply)
            mpoActorObj->f_vRefresh();
    }
    else
        ms32RefreshChannel--;
    return b_Answer;
}

/* 0x00467870 */
unsigned char CExtraEventActor::mfn_bApplyPositionAndVelocity(void)
{
    unsigned char b_Answer = ms32ACPObjectId == -1;
    struct _stVector stPos;
    struct _stVector stVelocity;

    if (!b_Answer && mpoActorType->mstIActor.pfnPosition(ms32ACPObjectId, ms32ACPChannelId, &stPos))
    {
        C3DParam &ro_Params = mpoActorObj->f_roGet3DParams();
        V3Ds o_Pos(stPos.f32x, stPos.f32y, stPos.f32z);

        b_Answer = 1;
        if (o_Pos.fX != ro_Params.m_oPos.fX || o_Pos.fY != ro_Params.m_oPos.fY || o_Pos.fZ != ro_Params.m_oPos.fZ)
            mpoActorObj->fv_vSetPos(o_Pos.fX, o_Pos.fY, o_Pos.fZ);
        if (meExtraCoeff && mpoActorType->mstIActor.pfnVelocity(ms32ACPObjectId, ms32ACPChannelId, &stVelocity))
        {
            V3Ds o_Speed(stVelocity.f32x, stVelocity.f32y, stVelocity.f32z);

            if (o_Speed.fX != ro_Params.m_oSpeed.fX || o_Speed.fY != ro_Params.m_oSpeed.fY || o_Speed.fZ != ro_Params.m_oSpeed.fZ)
            {
                float fDist = sqrt((double)o_Speed.fZ * o_Speed.fZ + (double)o_Speed.fY * o_Speed.fY + (double)o_Speed.fX * o_Speed.fX);
                double f32_Value = (double)fDist * mfCoeffA + mfCoeffB;

                switch (meExtraCoeff)
                {
                case 3:
                    mpoVolumeModifier->f_vSetValue(int2dB((int)f32_Value));
                    break;
                case 2:
                    mpoPitchModifier->f_vSetValue(f32_Value);
                    break;
                case 4:
                    mpoVolumeModifier->f_vSetValue(f32_Value);
                    mpoPitchModifier->f_vSetValue((double)fDist * mfCoeffC + mfCoeffD);
                    break;
                }
            }
        }
    }
    return b_Answer;
}

/* 0x00467A00 */
unsigned char CExtraEventActor::mfn_bPlay(const CEventResData &ro_EventResData, int s32_EventId, void (*pfn_Proc)(int))
{
    unsigned char b_Answer = 0;
    CResData *po_ResData;

    ms32RefreshChannel = 0;
    po_ResData = ro_EventResData.m_oTargetRes;
    if (po_ResData)
    {
        CActorProgramContext &ro_Context = mpoActorObj->f_roGetProgramContext();

        if (fn_bCanBePlayed(*po_ResData, ro_Context))
        {
            usnd::sstring o_Name;
            CResObj *po_ResObj = po_ResData->fv_poCreateResObj();

            if (po_ResObj && fn_bMakeVolumeVarName(s32_EventId, o_Name))
            {
                ro_Context.fv_vAddRunningObj(*po_ResObj, o_Name, 0, NULL);
                if (ro_EventResData.m_eEventType != 6)
                {
                    po_ResObj->fv_vExecCmd(0, NULL);
                    if (pfn_Proc)
                        CLinkCallbackResObjCont::mfn_roGetInstance().mfn_poAddCallback(*mpoActorObj, *po_ResObj, s32_EventId, pfn_Proc);
                }
                else
                {
                    int s32_StopLowWord = 0;
                    int s32_StopHighWord = 0;
                    int s32_PlayLowWord = 0;
                    int s32_PlayHighWord = 0;
                    stMiniStackDesc st_Stack[4] = {
                        {1, &s32_StopLowWord},
                        {1, &s32_StopHighWord},
                        {1, &s32_PlayLowWord},
                        {1, &s32_PlayHighWord},
                    };
                    CEventResData *po_EventResData;
                    static usnd::sstring o_Handler("OnGetStopNGoIds");

                    mpoActorObj->fv_vCallHandler(o_Handler, st_Stack);
                    ro_Context.fv_vRemoveRunningObj(*po_ResObj);
                    CUUID o_StopId(s32_StopHighWord, s32_StopLowWord);
                    CUUID o_PlayId(s32_PlayHighWord, s32_PlayLowWord);
                    CIdObjPtrMgr &ro_Mgr = CIdObjPtrMgr::fs_roGetInst();
                    po_EventResData = (CEventResData *)ro_Mgr.f_poGetIdObj(o_PlayId);
                    mfn_bExecute(1, o_StopId);
                    if (po_EventResData)
                        mfn_bPlay(*po_EventResData, s32_EventId, pfn_Proc);
                }
                b_Answer = 1;
            }
        }
    }
    return b_Answer;
}

/* 0x00467CB0 */
unsigned char fn_bCanBePlayed(const CResData &ro_ResData, CActorProgramContext &ro_Context)
{
    const CClassInfo &ro_ClassInfo = ro_ResData.fv_roGetClassInfo();
    unsigned char b_Answer = 1;
    static usnd::sstring o_ProgramResData("CProgramResData");

    if (ro_ClassInfo.f_bIsKindOf(o_ProgramResData))
    {
        static usnd::sstring o_IsTheme("OnIsTheme");
        CProgramResData &ro_Program = (CProgramResData &)ro_ResData;
        CHandlerMap::iterator it_Handler = ro_Program.m_oHdr.m_oHandlerIds.find(o_IsTheme);
        unsigned int uiHandlerId = it_Handler == ro_Program.m_oHdr.m_oHandlerIds.end() ? ro_Program.m_oHdr.m_oHandlerIds.size() : (*it_Handler).second;

        if (uiHandlerId != ro_Program.m_oHdr.m_oHandlerIds.size())
        {
            usnd::slist<CResObj *> o_ResObjs;
            usnd::slist<CResObj *>::iterator it;

            ro_Context.fv_uiGetAllRunningObjs(o_ResObjs);
            for (it = o_ResObjs.begin(); it != o_ResObjs.end(); it++)
            {
                if (ro_ResData.m_oId == (*it)->f_roGetResData().m_oId)
                {
                    b_Answer = 0;
                    break;
                }
            }
        }
    }
    return b_Answer;
}

/* 0x00467E90 */
unsigned char CExtraEventActor::mfn_bExecute(int s32_CmdId, const CUUID &ro_Id)
{
    usnd::slist<CResObj *> o_ResObjs;
    usnd::slist<CResObj *>::iterator it;
    unsigned char b_Answer = 0;

    mpoActorObj->f_roGetProgramContext().fv_uiGetAllRunningObjs(o_ResObjs);
    for (it = o_ResObjs.begin(); it != o_ResObjs.end(); it++)
    {
        CResObj *po_ResObj = *it;

        if (ro_Id == po_ResObj->f_roGetResData().m_oId)
        {
            po_ResObj->fv_vExecCmd(s32_CmdId, NULL);
            b_Answer = 1;
            break;
        }
    }
    return b_Answer;
}
