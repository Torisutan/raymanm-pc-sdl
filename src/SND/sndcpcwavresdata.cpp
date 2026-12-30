#include "SND/sndcwavresdata.hpp"

using namespace usnd;

const CClassInfo &usnd::CPCWavResData::ms_oClassInfo = fs_roGetPrivateClassInfo();

/* 0x0046F9C0 */
const CClassInfo &usnd::CPCWavResData::fs_roGetPrivateClassInfo(void)
{
    static const CClassInfo *po_Info = CClassFactory::fs_roGetInst().f_poDeclareClass("CPCWavResData", &CWavResData::fs_roGetPrivateClassInfo(), sizeof(CPCWavResData), 2, fs_poCreateObj, 0);

    return *po_Info;
}

/* 0x0046FAC0 */
CRTTIClass *usnd::CPCWavResData::fs_poCreateObj(void)
{
    return new CPCWavResData;
}

/* 0x0046FB20 */
usnd::CPCWavResData::CPCWavResData(void) : m_iNbResObjs(0), m_poSample(NULL)
{
}

/* 0x0046FB40 */
const CClassInfo &usnd::CPCWavResData::fv_roGetClassInfo(void) const
{
    return fs_roGetPrivateClassInfo();
}

/* 0x0046FB70 */
usnd::CPCWavResData::~CPCWavResData()
{
    f_vFreeSample();
    if (!(CUUID::ms_NULL == m_oWaveFile.f_roGetId()))
    {
        delete (CWaveFileIdObj *)m_oWaveFile;
        m_oWaveFile = NULL;
    }
}

/* 0x0046FC30 */
CResObj *usnd::CPCWavResData::fv_poCreateResObj(void)
{
    CResObj *po_Obj;
    CWaveFileIdObj *po_File = m_oWaveFile;

    if (!po_File)
        po_Obj = new CPCEmptyWavResObj(*this);
    else if (!po_File->m_bStreamed)
    {
        if (!m_poSample)
            f_vLoadSample();
        m_iNbResObjs++;
        po_Obj = new CPCStaticWavResObj(*this);
    }
    else
        po_Obj = new CPCStreamWavResObj(*this);
    if (g_poResDataNotifTarget)
        g_poResDataNotifTarget->fv_vResObjCreated(*this, po_Obj);
    return po_Obj;
}

/* 0x0046FD20 */
void usnd::CPCWavResData::f_vResObjDestroyed(CResObj *po_Obj)
{
    m_iNbResObjs--;
}

/* 0x0046FD30 */
void usnd::CPCWavResData::f_vLoadSample(void)
{
    CPCWaveFileIdObj *po_File = (CPCWaveFileIdObj *)(CWaveFileIdObj *)m_oWaveFile;

    CPCStaticSample *po_Shared = po_File->m_poPCSample;

    if (po_Shared)
    {
        m_poSample = po_Shared;
        if (m_bLoop)
            po_Shared->f_vSetLoop();
        po_File->m_poPCSample = NULL;
        return;
    }

    CEdiWaveFile *po_Edi = ((CWaveFileIdObj *)m_oWaveFile)->f_poGetEdiWaveFile();
    const tdstWaveFormat *p_stFormat = po_Edi->m_p_stFormat;
    CMemSrcFlow o_Flow(po_Edi->m_pvData, po_Edi->m_uiSize);
    tdstSampleFormat st_Format(tdstSampleFormat::ms_c_iPCM, (unsigned char)p_stFormat->m_uwNbChannels, p_stFormat->m_uiFrequency, (unsigned char)p_stFormat->m_uwNbBits, p_stFormat->m_uwNbBlockBytes);

    if (p_stFormat->m_uwFormat == tdstSampleFormat::ms_c_iPCM)
    {
        unsigned int uiNbSamples = po_Edi->m_uiSize / st_Format.m_uwNbBlockBytes;
        CFlowSampleSource o_Source(&o_Flow);
        CPCStaticSample *po_Sample = new CPCStaticSample(uiNbSamples, st_Format);

        if (m_bLoop)
            po_Sample->f_vSetLoop();
        po_Sample->fv_vSetSource(&o_Source, 0, 0);
        po_Sample->fv_bLoadSamples();
        m_poSample = po_Sample;
    }
}

/* 0x0046FF90 */
void usnd::CPCWavResData::f_vFreeSample(void)
{
    if (m_poSample)
    {
        delete m_poSample;
        m_poSample = NULL;
    }
}

/* 0x0046FFB0 */
void usnd::CPCWavResData::fv_vReadFromFlow(CSrcFlow &ro_Flow)
{
    CWavResData::fv_vReadFromFlow(ro_Flow);
    if (!CFlowContext::fs_poGetFlowContext(ro_Flow)->f_bInEditor())
        m_oWaveFile.f_vSetId(m_oWaveFileId);
}

/* 0x00470050 */
void usnd::CPCWavResData::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    CWavResData::fv_vWriteToFlow(ro_Flow);
}
