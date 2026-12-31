#include <SDL3/SDL_stdinc.h>
#include "NET/netgamesocket.hpp"
#include "TMR/Specif/SDL_Timer.h"

static long long NET_g_llClockStart;
static bool NET_g_bClockStopped = true;
static int gs_iNextConnectId = 1;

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

/* the owner of a shared object is sent as 8 bits, and 255 is the host: the numbers start again behind 254 */
int NET_fn_iGetNextConnectId(void)
{
    int iId = gs_iNextConnectId;

    gs_iNextConnectId = iId < NET_C_iMaxConnectId ? iId + 1 : 1;
    return iId;
}

/* 0x0056C8B0 */
clConnectElem::clConnectElem(int iFlags, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout)
{
    m_iId = NET_fn_iGetNextConnectId();
    strcpy(m_a132_cAddress, "");
    m_iKeepAliveTime = iKeepAliveTime;
    m_ucSender = ucSender;
    m_ucReceiver = ucReceiver;
    m_iTimeout = iTimeout;
    m_iFlags = iFlags;
    m_ulAddress = 0;
    m_iPeerTime = 0;
    m_iPeerTimeReceived = 0;
    m_poParent = NULL;
    m_poSocket = new clConnectSocket(iFlags, iKeepAliveTime, ucSender, ucReceiver, iTimeout);
}

/* 0x0056CA50 */
clConnectElem::clConnectElem(int iFlags, clTCPClient *po_Client, clConnectSocket *po_Parent, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout, int iId)
{
    m_iId = iId;
    m_poParent = po_Parent;
    m_iKeepAliveTime = iKeepAliveTime;
    m_ucSender = ucSender;
    m_ucReceiver = ucReceiver;
    m_iTimeout = iTimeout;
    m_iFlags = iFlags;
    m_ulAddress = 0;
    m_iPeerTime = 0;
    m_iPeerTimeReceived = 0;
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
    clGameMessage oMessage(wSender, ucType, ucPriority, p_cData, iSize);

    fn_bSendGameMessage(&oMessage);
    return true;
}

/* 0x0056CF50 */
bool clConnectElem::fn_bSendGameMessage(clGameMessage *po_Message)
{
    clPointerList<clGameMessage *>::iterator oIt;
    clGameMessage *po_New;
    bool           bSame;
    int            iNb;

    if (po_Message->m_ucPriority & 0x20)
    {
        for (oIt = m_oMessages.begin(); oIt != m_oMessages.end(); ++oIt)
        {
            bSame = (*oIt)->m_ucType == po_Message->m_ucType;
            bSame &= (*oIt)->m_wSender == po_Message->m_wSender;
            iNb = po_Message->m_ucType == 3 || po_Message->m_ucType == 2 ? 3 : 1;
            iNb = SDL_min(iNb, SDL_min((*oIt)->m_iSize, po_Message->m_iSize));
            bSame &= memcmp((*oIt)->m_p_ucData, po_Message->m_p_ucData, iNb) == 0;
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
    unsigned int   ulAddress;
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
