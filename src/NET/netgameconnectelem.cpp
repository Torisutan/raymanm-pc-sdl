#include "NET/netgamesocket.hpp"
#include "TMR/Specif/SDL_Timer.h"

static long long NET_g_llClockStart;
static bool NET_g_bClockStopped = true;
int NET_g_iNextConnectId = 1;

static long long fn_llGetCounter(void)
{
    stTimerCount stCounter;

    fn_vTimerGetCounter(C_wTimerFrequencyMedium, &stCounter);
    return (long long)stCounter.m_ulHighPart << 32 | stCounter.m_ulLowPart;
}

/* 0x0056C820 */
bool NET_fn_bInitClock(void)
{
    NET_g_llClockStart = fn_llGetCounter();
    NET_g_bClockStopped = false;
    return true;
}

/* 0x0056C850 */
int NET_fn_iGetClock(void)
{
    if (NET_g_bClockStopped)
        NET_fn_bInitClock();
    return (int)((fn_llGetCounter() - NET_g_llClockStart) * 1000 / fn_ulTimerTickPerSecond(C_wTimerFrequencyMedium));
}

/* 0x0056C8B0 */
clConnectElem::clConnectElem(int iFlags, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout)
{
    int i;

    m_iId = NET_g_iNextConnectId;
    NET_g_iNextConnectId++;
    strcpy(m_a132_cAddress, "");
    m_iKeepAliveTime = iKeepAliveTime;
    m_ucSender = ucSender;
    m_ucReceiver = ucReceiver;
    m_iTimeout = iTimeout;
    m_iFlags = iFlags;
    m_ulAddress = 0;
    m_iPeerTime = 0;
    m_iPeerTimeReceived = 0;
    m_iUnknown34 = 0;
    m_iUnknown38 = 99999;
    m_iUnknown3C = 800;
    for (i = 0; i < 20; i++)
        m_a20_iUnknown40[i] = 0;
    m_iUnknown90 = 0;
    m_poParent = NULL;
    m_poSocket = new clConnectSocket(iFlags, iKeepAliveTime, ucSender, ucReceiver, iTimeout);
}

/* 0x0056CA50 */
clConnectElem::clConnectElem(int iFlags, clTCPClient *po_Client, clConnectSocket *po_Parent, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout, int iIdOffset)
{
    m_iId = NET_g_iNextConnectId + iIdOffset;
    NET_g_iNextConnectId++;
    m_poParent = po_Parent;
    m_iKeepAliveTime = iKeepAliveTime;
    m_ucSender = ucSender;
    m_ucReceiver = ucReceiver;
    m_iTimeout = iTimeout;
    m_iFlags = iFlags;
    m_ulAddress = 0;
    m_iPeerTime = 0;
    m_iPeerTimeReceived = 0;
    m_iUnknown34 = 0;
    m_iUnknown38 = 99999;
    m_iUnknown3C = 500;
    m_iUnknown90 = 0;
    m_poSocket = new clConnectSocket(iFlags, po_Client, iKeepAliveTime, ucSender, ucReceiver, iTimeout);
    m_poSocket->fn_vGetAddress(m_a132_cAddress);
    m_ulAddress = ntohl(inet_addr(m_a132_cAddress));
    m_iPort = 0;
}

/* 0x0056CBD0 */
clConnectElem::~clConnectElem()
{
    m_poSocket->fn_bClose();
    delete m_poSocket;
}

/* 0x0056CCA0 */
bool clConnectElem::fn_bConnect(const char *szAddress, unsigned short uwPort)
{
    if (m_poSocket->fn_bConnect(szAddress, uwPort))
    {
        strcpy(m_a132_cAddress, "");
        m_ulAddress = 0;
        m_iPort = 0;
        return true;
    }
    return false;
}

/* 0x0056CCF0 */
bool clConnectElem::fn_bClose(void)
{
    return m_poSocket->fn_bClose();
}

/* 0x0056CD00 */
bool clConnectElem::fn_bUpdate(void)
{
    clPointerList<clGameMessage *>::iterator oIt;
    clPointerList<clGameMessage *>::iterator oOld;
    int iNow;
    int iEcho;

    if (!m_poSocket->fn_bUpdate())
        return false;
    oIt = m_oMessages.begin();
    while (oIt != m_oMessages.end())
    {
        iNow = NET_fn_iGetTime();
        iEcho = m_iPeerTime ? m_iPeerTime - m_iPeerTimeReceived + iNow : 0;
        m_iPeerTime = 0;
        m_iPeerTimeReceived = 0;
        m_iUnknown34 = iNow;
        if (m_poParent)
            m_poParent->fn_bSendByUDP(*oIt, iNow, iEcho, m_ulAddress, (unsigned short)m_iPort);
        else
            m_poSocket->fn_bSendByUDP(*oIt, iNow, iEcho, 0, 0);
        oOld = oIt;
        ++oIt;
        m_oMessages.erase(oOld);
    }
    return true;
}

