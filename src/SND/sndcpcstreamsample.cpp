#include "SND/sndcwavresdata.hpp"

using namespace usnd;

/* 0x0048EB10 */
usnd::CUnknown0048EB10::CUnknown0048EB10(unsigned int uiNbSamples, const sUnknown0047DA30 &ro_Format)
    : m_oFormat(ro_Format), m_uiUnknown14(0xFFFFFFFF), m_uiNbSamples(uiNbSamples), m_poSound(NULL), m_poSamples(NULL)
{
}

/* 0x0048EB80 */
usnd::CUnknown0048EB10::~CUnknown0048EB10()
{
    if (m_poSound)
        fv_vUnknownC(m_poSound);
}

/* 0x0048EBD0 */
unsigned int usnd::CUnknown0048EB10::FUN_0048EBD0(void *pv_Data)
{
    int iEnd = 0;
    unsigned char *p_ucData = m_poSamples->f_p_ucGetData();
    sUnknown0047D810 st_Data;
    st_Data.m_pvData = p_ucData;
    st_Data.m_uiNbSamples = m_uiNbSamples;
    st_Data.m_p_stFormat = &m_oFormat;
    m_poSource->fv_vGetData(st_Data, m_uiUnknown14, &iEnd);
    unsigned int uiNb = st_Data.f_uiUnknownGetNbSamples();
    unsigned int uiBlock = m_oFormat.m_uwNbBlockBytes;
    unsigned int uiRest = m_uiNbSamples - uiNb;
    if (uiRest)
    {
 sUnknown0047D810 st_Rest;
 st_Rest.m_pvData = p_ucData + uiNb * uiBlock;
 st_Rest.m_uiNbSamples = m_uiNbSamples - uiNb;
 usnd_memset(st_Rest.m_pvData, 0, st_Rest.m_uiNbSamples * uiBlock);
    }
    return iEnd != 1 ? m_uiNbSamples * uiBlock : uiNb * uiBlock;
}

/* 0x0048EC80 */
void usnd::CUnknown0048EB10::fv_vUnknown0(CUnknown0058476C *po_Source, unsigned int uiUnknown, int iUnknown)
{
    m_poSource = po_Source;
    m_uiUnknown14 = uiUnknown;
}

/* 0x0048ECA0 */
void *usnd::CUnknown0048EB10::fv_pvUnknown8(void)
{
    m_poSamples = new CUnknown0047DC80(m_uiNbSamples, m_oFormat);
    m_poSound = new CUnknown0048EE80(m_poSamples);
    return m_poSound;
}

/* 0x0048F2E0 */
bool usnd::CUnknown0048EE80::FUN_0048F2E0(unsigned int uiSize)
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
        m_iNbBytes += m_poStream->FUN_0048EBD0(p_ucData);
    else
        usnd_memset(p_ucData, 0, uiSize);
    g_oPlayCritSect.f_vLeave();
    return FUN_0046E720(m_p_stBuffer, m_bSecondHalf ? uiSize : 0, p_ucData, uiSize);
}

/* 0x0048F380 */
void usnd::CUnknown0048EB10::fv_vUnknownC(void *pv_Handle)
{
    fv_vUnknown18(pv_Handle);
    m_poSound->m_bUnknown20 = true;
    m_poSamples->f_vRemoveUser();
    m_poSound = NULL;
}

/* 0x0048F3D0 */
bool usnd::CUnknown0048EB10::fv_bUnknown14(void *pv_Handle)
{
    return m_poSound->f_bStart(this);
}

/* 0x0048F430 */
bool usnd::CUnknown0048EB10::fv_bUnknown10(void *pv_Handle, void (*pfn_vProc)(void *), void *pv_User)
{
    m_poSound->f_vSetProc(pfn_vProc, pv_User);
    return true;
}

/* 0x0048F450 */
void usnd::CUnknown0048EB10::fv_vUnknown18(void *pv_Handle)
{
    CUnknown0048EE80 *po_Sound = m_poSound;

    po_Sound->f_vSetStream(NULL);
    po_Sound->f_vStop();
}

/* 0x0048F510 */
void usnd::CUnknown0048EB10::fv_vUnknown1C(void *pv_Handle)
{
    m_poSound->f_vSetSilent(true);
}

/* 0x0048F540 */
void usnd::CUnknown0048EB10::fv_vUnknown20(void *pv_Handle)
{
    m_poSound->f_vSetSilent(false);
}

/* 0x0048F570 */
bool usnd::CUnknown0048EB10::fv_bUnknown24(void *pv_Handle)
{
    return m_poSound->f_bIsRunning();
}

/* 0x0048F590 */
void usnd::CUnknown0048EB10::fv_vUnknown28(float f_Volume, void *pv_Handle)
{
    m_poSound->m_fVolume = f_Volume;
}

/* 0x0048F5A0 */
float usnd::CUnknown0048EB10::fv_fUnknown2C(void *pv_Handle)
{
    return m_poSound->m_fVolume;
}

/* 0x0048F5B0 */
void usnd::CUnknown0048EB10::fv_vUnknown30(float f_Pitch, void *pv_Handle)
{
    m_poSound->m_fPitch = f_Pitch;
}

/* 0x0048F5C0 */
float usnd::CUnknown0048EB10::fv_fUnknown34(void *pv_Handle)
{
    return m_poSound->m_fPitch;
}

/* 0x0048F5D0 */
void usnd::CUnknown0048EB10::fv_vUnknown38(float f_Pan, void *pv_Handle)
{
    m_poSound->m_fPan = f_Pan;
}

/* 0x0048F5E0 */
float usnd::CUnknown0048EB10::fv_fUnknown3C(void *pv_Handle)
{
    return m_poSound->m_fPan;
}

/* 0x0048EF70 */
bool usnd::CUnknown0048EE80::fv_bUnknown4(void)
{
    unsigned int uiSize = m_poSamples->m_uiSize;

    m_p_stBuffer = m_poSamples->f_p_stGetBuffer();
    if (m_p_stBuffer)
        fn_vSetPos(m_p_stBuffer, 0);
    else
        m_p_stBuffer = FUN_0046E630(m_poSamples->m_stFormat, 2 * uiSize);
    if (m_p_stBuffer && fv_bUnknown8(true) && fn_bPlay(m_p_stBuffer, true, &m_stNbHalves))
        return true;
    return false;
}

/* 0x0048F080 */
bool usnd::CUnknown0048EE80::fv_bUnknown8(bool bUnknown)
{
    bool bResult = false;
    unsigned int uiSize = m_poSamples->m_uiSize;

    if (bUnknown || fn_bIsPlaying(m_p_stBuffer))
    {
        fn_vSetPan(m_p_stBuffer, m_fPan);
        f_vUpdate();
        if (SDL_GetAtomicInt(&m_stNbHalves) > 0)
        {
            SDL_AddAtomicInt(&m_stNbHalves, -1);
            m_iNbBytes -= uiSize;
            bResult = FUN_0048F2E0(uiSize);
        }
        else if (!bUnknown)
            bResult = true;
        else
        {
            bResult = FUN_0048F2E0(uiSize);
            if (bResult && m_iNbBytes == uiSize)
                bResult &= FUN_0048F2E0(uiSize);
        }
    }
    return bResult && m_iNbBytes > 0;
}
