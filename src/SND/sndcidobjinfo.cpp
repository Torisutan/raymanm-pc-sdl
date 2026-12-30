#include "SND/sndcidobjsource.hpp"

using namespace usnd;

unsigned int usnd::CIdObjInfo::ms_uiLoadedVersion;

/* 0x00479B70 */
usnd::CIdObjInfo::CIdObjInfo(const CUUID &ro_Id, const sstring &ro_ClassName, unsigned int uiPos)
    : m_oClassName(ro_ClassName), m_oId(ro_Id), m_uiPos(uiPos), m_bLoadWithFile(false), m_bUnknown25(false)
{
}

/* 0x00479C80 */
usnd::CIdObjInfo::CIdObjInfo(const CIdObjInfo &ro_Info)
    : m_oClassName(ro_Info.m_oClassName), m_oId(ro_Info.m_oId), m_uiPos(ro_Info.m_uiPos), m_oFileName(ro_Info.m_oFileName),
      m_bLoadWithFile(ro_Info.m_bLoadWithFile), m_bUnknown25(ro_Info.m_bUnknown25), m_uiSize(ro_Info.m_uiSize), m_oRefs(ro_Info.m_oRefs)
{
}

/* 0x00479E60 */
void usnd::CIdObjInfo::f_vReadInfoFromFlow(CSrcFlow &ro_Flow)
{
    int bLoadWithFile;

    CSrcFlowHelper::fs_vRead(ro_Flow, m_oClassName);
    m_oId.f_vReadFromFlow(ro_Flow);
    ro_Flow.fv_uiRead(&m_uiPos, sizeof(unsigned int), 1);
    ro_Flow.fv_uiRead(&m_uiSize, sizeof(unsigned int), 1);
    ro_Flow.fv_uiRead(&bLoadWithFile, sizeof(int), 1);
    m_bLoadWithFile = bLoadWithFile != 0;
    if (ms_uiLoadedVersion > 1)
        m_oRefs.f_vReadRefsFromFlow(ro_Flow);
}

/* 0x00479ED0 */
usnd::CIdObjRefs::CIdObjRefs(const CIdObjRefs &ro_Refs)
    : m_oRefsByKey(ro_Refs.m_oRefsByKey), m_oIds(ro_Refs.m_oIds)
{
}

/* 0x0047A030 */
usnd::CIdObjRefs::CIdObjRefs(void)
{
}

/* 0x0047A0A0 */
void usnd::CIdObjRefs::f_vReadRefsFromFlow(CSrcFlow &ro_Flow)
{
    unsigned int ui_Nb;
    unsigned int ui_NbKeys;
    unsigned int i;

    ro_Flow.fv_uiRead(&ui_Nb, sizeof(unsigned int), 1);
    for (i = 0; i < ui_Nb; i++)
    {
        CUUID o_Id;

        o_Id.f_vReadFromFlow(ro_Flow);
        m_oIds.insert(o_Id);
    }
    ro_Flow.fv_uiRead(&ui_NbKeys, sizeof(unsigned int), 1);

    smultimap<unsigned int, CUUID, less<unsigned int> >::iterator o_End = m_oRefsByKey.end();

    for (i = 0; i < ui_NbKeys; i++)
    {
        unsigned int ui_Key = 0;
        unsigned int j;

        ro_Flow.fv_uiRead(&ui_Key, sizeof(unsigned int), 1);
        ro_Flow.fv_uiRead(&ui_Nb, sizeof(unsigned int), 1);
        for (j = 0; j < ui_Nb; j++)
        {
            CUUID o_Id;

            o_Id.f_vReadFromFlow(ro_Flow);
            m_oRefsByKey.insert(o_End, spair<const unsigned int, CUUID>(ui_Key, o_Id));
        }
    }
}
