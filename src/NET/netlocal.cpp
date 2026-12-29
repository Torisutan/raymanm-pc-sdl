#include "NET/netserver.hpp"

static tdstUnknown0049B360 DAT_007661F0(255);

/* 0x0054C9F0 */
CUnknown005985C0::CUnknown005985C0(CUnknown0059852C *po_Way) : CUnknown005986F0(po_Way), m_oSession(new CUnknown00598750)
{
    CUnknown00598750 *po_Other = (CUnknown00598750 *)m_oSession.m_poWay;

    po_Other->fn_vUnknownInlinedOther(&m_oWay);
    po_Other->fn_vUnknownInlinedName(fn_poUnknownInlinedSessionWay()->m_oName.c_str());
    m_oWay.fn_vUnknownInlinedName(fn_poUnknownInlinedSessionWay()->m_oName.c_str());
    m_oWay.fn_vUnknownInlinedOther(po_Other);
    m_oWay.fv_vUnknown4(this);
}

/* 0x0054CB80 */
long CUnknown005986F0::fv_lUnknown38(void)
{
    return FUN_005426A0();
}

/* 0x0054CBC0 */
CUnknown005985C0::~CUnknown005985C0()
{
}

/* 0x0054CC30 */
void CUnknown005985C0::fv_vUnknown3C(unsigned long ulPlayer, const char *szName)
{
    CUnknown005986F0::fv_vUnknown3C(ulPlayer, szName);
    m_oSession.fv_vUnknown3C(ulPlayer, szName);
}

/* 0x0054CC60 */
long CUnknown005985C0::fv_lUnknown4(unsigned long ulPlayer)
{
    return m_oSession.fv_lUnknown4(ulPlayer);
}

/* 0x0054CC70 */
CUnknown005984E0 *CUnknown005985C0::fv_poUnknown8(unsigned long ulPlayer)
{
    return m_oSession.fv_poUnknown8(ulPlayer);
}

/* 0x0054CC80 */
bool CUnknown005985C0::fv_bUnknownC(unsigned long ulPlayer)
{
    return m_oSession.fv_bUnknownC(ulPlayer);
}

/* 0x0054CC90 */
long CUnknown005985C0::fv_lUnknown10(void)
{
    return m_oSession.fv_lUnknown10();
}

/* 0x0054CCA0 */
long CUnknown005985C0::fv_lUnknown14(void)
{
    return m_oSession.fv_lUnknown14();
}

/* 0x0054CCB0 */
void CUnknown005985C0::fv_vUnknown18(unsigned long ulUnknown)
{
    CUnknown005986F0::fv_vUnknown18(ulUnknown);
    m_oSession.fv_vUnknown18(ulUnknown);
}

/* 0x0054CCD0 */
long CUnknown005985C0::fv_lUnknown1C(unsigned long ulPlayer)
{
    return m_oSession.fv_lUnknown1C(ulPlayer);
}

/* 0x0054CCE0 */
long CUnknown005985C0::fv_lUnknown20(unsigned long ulUnknown)
{
    return m_oSession.fv_lUnknown20(ulUnknown);
}

/* 0x0054CCF0 */
bool CUnknown005985C0::fv_bUnknown24(void)
{
    return m_oSession.fv_bUnknown24();
}

/* 0x0054CD00 */
long CUnknown005985C0::fv_lUnknown28(void)
{
    return m_oSession.m_ulUnknown34;
}

/* 0x0054CD10 */
int CUnknown005985C0::fv_iUnknown2C(void)
{
    int iState = CUnknown005986F0::fv_iUnknown2C();

    if (iState == 0 && m_oPlayers.size() == 0)
    {
        CUnknown005986F0::fv_vUnknown3C(DAT_007661F0.m_ulValue, m_poWay->m_oName.c_str());
        CUnknown005986F0::fv_vUnknown18(1);
    }
    return iState;
}

/* 0x0054CD50 */
bool CUnknown005985C0::fv_bUnknown30(void)
{
    return CUnknown005986F0::fv_bUnknown30() && m_oSession.fv_bUnknown30();
}

/* 0x0054CD80 */
void CUnknown005985C0::fv_vUnknown34(unsigned long ulTime, bool bUnknown)
{
    CUnknown005986F0::fv_vUnknown34(ulTime, bUnknown);
    m_oWay.fv_vUnknown14();
    m_oSession.fv_vUnknown34(ulTime, bUnknown);
}

/* 0x0054CDC0 */
void CUnknown005985C0::FUN_0054CDC0(unsigned long ulType, CUnknown005956C0 *po_Handler, CUnknown00598460 *po_Message)
{
    FUN_0054ECC0(ulType, po_Handler);
    m_oSession.FUN_00547E40(ulType, po_Message);
}

/* 0x0054CDF0 */
CUnknown005984E0 *CUnknown005985C0::fv_poUnknown40(unsigned long ulPlayer, const char *szName)
{
    return new CUnknown005986D8(ulPlayer, szName, this, ulPlayer != DAT_007661F0.m_ulValue ? m_poWay : &m_oWay);
}