/* 0x0056CDA0 */
bool clConnectElem::fn_bEmptyQueues(void)
{
    m_poSocket->fn_bEmptyQueues();
    m_oMessages.clear();
    return true;
}

/* 0x0056CDC0 */
bool clConnectElem::fn_bSendGSMessage(unsigned char ucType, unsigned char ucSender, unsigned char ucReceiver, const clDataList *po_Data)
{
    clGSMessage *po_Message = new clGSMessage(ucType, 0, ucSender, ucReceiver, po_Data);

    m_poSocket->fn_bSendByTCP(po_Message);
    delete po_Message;
    return true;
}

/* 0x0056CE50 */
bool clConnectElem::fn_bSendMessage(clMessage *po_Message)
{
    m_poSocket->fn_bSendByTCP(po_Message);
    return true;
}

/* 0x0056CE70 */
bool clConnectElem::fn_bSendGameData(unsigned char ucType, short wSender, unsigned char ucPriority, const char *p_cData, int iSize)
{
    clGameMessage *po_Message;

    if (ucPriority & 0x20)
    {
        po_Message = new clGameMessage(wSender, ucType, ucPriority, p_cData, iSize);
        fn_bSendGameMessage(po_Message);
    }
    else
    {
        po_Message = new clGameMessage(wSender, ucType, ucPriority, p_cData, iSize);
        m_poSocket->fn_bSendByTCP(po_Message);
    }
    delete po_Message;
    return true;
}

/* 0x0056CF50 */
bool clConnectElem::fn_bSendGameMessage(clGameMessage *po_Message)
{
    clPointerList<clGameMessage *>::iterator oIt;
    clGameMessage *po_New;
    bool           bSame;

    if (po_Message->m_ucPriority & 0x20)
    {
        for (oIt = m_oMessages.begin(); oIt != m_oMessages.end(); ++oIt)
        {
            bSame = (*oIt)->m_ucType == po_Message->m_ucType;
            bSame &= (*oIt)->m_wSender == po_Message->m_wSender;
            bSame &= (*oIt)->m_p_ucData[0] == po_Message->m_p_ucData[0];
            if (bSame && (po_Message->m_ucType == 3 || po_Message->m_ucType == 2))
                bSame &= (*oIt)->m_p_ucData[1] == po_Message->m_p_ucData[1] && (*oIt)->m_p_ucData[2] == po_Message->m_p_ucData[2];
            if (bSame)
            {
                m_oMessages.erase(oIt);
                break;
            }
        }
        po_New = new clGameMessage(*po_Message);
        m_oMessages.push_back(po_New);
    }
    else
        m_poSocket->fn_bSendByTCP(po_Message);
    return true;
}

/* 0x0056D0B0 */
clMessage *clConnectElem::fn_poReceiveByTCP(void)
{
    unsigned char ucKind;

    return m_poSocket->fn_poReceiveByTCP(&ucKind);
}

/* 0x0056D0C0 */
clMessage *clConnectElem::fn_poReceiveByUDP(void)
{
    int            iPeerTime;
    int            iOwnTime;
    unsigned long  ulAddress;
    unsigned short uwPort;
    clMessage     *po_Message;

    if (m_iFlags & 8)
    {
        po_Message = m_poSocket->fn_poReceiveByUDP(&iPeerTime, &iOwnTime, &ulAddress, &uwPort);
        if (po_Message)
            fn_vSetPeerTime(iOwnTime, iPeerTime);
        return po_Message;
    }
    return NULL;
}

/* 0x0056D110 */
clMessage *clConnectElem::fn_poReceive(unsigned char *p_ucWay)
{
    clMessage *po_Message;

    *p_ucWay = 2;
    po_Message = fn_poReceiveByTCP();
    if (po_Message == NULL)
    {
        *p_ucWay = 8;
        po_Message = fn_poReceiveByUDP();
    }
    return po_Message;
}

/* 0x0056D140 */
void clConnectElem::fn_vSetPeerTime(int iOwnTime, int iPeerTime)
{
    m_iPeerTime = iPeerTime;
    m_iPeerTimeReceived = NET_fn_iGetTime();
}
