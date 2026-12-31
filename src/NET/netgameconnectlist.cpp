#include "NET/netgamesocket.hpp"

/* 0x0056D160 */
clConnectList::clConnectList(int iFlags, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout)
{
    iFlags |= 0x10;
    m_iKeepAliveTime = iKeepAliveTime;
    m_ucSender = ucSender;
    m_ucReceiver = ucReceiver;
    m_iTimeout = iTimeout;
    m_iFlags = iFlags;
    m_poSocket = new clConnectSocket(iFlags, iKeepAliveTime, ucSender, ucReceiver, iTimeout);
}

/* 0x0056D280 */
clConnectList::~clConnectList()
{
    delete m_poSocket;
}

/* 0x0056D410 */
int clConnectList::fn_iListen(unsigned short uwPort, int iMode)
{
    return m_poSocket->fn_iListen(uwPort, iMode);
}

/* 0x0056D420 */
int clConnectList::fn_iAccept(int iIdOffset)
{
    clTCPClient   *po_Client;
    clConnectElem *po_Elem;

    po_Client = m_poSocket->fn_poAccept();
    if (po_Client && size() >= NET_C_iMaxConnectId)
    {
        delete po_Client;
        return 0;
    }
    if (po_Client)
    {
        int iId;

        do      /* who came long ago may still be there */
            iId = NET_fn_iGetNextConnectId() + iIdOffset;
        while (find(iId) != end());
        po_Elem = new clConnectElem(2, po_Client, m_poSocket, m_iKeepAliveTime, m_ucSender, m_ucReceiver, m_iTimeout, iId);
        insert(value_type(po_Elem->m_iId, po_Elem));
        return po_Elem->m_iId;
    }
    return 0;
}

/* 0x0056D5F0 */
int clConnectList::fn_iUpdate(void)
{
    int iId;

    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (!(*oIt).second->fn_bUpdate())
        {
            iId = (*oIt).first;
            erase(oIt);
            return iId;
        }
    }
    return 0;
}

/* 0x0056D660 */
bool clConnectList::fn_bRemove(int iId)
{
    iterator oIt = find(iId);

    if (oIt != end())
    {
        erase(oIt);
        return true;
    }
    return false;
}

/* 0x0056D6C0 */
bool clConnectList::fn_bGetAddress(int iId, char *szAddress)
{
    iterator oIt = find(iId);

    if (oIt != end())
    {
        if (m_iFlags & 2)
            strcpy(szAddress, (*oIt).second->m_a132_cAddress);
        else
            strcpy(szAddress, "");
        return true;
    }
    return false;
}

/* 0x0056D740 */
clMessage *clConnectList::fn_poReceiveByTCP(int *p_iId)
{
    clMessage *po_Message;

    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        po_Message = (*oIt).second->fn_poReceiveByTCP();
        if (po_Message)
        {
            *p_iId = (*oIt).second->m_iId;
            return po_Message;
        }
    }
    return NULL;
}

/* 0x0056D7A0 */
clMessage *clConnectList::fn_poReceiveByUDP(int *p_iId)
{
    unsigned int   ulAddress = 0;
    unsigned short uwPort = 0;
    int            iPeerTime;
    int            iOwnTime;
    clConnectElem *po_Elem;
    clMessage     *po_Message;

    po_Message = m_poSocket->fn_poReceiveByUDP(&iPeerTime, &iOwnTime, &ulAddress, &uwPort);
    if (po_Message)
    {
        po_Elem = fn_poFind(ulAddress, uwPort, po_Message->m_ucKind == 1 ? ((clGameMessage *)po_Message)->m_wSender : 0);
        if (po_Elem)
        {
            po_Elem->fn_vSetPeerTime(iOwnTime, iPeerTime);
            *p_iId = po_Elem->m_iId;
            return po_Message;
        }
        delete po_Message;
    }
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        po_Message = (*oIt).second->fn_poReceiveByUDP();
        if (po_Message)
        {
            *p_iId = (*oIt).second->m_iId;
            return po_Message;
        }
    }
    return NULL;
}

/* 0x0056D880 */
clMessage *clConnectList::fn_poReceive(int *p_iId, unsigned char *p_ucWay)
{
    clMessage *po_Message;

    po_Message = fn_poReceiveByTCP(p_iId);
    *p_ucWay = 2;
    if (po_Message == NULL)
    {
        *p_ucWay = 8;
        po_Message = fn_poReceiveByUDP(p_iId);
    }
    return po_Message;
}

/* 0x0056D8B0 */
bool clConnectList::fn_bSendGameMessage(int iId, clGameMessage *po_Message)
{
    iterator oIt = find(iId);

    if (oIt != end())
    {
        (*oIt).second->fn_bSendGameMessage(po_Message);
        return true;
    }
    return false;
}

/* 0x0056D8F0 */
/* players behind one router have the same address, and the router may change a port at any time: the number in the message says who it is.
   Retail: a new port belongs to the first player with that address who has none, and nobody may change his */
clConnectElem *clConnectList::fn_poFind(unsigned int ulAddress, unsigned short uwPort, int iSender)
{
    iterator oSender = find(iSender);

    if (oSender != end() && (*oSender).second->m_ulAddress == ulAddress)
    {
        (*oSender).second->m_iPort = uwPort;
        return (*oSender).second;
    }
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt).second->m_ulAddress == ulAddress)
        {
            if ((*oIt).second->m_iPort == uwPort)
                return (*oIt).second;
            if ((*oIt).second->m_iPort == 0)
            {
                (*oIt).second->m_iPort = uwPort;
                return (*oIt).second;
            }
        }
    }
    return NULL;
}
