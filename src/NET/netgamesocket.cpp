#include "NET/netgamesocket.hpp"
#include "NET/netgamesocket.h"

/* 0x00555340 */
clInternetSocket::clInternetSocket(void)
{
    m_hSocket = NET_C_hNoSocket;
    m_iError = 0;
}

/* 0x00555430 */
bool clInternetSocket::fv_bCreate(int iType, int iProtocol, int iFamily)
{
    bool bError = false;

    m_hSocket = socket(iFamily, iType, iProtocol);
    if (m_hSocket == NET_C_hNoSocket)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
        m_hSocket = NET_C_hNoSocket;
    }
    else
        m_iError = 0;
    return !bError;
}

/* 0x00555480 */
bool clInternetSocket::fn_bSetSocket(NET_tdhSocket hSocket)
{
    m_hSocket = hSocket;
    return true;
}

/* 0x005554E0 */
bool clInternetSocket::fv_bBindAddress(const struct sockaddr *p_stAddress, int iSize)
{
    if (bind(m_hSocket, p_stAddress, iSize) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        return false;
    }
    return true;
}

/* 0x00555520 */
bool clInternetSocket::fv_bBind(unsigned short uwPort, const tString &r_oAddress)
{
    struct sockaddr_in stAddress;

    if (!fn_bMakeAddress(r_oAddress.c_str(), uwPort, &stAddress) || bind(m_hSocket, (struct sockaddr *)&stAddress, sizeof(stAddress)) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        return false;
    }
    return true;
}

/* 0x00555580 */
bool clInternetSocket::fv_bListen(int iBacklog)
{
    if (listen(m_hSocket, iBacklog) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        return false;
    }
    return true;
}

/* 0x00555600 */
bool clInternetSocket::fv_bAccept(clInternetSocket *po_Socket, tString *po_Address, unsigned short *p_uwPort)
{
    bool               bError = false;
    int                iSize = sizeof(struct sockaddr_in);
    struct sockaddr_in stAddress;
    char               a128_cAddress[128];
    NET_tdhSocket      hSocket;

    hSocket = accept(m_hSocket, (struct sockaddr *)&stAddress, (socklen_t *)&iSize);
    if (hSocket != NET_C_hNoSocket)
    {
        po_Socket->fn_bSetSocket(hSocket);
        if (fn_bReadAddress(&stAddress, a128_cAddress, sizeof(a128_cAddress), p_uwPort))
            *po_Address = a128_cAddress;
        else
        {
            m_iError = NET_fn_iGetSocketError();
            bError = true;
        }
    }
    else
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return !bError;
}

/* 0x005557C0 */
bool clInternetSocket::fv_bConnect(const tString &r_oAddress, unsigned short uwPort)
{
    struct sockaddr_in stAddress;
    fd_set             stSet;
    struct timeval     stTime;
    int                iError = 0;
    int                iSize = sizeof(iError);
    bool               bError = false;

    m_iError = 0;
    if (fn_bMakeAddress(r_oAddress.c_str(), uwPort, &stAddress))
    {
        if (connect(m_hSocket, (struct sockaddr *)&stAddress, sizeof(stAddress)) == NET_C_iSocketError)
        {
            m_iError = NET_fn_iGetSocketError();
            bError = true;
            if (NET_fn_bIsWaiting(m_iError))
            {
                FD_ZERO(&stSet);
                FD_SET(m_hSocket, &stSet);
                stTime.tv_sec = 5;
                stTime.tv_usec = 0;
                /* a refused connection is writable too, except on Windows */
                if (select(FD_SETSIZE, NULL, &stSet, NULL, &stTime) == 1 && FD_ISSET(m_hSocket, &stSet)
                    && fv_bGetOption(SOL_SOCKET, SO_ERROR, (char *)&iError, &iSize) && iError == 0)
                {
                    bError = false;
                    m_iError = 0;
                }
            }
            if (bError && m_iError == 0)
                m_iError = 1;
        }
    }
    else
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return !bError;
}

/* 0x005558C0 */
int clInternetSocket::fv_iSend(const char *p_cData, int iSize, int iFlags)
{
    int iSent;
    int iError;

    iSent = send(m_hSocket, p_cData, iSize, iFlags);
    if (iSent == NET_C_iSocketError)
    {
        iError = NET_fn_iGetSocketError();
        if (!NET_fn_bIsWaiting(iError))
            m_iError = iError;
    }
    return iSent;
}

/* 0x005559D0 */
int clInternetSocket::fv_iSendToAddress(const char *p_cData, int iSize, const struct sockaddr *p_stAddress, int iAddressSize, int iFlags)
{
    int iSent;

    iSent = sendto(m_hSocket, p_cData, iSize, iFlags, p_stAddress, iAddressSize);
    if (iSent == NET_C_iSocketError)
        m_iError = NET_fn_iGetSocketError();
    return iSent;
}

/* 0x00555B20 */
int clInternetSocket::fv_iReceive(char *p_cData, int iSize, int iFlags)
{
    int iRead;
    int iError;

    iRead = recv(m_hSocket, p_cData, iSize, iFlags);
    if (iRead != NET_C_iSocketError)
    {
        if (iRead == 0)
        {
            iRead = -2;
            m_iError = -2;
        }
    }
    else
    {
        iError = NET_fn_iGetSocketError();
        if (NET_fn_bIsWaiting(iError))
            iRead = 0;
        else if (NET_fn_bIsConnectionLost(iError))
        {
            m_iError = iError;
            iRead = -2;
        }
    }
    return iRead;
}

