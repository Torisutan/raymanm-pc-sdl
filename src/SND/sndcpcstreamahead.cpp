#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x00486E80 */
usnd::CPCStreamAheadSample::CPCStreamAheadSample(const tdstSampleFormat &ro_Format) : m_pvHandle(NULL), m_bWaiting(false), m_poStream(NULL)
{
    m_poStream = new CPCStreamSample(4096, ro_Format);
    m_poStream->f_vConnect(&m_oMarkers);
}

/* 0x00486FA0 */
usnd::CPCStreamAheadSample::~CPCStreamAheadSample()
{
    if (m_pvHandle)
    {
        m_poStream->fv_vStop(m_pvHandle);
        m_poStream->fv_vDeleteHandle(m_pvHandle);
        m_pvHandle = NULL;
    }
    delete m_poStream;
    m_poStream = NULL;
}

/* 0x00487080 */
void *usnd::CPCStreamAheadSample::fv_pvCreateHandle(void)
{
    return m_poStream->fv_pvCreateHandle();
}

/* 0x00487090 */
void usnd::CPCStreamAheadSample::fv_vDeleteHandle(void *pv_Handle)
{
    if (m_pvHandle)
    {
        m_poStream->fv_vDeleteHandle(m_pvHandle);
        m_pvHandle = NULL;
    }
}

/* 0x004870C0 */
bool usnd::CPCStreamAheadSample::fv_bSetEndProc(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User)
{
    return m_poStream->fv_bSetEndProc(pv_Handle, pfn_vProc, pv_User);
}

/* 0x004870D0 */
void usnd::CPCStreamAheadSample::fv_vPause(void *pv_Handle)
{
    m_poStream->fv_vPause(pv_Handle);
}

/* 0x004870E0 */
void usnd::CPCStreamAheadSample::fv_vResume(void *pv_Handle)
{
    m_poStream->fv_vResume(pv_Handle);
}

/* 0x004870F0 */
void usnd::CPCStreamAheadSample::fv_vSetVolume(float f_Volume, void *pv_Handle)
{
    m_poStream->fv_vSetVolume(f_Volume, pv_Handle);
}

/* 0x00487110 */
float usnd::CPCStreamAheadSample::fv_fGetVolume(void *pv_Handle)
{
    return m_poStream->fv_fGetVolume(pv_Handle);
}

/* 0x00487120 */
void usnd::CPCStreamAheadSample::fv_vSetPitch(float f_Pitch, void *pv_Handle)
{
    m_poStream->fv_vSetPitch(f_Pitch, pv_Handle);
}

/* 0x00487140 */
float usnd::CPCStreamAheadSample::fv_fGetPitch(void *pv_Handle)
{
    return m_poStream->fv_fGetPitch(pv_Handle);
}

/* 0x00487150 */
void usnd::CPCStreamAheadSample::fv_vSetPan(float f_Pan, void *pv_Handle)
{
    m_poStream->fv_vSetPan(f_Pan, pv_Handle);
}

/* 0x00487170 */
float usnd::CPCStreamAheadSample::fv_fGetPan(void *pv_Handle)
{
    return m_poStream->fv_fGetPan(pv_Handle);
}

/* 0x00487180 */
void usnd::CPCStreamAheadSample::fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput)
{
    CSampleDest *po_Dest = &m_oMarkers;

    po_Dest->fv_vSetSource(po_Source, uiOutput, 0);
}

/* 0x00487190 */
void usnd::CPCStreamAheadSample::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    m_bWaiting = false;
    m_poStream->fv_bPlay(m_pvHandle);
}

/* 0x004871B0 */
bool usnd::CPCStreamAheadSample::fv_bPlay(void *pv_Handle)
{
    m_pvHandle = pv_Handle;
    return m_poStream->fv_bPlay(pv_Handle);
}

/* 0x004871D0 */
void usnd::CPCStreamAheadSample::fv_vStop(void *pv_Handle)
{
    if (m_pvHandle)
    {
        m_poStream->fv_vStop(m_pvHandle);
        m_oAhead.f_vStopAhead();
    }
    m_pvHandle = NULL;
}

/* 0x00487200 */
bool usnd::CPCStreamAheadSample::fv_bIsHandlePlaying(void *pv_Handle)
{
    if (!m_pvHandle)
        return false;
    if (m_bWaiting)
        return true;
    return m_poStream->fv_bIsHandlePlaying(pv_Handle);
}
