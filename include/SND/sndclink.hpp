#ifndef SND_SNDCLINK_HPP
#define SND_SNDCLINK_HPP

extern "C" {
#include "SND.h"
}

#include "SND/slist.hpp"
#include "SND/sstring.hpp"
#include "SND/sndvar.hpp"
#include "SND/sndrestype.hpp"
#include "SND/sndcboolrefparam.hpp"
#include "SND/sndcrolloffparam.hpp"
#include "SND/sndcactormodifiers.hpp"
#include "SND/sndcactorprogramcontext.hpp"
#include "SND/sndcwavresdata.hpp"
#include "SND/sndcmicromanager.hpp"

using namespace usnd;


struct stMiniStackDesc
{
    int  iType;
    int *piValue;
};

class CLinkTypeActor;

class CUnknown004659C0;

struct CNetMap : public usnd::smap<sstring, CUnknown004659C0 *, usnd::less<sstring> >
{
};

class CActorObj : public CResObj
{
public:
    CActorObj(CActorResData &ro_ResData);
    virtual ~CActorObj();
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param);
    virtual void fv_vSetPos(float f_X, float f_Y, float f_Z);
    virtual void fv_vCallHandler(const usnd::sstring &ro_Name, void *pv_Data);
    virtual void f_vInternalCallHandler(const usnd::sstring &ro_Name, void *pv_Data);
    void f_vExecCmdOnAll(unsigned int uiCmd, void *pv_Param);
    C3DParam &f_roGet3DParams(void);
    void f_vSetActorVolume(float fVolume);
    float f_fGetActorVolume(void);
    void f_vRefresh(void);
    C2DParams &f_roGet2DParams(void);
    void f_vRefreshObjState(CResObjState &ro_State, bool bForce);
    unsigned char f_bExecCmd(int s32_CmdId, void *pv_Param) { fv_vExecCmd(s32_CmdId, pv_Param); return 1; }
    CActorProgramContext &f_roGetProgramContext(void);
    void f_vSetInfo(const usnd::sstring &ro_Info);
    void f_vKillRunningObjs(void);
    C3DParam             m_o3DParams;
    CPitchActorModifier  m_oPitchModifier;
    CRolloffParam        m_oRolloff;
    C2DParams            m_o2DParams;
    bool                 m_b3DChanged;
    bool                 m_bPositioned;
    sstring              m_oInfo;
    bool                 m_b2DValid;
    CNetMap          m_oUnknown8C;
    CVolumeActorModifier m_oVolModifier;
    CActorProgramContext m_oContext;
};

class CExtraEventActor
{
public:
    SND_M_UsndNewDelete
    CExtraEventActor(CActorObj *po_ActorObj, CLinkTypeActor *po_ActorType, int s32_ACPObjectId, int s32_ACPChannelId, int e_ExtraCoeff,
        float f_CoeffA, float f_CoeffB, float f_CoeffC, float f_CoeffD);
    ~CExtraEventActor();
    unsigned char mfn_bIsValid(void)
    {
        unsigned char b_Answer = ms32ACPObjectId == -1;

        if (!b_Answer)
            b_Answer = mstRollOff.rDistBackGround && mstRollOff.rDistSatur;
        return b_Answer;
    }
    unsigned char mfn_bApplyRollOff(void);
    unsigned char mfn_bApplySectorActivation(void);
    unsigned char mfn_bApplyAllParams(unsigned char bForce);
    unsigned char mfn_bApplyPositionAndVelocity(void);
    unsigned char mfn_bPlay(const CEventResData &ro_EventResData, int s32_EventId, void (*pfn_Proc)(int));
    unsigned char mfn_bExecute(int s32_CmdId, const CUUID &ro_Id);
    CActorObj        *mpoActorObj;
    TTypedVar<float> *mpoVolumeModifier;
    TTypedVar<float> *mpoPitchModifier;
    CLinkTypeActor   *mpoActorType;
    int               ms32ACPObjectId;
    int               ms32ACPChannelId;
    int               meExtraCoeff;
    float             mfCoeffA;
    float             mfCoeffB;
    float             mfCoeffC;
    float             mfCoeffD;
    int               ms32RefreshChannel;
    RollOffParam      mstRollOff;
    unsigned char     mbWaitForKill;
    unsigned char     mbAllSoundPaused;
};

