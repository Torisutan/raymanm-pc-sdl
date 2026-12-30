#include "NET/netgamesocket.hpp"
#include "NET/netgamesocket.h"
#include "NET/netsession.h"

/* 0x0056DC80 */
clConnectSocket::clConnectSocket(int iFlags, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout)
{
    m_iFlags = iFlags;
    if (iFlags & 0x10)
    {
        if (iFlags & 2)
        {
            m_poProtocol = new clTCPServer;
            m_poProtocol->fn_bSetTimeout(iTimeout);
        }
    }
    else
    {
        if (iFlags & 2)
        {
            m_poProtocol = new clTCPClient;
            m_poProtocol->fn_bSetTimeout(iTimeout);
        }
    }
    if (iFlags & 8)
        m_poUDP = new clUDPSocket;
    else
        m_poUDP = NULL;
    m_bKeepAlive = iKeepAliveTime > 0 ? true : false;
    fn_vSetTimeInlined();
    m_iKeepAliveTime = iKeepAliveTime;
    m_ucSender = ucSender;
    m_ucReceiver = ucReceiver;
}

/* 0x0056DFD0 */
clConnectSocket::clConnectSocket(int iFlags, clTCPClient *po_Client, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout)
{
    m_iFlags = iFlags;
    m_bKeepAlive = iKeepAliveTime > 0 ? true : false;
    m_iTime = time(NULL);
    m_iKeepAliveTime = iKeepAliveTime;
    m_ucSender = ucSender;
    m_ucReceiver = ucReceiver;
    m_poProtocol = po_Client;
    m_poUDP = NULL;
    m_poProtocol->fn_bSetTimeout(iTimeout);
}

/* 0x0056E0A0 */
clConnectSocket::~clConnectSocket()
{
    fn_bClose();
    delete m_poProtocol;
    delete m_poUDP;
}

/* 0x0056E1B0 */
bool clConnectSocket::fn_bConnect(const char *szAddress, unsigned short uwPort)
{
    bool bOk;

    if (!(m_iFlags & 0x10) && (m_iFlags & 2))
    {
        bOk = ((clTCPClient *)m_poProtocol)->fn_bConnect(szAddress, uwPort);
        if (bOk)
        {
            if (m_poUDP)
                bOk &= m_poUDP->fn_bConnect(szAddress, uwPort + 1);
            if (!bOk)
            {
                fn_bClose();
                return false;
            }
            return true;
        }
    }
    return false;
}

/* 0x0056E2A0 */
int clConnectSocket::fn_iListen(unsigned short uwPort, int iMode)
{
    unsigned short uwTCPPort;
    unsigned short uwUDPPort;

    if ((m_iFlags & 0x10) && (m_iFlags & 2))
    {
        uwTCPPort = uwPort;
        uwUDPPort = uwPort;
        while (true)
        {
            switch (iMode)
            {
            case 1:
                while (!((clTCPServer *)m_poProtocol)->fn_bListen(uwTCPPort))
                {
                    if (uwTCPPort >= 0xFFFF)
                        uwTCPPort = 0x401;
                    else
                        uwTCPPort++;
                }
                NET_fn_vPrintDebug("TCP port %d reserved\n", uwTCPPort);
                uwUDPPort = uwTCPPort + 1;
                break;
            case 2:
                if (!((clTCPServer *)m_poProtocol)->fn_bListen(uwPort))
                    return -1;
                break;
            }
            if (m_poUDP == NULL)
                break;
            NET_fn_vPrintDebug("Trying to reserve UPD port %d\n", uwUDPPort);
            if (m_poUDP->fn_bOpen(uwUDPPort))
                break;
            switch (iMode)
            {
            case 1:
                m_poProtocol->fn_bClose();
                NET_fn_vPrintDebug("TCP port %d closed\n", uwTCPPort);
                uwTCPPort = uwUDPPort + 1;
                continue;
            case 2:
                return -1;
            }
            break;
        }
        if (m_poProtocol)
            NET_fn_vPrintDebug("Port %d reserved for TCP connections\n", uwTCPPort);
        if (m_poUDP)
            NET_fn_vPrintDebug("Port %d reserved for UDP connections\n", uwUDPPort);
        return uwTCPPort;
    }
    return -1;
}

