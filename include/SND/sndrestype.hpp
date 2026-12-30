#ifndef SND_SNDRESTYPE_HPP
#define SND_SNDRESTYPE_HPP

#include "SND/smap.hpp"
#include "SND/sndresdata.hpp"
#include "SND/slist.hpp"
#include "SND/sndcprogramhdr.hpp"
#include "SND/sndcrolloffparam.hpp"
#include "SND/sndvar.hpp"

namespace usnd
{
class CCmdDescr
{
public:
    CCmdDescr(unsigned int uiId, const sstring &ro_Declaration, bool bPrivate);
    CCmdDescr(const CCmdDescr &ro_Command);
    unsigned int f_uiGetId(void) const { return m_uiId; }
    bool f_bIsPrivate(void) const { return m_bPrivate; }
    unsigned int m_uiId;
    sstring      m_oDeclaration;
    bool         m_bPrivate;
};

typedef slist<const CCmdDescr *> CCmdDescrList;

class CCmdInterface;

typedef smap<unsigned int, CCmdDescr, less<unsigned int> > CCmdDescrMapBase;
typedef smap<sstring, const CCmdInterface *, less<sstring> > CCmdInterfacePtrMap;

typedef smap_class<unsigned int, CCmdDescr, less<unsigned int> > CCmdDescrMap;

typedef smap_class<sstring, const CCmdInterface *, less<sstring> > CInterfaceMap;

class CCmdInterface
{
public:
    CCmdInterface(const sstring &ro_Name);
    void f_vAddCommand(unsigned int uiId, const sstring &ro_Declaration, bool bPrivate);
    void f_vInsertCommand(const CCmdDescr &ro_Command);
    void f_vInsertInterface(const CCmdInterface &ro_Interface);
    void f_vGetPublicCommands(CCmdDescrList &ro_List) const;
    void f_vGetPrivateCommands(CCmdDescrList &ro_List) const;
    const CCmdInterface *f_poFindInterface(const sstring &ro_Name) const;

    mutable CCmdDescrMap     m_oCommands;
    mutable CInterfaceMap    m_oInterfaces;
    mutable CInterfaceMap    m_oSubInterfaces;
    sstring                     m_oName;
};

typedef smap_class<sstring, CCmdInterface, less<sstring> > CStdInterfaceMap;

class CStdCmdInterfaces
{
public:
    CStdCmdInterfaces(void);
    ~CStdCmdInterfaces();
    static CStdCmdInterfaces &fs_roGetInst(void);
    CCmdInterface *f_poGetInterface(const sstring &ro_Name);
    void f_vAddInterface(const CCmdInterface &ro_Interface);
    CStdInterfaceMap m_oInterfaces;
};

typedef smap_class<unsigned int, CCmdDescr, less<unsigned int> > CResTypeMap;

class CResType
{
public:
    CResType(const sstring &ro_DataClassName, const sstring &ro_Name);
    CResTypeMap   m_oUnknown00;
    CCmdInterface m_oCommands;
    sstring       m_oDataClassName;
};

class CEventResType : public CResType
{
public:
    CEventResType(void);
    static CEventResType &fs_roGetInst(void);
};

class CActorResType : public CResType
{
public:
    CActorResType(void);
    static CActorResType &fs_roGetInst(void);
};

class CProgramResType : public CResType
{
public:
    CProgramResType(void);
    static CProgramResType &fs_roGetInst(void);
};

class CWavResType : public CResType
{
public:
    CWavResType(void);
    static CWavResType &fs_roGetInst(void);
};

class CEventResObj : public CResObj
{
public:
    CEventResObj(CResData &ro_ResData);
    virtual void fv_vExecCmd(unsigned int uiCmd, void *pv_Param) {}
};

class CProgramResData;

typedef sset<CIdObjPtr<CProgramResData>, less<CIdObjPtr<CProgramResData> > > CProgramSet;
typedef smap_class<sstring, CVarData *, less<sstring> > CVarDataMap;

class CActorResData : public CResData
{
public:
    CActorResData(void);
    virtual ~CActorResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs);
    virtual CResType &fv_roGetResType(void);
    virtual CResObj *fv_poCreateResObj(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static const CClassInfo &ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    void f_vAddProgram(const CUUID &ro_Id);
    void f_vAddVar(CVarData *po_Data, const sstring &ro_Name);
    void f_vClearVars(void);
    void f_vDeclareVars(CVarAccess *po_VarAccess);
    bool          m_b3D;
    CProgramSet   m_oPrograms;
    CVarDataMap   m_oVars;
    CRolloffParam m_oRolloff;
    CVarAccess   *m_poVarAccess;
};

class CProgramResData : public CResData
{
public:
    CProgramResData(void);
    virtual ~CProgramResData();
    virtual const CClassInfo &fv_roGetClassInfo(void) const;
    virtual void fv_vReadFromFlow(CSrcFlow &ro_Flow);
    virtual void fv_vWriteToFlow(CDestFlow &ro_Flow);
    virtual void fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs);
    virtual CResType &fv_roGetResType(void);
    virtual CResObj *fv_poCreateResObj(void);
    static const CClassInfo &fs_roGetPrivateClassInfo(void);
    static const CClassInfo &ms_oClassInfo;
    static CRTTIClass *fs_poCreateObj(void);
    unsigned char *f_pcGetDataPtr(void);
    unsigned int f_uiGetDataSize(void) const;
    bool f_bAllocData(void);
    void f_vAddReferencedRes(const CUUID &ro_Id);
    CProgramHdr             m_oHdr;
    slist< CIdObjPtr<CResData> > m_oReferencedRes;
    bool                    m_bDataAllocated;
    unsigned char          *m_p_ucData;
};

class CResDataNotifTarget
{
public:
    virtual void fv_vResObjCreated(CResData &ro_ResData, CResObj *po_ResObj) = 0;
};
}

extern usnd::CResDataNotifTarget *g_poResDataNotifTarget;

#endif
