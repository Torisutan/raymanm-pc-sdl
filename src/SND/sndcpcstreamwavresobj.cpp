#include "SND/sndcboolrefparam.hpp"
#include "SND/sndcwavresdata.hpp"

using namespace usnd;

CPCStreamWavResObj *usnd::CPCStreamWavResObj::ms_poFirstStream;

/* 0x0047C4A0 */
usnd::CPCStreamWavResObj::CPCStreamWavResObj(CPCWavResData &ro_ResData)
    : CPCWavResObj(ro_ResData), m_poSource(NULL), m_poNext(NULL), m_poEndTarget(NULL), m_poLoopTarget(NULL), m_poAllTarget(NULL),
      m_poNameTarget(NULL), m_iPos(-1)
{
    CWaveFileIdObj *po_File = ro_ResData.m_oWaveFile;
    CStdFileSrcFlow *po_Flow = new CStdFileSrcFlow;

    m_poFile = po_Flow;
    po_Flow->f_bOpen(po_File->m_oPath.m_oText.c_str());

    unsigned int uiPos = po_File->f_poGetEdiWaveFile()->m_uiDataPos;

    if (!po_File->m_bExternFile)
        uiPos += po_File->m_uiPosInFile;
    m_poFile->fv_uiSetPos(uiPos, CFlow::E_Begin);
    m_poFlow = new CConfinedSrcFlow(*m_poFile, po_File->f_poGetEdiWaveFile()->m_uiSize);

    CEdiWaveFile *po_Edi = po_File->f_poGetEdiWaveFile();

    if (po_Edi->m_p_stFormat->m_uwFormat == tdstSampleFormat::ms_c_iPCM)
        m_poSource = new CFlowSampleSource(m_poFlow);

    CCritSectUser oUser(g_oPlayCritSect);

    m_poNextStream = ms_poFirstStream;
    ms_poFirstStream = this;
}

/* 0x0047C780 */
usnd::CPCStreamWavResObj::~CPCStreamWavResObj()
{
    CCritSectUser oUser(g_oPlayCritSect);

    for (CPCStreamWavResObj **ppo_Stream = &ms_poFirstStream; *ppo_Stream;)
    {
        if ((*ppo_Stream)->m_poNext == this)
            (*ppo_Stream)->m_poNext = NULL;
        if (*ppo_Stream == this)
            *ppo_Stream = m_poNextStream;
        else
            ppo_Stream = &(*ppo_Stream)->m_poNextStream;
    }
    if (m_pvHandle)
    {
        m_poSample->fv_vDeleteHandle(m_pvHandle);
        m_pvHandle = NULL;
    }
    if (m_poEndTarget)
        m_poEndTarget->fv_vNotCalled(this, NULL);
    if (m_poSample)
    {
        delete m_poSample;
        m_poSample = NULL;
    }
    delete m_poFile;
    delete m_poSource;
    delete m_poFlow;
}

/* 0x0047C920 */
void usnd::CPCStreamWavResObj::f_vTakeOverStream(CPCStreamWavResObj *po_Other)
{
    m_poSample = po_Other->m_poSample;
    if (m_oMarkers.size() != 0)
        ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetMarkers(m_oMarkers);

    unsigned int uiPos = m_poFlow->fv_uiGetPos();

    ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetMarkerPos(uiPos);

    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    if (!m_poLoopTarget && !ro_ResData.m_bLoop)
        ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetEndTarget(NULL, NULL);
    else
        ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetEndTarget(this, NULL);
    if (m_iPos != -1)
    {
        ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetMarkerPos(m_iPos);
        m_iPos = -1;
    }
    m_pvHandle = po_Other->m_pvHandle;
    m_o2DParams = po_Other->m_o2DParams;
    ((CPCStreamAheadSample *)m_poSample)->fv_vSetSource(m_poSource, 0, 0);
}

