#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x0047E050 */
bool usnd::CPCSound::fv_bStart(void)
{
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    unsigned int uiSize = m_poSamples->m_uiSize;

    m_p_stBuffer = m_poSamples->f_p_stGetBuffer();
    if (m_p_stBuffer)
        fn_vSetPos(m_p_stBuffer, m_uiPos);
    else
    {
        m_p_stBuffer = fn_p_stCreateBuffer(m_poSamples->m_stFormat, uiSize);
        if (m_p_stBuffer && !fn_bWriteBuffer(m_p_stBuffer, 0, p_ucData, uiSize))
            return false;
    }
    if (m_p_stBuffer && fv_bUpdate(true) && fn_bPlay(m_p_stBuffer, m_bLoop, NULL))
        return true;
    return false;
}

/* 0x0047E130 */
bool usnd::CPCSound::fv_bUpdate(bool bStart)
{
    f_vUpdate();
    return true;
}

/* 0x0047E2A0 */
bool usnd::CPCStaticSound::fv_bUpdate(bool bStart)
{
    if (!bStart && !fn_bIsPlaying(m_p_stBuffer))
        return false;
    fn_vSetPan(m_p_stBuffer, m_fPan);
    f_vUpdate();
    return true;
}
