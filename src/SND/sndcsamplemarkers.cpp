#include "SND/sndsampledata.hpp"

using namespace usnd;

/* 0x00486080 */
usnd::CSampleMarkers::CSampleMarkers(void)
    : m_uiPos(0), m_oEnd(NULL, NULL), m_bBegin(true)
{
}

/* 0x00486140 */
usnd::CSampleMarkers::~CSampleMarkers()
{
}

/* 0x00486250 */
void usnd::CSampleMarkers::fv_vGetData(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End)
{
    tdoMarkers::iterator o_It;

    o_It = m_oMarkers.begin();
    if (m_oMarkers.size() != 0 && ((*o_It).first != 0 || m_uiPos != 0 || !m_bBegin || o_It == m_oMarkers.end()))
        o_It = m_oMarkers.upper_bound(m_uiPos);

    if (o_It != m_oMarkers.end() && (*o_It).first <= m_uiPos + ro_Data.f_uiGetNbSamples())
    {
        unsigned int uiPos = (*o_It).first;
        CNotifTarget *po_Target = (*o_It).second.m_poTarget;
        void *pv_Param = (*o_It).second.m_pvParam;

        m_bBegin = uiPos != 0;
        m_oReached.insert(tdoMarkers::V(uiPos, CMarkerNotifInfo(po_Target, pv_Param)));
        unsigned int uiNb = uiPos - m_uiPos;
        tdstSampleBlock st_Data = f_stGetPart(ro_Data, uiOutput, pi_End, uiNb, NULL);

        if (uiNb > st_Data.f_uiGetNbSamples())
        {
            ro_Data.m_uiNbSamples = st_Data.f_uiGetNbSamples();
            return;
        }
        o_It++;
        while ((*o_It).first == uiPos)
        {
            po_Target = (*o_It).second.m_poTarget;
            pv_Param = (*o_It).second.m_pvParam;
            m_oReached.insert(tdoMarkers::V(uiPos, CMarkerNotifInfo(po_Target, pv_Param)));
            o_It++;
        }
        for (tdoMarkers::iterator o_Reached = m_oReached.begin(); o_Reached != m_oReached.end(); o_Reached++)
            (*o_Reached).second.m_poTarget->fv_vNotify(this, (*o_Reached).second.m_pvParam);
        m_oReached.clear();
        tdstSampleBlock st_Rest = f_stGetPart(ro_Data, uiOutput, pi_End, ro_Data.f_uiGetNbSamples() - st_Data.f_uiGetNbSamples(), (unsigned char *)ro_Data.f_pvGetData() + st_Data.f_roGetFormat().m_uwNbBlockBytes * st_Data.f_uiGetNbSamples());
    }
    else
    {
        tdstSampleBlock st_Data = f_stGetPart(ro_Data, uiOutput, pi_End, ro_Data.f_uiGetNbSamples(), NULL);

        m_bBegin = *pi_End == 1;
        if (m_oEnd.first && *pi_End == 1)
        {
            m_oEnd.first->fv_vNotify(this, m_oEnd.second);
            tdstSampleBlock st_Rest = f_stGetPart(ro_Data, uiOutput, pi_End, ro_Data.f_uiGetNbSamples() - st_Data.f_uiGetNbSamples(), (unsigned char *)ro_Data.f_pvGetData() + st_Data.f_roGetFormat().m_uwNbBlockBytes * st_Data.f_uiGetNbSamples());
            ro_Data.m_uiNbSamples = st_Data.f_uiGetNbSamples() + st_Rest.f_uiGetNbSamples();
        }
        else
            ro_Data.m_uiNbSamples = st_Data.f_uiGetNbSamples();
    }
}

/* 0x004864B0 */
void usnd::CSampleMarkers::fv_vSetSource(CSampleSource *po_Source, unsigned int uiOutput, int iInput)
{
    m_poSource = po_Source;
    m_uiSourceOutput = uiOutput;
}

/* 0x004864D0 */
tdstSampleBlock usnd::CSampleMarkers::f_stGetPart(tdstSampleBlock &ro_Data, unsigned int uiOutput, int *pi_End, unsigned int uiNbSamples, void *pv_Data)
{
    tdstSampleBlock st_Data;

    if (pv_Data)
    {
        st_Data.m_pvData = pv_Data;
        st_Data.m_uiNbSamples = uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        fv_vGetData(st_Data, uiOutput, pi_End);
        return st_Data;
    }
    else
    {
        st_Data.m_pvData = ro_Data.f_pvGetData();
        st_Data.m_uiNbSamples = uiNbSamples;
        st_Data.m_p_stFormat = ro_Data.m_p_stFormat;
        m_poSource->fv_vGetData(st_Data, m_uiSourceOutput, pi_End);
        m_uiPos += st_Data.f_uiGetNbSamples();
        return st_Data;
    }
}

/* 0x00486590 */
void usnd::CSampleMarkers::f_vAddMarker(unsigned int uiPos, CNotifTarget *po_Target, void *pv_Param)
{
    m_oMarkers.insert(tdoMarkers::V(uiPos, CMarkerNotifInfo(po_Target, pv_Param)));
}

/* 0x00486720 */
void usnd::CSampleMarkers::f_vSetEndTarget(CNotifTarget *po_Target, void *pv_Param)
{
    m_oEnd.first = po_Target;
    m_oEnd.second = pv_Param;
}

/* 0x00486740 */
void usnd::CSampleMarkers::f_vSetMarkers(tdoMarkers o_Markers)
{
    m_oMarkers = o_Markers;
}

/* 0x00486880 */
void usnd::CSampleMarkers::f_vClearMarkers(void)
{
    m_oMarkers.clear();
}

/* 0x004A6360 */
void usnd::CSampleMarkers::f_vSetMarkerPos(unsigned int uiPos)
{
    m_uiPos = uiPos;
}

unsigned int usnd::CSampleMarkers::f_uiGetPos(void)
{
    return m_uiPos;
}
