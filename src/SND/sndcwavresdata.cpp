#include "SND/sndcwavresdata.hpp"
#include "SND/sndclanguagemng.hpp"

using namespace usnd;

const CClassInfo &usnd::CWavResData::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x0047B5B0 */
const CClassInfo &usnd::CWavResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().f_poDeclareClass("CWavResData", &CResData::fs_roGetPrivateClassInfo(), sizeof(CWavResData), 2, 0, 0);

    return *po_Info;
}

/* 0x0047B6B0 */
usnd::CWavResData::CWavResData(void)
    : m_fVolume(0.0f), m_fPitch(1.0f), m_fPan(0.5f), m_bLoop(false), m_bMultiLanguage(false), m_bStopWhenAsked(true), m_bPositionable(true)
{
}

/* 0x0047B750 */
const CClassInfo &usnd::CWavResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x0047B780 */
usnd::CWavResData::~CWavResData()
{
}

/* 0x0047B900 */
CResType &usnd::CWavResData::fv_roGetResType(void)
{
    return CWavResType::fs_roGetInst();
}

/* 0x0047B910 */
void usnd::CWavResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CResData::fv_vReadFromFlow(ro_Flow);
    if (m_uiVersion > 1)
    {
        sstring o_Comment;

        ReadFromFlow(ro_Flow, o_Comment);
        m_oComment = o_Comment;
    }
    ReadFromFlow(ro_Flow, m_fVolume);
    ReadFromFlow(ro_Flow, m_fPan);
    ReadFromFlow(ro_Flow, m_fPitch);
    ReadFromFlow(ro_Flow, m_bLoop);
    if (m_uiVersion > 1)
    {
        ReadFromFlow(ro_Flow, m_bPositionable);
        ReadFromFlow(ro_Flow, m_bStopWhenAsked);
    }
    else
    {
        unsigned int uiNotUsed;

        ReadFromFlow(ro_Flow, uiNotUsed);
        ReadFromFlow(ro_Flow, uiNotUsed);
        ReadFromFlow(ro_Flow, uiNotUsed);
        ReadFromFlow(ro_Flow, uiNotUsed);
        ReadFromFlow(ro_Flow, uiNotUsed);
    }
    m_oWaveFileId.f_vReadFromFlow(ro_Flow);
    ReadFromFlow(ro_Flow, m_bMultiLanguage);
    if (m_bMultiLanguage)
    {
        unsigned int uiNb;

        m_oWaveFileIds.clear();
        ReadFromFlow(ro_Flow, uiNb);
        for (unsigned int ui = 0; ui < uiNb; ui++)
        {
            CUUID o_Id;
            unsigned int uiLanguage;

            ReadFromFlow(ro_Flow, uiLanguage);
            o_Id.f_vReadFromFlow(ro_Flow);
            m_oWaveFileIds.insert(spair<const unsigned int, CUUID>(uiLanguage, o_Id));
        }

        unsigned int uiLanguage = CLanguageMng::fs_roGetInst().f_uiGetCurrentLanguage();
        smap<unsigned int, CUUID, less<unsigned int> >::iterator it = m_oWaveFileIds.find(uiLanguage);

        if (it == m_oWaveFileIds.end())
            it = m_oWaveFileIds.begin();
        m_oWaveFileId = (*it).second;
    }
}

/* 0x0047BDF0 */
void usnd::CWavResData::fv_vGetReferencedObjects(slist<CRefIdObj *> &ro_Objs)
{
    if (m_oWaveFile)
    {
        CWaveFileIdObj *po_Obj = m_oWaveFile;

        ro_Objs.push_back(po_Obj);
    }
}

/* 0x0047BB50 */
void usnd::CWavResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CResData::fv_vWriteToFlow(ro_Flow);
    if (fv_roGetClassInfo().m_uiVersion > 1)
        WriteToFlow(ro_Flow, m_oComment);
    WriteToFlow(ro_Flow, m_fVolume);
    WriteToFlow(ro_Flow, m_fPan);
    WriteToFlow(ro_Flow, m_fPitch);
    WriteToFlow(ro_Flow, m_bLoop);
    if (fv_roGetClassInfo().m_uiVersion > 1)
    {
        WriteToFlow(ro_Flow, m_bPositionable);
        WriteToFlow(ro_Flow, m_bStopWhenAsked);
    }
    else
    {
        WriteToFlow(ro_Flow, true);
        WriteToFlow(ro_Flow, true);
        WriteToFlow(ro_Flow, true);
        WriteToFlow(ro_Flow, true);
    }
    m_oWaveFileId.f_vWriteToFlow(ro_Flow);
    WriteToFlow(ro_Flow, m_bMultiLanguage);
    if (m_bMultiLanguage)
    {
        WriteToFlow(ro_Flow, m_oWaveFileIds.size());
        smap<unsigned int, CUUID, less<unsigned int> >::iterator it;

        for (it = m_oWaveFileIds.begin(); it != m_oWaveFileIds.end(); it++)
        {
            unsigned int uiLanguage = (*it).first;
            CUUID o_Id = (*it).second;

            WriteToFlow(ro_Flow, uiLanguage);
            o_Id.f_vWriteToFlow(ro_Flow);
        }
    }
}
