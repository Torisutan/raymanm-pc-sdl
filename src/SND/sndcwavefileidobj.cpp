#include <SDL3/SDL_stdinc.h>
#include "SND/sndcwavresdata.hpp"
#include <string.h>

using namespace usnd;

const CClassInfo &usnd::CWaveFileIdObj::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x0047E830 */
const CClassInfo &usnd::CWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().f_poDeclareClass("CWaveFileIdObj", &CRefIdObj::fs_roGetPrivateClassInfo(), sizeof(CWaveFileIdObj), 2, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x0047E930 */
CRTTIClass *usnd::CWaveFileIdObj::fs_poCreateObj(void)
{
    return new CWaveFileIdObj;
}

/* 0x0047E990 */
usnd::CWaveFileIdObj::CWaveFileIdObj(void) : m_fVolume(0.0f), m_bExternFile(true), m_bStreamed(false), m_uiPosInFile(0), m_uiSizeInFile(0)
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
    sstring o_Comment;

    CRefIdObj::fv_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_uiFileVersion);
    ReadFromFlow(ro_Flow, m_fVolume);
    if (m_fVolume > 0.0f)
        m_fVolume = 0.0f;
    ReadFromFlow(ro_Flow, m_bExternFile);
    ReadFromFlow(ro_Flow, m_bStreamed);

    CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

    if (m_bExternFile)
    {
        char cz_Path[260];
        char cz_Extension[4];

        ReadFromFlow(ro_Flow, m_oRelativePath.m_oText);
        if (m_uiFileVersion < 2)
            ReadFromFlow(ro_Flow, m_uiPosInFile);
        fn_bMakeAbsolutePath(po_Context->m_oName.c_str(), m_oRelativePath.m_oText.c_str(), cz_Path, 260);
        m_oPath.m_oText = cz_Path;
        m_uiPosInFile = 0;
        if (po_Context->f_bInEditor())
            m_poEdiWaveFile->fv_bRead(m_oPath.m_oText, false);
        if (m_bStreamed && !po_Context->f_bInEditor())
        {
            strcpy(cz_Extension, po_Context->m_oName.c_str() + po_Context->m_oName.size() - 3);
            SDL_strupr(cz_Extension);
            if (strcmp("HXB", cz_Extension) == 0)
                m_poEdiWaveFile->fv_bRead(m_oPath.m_oText, false);
            else
            {
                unsigned int uiFlowPos = po_Context->m_uiPosInFile;
                unsigned int uiPos = ro_Flow.fv_uiGetPos();
                unsigned int uiSize = fs_uiGetRest(ro_Flow, uiPos);

                CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
                CFlowContext o_Context(po_Context->f_bInEditor(), po_Context->m_oName, o_Flow, uiFlowPos);

                m_poEdiWaveFile->fv_bReadFromFlow(o_Flow, false);
            }
        }
        if (!m_bStreamed && !po_Context->f_bInEditor())
            m_poEdiWaveFile->fv_bRead(m_oPath.m_oText, true);
    }
    else
    {
        unsigned int uiFlowPos = po_Context->m_uiPosInFile;
        unsigned int uiPos = ro_Flow.fv_uiGetPos();
        unsigned int uiSize = fs_uiGetRest(ro_Flow, uiPos);
        m_oPath.m_oText = po_Context->m_oName;
        m_uiPosInFile = uiPos + uiFlowPos;

        CConfinedSrcFlow o_Flow(ro_Flow, uiSize);
        CFlowContext o_Context(po_Context->f_bInEditor(), m_oPath.m_oText, o_Flow, m_uiPosInFile);

        if (!m_bStreamed && !po_Context->f_bInEditor())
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
    WriteToFlow(ro_Flow, m_fVolume);
    WriteToFlow(ro_Flow, m_bExternFile);
    WriteToFlow(ro_Flow, m_bStreamed);
    if (m_bExternFile)
    {
        char cz_Path[260];

        CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

        if (fn_bMakeRelativePath(po_Context->m_oName.c_str(), m_oPath.m_oText.c_str(), cz_Path, 260))
            m_oRelativePath.m_oText = cz_Path;
        WriteToFlow(ro_Flow, m_oRelativePath.m_oText);
    }
    else
    {
        unsigned int uiFlowPos = CFlowContext::fs_poGetFlowContext(ro_Flow)->m_uiPosInFile;

        {
            CFlowContext *po_Context = CFlowContext::fs_poGetFlowContext(ro_Flow);

            if (&po_Context->m_oName != &m_oPath.m_oText)
                m_oPath.m_oText.assign(po_Context->m_oName.begin(), po_Context->m_oName.end());
        }

        unsigned int uiPos = ro_Flow.fv_uiGetPos();

        m_uiPosInFile = uiPos + uiFlowPos;
        m_poEdiWaveFile->fv_vWriteToFlow(ro_Flow);
        m_uiSizeInFile = ro_Flow.fv_uiGetPos() - uiPos;
    }
}
