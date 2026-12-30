#include "SND/sndsampledata.hpp"

using namespace usnd;

/* 0x0048E7B0 */
usnd::CSampleAhead::CSampleAhead(void) : m_bEnd(false), m_bDataRead(false)
{
}

/* 0x0048E840 */
usnd::CSampleAhead::~CSampleAhead()
{
}

/* 0x0048E8B0 */
void usnd::CSampleAhead::fv_vGetData(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    if (!ro_Data.f_uiGetNbSamples())
    {
        if (pi_End)
            *pi_End = m_oRing.m_bEmpty && m_bEnd ? 1 : 0;
        return;
    }

    unsigned int uiSize = ro_Data.f_roGetFormat().m_uwNbBlockBytes * ro_Data.f_uiGetNbSamples();
    unsigned char *p_ucData = (unsigned char *)ro_Data.f_pvGetData();
    unsigned int uiDone = 0;

    while (uiSize > 0)
    {
        void *pv_Data;
        unsigned int uiReady = m_oRing.f_uiGetReadPlace(&pv_Data);

        if (uiReady <= 0)
            break;

        unsigned int uiPart = uiReady < uiSize ? uiReady : uiSize;

        FUN_00468070(p_ucData, pv_Data, uiPart);
        p_ucData += uiPart;
        uiDone += uiPart;
        uiSize -= uiPart;
        m_oRing.f_vDataRead(uiPart);
    }
    ro_Data.m_uiNbSamples = uiDone / ro_Data.f_roGetFormat().m_uwNbBlockBytes;
    if (pi_End)
        *pi_End = m_oRing.m_bEmpty && m_bEnd ? 1 : 0;
    f_vStartAhead();
    f_vStartAhead();
}

/* 0x0048E9B0 */
void usnd::CSampleAhead::fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

/* 0x0048E9D0 */
void usnd::CSampleAhead::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    f_vFillAhead();
    if (f_bIsReady())
    {
        m_oTimer.f_vKill();
        if (m_poTarget)
        {
            m_poTarget->fv_vNotify(this, NULL);
            m_poTarget = NULL;
        }
    }
}

/* 0x0048EA10 */
void usnd::CSampleAhead::f_vStartAhead(void)
{
    if (!m_oTimer.m_p_stTimer)
    {
        if (f_bIsReady())
        {
            if (m_poTarget)
            {
                m_poTarget->fv_vNotify(this, NULL);
                m_poTarget = NULL;
            }
        }
        else
            m_oTimer.f_bSet(10, 10, this, NULL, true);
    }
}

/* 0x0048EA50 */
void usnd::CSampleAhead::f_vFillAhead(void)
{
    void *pv_Data;
    int iEnd;
    unsigned int uiSize = m_oRing.f_uiGetWritePlace(&pv_Data);
    tdstSampleBlock st_Data;

    st_Data.m_pvData = pv_Data;
    st_Data.m_uiNbSamples = uiSize / m_oFormat.m_uwNbBlockBytes;
    st_Data.m_p_stFormat = &m_oFormat;
    m_poSource->fv_vGetData(st_Data, m_uiSourceOutput, &iEnd);
    if (iEnd == 1)
        m_bEnd = true;
    m_oRing.f_vDataWritten(st_Data.f_roGetFormat().m_uwNbBlockBytes * st_Data.f_uiGetNbSamples());
}

/* 0x0048EAD0 */
bool usnd::CSampleAhead::f_bIsReady(void)
{
    return m_bEnd || m_oRing.f_bIsBufferFull();
}

/* 0x0048EAF0 */
void usnd::CSampleAhead::f_vStopAhead(void)
{
    if (m_oTimer.m_p_stTimer)
        m_oTimer.f_vKill();
    m_bDataRead = true;
}