/* 0x0056E3D0 */
clTCPClient *clConnectSocket::fn_poAccept(void)
{
    if (!(m_iFlags & 0x12))
        return NULL;
    return ((clTCPServer *)m_poProtocol)->fn_poAccept();
}

/* 0x0056E3F0 */
bool clConnectSocket::fn_bClose(void)
{
    m_poProtocol->fn_bClose();
    if (m_poUDP)
        m_poUDP->fn_bClose();
    return true;
}

/* 0x0056E410 */
bool clConnectSocket::fn_bSendByTCP(clMessage *po_Message)
{
    if (po_Message == NULL)
        return false;
    switch (po_Message->m_ucKind)
    {
    case 0:
        m_oToSend.fn_bAddMessage(0, po_Message);
        break;
    case 1:
        m_oToSend.fn_bAddMessage(((clGameMessage *)po_Message)->m_wSender, po_Message);
        break;
    }
    return true;
}

/* 0x0056E450 */
bool clConnectSocket::fn_bSendByUDP(clMessage *po_Message, int iTime, int iPeerTime, unsigned long ulAddress, unsigned short uwPort)
{
    clGameMessage *po_Game;
    clGameMessage *po_New;
    int           *p_iBuffer;
    char          *p_cData;
    int            iSize;

    if (m_poUDP && po_Message)
    {
        po_Message->m_ucPriority |= 0x1F;
        switch (po_Message->m_ucKind)
        {
        case 0:
            m_oToSend.fn_bAddMessage(0, po_Message);
            break;
        case 1:
            if (m_poUDP)
            {
                po_Game = (clGameMessage *)po_Message;
                iSize = po_Game->m_iSize;
                p_iBuffer = (int *)NET_fn_p_vMalloc(iSize + 8);
                p_iBuffer[0] = iTime;
                p_iBuffer[1] = iPeerTime;
                memcpy(&p_iBuffer[2], po_Game->m_p_ucData, iSize);
                iSize += 8;
                po_New = new clGameMessage(po_Game->m_wSender, po_Game->m_ucType, po_Game->m_ucPriority, (char *)p_iBuffer, iSize);
                NET_fn_vFree(p_iBuffer);
                p_cData = po_New->fv_p_cWrite(&iSize);
                m_poUDP->fn_bSend(p_cData, iSize, ulAddress, uwPort);
                NET_fn_vFree(p_cData);
                delete po_New;
                return true;
            }
            break;
        }
    }
    return false;
}

/* 0x0056E5A0 */
clMessage *clConnectSocket::fn_poReceiveByTCP(unsigned char *p_ucKind)
{
    clMessage *po_Message;

    po_Message = m_oReceived.fn_poGetMessage();
    if (po_Message)
    {
        *p_ucKind = po_Message->m_ucKind;
        return po_Message;
    }
    return NULL;
}

/* 0x0056E5C0 */
clMessage *clConnectSocket::fn_poReceiveByUDP(int *p_iPeerTime, int *p_iOwnTime, unsigned long *p_ulAddress, unsigned short *p_uwPort)
{
    clGameMessage *po_Game;
    clMessage     *po_Message;
    unsigned char *p_ucData;
    char          *p_cData;
    int            iSize;

    if (m_poUDP)
    {
        p_cData = m_poUDP->fn_p_cReceive(p_ulAddress, p_uwPort, &iSize);
        if (p_cData)
        {
            switch (NET_fn_ucGetHeadKind(p_cData))
            {
            case 0:
                po_Message = NET_fn_poReadGSMessage(p_cData);
                NET_fn_vFree(p_cData);
                return po_Message;
            case 1:
                po_Game = NET_fn_poReadGameMessage(p_cData);
                *p_iPeerTime = ((int *)po_Game->m_p_ucData)[0];
                *p_iOwnTime = ((int *)po_Game->m_p_ucData)[1];
                p_ucData = (unsigned char *)NET_fn_p_vMalloc(iSize - 8);
                po_Game->m_iSize -= 8;
                memcpy(p_ucData, po_Game->m_p_ucData + 8, po_Game->m_iSize);
                NET_fn_vFree(po_Game->m_p_ucData);
                po_Game->m_p_ucData = p_ucData;
                NET_fn_vFree(p_cData);
                return po_Game;
            }
            NET_fn_vFree(p_cData);
        }
    }
    return NULL;
}

