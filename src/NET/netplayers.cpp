#include "NET/netshared.hpp"
#include "NET/netplayers.hpp"

/* 0x0054DA70 */
void CClient::fn_vSetNumbers(unsigned long ulClient, unsigned long ulPlayer)
{
    m_ulClient = ulClient;
    m_ulPlayer = ulPlayer;
}

/* 0x0054DA90 */
void CSession::fv_vAddClient(unsigned long ulPlayer, const char *szName)
{
    CClient *po_Player = fv_poNewClient(ulPlayer, szName);

    if (!m_oClients.insert(std::pair<const unsigned long, CClient *>(ulPlayer, po_Player)).second)
        delete po_Player;
}

/* 0x0054DBD0 */
CClient *CSession::fv_poNewClient(unsigned long ulPlayer, const char *szName)
{
    return new CClient(szName);
}

/* 0x0054DCB0 */
long CSession::fv_lGetRank(unsigned long ulPlayer)
{
    CNetMap<unsigned long, CClient *>::iterator oIt = m_oClients.find(ulPlayer);

    if (oIt == m_oClients.end())
        NET_fn_vThrowError("Client invalid or disconnected");
    CNetMap<unsigned long, CClient *>::iterator oFirst = m_oClients.begin();
    long lNb = 0;

    while (oFirst != oIt)
    {
        ++oFirst;
        ++lNb;
    }
    return lNb;
}

/* 0x0054DD10 */
bool CSession::fv_bIsConnected(unsigned long ulPlayer)
{
    CNetMap<unsigned long, CClient *>::iterator oIt = m_oClients.find(ulPlayer);

    if (oIt == m_oClients.end())
        return false;
    return true;
}

/* 0x0054DD50 */
CClient *CSession::fv_poGetClient(unsigned long ulPlayer)
{
    CNetMap<unsigned long, CClient *>::iterator oIt = m_oClients.find(ulPlayer);

    if (oIt == m_oClients.end())
        NET_fn_vThrowError("Client invalid or disconnected");
    return (*oIt).second;
}

/* 0x0054DDA0 */
long CSession::fv_lGetPlayerID(void)
{
    return m_ulPlayerID;
}

void CSession::fv_vSetPlayerID(unsigned long ulPlayer)
{
    m_ulPlayerID = ulPlayer;
}

/* 0x0054DDB0 */
long CSession::fv_lGetPlayerOfClient(unsigned long ulPlayer)
{
    if (ulPlayer != 0xFF)
    {
        for (CNetMap<unsigned long, CClient *>::iterator oIt = m_oClients.begin(); oIt != m_oClients.end(); ++oIt)
        {
            if ((*oIt).first == ulPlayer)
                return (*oIt).second->m_ulPlayer;
        }
        return 0;
    }
    return 1;
}

/* 0x0054DE10 */
long CSession::fv_lGetClientOfPlayer(unsigned long ulPlayer)
{
    for (CNetMap<unsigned long, CClient *>::iterator oIt = m_oClients.begin(); oIt != m_oClients.end(); ++oIt)
    {
        if ((*oIt).second->m_ulPlayer == ulPlayer)
            return (*oIt).first;
    }
    return 0;
}

/* 0x0054DE60 */
void CSession::fv_vRemoveClient(unsigned long ulPlayer)
{
    CNetMap<unsigned long, CClient *>::iterator oIt = m_oClients.find(ulPlayer);

    if (oIt != m_oClients.end())
    {
        delete (*oIt).second;
        m_oClients.erase(oIt);
    }
}

void CSession::fv_vConnectionLost(void)
{
}

/* 0x0054DEC0 */
CSession::CSession(CWay *po_Way) : m_iState(0), m_ulClientID(0), m_ulPlayerID(0), m_poWay(po_Way)
{
    m_poWay->fv_vOpen(this);
}

/* 0x0054E030 */
CSession::~CSession()
{
    fn_vDeleteAll(m_oClients);
    m_poWay->fv_vClose();
    delete m_poWay;
}

/* 0x0054E150 */
void CSession::fn_vAddNumberedClient(unsigned long ulClient, unsigned long ulPlayer, const char *szName)
{
    CClient *po_Player = fv_poNewClient(ulClient, szName);

    po_Player->fn_vSetNumbers(ulClient, ulPlayer);
    if (!m_oClients.insert(std::pair<const unsigned long, CClient *>(ulClient, po_Player)).second)
        delete po_Player;
}

/* 0x0054E2A0 */
int CSession::fv_iConnect(void)
{
    m_poWay->fv_vUpdate();
    try
    {
        switch (m_iState)
        {
        case 0:
            m_poWay->fv_vStartConnection();
            m_iState = 1;
        case 1:
            if (m_poWay->fv_bConnect())
            {
                m_iState = 2;
                return 2;
            }
            return 1;
        case 2:
            if (m_ulClientID)
            {
                m_iState = 3;
                return 0;
            }
            return 2;
        }
        return 7;
    }
    catch (int iError)
    {
        m_iState = 0;
        return iError;
    }
}

/* 0x0054E3A0 */
bool CSession::fv_bDisconnect(void)
{
    fv_vDisconnecting();
    m_poWay->fv_vDisconnect();
    m_iState = 0;
    fv_vClear();
    return true;
}

/* 0x0054E3D0 */
void CSession::fv_vClear(void)
{
    fn_vDeleteAll(m_oClients);
    m_oClients.clear();
}

/* 0x0054E480 */
void CSession::fv_vUpdate(unsigned long ulTime, bool bSend)
{
    m_poWay->fv_vUpdate();
}

/* 0x0054E4A0 */
void CWay::fn_vReceive(unsigned long ulPlayer, CBitReader *po_Bits)
{
    try
    {
        m_poSession->fv_vReceive(ulPlayer, po_Bits);
    }
    catch (const std::runtime_error &r_oError)
    {
    }
}

/* 0x0054E500 */
void NET_fn_vThrowError(const char *szText)
{
    throw std::runtime_error(szText);
}