/* 0x0047CB10 */
void usnd::CPCStreamWavResObj::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    CCritSectUser oUser(g_oPlayCritSect);

    if (m_poNext)
    {
        if (!m_pvHandle)
            return;
        ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vClearMarkers();
        m_poNext->f_vTakeOverStream(this);
        m_poSample = NULL;
        m_pvHandle = NULL;
        if (m_poEndTarget)
        {
            m_poEndTarget->fv_vNotify(pv_Sender, pv_Param);
            m_poEndTarget = NULL;
        }
        return;
    }
    if (m_poLoopTarget)
        m_poLoopTarget->fv_vNotify(pv_Sender, pv_Param);
    if (((CPCWavResData &)f_roGetResData()).m_bLoop)
    {
        m_poFlow->fv_uiSetPos(0, CFlow::E_Begin);

        CSample2D *po_Sample = m_poSample;

        if (po_Sample)
            ((CPCStreamAheadSample *)po_Sample)->m_oMarkers.f_vSetMarkerPos(m_poFlow->fv_uiGetPos());
    }
}

/* 0x0047CC20 */
void usnd::CPCStreamWavResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    g_oPlayCritSect.f_vEnter();
    switch (uiCmd)
    {
    case 0:
        fv_vPlay();
        break;
    case 1:
        if (m_poEndTarget)
        {
            m_poEndTarget->fv_vNotCalled(this, NULL);
            m_poEndTarget = NULL;
        }
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    case 4:
        CBoolRefParam::fs_vSetValue(pv_Param, fv_bIsPlaying());
        break;
    case 0x3E8:
        m_poNext = fn_oGetValue<CPCStreamWavResObj *>(pv_Param);
        break;
    case 0x3E9:
        if (m_poNext)
        {
            CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();
            CNotifTarget *po_Target = fn_oGetValue<CNotifTarget *>(pv_Param);

            if (m_poEndTarget)
                m_poEndTarget->fv_vNotCalled(this, NULL);
            m_poEndTarget = po_Target;
            if (m_poSample)
                ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetEndTarget(this, NULL);
            else
                m_poLoopTarget = this;
        }
        break;
    case 0x3EA:
    {
        CPCStreamWavResObj *po_Other = fn_oGetValue<CPCStreamWavResObj *>(pv_Param);
        CPCStreamAheadSample *po_Stream = ((CPCStreamAheadSample *)m_poSample);

        po_Stream->m_oMarkers.f_vClearMarkers();
        po_Stream->m_oMarkers2.f_vClearMarkers();
        po_Other->f_vTakeOverStream(this);
        m_poSample = NULL;
        m_pvHandle = NULL;
        break;
    }
    case 0x3EE:
    {
        CWaveFileIdObj *po_File = ((CPCWavResData &)f_roGetResData()).m_oWaveFile;
        const sstring *po_Name = fn_oGetValue<const sstring *>(pv_Param);
        CNotifTarget *po_Target = fn_oGetValue<CNotifTarget *>((unsigned char *)pv_Param + sizeof(tdxProgPointer));

        for (smultimap<unsigned int, sstring, less<unsigned int> >::iterator o_It = po_File->m_poEdiWaveFile->m_oMarkers.begin(); o_It != po_File->m_poEdiWaveFile->m_oMarkers.end(); ++o_It)
        {
            sstring &ro_Name = (*o_It).second;
            unsigned int uiPos = (*o_It).first;

            if (m_poSample && ro_Name == *po_Name)
                ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vAddMarker(uiPos, po_Target, &ro_Name);
            else if (ro_Name == *po_Name)
                m_oMarkers.insert(tdoMarkers::V(uiPos, CMarkerNotifInfo(po_Target, &ro_Name)));
        }
        break;
    }
    case 0x3EF:
    {
        CEdiWaveFile *po_Edi = ((CWaveFileIdObj *)((CPCWavResData &)f_roGetResData()).m_oWaveFile)->m_poEdiWaveFile;
        const sstring *po_Name = fn_oGetValue<const sstring *>(pv_Param);

        for (smultimap<unsigned int, sstring, less<unsigned int> >::iterator o_It = po_Edi->m_oMarkers.begin(); o_It != po_Edi->m_oMarkers.end(); ++o_It)
            if ((*o_It).second == *po_Name)
            {
                unsigned int uiPos = (*o_It).first;
                unsigned int uiOffset = po_Edi->m_p_stFormat->m_uwNbBits / 8 * po_Edi->m_p_stFormat->m_uwNbChannels * uiPos;

                if (m_poSample)
                    ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetMarkerPos(uiPos);
                else
                    m_iPos = uiPos;
                m_poFlow->fv_uiSetPos(uiOffset, CFlow::E_Begin);
                break;
            }
        break;
    }
    case 0x3F0:
    {
        CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

        m_poLoopTarget = fn_oGetValue<CNotifTarget *>(pv_Param);
        if (m_poSample)
            ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetEndTarget(this, NULL);
        break;
    }
    case 0x3F1:
    {
        CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

        m_poFlow->fv_uiSetPos(0, CFlow::E_Begin);

        CSample2D *po_Sample = m_poSample;

        if (po_Sample)
            ((CPCStreamAheadSample *)po_Sample)->m_oMarkers.f_vSetMarkerPos(m_poFlow->fv_uiGetPos());
        break;
    }
    case 0x3F2:
    {
        CNotifTarget *po_Target = fn_oGetValue<CNotifTarget *>(pv_Param);

        if (m_poSample)
            f_vSetMarkerTarget(NULL, po_Target);
        else
            m_poAllTarget = po_Target;
        break;
    }
    case 0x3F3:
    {
        const sstring *po_Name = fn_oGetValue<const sstring *>(pv_Param);
        CNotifTarget *po_Target = fn_oGetValue<CNotifTarget *>((unsigned char *)pv_Param + sizeof(tdxProgPointer));

        if (m_poSample)
            f_vSetMarkerTarget(po_Name, po_Target);
        else
        {
            m_poNameTarget = po_Target;
            m_poName = po_Name;
        }
        break;
    }
    default:
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
    g_oPlayCritSect.f_vLeave();
}

