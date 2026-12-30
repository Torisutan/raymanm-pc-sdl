#include "NET/netgamelan.hpp"
#include "NET/netgamesocket.h"
#include "NET/netsession.h"

extern char *NET_g_szLocalAddress;
void NET_fn_vInitLocalAddress(void);

/* 0x005545F0 */
clUDPSocket::clUDPSocket(void)
{
    m_iState = 0;
}

/* 0x00554660 */
clUDPSocket::~clUDPSocket()
{
    m_oSocket.fv_bClose();
}

/* 0x005546B0 */
bool clUDPSocket::fn_bOpen(unsigned short uwPort)
{
    unsigned long ulNonBlocking;
    unsigned long ulLocal;

    if (m_iState == 2)
        return false;
    m_oSocket.fv_bCreate(SOCK_DGRAM, 0, AF_INET);
    ulNonBlocking = 1;
    m_oSocket.fv_bControl(FIONBIO, &ulNonBlocking);

    tString oAddress;

    NET_fn_vInitLocalAddress();
    oAddress = NET_g_szLocalAddress;
    ulLocal = inet_addr(NET_g_szLocalAddress);
    if (ulLocal == INADDR_NONE)
        ulLocal = 0;
    memset(&m_stLocal, 0, sizeof(m_stLocal));
    m_stLocal.sin_family = AF_INET;
    m_stLocal.sin_addr.s_addr = ulLocal;
    m_stLocal.sin_port = htons(uwPort);
    if (!m_oSocket.fv_bBind(uwPort, oAddress))
    {
        NET_fn_vPrintDebug("Udp bind error\n");
        m_iError = fn_iGetErrorInlined();
        return false;
    }
    NET_fn_vPrintDebug("Socket=%d\n", m_oSocket.fn_hGetSocketInlined());
    fn_vSetStateInlined(1);
    return true;
}

/* 0x00554970 */
bool clUDPSocket::fn_bOpenShared(unsigned short uwPort, const char *szAddress)
{
    unsigned long ulNonBlocking;
    int           iReuse;

    if (m_iState == 2)
        return false;
    m_oSocket.fv_bCreate(SOCK_DGRAM, 0, AF_INET);
    ulNonBlocking = 1;
    iReuse = 1;
    m_oSocket.fv_bSetOption(SOL_SOCKET, SO_REUSEADDR, (const char *)&iReuse, sizeof(iReuse));
    m_oSocket.fv_bControl(FIONBIO, &ulNonBlocking);
    memset(&m_stLocal, 0, sizeof(m_stLocal));
    m_stLocal.sin_family = AF_INET;
    m_stLocal.sin_addr.s_addr = inet_addr(szAddress);
    m_stLocal.sin_port = htons(uwPort);
    if (!m_oSocket.fv_bBindAddress((struct sockaddr *)&m_stLocal, sizeof(m_stLocal)))
    {
        NET_fn_vPrintDebug("Udp bind error\n");
        m_iError = m_oSocket.fv_iGetError();
        return false;
    }
    NET_fn_vPrintDebug("Socket=%d\n", m_oSocket.m_hSocket);
    m_iState = 1;
    return true;
}

/* 0x00554A60 */
bool clUDPSocket::fn_bConnect(const char *szAddress, unsigned short uwPort)
{
    unsigned long   ulNonBlocking;
    unsigned long   ulAddress;
    unsigned long   ulLocal;
    char            a16_cAddress[16];
    struct hostent *p_stHost;
    int             i;

    if (m_iState == 1)
        return false;
    m_oSocket.fv_bCreate(SOCK_DGRAM, 0, AF_INET);
    ulNonBlocking = 1;
    m_oSocket.fv_bControl(FIONBIO, &ulNonBlocking);
    ulAddress = inet_addr(szAddress);
    if (ulAddress == INADDR_NONE)
    {
        p_stHost = gethostbyname(szAddress);
        if (p_stHost)
        {
            for (i = 0; p_stHost->h_addr_list[i]; i++)
                ;
            ulAddress = ntohl(*(unsigned long *)p_stHost->h_addr_list[0]);
            sprintf(a16_cAddress, "%d.%d.%d.%d", ((unsigned char *)&ulAddress)[3], ((unsigned char *)&ulAddress)[2], ((unsigned char *)&ulAddress)[1], ((unsigned char *)&ulAddress)[0]);
            NET_fn_vPrintDebug("UDPConnect to %s\n", a16_cAddress);
            ulAddress = htonl(ulAddress);
        }
        else
            NET_fn_vPrintDebug("Could not resolve hostname!\n");
    }
    memset(&m_stRemote, 0, sizeof(m_stRemote));
    m_stRemote.sin_family = AF_INET;
    m_stRemote.sin_addr.s_addr = ulAddress;
    m_stRemote.sin_port = htons(uwPort);
    NET_fn_vInitLocalAddress();
    ulLocal = inet_addr(NET_g_szLocalAddress);
    if (ulLocal == INADDR_NONE)
        ulLocal = 0;
    memset(&m_stLocal, 0, sizeof(m_stLocal));
    m_stLocal.sin_family = AF_INET;
    m_stLocal.sin_addr.s_addr = ulLocal;
    m_stLocal.sin_port = htons(0);
    if (!m_oSocket.fv_bBindAddress((struct sockaddr *)&m_stLocal, sizeof(m_stLocal)))
    {
        NET_fn_vPrintDebug("Erreur bind udp\n");
        m_iError = m_oSocket.fv_iGetError();
        return false;
    }
    m_iState = 2;
    return true;
}

