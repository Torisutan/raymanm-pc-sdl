#include "SND/sndcidobjsource.hpp"

using namespace usnd;

extern const long g_c_lNbSynchroDelays = 0;

/* 0x00468100 */
usnd::CIdObjSource::CIdObjSource(void)
{
}

/* 0x004681A0 */
usnd::CIdObjSource::~CIdObjSource()
{
}

/* 0x00468350 */
CIdObj *usnd::CIdObjSource::fv_poLoadIdObj(const CUUID &ro_Id)
{
    smap<CUUID, CIdObj *, less<CUUID> >::iterator o_Obj = m_oObjs.find(ro_Id);

    if (o_Obj != m_oObjs.end())
    {
        CIdObj *po_Obj = (*o_Obj).second;

        m_oObjs.erase(o_Obj);
        return po_Obj;
    }

    smap<CUUID, CIdObjInfo, less<CUUID> >::iterator o_It = m_oInfos.find(ro_Id);

    if (o_It == m_oInfos.end())
        return NULL;

    CIdObjInfo &ro_Info = (*o_It).second;
    CStdFileSrcFlow   o_File;

    if (!o_File.f_bOpen(ro_Info.m_oFileName.c_str()))
        return NULL;
    o_File.fv_uiSetPos(ro_Info.m_uiPos, CFlow::E_Begin);

    CConfinedSrcFlow o_Flow(o_File, ro_Info.m_uiSize);
    CFlowContext     o_Context(false, ro_Info.m_oFileName, o_Flow, o_File.fv_uiGetPos());
    sstring          o_Name;

    CSrcFlowHelper::fs_vRead(o_Flow, o_Name);

    CIdObj *po_New = (CIdObj *)CClassFactory::fs_roGetInst().f_poCreateObj(sstring(ro_Info.m_oClassName.c_str()));

    po_New->fv_vReadFromFlow(o_Flow);
    return po_New;
}

/* 0x004685F0 */
bool usnd::CIdObjSource::fv_bOpenBankFile(const sstring &ro_FileName)
{
    CStdFileSrcFlow o_File;

    if (!o_File.f_bOpen(ro_FileName.c_str()))
        return false;

    unsigned int ui_Size;
    unsigned int ui_NotUsed;
    unsigned int ui_Nb;

    ReadFromFlow(o_File, ui_Size);
    o_File.fv_uiSetPos(ui_Size - 4, CFlow::E_Current);
    ReadFromFlow(o_File, ui_NotUsed);
    ReadFromFlow(o_File, CIdObjInfo::ms_uiLoadedVersion);
    ReadFromFlow(o_File, ui_Nb);

    slist<CIdObjInfo> o_ToLoad(0);

    for (unsigned int ui = 0; ui < ui_Nb; ui++)
    {
        CIdObjInfo o_Info(CUUID::ms_NULL, "", 0);

        o_Info.f_vReadInfoFromFlow(o_File);
        o_Info.m_oFileName = ro_FileName;
        m_oInfos.insert(tdoInfos::V(o_Info.m_oId, o_Info));
        if (o_Info.m_bLoadWithFile)
            o_ToLoad.push_front(o_Info);
    }
    for (slist<CIdObjInfo>::iterator o_It = o_ToLoad.begin(); o_It != o_ToLoad.end(); ++o_It)
    {
        o_File.fv_uiSetPos((*o_It).m_uiPos, CFlow::E_Begin);

        CConfinedSrcFlow o_Flow(o_File, (*o_It).m_uiSize);
        CFlowContext     o_Context(false, ro_FileName, o_Flow, o_File.fv_uiGetPos());
        sstring          o_Name;

        CSrcFlowHelper::fs_vRead(o_Flow, o_Name);

        CIdObj *po_New = (CIdObj *)CClassFactory::fs_roGetInst().f_poCreateObj(sstring((*o_It).m_oClassName.c_str()));

        po_New->fv_vReadFromFlow(o_Flow);
        m_oObjs.insert(tdoObjs::V(po_New->m_oId, po_New));
    }
    return true;
}

/* 0x00468EA0 */
void usnd::CIdObjSource::fv_vLoadIdObjs(sset<CUUID, less<CUUID> > &ro_Ids)
{
    tdoSorted o_Infos;
    sset<CUUID, less<CUUID> >::iterator o_Id;

    for (o_Id = ro_Ids.begin(); o_Id != ro_Ids.end(); o_Id++)
    {
        tdoObjs::iterator o_Obj;

        o_Obj = m_oObjs.find(*o_Id);
        if (o_Obj == m_oObjs.end())
        {
            tdoInfos::iterator o_It;

            o_It = m_oInfos.find(*o_Id);

            if (o_It != m_oInfos.end())
                o_Infos.insert(tdoSorted::V((*o_It).second.m_oFileName.c_str(), CIdObjInfo((*o_It).second)));
        }
    }

    sstring         o_FileName("");
    CStdFileSrcFlow o_File;

    for (tdoSorted::iterator o_It = o_Infos.begin(); o_It != o_Infos.end(); o_It++)
    {
        CIdObjInfo &ro_Info = (*o_It).second;

        if (o_FileName != ro_Info.m_oFileName)
        {
            o_FileName = ro_Info.m_oFileName;
            o_File.f_vClose();
            if (!o_File.f_bOpen(o_FileName.c_str()))
                return;
        }
        o_File.fv_uiSetPos(ro_Info.m_uiPos, CFlow::E_Begin);

        CConfinedSrcFlow o_Flow(o_File, ro_Info.m_uiSize);
        CFlowContext     o_Context(false, o_FileName, o_Flow, o_File.fv_uiGetPos());
        sstring          o_Name;

        CSrcFlowHelper::fs_vRead(o_Flow, o_Name);

        CIdObj *po_New = (CIdObj *)CClassFactory::fs_roGetInst().f_poCreateObj(ro_Info.m_oClassName.c_str());

        po_New->fv_vReadFromFlow(o_Flow);
        m_oObjs.insert(tdoObjs::V(po_New->m_oId, po_New));
    }
}

/* 0x004694A0 */
void usnd::CIdObjSource::f_vClearObjs(void)
{
    m_oObjs.clear();
}

/* 0x004695B0 */
void usnd::CIdObjSource::f_vClearInfos(void)
{
    m_oInfos.clear();
}