/* 0x0047D050 */
void usnd::CPCStreamWavResObj::f_vSetMarkerTarget(const sstring *po_Name, CNotifTarget *po_Target)
{
    bool bAll = po_Name == NULL;
    unsigned int uiPos = ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_uiGetPos();
    smultimap<unsigned int, sstring, less<unsigned int> > &ro_Markers = ((CWaveFileIdObj *)((CPCWavResData &)f_roGetResData()).m_oWaveFile)->m_poEdiWaveFile->m_oMarkers;
    smultimap<unsigned int, sstring, less<unsigned int> >::iterator o_It = ro_Markers.upper_bound(uiPos - 1);
    unsigned int uiMarker = (*o_It).first;
    sstring &ro_Marker = (*o_It).second;

    if (bAll)
        ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vAddMarker(uiMarker, po_Target, &ro_Marker);
    else if (ro_Marker == *po_Name)
        ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vAddMarker(uiMarker, po_Target, &ro_Marker);
}

/* 0x0047D110 */
void usnd::CPCStreamWavResObj::fv_vPlay(void)
{
    g_oPlayCritSect.f_vEnter();

    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    const tdstWaveFormat *p_stFormat = ((CWaveFileIdObj *)ro_ResData.m_oWaveFile)->f_poGetEdiWaveFile()->m_p_stFormat;
    tdstSampleFormat st_Format(tdstSampleFormat::ms_c_iPCM, (unsigned char)p_stFormat->m_uwNbChannels, p_stFormat->m_uiFrequency, (unsigned char)p_stFormat->m_uwNbBits, p_stFormat->m_uwNbBits / 8 * p_stFormat->m_uwNbChannels);

    m_poSample = new CPCStreamAheadSample(st_Format);
    if (m_poAllTarget)
        f_vSetMarkerTarget(m_poName, m_poAllTarget);
    if (m_poNameTarget)
        f_vSetMarkerTarget(NULL, m_poNameTarget);
    if (m_poLoopTarget || ro_ResData.m_bLoop)
        ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetEndTarget(this, NULL);
    if (m_iPos != -1)
    {
        ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vSetMarkerPos(m_iPos);
        m_iPos = -1;
    }
    ((CPCStreamAheadSample *)m_poSample)->fv_vSetSource(m_poSource, 0, 0);
    if (m_oMarkers.size() != 0)
        for (tdoMarkers::iterator o_It = m_oMarkers.begin(); o_It != m_oMarkers.end(); ++o_It)
        {
            unsigned int uiPos = (*o_It).first;
            CNotifTarget *po_Target = (*o_It).second.m_poTarget;

            ((CPCStreamAheadSample *)m_poSample)->m_oMarkers.f_vAddMarker(uiPos, po_Target, (*o_It).second.m_pvParam);
        }
    m_pvHandle = m_poSample->fv_pvCreateHandle();
    f_vSetVolume(m_o2DParams.m_fVol);
    if (!m_poSample->fv_bPlay(m_pvHandle))
        m_pvHandle = NULL;
    g_oPlayCritSect.f_vLeave();
}