/* 0x00554D00 */
bool clUDPSocket::fn_bConnectBroadcast(const char *szAddress, unsigned short uwPort)
{
    unsigned long   ulNonBlocking;
    int             iBroadcast;
    unsigned long   ulAddress;
    unsigned long   ulLocal;
    unsigned long   ulMask;

    if (m_iState == 1)
        return false;
    m_oSocket.fv_bCreate(SOCK_DGRAM, 0, AF_INET);
    ulNonBlocking = 1;
    iBroadcast = 1;
    m_oSocket.fv_bSetOption(SOL_SOCKET, SO_BROADCAST, (const char *)&iBroadcast, sizeof(iBroadcast));
    m_oSocket.fv_bControl(FIONBIO, &ulNonBlocking);
    ulAddress = inet_addr(szAddress);
    if (ulAddress == INADDR_NONE)
        ulAddress = 0;
    memset(&m_stRemote, 0, sizeof(m_stRemote));
    m_stRemote.sin_family = AF_INET;
    m_stRemote.sin_addr.s_addr = ulAddress;
    m_stRemote.sin_port = htons(uwPort);
    /* the network that the broadcast belongs to. Retail: the first address of the computer's own name, or no value at all */
    ulLocal = 0;
    NET_fn_bGetNetwork(&ulLocal, &ulMask);
    memset(&m_stLocal, 0, sizeof(m_stLocal));
    m_stLocal.sin_family = AF_INET;
    m_stLocal.sin_addr.s_addr = ulLocal;
    m_stLocal.sin_port = htons(0);
    if (!m_oSocket.fv_bBindAddress((struct sockaddr *)&m_stLocal, sizeof(m_stLocal)))
    {
        NET_fn_vPrintDebug("Erreur bind udp\n");
        m_iError = m_oSocket.fv_iGetError();
        return false;
    }
    m_iState = 2;
    return true;
}

/* 0x00554F10 */
bool clUDPSocket::fn_bClose(void)
{
    m_oSocket.fv_bClose();
    return true;
}

/* 0x00554F20 */
bool clUDPSocket::fn_bSend(const char *p_cData, int iSize, unsigned long ulAddress, unsigned short uwPort)
{
    struct sockaddr_in stAddress;
    unsigned long      ulTo;
    char               a128_cAddress[128];

    NET_fn_vPrintDebug("SendUDPMessage to ");
    if (m_iState == 0)
        return false;
    if (ulAddress)
    {
        memset(&stAddress, 0, sizeof(stAddress));
        stAddress.sin_family = AF_INET;
        stAddress.sin_addr.s_addr = htonl(ulAddress);
        stAddress.sin_port = htons(uwPort);
    }
    else
        stAddress = m_stRemote;
    ulTo = ntohl(stAddress.sin_addr.s_addr);
    sprintf(a128_cAddress, "%d.%d.%d.%d", ((unsigned char *)&ulTo)[3], ((unsigned char *)&ulTo)[2], ((unsigned char *)&ulTo)[1], ((unsigned char *)&ulTo)[0]);
    NET_fn_vPrintDebug("%s %d\n", a128_cAddress, ntohs(stAddress.sin_port));
    return m_oSocket.fv_iSendToAddress(p_cData, iSize, (struct sockaddr *)&stAddress, sizeof(stAddress), 0) == iSize ? true : false;
}

/* 0x00555050 */
char *clUDPSocket::fn_p_cReceive(unsigned long *p_ulAddress, unsigned short *p_uwPort, int *p_iSize)
{
    int                iAddressSize;
    struct sockaddr_in stAddress;
    char               a1024_cData[1024];
    char              *p_cData;

    if (m_iState != 0)
    {
        iAddressSize = sizeof(stAddress);
        *p_iSize = m_oSocket.fv_iReceiveFromAddress(a1024_cData, sizeof(a1024_cData), (struct sockaddr *)&stAddress, &iAddressSize, 0);
        if (*p_iSize > 0)
        {
            p_cData = (char *)NET_fn_p_vMalloc(*p_iSize);
            memcpy(p_cData, a1024_cData, *p_iSize);
            *p_ulAddress = ntohl(stAddress.sin_addr.s_addr);
            *p_uwPort = ntohs(stAddress.sin_port);
            return p_cData;
        }
    }
    return NULL;
}
