#ifndef SND_SNDCACTORPROGRAMCONTEXT_HPP
#define SND_SNDCACTORPROGRAMCONTEXT_HPP

#include "SND/sndcprogramcontext.hpp"
#include "SND/sndcresobjstate.hpp"
#include "SND/sndthread.hpp"

class CActorObj;

namespace usnd
{
class CActorNotifTarget
{
public:
    virtual void fv_vRunningObjAdded(CActorObj *po_Actor, CResObj *po_Obj) = 0;
    virtual void fv_vRunningObjRemoved(CActorObj *po_Actor, CResObj *po_Obj) = 0;
    virtual void fv_vVarCreated(CActorObj *po_Actor, CVar *po_Var) = 0;
    virtual void fv_vUnknown3(void) = 0;
    virtual void fv_vActorCreated(CActorObj *po_Actor) = 0;
    virtual void fv_vActorDestroyed(CActorObj *po_Actor) = 0;
    virtual void fv_vActorInfoChanged(CActorObj *po_Actor) = 0;
};

struct CUnknownStringIsLess
{
    bool operator()(const char *sz_Left, const char *sz_Right) const { return strcmp(sz_Left, sz_Right) < 0; }
};

typedef smap_class<const char *, CVar *, CUnknownStringIsLess> CActorVarPtrMap;

class CActorProgramContext : public CProgramContext, public CVarAccess
{
public:
    CActorProgramContext(CActorObj *po_Actor);
    ~CActorProgramContext();
    virtual void fv_vAddRunningObj(CResObj &ro_Obj, const sstring &ro_Name, bool bResident, CResObj *po_Parent);
    virtual void fv_vRemoveRunningObj(CResObj &ro_Obj);
    virtual void fv_vGetRunningObjsByName(const sstring &ro_Name, slist<CResObj *> &ro_Objs);
    virtual void fv_uiGetAllRunningObjs(slist<CResObj *> &ro_Objs);
    virtual void fv_vCallHandler(const sstring &ro_Name, void *pv_Params);
    virtual bool fv_bGetRunningObjUserData(CResObj &ro_Obj, sstring &ro_Name, unsigned int &rui_Id);
    virtual void fv_vAddRunningObjRef(CResObj &ro_Obj);
    virtual void fv_vReleaseRunningObjRef(CResObj &ro_Obj);
    virtual unsigned char fv_bAreThereRunningObjs(void);
    virtual CVar *fv_poGetVar(const char *sz_Name);
    virtual CVar *fv_poCreateVar(const sstring &ro_Name, const CSndVarType &ro_Type, const CVarData *po_Data);
    void f_vUpdateRunningObjs(void);
    void f_vRefresh(void);
    void f_vKill(void);
    CResObjState *f_poAddState(CResObj &ro_Obj, const sstring &ro_Name, CResObj *po_Parent);
    CResObjState *f_poFindState(CResObj &ro_Obj);
    static CActorNotifTarget *ms_poNotifTarget;
    CResObjState m_oHead;
    CActorObj   *m_poActor;
    typedef CActorVarPtrMap tdoVars;
    tdoVars      m_oVars;
};
}

#endif
