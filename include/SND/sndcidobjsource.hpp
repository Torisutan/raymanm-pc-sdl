#ifndef SND_SNDCIDOBJSOURCE_HPP
#define SND_SNDCIDOBJSOURCE_HPP

#include "SND/sndresdata.hpp"

namespace usnd
{
class CIdObjRefs
{
public:
    CIdObjRefs(void);
    CIdObjRefs(const CIdObjRefs &ro_Refs);
    void f_vReadRefsFromFlow(CSrcFlow &ro_Flow);
    typedef smultimap_class<unsigned int, CUUID, less<unsigned int> > tdoRefs;
    tdoRefs m_oRefsByKey;
    typedef sset_class<CUUID, less<CUUID> > tdoIds;
    tdoIds m_oIds;
};

class CIdObjInfo
{
public:
    SND_M_UsndNewDelete
    CIdObjInfo(const CUUID &ro_Id, const sstring &ro_ClassName, unsigned int uiPos);
    CIdObjInfo(const CIdObjInfo &ro_Info);
    void f_vReadInfoFromFlow(CSrcFlow &ro_Flow);
    static unsigned int ms_uiLoadedVersion;
    sstring          m_oClassName;
    CUUID            m_oId;
    unsigned int     m_uiPos;
    sstring          m_oFileName;
    bool             m_bLoadWithFile;
    bool             m_bUnknown25;
    unsigned int     m_uiSize;
    CIdObjRefs m_oRefs;
};

class CIdObjSource
{
public:
    CIdObjSource(void);
    ~CIdObjSource();
    virtual CIdObj *fv_poLoadIdObj(const CUUID &ro_Id);
    virtual bool fv_bOpenBankFile(const sstring &ro_FileName);
    virtual void fv_vLoadIdObjs(sset<CUUID, less<CUUID> > &ro_Ids);
    void f_vClearObjs(void);
    void f_vClearInfos(void);
    typedef smap_class<CUUID, CIdObjInfo, less<CUUID> > tdoInfos;
    typedef smap_class<CUUID, CIdObj *, less<CUUID> > tdoObjs;
    typedef smultimap_class<const char *, CIdObjInfo, less<const char *> > tdoSorted;
    tdoInfos m_oInfos;
    tdoObjs  m_oObjs;
};
}

#endif
