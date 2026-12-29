#include "SND/sndcwavresdata.hpp"
#include "SND/sndcflowcontext.hpp"

#include <windows.h>
#include <string.h>

using namespace usnd;

const CClassInfo &usnd::CWaveFileIdObj::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x0047E830 */
const CClassInfo &usnd::CWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().FUN_00479050("CWaveFileIdObj", &CRefIdObj::fs_roGetPrivateClassInfo(), sizeof(CWaveFileIdObj), 2, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x0047E930 */
CRTTIClass *usnd::CWaveFileIdObj::fs_poCreateObj(void)
{
    return new CWaveFileIdObj;
}

/* 0x0047E990 */
usnd::CWaveFileIdObj::CWaveFileIdObj(void) : m_fUnknown10(0.0f), m_bUnknown14(true), m_bUnknown15(false), m_uiUnknown18(0), m_uiUnknown1C(0)
{
}

/* 0x0047EA50 */
const CClassInfo &usnd::CWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x0047EA80 */
usnd::CWaveFileIdObj::~CWaveFileIdObj()
{
    delete m_poEdiWaveFile;
    m_poEdiWaveFile = NULL;
}

/* 0x0047EB10 */
CEdiWaveFile *usnd::CWaveFileIdObj::f_poGetEdiWaveFile(void)
{
    return m_poEdiWaveFile;
}

/* 0x0047EB20 */
static inline unsigned int fs_uiGetRest(CSrcFlow &ro_Flow, unsigned int uiPos)
{
    unsigned int uiSize = ro_Flow.fv_uiSetPos(0, CFlow::E_End) - uiPos;

    ro_Flow.fv_uiSetPos(uiPos, CFlow::E_Begin);
    return uiSize;
}

void usnd::CWaveFileIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    sstring o_Unknown;

    CRefIdObj::fv_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_uiUnknown3C);
    ReadFromFlow(ro_Flow, m_fUnknown10);
    if (m_fUnknown10 > 0.0f)
        m_fUnknown10 = 0.0f;
    ReadFromFlow(ro_Flow, m_bUnknown14);
    ReadFromFlow(ro_Flow, m_bUnknown15);

    CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

    if (m_bUnknown14)
    {
        char cz_Path[MAX_PATH];
        char cz_Extension[4];

        ReadFromFlow(ro_Flow, m_oUnknown2C.m_oText);
        if (m_uiUnknown3C < 2)
            ReadFromFlow(ro_Flow, m_uiUnknown18);
        FUN_00462110(po_Context->m_oName.c_str(), m_oUnknown2C.m_oText.c_str(), cz_Path, MAX_PATH);
        m_oUnknown20.m_oText = cz_Path;
        m_uiUnknown18 = 0;
        if (po_Context->f_bInEditor())
            m_poEdiWaveFile->fv_bRead(m_oUnknown20.m_oText, false);
        if (m_bUnknown15 && !po_Context->f_bInEditor())
        {
            strcpy(cz_Extension, po_Context->m_oName.c_str() + po_Context->m_oName.size() - 3);
            strupr(cz_Extension);
            if (strcmp("HXB", cz_Extension) == 0)
                m_poEdiWaveFile->fv_bRead(m_oUnknown20.m_oText, false);
            else
            {
                unsigned int uiUnknown = po_Context->m_uiUnknown14;
                unsigned int uiPos = ro_Flow.fv_uiGetPos();
                unsigned int uiSize = fs_uiGetRest(ro_Flow, uiPos);

                CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
                CFlowContext o_Context(po_Context->f_bInEditor(), po_Context->m_oName, o_Flow, uiUnknown);

                m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, false);
            }
        }
        if (!m_bUnknown15 && !po_Context->f_bInEditor())
            m_poEdiWaveFile->fv_bRead(m_oUnknown20.m_oText, true);
    }
    else
    {
        unsigned int uiUnknown = po_Context->m_uiUnknown14;
        unsigned int uiPos = ro_Flow.fv_uiGetPos();
        unsigned int uiSize = fs_uiGetRest(ro_Flow, uiPos);
        m_oUnknown20.m_oText = po_Context->m_oName;
        m_uiUnknown18 = uiPos + uiUnknown;

        CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
        CFlowContext o_Context(po_Context->f_bInEditor(), m_oUnknown20.m_oText, o_Flow, m_uiUnknown18);

        if (!m_bUnknown15 && !po_Context->f_bInEditor())
            m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, true);
        else
            m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, false);
    }
}

/* 0x0047EFA0 */
void usnd::CWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CRefIdObj::fv_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, fs_roGetPrivateClassInfo().m_uiVersion);
    WriteToFlow(ro_Flow, m_fUnknown10);
    WriteToFlow(ro_Flow, m_bUnknown14);
    WriteToFlow(ro_Flow, m_bUnknown15);
    if (m_bUnknown14)
    {
        char cz_Path[MAX_PATH];

        CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

        if (FUN_004620B0(po_Context->m_oName.c_str(), m_oUnknown20.m_oText.c_str(), cz_Path, MAX_PATH))
            m_oUnknown2C.m_oText = cz_Path;
        WriteToFlow(ro_Flow, m_oUnknown2C.m_oText);
    }
    else
    {
        unsigned int uiUnknown = CFlowContext::fs_poGetFlowContext(ro_Flow)->m_uiUnknown14;

        {
            CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

            if (&po_Context->m_oName != &m_oUnknown20.m_oText)
                m_oUnknown20.m_oText.assign(po_Context->m_oName.begin(), po_Context->m_oName.end());
        }

        unsigned int uiPos = ro_Flow.fv_uiGetPos();

        m_uiUnknown18 = uiPos + uiUnknown;
        m_poEdiWaveFile->fv_vWriteToFlow(ro_Flow);
        m_uiUnknown1C = ro_Flow.fv_uiGetPos() - uiPos;
    }
}