/* 0x00555C90 */
int clInternetSocket::fv_iReceiveFromAddress(char *p_cData, int iSize, struct sockaddr *p_stAddress, int *p_iAddressSize, int iFlags)
{
    int iRead;

    iRead = recvfrom(m_hSocket, p_cData, iSize, iFlags, p_stAddress, (socklen_t *)p_iAddressSize);
    if (iRead == NET_C_iSocketError)
        m_iError = NET_fn_iGetSocketError();
    return iRead;
}

/* 0x00555FF0 */
bool clInternetSocket::fv_bGetPeer(tString &r_oAddress, unsigned short *p_uwPort)
{
    bool               bError = false;
    int                iSize = sizeof(struct sockaddr_in);
    struct sockaddr_in stAddress;
    char               a128_cAddress[128];

    if (getpeername(m_hSocket, (struct sockaddr *)&stAddress, (socklen_t *)&iSize) == NET_C_iSocketError || !fn_bReadAddress(&stAddress, a128_cAddress, sizeof(a128_cAddress), p_uwPort))
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    else
        r_oAddress = a128_cAddress;
    return !bError;
}

/* 0x00556140 */
bool clInternetSocket::fv_bGetLocal(tString &r_oAddress, unsigned short *p_uwPort)
{
    bool               bError = false;
    int                iSize = sizeof(struct sockaddr_in);
    struct sockaddr_in stAddress;
    char               a128_cAddress[128];

    if (getsockname(m_hSocket, (struct sockaddr *)&stAddress, (socklen_t *)&iSize) == NET_C_iSocketError || !fn_bReadAddress(&stAddress, a128_cAddress, sizeof(a128_cAddress), p_uwPort))
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    else
        r_oAddress = a128_cAddress;
    return !bError;
}

/* 0x00556290 */
bool clInternetSocket::fv_bGetOption(int iLevel, int iName, char *p_cValue, int *p_iSize)
{
    if (getsockopt(m_hSocket, iLevel, iName, p_cValue, (socklen_t *)p_iSize) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        return false;
    }
    return true;
}

/* 0x005562D0 */
bool clInternetSocket::fv_bSetOption(int iLevel, int iName, const char *p_cValue, int iSize)
{
    if (setsockopt(m_hSocket, iLevel, iName, p_cValue, iSize) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        return false;
    }
    return true;
}

/* 0x00556320 */
bool clInternetSocket::fv_bControl(int lCommand, unsigned int *p_ulValue)
{
    if (NET_fn_iControlSocket(m_hSocket, lCommand, p_ulValue) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        return false;
    }
    return true;
}

/* 0x00556360 */
bool clInternetSocket::fv_bClose(void)
{
    bool bError = false;

    if (m_hSocket == NET_C_hNoSocket)
        return true;
    if (NET_fn_iCloseSocket(m_hSocket) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    m_hSocket = NET_C_hNoSocket;
    return !bError;
}

/* 0x00556590 */
bool clInternetSocket::fn_bWait(unsigned int uiSeconds, int iWhat)
{
    bool           bError = false;
    struct timeval stTime;
    fd_set         stSet;
    int            iNb;

    if (m_hSocket == NET_C_hNoSocket)
    {
        m_iError = 1;
        return false;
    }
    stTime.tv_sec = uiSeconds / 1000;   /* they are milliseconds */
    stTime.tv_usec = uiSeconds % 1000 * 1000;
    FD_ZERO(&stSet);
    FD_SET(m_hSocket, &stSet);
    if (iWhat == 1)
        iNb = select(m_hSocket + 1, &stSet, NULL, NULL, &stTime);
    else
        iNb = select(m_hSocket + 1, NULL, &stSet, NULL, &stTime);
    if (iNb == 0)
    {
        bError = true;
        m_iError = 1001;
    }
    else if (iNb < 0)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return !bError;
}

/* 0x00556630 */
bool clInternetSocket::fn_bMakeAddress(const char *szAddress, unsigned short uwPort, struct sockaddr_in *p_stAddress)
{
    bool            bError = false;
    unsigned int    ulAddress;
    struct hostent *p_stHost;

    memset(p_stAddress, 0, sizeof(*p_stAddress));
    p_stAddress->sin_family = AF_INET;
    p_stAddress->sin_port = htons(uwPort);
    if (!szAddress)
        p_stAddress->sin_addr.s_addr = htonl(INADDR_ANY);
    else
    {
        ulAddress = inet_addr(szAddress);
        if (ulAddress != INADDR_NONE)
            p_stAddress->sin_addr.s_addr = ulAddress;
        else
        {
            p_stHost = gethostbyname(szAddress);
            if (p_stHost)
                p_stAddress->sin_addr.s_addr = ((struct in_addr *)p_stHost->h_addr_list[0])->s_addr;
            else
                bError = true;
        }
    }
    return !bError;
}

/* 0x005566D0 */
bool clInternetSocket::fn_bReadAddress(const struct sockaddr_in *p_stAddress, char *szAddress, unsigned int uiSize, unsigned short *p_uwPort)
{
    bool  bError = false;
    char *szName;

    szName = inet_ntoa(p_stAddress->sin_addr);
    if (szName && strlen(szName) < uiSize)
    {
        strcpy(szAddress, szName);
        *p_uwPort = ntohs(p_stAddress->sin_port);
    }
    else
        bError = true;
    return !bError;
}

/* 0x00576520 */
extern "C" void NET_fn_vPrintDebug(const char *szFormat, ...)
{
}