class CLinkActor : public usnd::slist<CExtraEventActor *>
{
public:
    SND_M_UsndNewDelete
    CLinkActor(int s32_ObjectId, CLinkTypeActor *po_Type) : usnd::slist<CExtraEventActor *>(0), ms32ACPObjectId(s32_ObjectId), mpoType(po_Type)
    {
        mfn_poAddExtraEventActorInstance(-1, NULL);
    }
    virtual ~CLinkActor();
    CExtraEventActor *mfn_poGetExtraEventActorInstance(int s32_ChannelId, const CEventResData *po_ResData);
    CExtraEventActor *mfn_poAddExtraEventActorInstance(int s32_ChannelId, const CEventResData *po_ResData);
    unsigned char mfn_bExecuteActorInstance(int s32_CmdId, int s32_ChannelId);
    unsigned char mfn_bExecuteListOfChannels(int s32_CmdId, usnd::slist<int> &ro_Channels);
    unsigned char mfn_bSynchroniseActorInstance(void);
    int             ms32ACPObjectId;
    CLinkTypeActor *mpoType;
};

class CLinkTypeActor : public usnd::smap<int, CLinkActor *, usnd::less<int> >
{
public:
    SND_M_UsndNewDelete
    CLinkTypeActor(TTypedVar<float> &ro_VolumeModifier, int s32_TypeId, int s32_LineId, const tdstAllRetObjectSound *pst_IActor);
    virtual ~CLinkTypeActor();
    CLinkActor *mfn_poGetActorFromIdInTypeActorInstance(int s32_ObjectId);
    CLinkActor *mfn_poAddActorInTypeActorInstance(int s32_ObjectId, int s32_ChannelId);
    unsigned char mfn_bDeleteActorInstance(int s32_ObjectId);
    unsigned char mfn_bDeleteListOfActorInstances(usnd::slist<int> &ro_Objects);
    unsigned char mfn_bSynchroniseTypeActorInstances(void);
    unsigned char mfn_bExecuteActorInTypeActorInstance(int s32_CmdId, int s32_ObjectId);
    unsigned char mfn_bExecuteListOfActors(int s32_CmdId, usnd::slist<int> &ro_Objects);
    TTypedVar<float>      &mroVolumeModifier;
    int                    ms32TypeId;
    int                    ms32LineId;
    tdstAllRetObjectSound  mstIActor;
};

struct _stVector
{
    float f32x;
    float f32y;
    float f32z;
};

class CLinkTypeActorCont : public usnd::smap<int, CLinkTypeActor *, usnd::less<int> >
{
public:
    CLinkTypeActorCont();
    ~CLinkTypeActorCont();
    static CLinkTypeActorCont &mfn_roGetInstance(void);
    CLinkTypeActor *mfn_poGetActorTypeFromId(int s32_TypeId);
    int mfn_s32AddActorType(int s32_VolId, const tdstAllRetObjectSound *pst_IActor);
    unsigned char mfn_bExecuteActorType(int s32_Cmd, int s32_TypeId);
    void mfn_vSetDefaultRolloff(const RollOffParam *pst_RollOff);
    unsigned char mfn_bExecuteListOfActorTypes(int s32_Cmd, usnd::slist<int> &ro_Types);
    unsigned char mfn_bSynchroniseTypes(void);
    static RollOffParam moACPRolloff;
    static CRolloffParam moRolloff;
};

class CSoundSemaphoreInfo
{
public:
    SND_M_UsndNewDelete
    CSoundSemaphoreInfo(int s32_ObjectId, int s32_TypeId, int s32_HandleId)
        : ms32ObjectId(s32_ObjectId), ms32TypeId(s32_TypeId), ms32HandleId(s32_HandleId) {}
    int ms32ObjectId;
    int ms32TypeId;
    int ms32HandleId;
};

