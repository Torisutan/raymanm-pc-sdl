#include "NET/netserver.hpp"

static tdstClientNumber gs_stLocalClient(255);

/* 0x0054C9F0 */
CHostSession::CHostSession(CWay *po_Way) : CServerSession(po_Way), m_oSession(new CLocalWay)
{
    CLocalWay *po_Other = (CLocalWay *)m_oSession.m_poWay;

    po_Other->fn_vSetOther(&m_oWay);
    po_Other->fn_vSetName(fn_poGetWay()->m_oName.c_str());
    m_oWay.fn_vSetName(fn_poGetWay()->m_oName.c_str());
    m_oWay.fn_vSetOther(po_Other);
    m_oWay.fv_vOpen(this);
}

/* 0x0054CB80 */
long CServerSession::fv_lGetTime(void)
{
    return NET_fn_ulGetTicks();
}

/* 0x0054CBC0 */
CHostSession::~CHostSession()
{
}

/* 0x0054CC30 */
void CHostSession::fv_vAddClient(unsigned long ulPlayer, const char *szName)
{
    CServerSession::fv_vAddClient(ulPlayer, szName);
    m_oSession.fv_vAddClient(ulPlayer, szName);
}

void CHostSession::fv_vRemoveClient(unsigned long ulPlayer)
{
    CServerSession::fv_vRemoveClient(ulPlayer);
    m_oSession.fv_vRemoveClient(ulPlayer);
}

/* 0x0054CC60 */
long CHostSession::fv_lGetRank(unsigned long ulPlayer)
{
    return m_oSession.fv_lGetRank(ulPlayer);
}

/* 0x0054CC70 */
CClient *CHostSession::fv_poGetClient(unsigned long ulPlayer)
{
    return m_oSession.fv_poGetClient(ulPlayer);
}

/* 0x0054CC80 */
bool CHostSession::fv_bIsConnected(unsigned long ulPlayer)
{
    return m_oSession.fv_bIsConnected(ulPlayer);
}

/* 0x0054CC90 */
long CHostSession::fv_lGetClientID(void)
{
    return m_oSession.fv_lGetClientID();
}

/* 0x0054CCA0 */
long CHostSession::fv_lGetPlayerID(void)
{
    return m_oSession.fv_lGetPlayerID();
}

/* 0x0054CCB0 */
void CHostSession::fv_vSetPlayerID(unsigned long ulPlayer)
{
    CServerSession::fv_vSetPlayerID(ulPlayer);
    m_oSession.fv_vSetPlayerID(ulPlayer);
}

/* 0x0054CCD0 */
long CHostSession::fv_lGetPlayerOfClient(unsigned long ulPlayer)
{
    return m_oSession.fv_lGetPlayerOfClient(ulPlayer);
}

/* 0x0054CCE0 */
long CHostSession::fv_lGetClientOfPlayer(unsigned long ulPlayer)
{
    return m_oSession.fv_lGetClientOfPlayer(ulPlayer);
}

/* 0x0054CCF0 */
bool CHostSession::fv_bIsMaster(void)
{
    return m_oSession.fv_bIsMaster();
}

/* 0x0054CD00 */
long CHostSession::fv_lGetPing(void)
{
    return m_oSession.m_ulRoundTrip;
}

/* 0x0054CD10 */
int CHostSession::fv_iConnect(void)
{
    int iState = CServerSession::fv_iConnect();

    if (iState == 0 && m_oClients.size() == 0)
    {
        CServerSession::fv_vAddClient(gs_stLocalClient.m_ulValue, m_poWay->m_oName.c_str());
        CServerSession::fv_vSetPlayerID(1);
    }
    return iState;
}

/* 0x0054CD50 */
bool CHostSession::fv_bDisconnect(void)
{
    return CServerSession::fv_bDisconnect() && m_oSession.fv_bDisconnect();
}

/* 0x0054CD80 */
void CHostSession::fv_vUpdate(unsigned long ulTime, bool bSend)
{
    CServerSession::fv_vUpdate(ulTime, bSend);
    m_oWay.fv_vUpdate();
    m_oSession.fv_vUpdate(ulTime, bSend);
}

/* 0x0054CDC0 */
void CHostSession::fn_vAddPorts(unsigned long ulType, CServerPort *po_Handler, CPort *po_Message)
{
    fn_vAddServerPort(ulType, po_Handler);
    m_oSession.fn_vAddPort(ulType, po_Message);
}

/* 0x0054CDF0 */
CClient *CHostSession::fv_poNewClient(unsigned long ulPlayer, const char *szName)
{
    return new CServerClient(ulPlayer, szName, this, ulPlayer != gs_stLocalClient.m_ulValue ? m_poWay : &m_oWay);
}
