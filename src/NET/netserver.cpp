#include "NET/netserver.hpp"
#include <stdlib.h>

CServerSession *NET_g_poServerSession = NULL;

/* 0x0054E610 */
bool CServerPort::fn_bIsTimeToUpdate(unsigned long ulTime)
{
    if (abs((long)(ulTime - m_ulLastUpdate)) >= m_ulPeriod)
    {
        m_ulLastUpdate = ulTime;
        return true;
    }
    return false;
}

/* 0x0054E640 */
CServerClient::CServerClient(unsigned long ulPlayer, const char *szName, CServerSession *po_Server, CWay *po_Way)
    : CClient(szName), m_poServer(po_Server), m_ulNumber(ulPlayer), m_poWay(po_Way)
{
}

/* 0x0054E780 */
CServerClient::~CServerClient()
{
}

/* 0x0054E7F0 */
void CServerClient::fv_vReceiveMessage(unsigned long ulType, CBitReader *po_Bits)
{
    m_poServer->fn_poGetServerPort(ulType)->fv_vReceive(m_ulNumber, po_Bits);
}

/* 0x0054E820 */
void CServerClient::fv_vSendPacket(CBitWriter *po_Bits)
{
    m_poWay->fv_vSendTo(m_ulNumber, po_Bits);
}

/* 0x0054E840 */
void CServerClient::fv_vSendGuaranteedPacket(CBitWriter *po_Bits)
{
    m_poWay->fv_vSendGuaranteedTo(m_ulNumber, po_Bits);
}

/* 0x0054E860 */
CServerSession::CServerSession(CWay *po_Way) : CSession(po_Way), m_ulAdministrator(0)
{
    NET_g_poServerSession = this;
    fn_vClearNumbers();
}

/* 0x0054E930 */
CServerSession::~CServerSession()
{
    fn_vDeleteAll(m_oPorts);
    NET_g_poServerSession = NULL;
}

/* 0x0054EB10 */
long CServerSession::fn_lGiveNumber(unsigned long ulPlayer)
{
    for (long i = 0; i < 4; i++)
    {
        if (m_awClientOfPlayer[i] == -1)
        {
            m_awClientOfPlayer[i] = (short)ulPlayer;
            return i + 1;
        }
    }
    return 0;
}

/* 0x0054EB40 */
void CServerSession::fn_vTakeNumberBack(unsigned long ulPlayer)
{
    for (long i = 0; i < 4; i++)
    {
        if (m_awClientOfPlayer[i] == (short)ulPlayer)
        {
            m_awClientOfPlayer[i] = -1;
            return;
        }
    }
}

/* Rayman Arena, 0x0056E71D: the players there are have the first numbers, in their order */
void CServerSession::fn_vShareNumbers(void)
{
    long lNb = 0;

    for (long i = 0; i < 4; i++)
    {
        short wClient = m_awClientOfPlayer[i];

        m_awClientOfPlayer[i] = -1;
        if (wClient != -1)
            m_awClientOfPlayer[lNb++] = wClient;
    }
}

/* 0x0054EB70 */
CClient *CServerSession::fv_poNewClient(unsigned long ulPlayer, const char *szName)
{
    return new CServerClient(ulPlayer, szName, this, fn_poGetWay());
}

/* 0x0054EBF0 */
void CServerSession::fv_vAddClient(unsigned long ulPlayer, const char *szName)
{
    CSession::fv_vAddClient(ulPlayer, szName);

    unsigned long ulNumber = fn_lGiveNumber(ulPlayer);

    for (CNetMap<unsigned long, CServerPort *>::iterator oIt = m_oPorts.begin(); oIt != m_oPorts.end(); ++oIt)
        (*oIt).second->fv_vAddClient(ulPlayer, ulNumber);
}

/* 0x0054EC50 */
void CServerSession::fv_vRemoveClient(unsigned long ulPlayer)
{
    for (CNetMap<unsigned long, CServerPort *>::iterator oIt = m_oPorts.begin(); oIt != m_oPorts.end(); ++oIt)
        (*oIt).second->fv_vRemoveClient(ulPlayer);
    fn_vTakeNumberBack(ulPlayer);
    CSession::fv_vRemoveClient(ulPlayer);
}

/* 0x0054ECB0 */
void CServerSession::fv_vConnectionLost(void)
{
    CSession::fv_vConnectionLost();
}

/* 0x0054ECC0 */
void CServerSession::fn_vAddServerPort(unsigned long ulType, CServerPort *po_Handler)
{
    m_oPorts.insert(std::pair<const unsigned long, CServerPort *>(ulType, po_Handler));
    po_Handler->fn_vSetPortID(ulType);
}