class CSoundSemaphore : public usnd::smap<int, CSoundSemaphoreInfo *, usnd::less<int> >
{
public:
    SND_M_UsndNewDelete
    CSoundSemaphore(unsigned int u32_ChannelId, unsigned int u32_ChannelSize);
    ~CSoundSemaphore();
    unsigned char mfn_bAddSoundRequest(int s32_ObjectId, int s32_TypeId, int s32_HandleId);
    unsigned char mfn_bRemoveHandle(int s32_HandleId);
    unsigned int mu32ChannelId;
    unsigned int mu32ChannelSize;
};

class CSoundSemaphoreCont : public usnd::smap<int, CSoundSemaphore *, usnd::less<int> >
{
public:
    CSoundSemaphoreCont();
    ~CSoundSemaphoreCont();
    CSoundSemaphore *mfn_poAddSoundSemaphore(int s32_ChannelId, int s32_ChannelSize);
    CSoundSemaphore *mfn_poFindSoundSemaphore(int s32_ChannelId);
    unsigned char mfn_bRemoveSoundSemaphore(int s32_ChannelId);
    unsigned char mfn_bSynchroSoundSemaphore(void);
    void mfn_vDelete(void);
    static CSoundSemaphoreCont &mfn_roGetInstance(void)
    {
        static CSoundSemaphoreCont oSingleton;
        return oSingleton;
    }
};

class CLinkCallbackResObj
{
public:
    SND_M_UsndNewDelete
    CLinkCallbackResObj(CActorObj &ro_ActorObj, CResObj &ro_ResObj, int s32_Param, void (*pfn_Proc)(int));
    ~CLinkCallbackResObj();
    unsigned char mfn_bSynchroCallbackResObj(void);
    CActorObj &mroActorObj;
    CResObj   &mroResObj;
    void     (*mpfnProc)(int);
    int        ms32Param;
};

class CLinkCallbackResObjCont : public usnd::slist<CLinkCallbackResObj *>
{
public:
    CLinkCallbackResObjCont(void) : usnd::slist<CLinkCallbackResObj *>(0) {}
    static CLinkCallbackResObjCont &mfn_roGetInstance(void)
    {
        static CLinkCallbackResObjCont o_LinkCallbackResObjCont;
        return o_LinkCallbackResObjCont;
    }
    CLinkCallbackResObj *mfn_poAddCallback(CActorObj &ro_ActorObj, CResObj &ro_ResObj, int s32_Param, void (*pfn_Proc)(int));
    unsigned char mfn_bSynchroCallbackInstance(void);
};

class CLinkMicro
{
public:
    SND_M_UsndNewDelete
    CLinkMicro(const tdstAllRetMicroSound *pst_IMicro, int s32_MicroId, CMicrophone *po_Micro)
        : mrstIMicro(pst_IMicro), ms32MicroId(s32_MicroId), mroMicro(po_Micro)
    {
        mfn_bApplyPositionAndVelocity();
    }
    unsigned char mfn_bApplyPositionAndVelocity(void);
    const tdstAllRetMicroSound *mrstIMicro;
    int                         ms32MicroId;
    CMicrophone                *mroMicro;
};

class CLinkMicroCont : public usnd::smap<int, CLinkMicro *, usnd::less<int> >
{
public:
    CLinkMicroCont();
    ~CLinkMicroCont();
    static CLinkMicroCont &mfn_roGetInstance(void);
    CLinkMicro *mfn_poGetLinkMicro(int s32_MicroId);
    int mfn_s32AddMicroInstance(void);
    unsigned char mfn_bRemoveMicroInstance(int s32_MicroId);
    unsigned char mfn_bSynchroMicroInstance(void);
    unsigned char mfn_bSetMicroInterface(const tdstAllRetMicroSound *pst_IMicro);
    static tdstAllRetMicroSound mstIMicro;
};

unsigned char fn_bGetVolumeLineModifierString(int s32_LineId, char *sz_Buffer, int s32_Size);
unsigned char fn_bSetVolumeModifier(const char *sz_Name, int s32_Value);
unsigned char fn_bCreateVolumeModifier(const char *sz_Name, float f32x_Volume);
int fn_s32GetVolumeModifier(const char *sz_Name);
unsigned char fn_bDeleteGlobalVar(const char *sz_Name);
unsigned char fn_bMakeVolumeVarName(int s32_Value, usnd::sstring &ro_Name);
double int2dB(int s32_volume);

#endif
