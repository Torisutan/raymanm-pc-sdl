#include "SND/sndcwavresdata.hpp"
#include "SND/sndclink.hpp"
#include <math.h>

using namespace usnd;

/* 0x00486A90 */
usnd::CWavResObj::CWavResObj(CWavResData &ro_ResData) : CResObj(ro_ResData, CWavResType::fs_roGetInst()), m_pvHandle(NULL), m_poSample(NULL)
{
    m_o2DParams.m_fVol = 0.0f;
    m_o2DParams.m_fPitch = 1.0f;
    m_o2DParams.m_fPan = 0.5f;
    m_o2DParams.m_fSpace = 0.5f;
}

/* 0x00486B30 */
usnd::CWavResObj::~CWavResObj()
{
    if (m_pvHandle)
    {
        m_poSample->fv_vDeleteHandle(m_pvHandle);
        m_pvHandle = NULL;
    }
}

/* 0x00486BA0 */
void usnd::CWavResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    CWavResData &ro_ResData = (CWavResData &)f_roGetResData();

    switch (uiCmd)
    {
    case 0:
        fv_vPlay();
        break;
    case 1:
        if (ro_ResData.m_bStopWhenAsked && m_pvHandle)
        {
            m_poSample->fv_vStop(m_pvHandle);
            m_poSample->fv_vDeleteHandle(m_pvHandle);
            m_pvHandle = NULL;
        }
        break;
    case 2:
        if (m_pvHandle)
        {
            if (!ro_ResData.m_bStopWhenAsked)
                m_poSample->fv_vStop(m_pvHandle);
            else
                m_poSample->fv_vPause(m_pvHandle);
        }
        break;
    case 3:
        if (m_pvHandle)
            m_poSample->fv_vResume(m_pvHandle);
        break;
    case 4:
        CBoolRefParam::fs_vSetValue(pv_Param, fv_bIsPlaying());
        break;
    case 6:
    {
        float fValue = fn_oGetValue<float>(pv_Param);

        f_vSetVolume(fValue);
        break;
    }
    case 8:
        fn_vSetValue<float>(pv_Param, f_fGetVolume());
        break;
    case 9:
    {
        float fValue = fn_oGetValue<float>(pv_Param);

        m_o2DParams.m_fPitch = fValue;
        if (m_pvHandle)
            m_poSample->fv_vSetPitch(fValue, m_pvHandle);
        break;
    }
    case 11:
        fn_vSetValue<float>(pv_Param, m_o2DParams.m_fPitch);
        break;
    case 12:
    {
        float fValue = fn_oGetValue<float>(pv_Param);

        m_o2DParams.m_fPan = fValue;
        if (m_pvHandle)
            m_poSample->fv_vSetPan(fValue, m_pvHandle);
        break;
    }
    case 13:
        fn_vSetValue<float>(pv_Param, m_o2DParams.m_fPan);
        break;
    case 14:
        f_vSet2DParams(*(C2DParams *)pv_Param);
        break;
    case 23:
        CBoolRefParam::fs_vSetValue(pv_Param, false);
        break;
    case 22:
        CBoolRefParam::fs_vSetValue(pv_Param, ro_ResData.m_bPositionable);
        break;
    }
}

/* 0x00486D70 */
void usnd::CWavResObj::fv_vPlay(void)
{
    if (m_pvHandle)
        m_poSample->fv_bPlay(m_pvHandle);
}

/* 0x00486D90 */
bool usnd::CWavResObj::fv_bIsPlaying(void)
{
    if (!m_pvHandle)
        return false;
    return m_poSample->fv_bIsHandlePlaying(m_pvHandle);
}

/* 0x00486DB0 */
void usnd::CWavResObj::f_vSetVolume(float f_Volume)
{
    CWavResData &ro_ResData = (CWavResData &)f_roGetResData();

    m_o2DParams.m_fVol = f_Volume;
    if (m_pvHandle)
    {
        CWaveFileIdObj *po_File = ro_ResData.m_oWaveFile;

        m_poSample->fv_vSetVolume(exp(((double)po_File->m_fVolume + ro_ResData.m_fVolume + f_Volume) * 0.15), m_pvHandle);
    }
}

/* 0x00486E10 */
float usnd::CWavResObj::f_fGetVolume(void)
{
    return m_o2DParams.m_fVol;
}

/* 0x00486E20 */
void usnd::CWavResObj::f_vSet2DParams(const C2DParams &ro_Params)
{
    m_o2DParams = ro_Params;
    if (m_pvHandle)
    {
        f_vSetVolume(ro_Params.m_fVol);
        m_poSample->fv_vSetPan(ro_Params.m_fPan, m_pvHandle);
        m_poSample->fv_vSetPitch(ro_Params.m_fPitch, m_pvHandle);
    }
}
