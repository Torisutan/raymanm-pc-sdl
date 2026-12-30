#ifndef SND_SNDCEVENTACTORMAP_HPP
#define SND_SNDCEVENTACTORMAP_HPP

#include "SND/sndclink.hpp"

class CEventActorMap : public usnd::smap<CVar *, CExtraEventActor *, usnd::less<CVar *> >
{
public:
    unsigned char f_ucAddEvent(CVar *po_Var, CExtraEventActor *po_Actor);
    CExtraEventActor *f_poFindEventActor(CVar *po_Var);
};

extern CEventActorMap &fn_roGetEventActorMap(void);

class CEventVarNotifTarget : public CVarNotifTarget
{
public:
    virtual void fv_vVarChanged(CVar &ro_Var) {}
    virtual void fv_vVarDestroyed(CVar &ro_Var) {}
    virtual void fv_vVarAccessed(CVar &ro_Var);
};

extern CEventVarNotifTarget &fn_roGetEventVarNotifTarget(void);

#endif
