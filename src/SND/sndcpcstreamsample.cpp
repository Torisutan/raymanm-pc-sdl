#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x0048EB10 */
usnd::CPCStreamSample::CPCStreamSample(unsigned int uiNbSamples, const tdstSampleFormat &ro_Format)
    : m_oFormat(ro_Format), m_uiSourceOutput(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_poSound(NULL), m_poSamples(NULL)
{
}

/* 0x0048EB80 */
usnd::CPCStreamSample::~CPCStreamSample()
{
    if (m_poSound)
        fv_vDeleteHandle(m_poSound);
}

/* 0x0048EBD0 */
unsigned int usnd::CPCStreamSample::f_uiReadSamples(void *pv_Data)
{
    int iEnd = 0;
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    tdstSampleBlock st_Data;
    st_Data.m_pvData = p_ucData;
    st_Data.m_uiNbSamples = m_uiNbSamples;
    st_Data.m_p_stFormat = &m_oFormat;
    m_poSource->fv_vGetData(st_Data, m_uiSourceOutput, &iEnd);
    unsigned int uiNb = st_Data.f_uiGetNbSamples();
    unsigned int uiBlock = m_oFormat.m_uwNbBlockBytes;
    unsigned int uiRest = m_uiNbSamples - uiNb;
    if (uiRest)
    {
 tdstSampleBlock st_Rest;
 st_Rest.m_pvData = p_ucData + uiNb * uiBlock;
 st_Rest.m_uiNbSamples = m_uiNbSamples - uiNb;
 usnd_memset(st_Rest.m_pvData, 0, st_Rest.m_uiNbSamples * uiBlock);
    }
    return iEnd != 1 ? m_uiNbSamples * uiBlock : uiNb * uiBlock;
}

/* 0x0048EC80 */
void usnd::CPCStreamSample::fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

/* 0x0048ECA0 */
void *usnd::CPCStreamSample::fv_pvCreateHandle(void)
{
    m_poSamples = new CSampleBuffers(m_uiNbSamples, m_oFormat);
    m_poSound = new CPCStreamSound(m_poSamples);
    return m_poSound;
}

/* 0x0048F2E0 */
bool usnd::CPCStreamSound::f_bFillHalf(unsigned int uiSize)
{
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();

    m_bSecondHalf = !m_bSecondHalf;
    g_oPlayCritSect.f_vEnter();
    if (m_bSilent)
    {
        m_iNbBytes += uiSize;
        usnd_memset(p_ucData, 0, uiSize);
    }
    else if (m_poStream)
        m_iNbBytes += m_poStream->f_uiReadSamples(p_ucData);
    else
        usnd_memset(p_ucData, 0, uiSize);
    g_oPlayCritSect.f_vLeave();
    return fn_bWriteBuffer(m_p_stBuffer, m_bSecondHalf ? uiSize : 0, p_ucData, uiSize);
}

/* 0x0048F380 */
void usnd::CPCStreamSample::fv_vDeleteHandle(void *pv_Handle)
{
    fv_vStop(pv_Handle);
    m_poSound->m_bToDelete = true;
    m_poSamples->f_vRemoveUser();
    m_poSound = NULL;
}

/* 0x0048F3D0 */
bool usnd::CPCStreamSample::fv_bPlay(void *pv_Handle)
{
    return m_poSound->f_bStart(this);
}

/* 0x0048F430 */
bool usnd::CPCStreamSample::fv_bSetEndProc(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User)
{
    m_poSound->f_vSetProc(pfn_vProc, pv_User);
    return true;
}

/* 0x0048F450 */
void usnd::CPCStreamSample::fv_vStop(void *pv_Handle)
{
    CPCStreamSound *po_Sound = m_poSound;

    po_Sound->f_vSetStream(NULL);
    po_Sound->f_vStop();
}

/* 0x0048F510 */
void usnd::CPCStreamSample::fv_vPause(void *pv_Handle)
{
    m_poSound->f_vSetSilent(true);
}

/* 0x0048F540 */
void usnd::CPCStreamSample::fv_vResume(void *pv_Handle)
{
    m_poSound->f_vSetSilent(false);
}

/* 0x0048F570 */
bool usnd::CPCStreamSample::fv_bIsHandlePlaying(void *pv_Handle)
{
    return m_poSound->f_bIsRunning();
}

/* 0x0048F590 */
void usnd::CPCStreamSample::fv_vSetVolume(float f_Volume, void *pv_Handle)
{
    m_poSound->m_fVolume = f_Volume;
}

/* 0x0048F5A0 */
float usnd::CPCStreamSample::fv_fGetVolume(void *pv_Handle)
{
    return m_poSound->m_fVolume;
}

/* 0x0048F5B0 */
void usnd::CPCStreamSample::fv_vSetPitch(float f_Pitch, void *pv_Handle)
{
    m_poSound->m_fPitch = f_Pitch;
}

/* 0x0048F5C0 */
float usnd::CPCStreamSample::fv_fGetPitch(void *pv_Handle)
{
    return m_poSound->m_fPitch;
}

/* 0x0048F5D0 */
void usnd::CPCStreamSample::fv_vSetPan(float f_Pan, void *pv_Handle)
{
    m_poSound->m_fPan = f_Pan;
}

/* 0x0048F5E0 */
float usnd::CPCStreamSample::fv_fGetPan(void *pv_Handle)
{
    return m_poSound->m_fPan;
}

/* 0x0048EF70 */
bool usnd::CPCStreamSound::fv_bStart(void)
{
    unsigned int uiSize = m_poSamples->m_uiSize;

    m_p_stBuffer = m_poSamples->f_p_stGetBuffer();
    if (m_p_stBuffer)
        fn_vSetPos(m_p_stBuffer, 0);
    else
        m_p_stBuffer = fn_p_stCreateBuffer(m_poSamples->m_stFormat, 2 * uiSize);
    if (m_p_stBuffer && fv_bUpdate(true) && fn_bPlay(m_p_stBuffer, true, &m_stNbHalves))
        return true;
    return false;
}

/* 0x0048F080 */
bool usnd::CPCStreamSound::fv_bUpdate(bool bStart)
{
    bool bResult = false;
    unsigned int uiSize = m_poSamples->m_uiSize;

    if (bStart || fn_bIsPlaying(m_p_stBuffer))
    {
        fn_vSetPan(m_p_stBuffer, m_fPan);
        f_vUpdate();
        if (SDL_GetAtomicInt(&m_stNbHalves) > 0)
        {
            SDL_AddAtomicInt(&m_stNbHalves, -1);
            m_iNbBytes -= uiSize;
            bResult = f_bFillHalf(uiSize);
        }
        else if (!bStart)
            bResult = true;
        else
        {
            bResult = f_bFillHalf(uiSize);
            if (bResult && m_iNbBytes == uiSize)
                bResult &= f_bFillHalf(uiSize);
        }
    }
    return bResult && m_iNbBytes > 0;
}