/* 0x0054ED80 */
void CServerSession::fv_vUpdate(unsigned long ulTime, bool bSend)
{
    for (CNetMap<unsigned long, CServerPort *>::iterator oIt = m_oPorts.begin(); oIt != m_oPorts.end(); ++oIt)
    {
        if ((*oIt).second->fn_bIsTimeToUpdate(ulTime))
            (*oIt).second->fv_vUpdate(ulTime);
    }
    for (CNetMap<unsigned long, CClient *>::iterator oIt2 = m_oClients.begin(); oIt2 != m_oClients.end(); ++oIt2)
        ((CServerClient *)(*oIt2).second)->fn_vSendMessages();
    CSession::fv_vUpdate(ulTime, bSend);
}

/* 0x0054EE10 */
void CServerSession::fn_vSendUnreliable(unsigned long ulType, unsigned long ulPlayer, CBitWriter *po_Bits, unsigned long ulPriority, unsigned long ulLife)
{
    tdstUnreliableMessage stMessage(ulType, po_Bits, ulPriority, ulLife);

    if (ulPlayer)
        ((CServerClient *)CSession::fv_poGetClient(ulPlayer))->fn_vAddMessage(stMessage);
    else
    {
        bool bFirst = true;

        for (CNetMap<unsigned long, CClient *>::iterator oIt = m_oClients.begin(); oIt != m_oClients.end(); ++oIt)
        {
            if (bFirst)
                bFirst = false;
            else
                stMessage.fn_vCopyBits();
            ((CServerClient *)(*oIt).second)->fn_vAddMessage(stMessage);
        }
        if (bFirst)
            delete po_Bits;
    }
}

/* 0x0054EF70 */
void tdstUnreliableMessage::fn_vCopyBits(void)
{
    m_po_Bits = new CBitWriter(*m_po_Bits);
}

/* 0x0054F040 */
void CServerSession::fn_vSendReliable(unsigned long ulType, unsigned long ulPlayer, CBitWriter *po_Bits)
{
    tdstReliableMessage stMessage(ulType, po_Bits);

    if (ulPlayer)
        ((CServerClient *)CSession::fv_poGetClient(ulPlayer))->fn_vAddMessage(stMessage);
    else
    {
        bool bFirst = true;

        for (CNetMap<unsigned long, CClient *>::iterator oIt = m_oClients.begin(); oIt != m_oClients.end(); ++oIt)
        {
            if (bFirst)
                bFirst = false;
            else
                stMessage.fn_vCopyBits();
            ((CServerClient *)(*oIt).second)->fn_vAddMessage(stMessage);
        }
        if (bFirst)
            delete po_Bits;
    }
}

/* 0x0054F170 */
CServerPort *CServerSession::fn_poGetServerPort(unsigned long ulType)
{
    CNetMap<unsigned long, CServerPort *>::iterator oIt = m_oPorts.find(ulType);

    if (oIt == m_oPorts.end())
        NET_fn_vThrowError("Unknown port ID received");
    return (*oIt).second;
}

/* 0x0054F1C0 */
void CServerSession::fv_vReceive(unsigned long ulPlayer, CBitReader *po_Bits)
{
    ((CServerClient *)CSession::fv_poGetClient(ulPlayer))->fn_vReadPacket(po_Bits);
}

/* 0x0054F1E0 */
void CServerSession::fv_vAddAdministrator(unsigned long ulPlayer)
{
    CSession::fv_vAddClient(ulPlayer, "Administrator");
    m_ulAdministrator = ulPlayer;
    for (CNetMap<unsigned long, CServerPort *>::iterator oIt = m_oPorts.begin(); oIt != m_oPorts.end(); ++oIt)
        (*oIt).second->fv_vAddAdministrator(ulPlayer);
}

/* 0x0054F230 */
void CServerSession::fv_vRemoveAdministrator(unsigned long ulPlayer)
{
    for (CNetMap<unsigned long, CServerPort *>::iterator oIt = m_oPorts.begin(); oIt != m_oPorts.end(); ++oIt)
        (*oIt).second->fv_vRemoveAdministrator(ulPlayer);
    m_ulAdministrator = 0;
    CSession::fv_vRemoveClient(ulPlayer);
}

/* 0x0054EF70 */
void tdstReliableMessage::fn_vCopyBits(void)
{
    m_po_Bits = new CBitWriter(*m_po_Bits);
}
