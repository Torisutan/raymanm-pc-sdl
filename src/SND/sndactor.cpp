#include <stdio.h>
#include <string.h>
#include "FIL/Specif/PC_Path.h"
#include "SND/sndclink.hpp"
#include "SND/sndcunknown00463840.hpp"
#include "SND/sndcunknown00464330.hpp"
#include "SND/snddef.h"
#include "SND/snd3d.h"
#include "SND/sndactor.h"
#include "SND/sndunknown004621d0.h"


static const char DAT_005B1778[] = "None";
static bool gs_bUnknown006264F8 = false;

/* 0x0045FD00 */
extern "C" int SND_fn_iInitSound(SND_tdstInitStruct *p_stInit)
{
    CUnknown00464330::FUN_00464340().FUN_00464390();
    if (!gs_bUnknown006264F8)
    {
        CUnknown00463840 o_Init;
        RollOffParam stRollOff;
        char szPath[0x400];
        char szValue[0x400];
        float f_Value;

        FUN_00463870(&o_Init);
        stRollOff.rDistSatur = 8 * 0x10000;
        stRollOff.rDistBackGround = 64 * 0x10000;
        if (SND_fn_bResolveFileName("dll\\SND_CPA.INI", szPath))
        {
            strcpy(szValue, DAT_005B1778);
            FIL_fn_vReadIniString(szPath, "Options", "SXD_DIST_SATUR", szValue, 0x3FF);
            if (strcmp(szValue, DAT_005B1778))
            {
                sscanf(szValue, "%f", &f_Value);
                stRollOff.rDistSatur = (long)((double)f_Value * 65536.0f);
            }
            strcpy(szValue, DAT_005B1778);
            FIL_fn_vReadIniString(szPath, "Options", "SXD_DIST_BACK", szValue, 0x3FF);
            if (strcmp(szValue, DAT_005B1778))
            {
                sscanf(szValue, "%f", &f_Value);
                stRollOff.rDistBackGround = (long)((double)f_Value * 65536.0f);
            }
        }
        CLinkTypeActorCont &ro_Cont = CLinkTypeActorCont::mfn_roGetInstance();
        ro_Cont.mfn_vSetDefaultRolloff(&stRollOff);
        gs_bUnknown006264F8 = true;
        o_Init.FUN_00402EA0();
    }
    return 3;
}

/* 0x0045FEC0 */
extern "C" long SND_fn_iDesInitSound(void)
{
    FUN_004638F0();
    return 3;
}

/* 0x0045FED0 */
extern "C" void __stdcall SND_fn_vGetDefaultRollOff(RollOffParam *rolloff)
{
    CLinkTypeActorCont::mfn_roGetInstance();
    rolloff->rDistSatur = CLinkTypeActorCont::moACPRolloff.rDistSatur;
    rolloff->rDistBackGround = CLinkTypeActorCont::moACPRolloff.rDistBackGround;
}

/* 0x0045FEF0 */
extern "C" void __stdcall SND_fn_vSetDefaultRollOff(RollOffParam *rolloff)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_vSetDefaultRolloff(rolloff);
}

/* 0x0045FF10 */
extern "C" long SND_fn_lAddObjectTypeSound2(tdstAllRetObjectSound *pst_IActor, long s32_VolId)
{
    return CLinkTypeActorCont::mfn_roGetInstance().mfn_s32AddActorType(s32_VolId, pst_IActor);
}

/* 0x0045FF30 */
void SND_fn_vScanActor(void)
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
                (*it)->mpoActorObj->fv_vExecCmd(0x44D, NULL);
                (*it)->mpoActorObj->FUN_004649C0();
            }
        }
    }
}

/* 0x00460020 */
extern "C" void SND_fn_vKillObjectSound2(long s32_ObjectId, long s32_TypeId)
{
    CLinkTypeActor *poType;

    poType = CLinkTypeActorCont::mfn_roGetInstance().mfn_poGetActorTypeFromId(s32_TypeId);
    if (poType)
        poType->mfn_bExecuteActorInTypeActorInstance(1, s32_ObjectId);
}

/* 0x00460050 */
extern "C" void SND_fn_vKillAllObjectTypeSound(long s32_TypeId)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(1, s32_TypeId);
}

/* 0x00460070 */
extern "C" void SND_fn_vPauseAllObjectTypeSound(long s32_TypeId)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(2, s32_TypeId);
}

/* 0x00460090 */
extern "C" void SND_fn_vResumeAllObjectTypeSound(long s32_TypeId)
{
    CLinkTypeActorCont::mfn_roGetInstance().mfn_bExecuteActorType(3, s32_TypeId);
}

/* 0x004600B0 */
extern "C" void SND_fn_vPauseSound(void)
{
    SND_fn_vPauseAllObjectTypeSound(-2);
}

/* 0x004600C0 */
extern "C" void SND_fn_vResumeSound(void)
{
    SND_fn_vResumeAllObjectTypeSound(-2);
}

extern const long DAT_00583B40;

/* 0x004600D0 */
extern "C" void __stdcall SND_fn_vKillAllObjectSound(void)
{
    long i;

    SND_fn_vSynchroSound();
    SND_fn_vPauseSound();
    SND_fn_vKillAllObjectTypeSound(-2);
    for (i = 0; i < 2 * (DAT_00583B40 + 1); i++)
        SND_fn_vSynchroSound();
    CSoundSemaphoreCont::mfn_roGetInstance().mfn_vDelete();
    SND_fn_vScanActor();
}
