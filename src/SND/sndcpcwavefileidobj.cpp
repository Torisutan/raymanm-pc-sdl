#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const CClassInfo &usnd::CPCWaveFileIdObj::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x00470080 */
const CClassInfo &usnd::CPCWaveFileIdObj::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().f_poDeclareClass("CPCWaveFileIdObj", &CWaveFileIdObj::fs_roGetPrivateClassInfo(), sizeof(CPCWaveFileIdObj), 1, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x00470180 */
CRTTIClass *usnd::CPCWaveFileIdObj::fs_poCreateObj(void)
{
    return new CPCWaveFileIdObj;
}

/* 0x004701E0 */
usnd::CPCWaveFileIdObj::CPCWaveFileIdObj(void) : m_poPCSample(NULL)
{
    m_poEdiWaveFile = new CWaveFile;
}

/* 0x00470250 */
const CClassInfo &usnd::CPCWaveFileIdObj::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x00470280 */
usnd::CPCWaveFileIdObj::~CPCWaveFileIdObj()
{
    if (m_poPCSample)
    {
        delete m_poPCSample;
        m_poPCSample = NULL;
    }
}

/* 0x004702E0 */
void usnd::CPCWaveFileIdObj::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vReadFromFlow(ro_Flow);
    if (!m_bStreamed && !CFlowContext::fs_poGetFlowContext(ro_Flow)->f_bInEditor())
    {
        CEdiWaveFile *po_Edi = f_poGetEdiWaveFile();
        const tdstWaveFormat *p_stFormat = po_Edi->m_p_stFormat;
        CMemSrcFlow o_Flow(po_Edi->m_pvData, po_Edi->m_uiSize);
        tdstSampleFormat st_Format(tdstSampleFormat::ms_c_iPCM, (unsigned char)p_stFormat->m_uwNbChannels, p_stFormat->m_uiFrequency, (unsigned char)p_stFormat->m_uwNbBits, p_stFormat->m_uwNbBlockBytes);
        CDeletableSampleSource *po_Source = NULL;
        CPCStaticSample *po_Sample = NULL;

        if (p_stFormat->m_uwFormat == tdstSampleFormat::ms_c_iPCM)
        {
            unsigned int uiNbSamples = po_Edi->m_uiSize / st_Format.m_uwNbBlockBytes;

            po_Source = new CFlowSampleSource(&o_Flow);
            po_Sample = new CPCStaticSample(uiNbSamples, st_Format);
        }
        po_Sample->fv_vSetSource(po_Source, 0, 0);
        po_Sample->fv_bLoadSamples();
        m_poPCSample = po_Sample;
        delete po_Source;
    }
}

/* 0x004704D0 */
void usnd::CPCWaveFileIdObj::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWaveFileIdObj::fv_vWriteToFlow(ro_Flow);
}
