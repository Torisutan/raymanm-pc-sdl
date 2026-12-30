#include "SND/sndceventactormap.hpp"

/* 0x00476020 */
void CEventVarNotifTarget::fv_vVarAccessed(CVar &ro_Var)
{
    CEventActorMap   &ro_Actors = fn_roGetEventActorMap();
    CExtraEventActor *po_Actor = ro_Actors.f_poFindEventActor(&ro_Var);

    if (po_Actor)
    {
        static sstring o_SwitchMaterial("iSwitchMaterial");
        static sstring o_SwitchEnvironement("iSwitchEnvironement");
        int s32_Switch = -1;

        if (ro_Var.f_roGetVarName() == o_SwitchMaterial)
            s32_Switch = 1;
        if (ro_Var.f_roGetVarName() == o_SwitchEnvironement)
            s32_Switch = 0;
        if (s32_Switch != -1)
            ((TTypedVar<int> &)ro_Var).f_vSetValue(po_Actor->mpoActorType->mstIActor.Switch(po_Actor->ms32ACPObjectId, s32_Switch));
    }
}

/* 0x00476130 */
CEventVarNotifTarget &fn_roGetEventVarNotifTarget(void)
{
    static CEventVarNotifTarget o_Inst;

    return o_Inst;
}

/* 0x00476180 */
CEventActorMap &fn_roGetEventActorMap(void)
{
    static CEventActorMap o_Inst;

    return o_Inst;
}

/* 0x00476260 */
unsigned char CEventActorMap::f_ucAddEvent(CVar *po_Var, CExtraEventActor *po_Actor)
{
    unsigned char b_Answer = 0;

    if (po_Var && po_Actor && !f_poFindEventActor(po_Var))
    {
        insert(usnd::spair<CVar *const, CExtraEventActor *>(po_Var, po_Actor));
        b_Answer = 1;
    }
    return b_Answer;
}

/* 0x004763A0 */
CExtraEventActor *CEventActorMap::f_poFindEventActor(CVar *po_Var)
{
    CExtraEventActor *po_Actor = 0;
    iterator it = find(po_Var);

    if (it != end())
        po_Actor = (*it).second;
    return po_Actor;
}