/* 0x0056E690 */
bool clConnectSocket::fn_bUpdate(void)
{
    if (m_poProtocol)
    {
        if (!m_poProtocol->m_bConnected)
            return false;
        if (!m_poProtocol->fn_bSendWaiting())
            return false;
        if (!m_poProtocol->fn_bReceive())
        {
            fn_bClose();
            return false;
        }
        if (!fn_bReadMessages())
            return false;
        fn_bWriteMessages();

        int iIdleTime = m_poProtocol->fn_iGetIdleTimeInlined();

        if (iIdleTime > m_iKeepAliveTime && m_bKeepAlive)
        {
            clDataList   oList;
            clGSMessage *po_Message;

            po_Message = new clGSMessage(0x3A, 0, m_ucSender, m_ucReceiver, &oList);
            fn_bSendByTCP(po_Message);
            delete po_Message;
        }

        int iError = fn_iGetErrorInlined();

        if (iError)
            return false;
    }
    if (m_poUDP)
    {
        if (m_poUDP->fn_iGetStateInlined() == 0)
            return false;
    }
    return true;
}

/* 0x0056E890 */
bool clConnectSocket::fn_bReadMessages(void)
{
    char  a8_cHead[8];
    char *p_cData;
    int   iNb;
    int   iSize;

    while (true)
    {
        iNb = m_poProtocol->m_oReceived.m_iSize;
        if (iNb < 6)
            return true;
        if (iNb > 7)
            iNb = 7;
        if (!m_poProtocol->m_oReceived.fn_bPeek(iNb, a8_cHead))
            return true;
        iSize = NET_fn_iGetHeadSize(a8_cHead);
        if (!NET_fn_bIsHeadValid(a8_cHead, iNb))
            return false;
        if (m_poProtocol->m_oReceived.m_iSize < iSize)
            return true;
        p_cData = (char *)NET_fn_p_vMalloc(iSize);
        if (!m_poProtocol->m_oReceived.fn_bRead(iSize, p_cData))
        {
            NET_fn_vFree(p_cData);
            return false;
        }
        if (!m_oReceived.fn_bAddMessage(0, p_cData))
        {
            NET_fn_vFree(p_cData);
            return false;
        }
        NET_fn_vFree(p_cData);
    }
}

/* 0x0056E930 */
bool clConnectSocket::fn_bWriteMessages(void)
{
    bool  bOk;
    char *p_cData;
    int   iSize;

    if (!m_poProtocol->m_bConnected)
        return false;
    bOk = true;
    while (m_oToSend.m_wNb && bOk)
    {
        p_cData = m_oToSend.fn_p_cGetData(1000, &iSize);
        bOk = m_poProtocol->fn_bSend(p_cData, iSize);
        if (bOk)
            m_oToSend.fn_bRemoveData(iSize);
        NET_fn_vFree(p_cData);
    }
    return true;
}

/* 0x0056E9A0 */
bool clConnectSocket::fn_bEmptyQueues(void)
{
    m_oToSend.clear();
    m_oReceived.clear();
    return true;
}

/* 0x0056E9C0 */
bool clConnectSocket::fn_bIsAddress(const char *szAddress)
{
    if (inet_addr(szAddress) == INADDR_NONE)
        return gethostbyname(szAddress) != NULL ? true : false;
    return true;
}

/* 0x0056E9F0 */
void clConnectSocket::fn_vGetAddress(char *szAddress)
{
    if (m_iFlags & 0x10)
        strcpy(szAddress, "");
    else
        strcpy(szAddress, ((clTCPClient *)m_poProtocol)->m_oRemoteAddress.c_str());
}
