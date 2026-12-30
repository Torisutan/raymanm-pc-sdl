#include "NET/netgame.hpp"

/* 0x00565210 */
CCurMessage::CCurMessage(unsigned char ucType, const clDataList *po_Data)
{
    m_ucType = ucType;
    m_poData = new clDataList(po_Data);
    m_iUnknownC = 0;
    m_iUnknown10 = 0;
    m_iUnknown14 = 0;
}

/* 0x005652A0 */
CCurMessage::CCurMessage(const CCurMessage &r_oMessage)
{
    m_ucType = r_oMessage.m_ucType;
    m_poData = new clDataList(r_oMessage.m_poData);
    m_iUnknownC = r_oMessage.m_iUnknownC;
    m_iUnknown10 = r_oMessage.m_iUnknown10;
    m_iUnknown14 = r_oMessage.m_iUnknown14;
}

CCurMessage::~CCurMessage()
{
    delete m_poData;
}

/* 0x00565340 */
CConnection::CConnection(void)
{
    m_poElem = NULL;
    strcpy(m_a132_cAddress, "");
    m_iPort = 0;
    m_iId = 0;
    m_iUnknownC = 0;
}

/* 0x00565390 */
CConnection::~CConnection()
{
    delete m_poElem;
    m_poElem = NULL;
}

/* 0x005653C0 */
bool CConnection::fn_bConnect(const char *szAddress, unsigned short uwPort, int iReceiver, int iKeepAliveTime, int iId, int iUnknown5)
{
    if (m_poElem)
    {
        delete m_poElem;
        m_poElem = NULL;
    }
    m_poElem = new clConnectElem(0x22, iKeepAliveTime, 4, iReceiver, 180);

    bool bOk = m_poElem->fn_bConnect(szAddress, uwPort) == true;

    strcpy(m_a132_cAddress, szAddress);
    m_iPort = uwPort;
    m_iId = iId;
    m_iUnknownC = iUnknown5;
    return bOk;
}

/* 0x00565490 */
bool CConnection::fn_bClose(void)
{
    if (m_poElem)
    {
        delete m_poElem;
        m_poElem = NULL;
    }
    return true;
}

/* 0x005654C0 */
bool CConnection::fn_bUpdate(void)
{
    if (m_poElem)
        return (m_poElem->fn_bUpdate() == 1) ? true : false;
    return false;
}

/* 0x005654E0 */
bool CConnection::fn_bSend(unsigned char ucType, unsigned char ucReceiver, clDataList *po_Data)
{
    if (m_poElem)
    {
        clGSMessage *po_Message = new clGSMessage(ucType, 0, 4, ucReceiver, po_Data);

        m_poElem->fn_bSendMessage(po_Message);
        delete po_Message;
        return true;
    }
    return false;
}

/* 0x00565580 */
CCurMessage *CConnection::fn_poReceive(void)
{
    if (m_poElem)
    {
        clGSMessage *po_Message = (clGSMessage *)m_poElem->fn_poReceiveByTCP();

        if (po_Message)
        {
            CCurMessage *po_CurMessage = new CCurMessage(po_Message->m_ucType, po_Message->m_poData);

            delete po_Message;
            return po_CurMessage;
        }
    }
    return NULL;
}

/* 0x00565610 */
CConnectionList::~CConnectionList()
{
    strcpy(m_a132_cName, "");
    clear();
}

/* 0x00565760 */
CConnectionList::CConnectionList(void)
{
}

/* 0x00565840 */
bool CConnectionList::fn_bAdd(char *szAddress, unsigned short uwPort, int iReceiver, int iKeepAliveTime, int iId, int iUnknown5)
{
    CConnection *po_Connection = fn_poFind(iId);

    if (!po_Connection)
    {
        po_Connection = new CConnection;
        if (po_Connection->fn_bConnect(szAddress, uwPort, iReceiver, iKeepAliveTime, iId, iUnknown5))
        {
            iterator oIt;

            for (oIt = begin(); oIt != end() && iId >= (*oIt)->m_iId; oIt++)
                ;
            insert(oIt, po_Connection);
            return true;
        }
        delete po_Connection;
    }
    return false;
}

/* 0x00565910 */
bool CConnectionList::fn_bRemove(int iId)
{
    iterator oIt;

    for (oIt = begin(); oIt != end(); oIt++)
    {
        if ((*oIt)->m_iId == iId)
            break;
        if ((*oIt)->m_iId > iId)
            return false;
    }
    if (oIt == end())
        return false;
    erase(oIt);
    return true;
}

/* 0x00565960 */
int CConnectionList::fn_iUpdate(void)
{
    for (iterator oIt = begin(); oIt != end(); oIt++)
    {
        if (!(*oIt)->fn_bUpdate())
            return (*oIt)->m_iId;
    }
    return 0;
}

/* 0x00565990 */
bool CConnectionList::fn_bSend(int iId, unsigned char ucType, unsigned char ucReceiver, clDataList *po_Data)
{
    CConnection *po_Connection = fn_poFind(iId);

    if (po_Connection)
        return po_Connection->fn_bSend(ucType, ucReceiver, po_Data);
    return false;
}

/* 0x005659C0 */
CCurMessage *CConnectionList::fn_poReceive(void)
{
    CCurMessage *po_Message;

    for (iterator oIt = begin(); oIt != end(); oIt++)
    {
        po_Message = (*oIt)->fn_poReceive();

        if (po_Message)
            m_oMessages.push_back(po_Message);
    }
    if (m_oMessages.size() > 0)
    {
        po_Message = new CCurMessage(**m_oMessages.begin());
        m_oMessages.pop_front();
        return po_Message;
    }
    return NULL;
}

/* 0x00565AC0 */
CConnection *CConnectionList::fn_poFind(int iId)
{
    for (iterator oIt = begin(); oIt != end(); oIt++)
    {
        if ((*oIt)->m_iId == iId)
            return *oIt;
        if ((*oIt)->m_iId > iId)
            break;
    }
    return NULL;
}
