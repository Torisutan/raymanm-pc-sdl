#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x0047E610 */
void usnd::CPCStaticSample::f_vSetLoop(void)
{
    m_bLoop = true;
}

/* 0x0047DD60 */
void usnd::CPCStaticSample::fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

/* 0x0047E430 */
bool usnd::CPCStaticSample::fv_bPlay(void *pv_Handle)
{
    CPCStaticSound *po_Sound = (CPCStaticSound *)pv_Handle;

    po_Sound->m_bLoop = m_bLoop;
    return po_Sound->f_bChangeState(CPCStaticSound::ms_c_iStopped, CPCStaticSound::ms_c_iStartAsked);
}

/* 0x0047E460 */
bool usnd::CPCStaticSample::fv_bSetEndProc(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User)
{
    CPCStaticSound *po_Sound = (CPCStaticSound *)pv_Handle;

    po_Sound->m_pvUser = pv_User;
    po_Sound->m_pfn_vProc = pfn_vProc;
    return true;
}

/* 0x0047E480 */
void usnd::CPCStaticSample::fv_vStop(void *pv_Handle)
{
    CPCStaticSound *po_Sound = (CPCStaticSound *)pv_Handle;

    po_Sound->f_vStop();
}

/* 0x0047E510 */
void usnd::CPCStaticSample::fv_vPause(void *pv_Handle)
{
    CPCStaticSound *po_Sound = (CPCStaticSound *)pv_Handle;

    if (!po_Sound->f_bChangeState(CPCStaticSound::ms_c_iPlaying, CPCStaticSound::ms_c_iPauseAsked))
        po_Sound->f_bChangeState(CPCStaticSound::ms_c_iStartAsked, CPCStaticSound::ms_c_iPaused);
}

/* 0x0047E550 */
void usnd::CPCStaticSample::fv_vResume(void *pv_Handle)
{
    CPCStaticSound *po_Sound = (CPCStaticSound *)pv_Handle;

    if (!po_Sound->f_bChangeState(CPCStaticSound::ms_c_iPaused, CPCStaticSound::ms_c_iStartAsked))
        po_Sound->f_bChangeState(CPCStaticSound::ms_c_iPauseAsked, CPCStaticSound::ms_c_iPlaying);
}

/* 0x0047E590 */
bool usnd::CPCStaticSample::fv_bIsHandlePlaying(void *pv_Handle)
{
    return ((CPCStaticSound *)pv_Handle)->f_bIsRunning();
}

/* 0x0047E5B0 */
void usnd::CPCStaticSample::fv_vSetVolume(float f_Volume, void *pv_Handle)
{
    ((CPCStaticSound *)pv_Handle)->m_fVolume = f_Volume;
}

/* 0x0047E5D0 */
void usnd::CPCStaticSample::fv_vSetPitch(float f_Pitch, void *pv_Handle)
{
    ((CPCStaticSound *)pv_Handle)->m_fPitch = f_Pitch;
}

/* 0x0047E5F0 */
void usnd::CPCStaticSample::fv_vSetPan(float f_Pan, void *pv_Handle)
{
    ((CPCStaticSound *)pv_Handle)->m_fPan = f_Pan;
}

/* 0x0047E5C0 */
float usnd::CPCStaticSample::fv_fGetVolume(void *pv_Handle)
{
    return ((CPCStaticSound *)pv_Handle)->m_fVolume;
}

/* 0x0047E5E0 */
float usnd::CPCStaticSample::fv_fGetPitch(void *pv_Handle)
{
    return ((CPCStaticSound *)pv_Handle)->m_fPitch;
}

/* 0x0047E600 */
float usnd::CPCStaticSample::fv_fGetPan(void *pv_Handle)
{
    return ((CPCStaticSound *)pv_Handle)->m_fPan;
}

/* 0x0047DB30 */
usnd::CPCStaticSample::~CPCStaticSample()
{
    while (!m_oSounds.empty())
    {
        CPCStaticSound *po_Sound = f_poGetSound();

        po_Sound->f_vStop();
        po_Sound->m_bToDelete = true;
    }
    if (m_poSamples)
        m_poSamples->f_vRemoveUser();
}

/* 0x0047DA30 */
usnd::CPCStaticSample::CPCStaticSample(unsigned int uiNbSamples, const tdstSampleFormat &ro_Format)
    : m_oFormat(ro_Format), m_uiSourceOutput(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_bLoop(false), m_oSounds(0), m_poSource(NULL), m_poSamples(NULL)
{
}

/* 0x0047DD80 */
bool usnd::CPCStaticSample::fv_bLoadSamples(void)
{
    void *pv_Data = usnd_malloc(m_oFormat.m_uwNbBlockBytes * m_uiNbSamples);
    tdstSampleBlock st_Data;

    st_Data.m_pvData = pv_Data;
    st_Data.m_uiNbSamples = m_uiNbSamples;
    st_Data.m_p_stFormat = &m_oFormat;

    int iEnd = 0;

    m_poSource->fv_vGetData(st_Data, m_uiSourceOutput, &iEnd);
    m_uiNbSamples = st_Data.f_uiGetNbSamples();
    if (!m_uiNbSamples)
    {
        usnd_free(pv_Data);
        return false;
    }
    m_poSamples = new CSampleBuffers(st_Data.f_pvGetData(), m_uiNbSamples, m_oFormat);
    return true;
}

/* 0x0047DEA0 */
void *usnd::CPCStaticSample::fv_pvCreateHandle(void)
{
    CPCStaticSound *po_Sound = new CPCStaticSound(m_poSamples);

    m_oSounds.push_front(po_Sound);
    return po_Sound;
}

/* 0x0047E370 */
void usnd::CPCStaticSample::fv_vDeleteHandle(void *pv_Handle)
{
    CPCStaticSound *po_Sound = (CPCStaticSound *)pv_Handle;

    m_oSounds.remove(po_Sound);
    po_Sound->f_vStop();
    po_Sound->m_bToDelete = true;
}
