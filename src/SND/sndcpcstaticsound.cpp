#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x0047E050 */
bool usnd::CUnknown0047DFF0::fv_bUnknown4(void)
{
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    unsigned int uiSize = m_poSamples->m_uiSize;

    m_p_stBuffer = m_poSamples->f_p_stGetBuffer();
    if (m_p_stBuffer)
        fn_vSetPos(m_p_stBuffer, m_uiPos);
    else
    {
        m_p_stBuffer = FUN_0046E630(m_poSamples->m_stFormat, uiSize);
        if (m_p_stBuffer && !FUN_0046E720(m_p_stBuffer, 0, p_ucData, uiSize))
            return false;
    }
    if (m_p_stBuffer && fv_bUnknown8(true) && fn_bPlay(m_p_stBuffer, m_bUnknown2C, NULL))
        return true;
    return false;
}

/* 0x0047E130 */
bool usnd::CUnknown0047DFF0::fv_bUnknown8(bool bUnknown)
{
    f_vUpdate();
    return true;
}

/* 0x0047E2A0 */
bool usnd::CUnknown0047DEA0::fv_bUnknown8(bool bUnknown)
{
    if (!bUnknown && !fn_bIsPlaying(m_p_stBuffer))
        return false;
    fn_vSetPan(m_p_stBuffer, m_fPan);
    f_vUpdate();
    return true;
}
