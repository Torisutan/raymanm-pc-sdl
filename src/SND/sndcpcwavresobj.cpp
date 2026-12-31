#include "SND/sndcwavresdata.hpp"
#include "SND/sndvalue.hpp"

using namespace usnd;

/* 0x0047D480 */
usnd::CPCStaticWavResObj::CPCStaticWavResObj(CPCWavResData &ro_ResData) : CPCWavResObj(ro_ResData)
{
    m_pvHandle = m_poSample->fv_pvCreateHandle();
    f_vSetVolume(m_o2DParams.m_fVol);
    m_poSample->fv_vSetPitch(ro_ResData.m_fPitch, m_pvHandle);
}

/* 0x0047D520 */
usnd::CPCStaticWavResObj::~CPCStaticWavResObj()
{
    CPCWavResData &ro_ResData = (CPCWavResData &)f_roGetResData();

    if (m_pvHandle)
    {
        m_poSample->fv_vDeleteHandle(m_pvHandle);
        m_pvHandle = NULL;
    }
    ro_ResData.f_vResObjDestroyed(this);
}

/* 0x0047D5A0 */
void usnd::CPCStaticWavResObj::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    m_poEndTarget->fv_vNotify(this, 0);
}

/* 0x0047D5C0 */
void usnd::CPCStaticWavResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    switch (uiCmd)
    {
    case 0x3F0:
        m_poEndTarget = fn_oGetValue<CNotifTarget *>(pv_Param);
        m_poSample->fv_bSetEndProc(m_pvHandle, CEndNotifier::fs_pfn_vGetProc(), CEndNotifier::fs_pvGetUser(this));
        break;
    default:
        CWavResObj::fv_vExecCmd(uiCmd, pv_Param);
        break;
    }
}

/* 0x0047D610 */
usnd::CPCEmptyWavResObj::CPCEmptyWavResObj(CPCWavResData &ro_ResData) : CPCWavResObj(ro_ResData)
{
}

/* 0x00486020 */
usnd::CPCWavResObj::CPCWavResObj(CPCWavResData &ro_ResData) : CWavResObj(ro_ResData)
{
    m_poSample = ro_ResData.m_poSample;
}

/* 0x00486070 */
usnd::CPCWavResObj::~CPCWavResObj()
{
}

/* 0x00487230 */
CEndNotifier::tdfnProc usnd::CEndNotifier::fs_pfn_vGetProc(void)
{
    return fs_vNotifyEnd;
}

/* 0x00487240 */
void usnd::CEndNotifier::fs_vNotifyEnd(void *pv_This)
{
    ((CNotifTarget *)pv_This)->fv_vNotify(NULL, 0);
}

/* 0x00509FC0 */
void *usnd::CEndNotifier::fs_pvGetUser(CNotifTarget *po_This)
{
    return po_This;
}
