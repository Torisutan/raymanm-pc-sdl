#include "NET/netgamesocket.hpp"
#include "NET/netgamesocket.h"
#include "NET/netsession.h"

clPointerList<tdSocketClosed *> *g_poSocketsClosed = NULL;

/* 0x00555340 */
clInternetSocket::clInternetSocket(void)
{
    m_hSocket = NET_C_hNoSocket;
    m_iError = 0;
}

/* 0x00555370 */
bool clInternetSocket::FUN_00555370(void)
{
    bool bWaiting = false;
    char a32_cData[32];
    int  iTime;
    int  iRead;

    if (!g_poSocketsClosed)
        return false;
    iTime = time(NULL);
    clPointerList<tdSocketClosed *>::iterator oIt = g_poSocketsClosed->begin();
    while (oIt != g_poSocketsClosed->end())
    {
        bWaiting = true;
        iRead = recv((*oIt)->m_hSocket, a32_cData, sizeof(a32_cData), 0);
        if (iTime > (*oIt)->m_iTime)
            iRead = 0;
        switch (iRead)
        {
        case 0:
            NET_fn_iCloseSocket((*oIt)->m_hSocket);
            oIt = g_poSocketsClosed->erase(oIt);
            break;
        default:
            ++oIt;
        }
    }
    if (g_poSocketsClosed->empty())
    {
        delete g_poSocketsClosed;
        g_poSocketsClosed = NULL;
    }
    return bWaiting;
}

/* 0x00555430 */
bool clInternetSocket::FUN_00555430(int iType, int iProtocol, int iFamily)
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
    return bError ? false : true;
}

/* 0x00555480 */
bool clInternetSocket::FUN_00555480(NET_tdhSocket hSocket)
{
    m_hSocket = hSocket;
    return true;
}

/* 0x00555490 */
bool clInternetSocket::FUN_00555490(unsigned short uwPort, const char *szAddress)
{
    struct sockaddr_in stAddress;
    bool               bError = false;

    if (!FUN_00556630(szAddress, uwPort, &stAddress) || bind(m_hSocket, (struct sockaddr *)&stAddress, sizeof(stAddress)) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x005554E0 */
bool clInternetSocket::FUN_005554E0(const struct sockaddr *p_stAddress, int iSize)
{
    bool bError = false;

    if (bind(m_hSocket, p_stAddress, iSize) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x00555520 */
bool clInternetSocket::FUN_00555520(unsigned short uwPort, const tString &r_oAddress)
{
    struct sockaddr_in stAddress;
    bool               bError = false;

    if (!FUN_00556630(r_oAddress.c_str(), uwPort, &stAddress) || bind(m_hSocket, (struct sockaddr *)&stAddress, sizeof(stAddress)) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x00555580 */
bool clInternetSocket::FUN_00555580(int iBacklog)
{
    bool bError = false;

    if (listen(m_hSocket, iBacklog) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x005555B0 */
bool clInternetSocket::FUN_005555B0(clInternetSocket *po_Socket, struct sockaddr *p_stAddress, int *p_iSize)
{
    NET_tdhSocket hSocket;
    bool   bError = false;

    hSocket = accept(m_hSocket, p_stAddress, (socklen_t *)p_iSize);
    if (hSocket != NET_C_hNoSocket)
        po_Socket->FUN_00555480(hSocket);
    else
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x00555600 */
bool clInternetSocket::FUN_00555600(clInternetSocket *po_Socket, tString *po_Address, unsigned short *p_uwPort)
{
    bool               bError = false;
    int                iSize = sizeof(struct sockaddr_in);
    struct sockaddr_in stAddress;
    char               a128_cAddress[128];
    NET_tdhSocket      hSocket;

    hSocket = accept(m_hSocket, (struct sockaddr *)&stAddress, (socklen_t *)&iSize);
    if (hSocket != NET_C_hNoSocket)
    {
        po_Socket->FUN_00555480(hSocket);
        if (FUN_005566D0(&stAddress, a128_cAddress, sizeof(a128_cAddress), p_uwPort))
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
    return bError ? false : true;
}

/* 0x00555720 */
bool clInternetSocket::FUN_00555720(const char *szAddress, unsigned short uwPort)
{
    struct sockaddr_in stAddress;
    bool               bError = false;

    m_iError = 0;
    if (!FUN_00556630(szAddress, uwPort, &stAddress) || connect(m_hSocket, (struct sockaddr *)&stAddress, sizeof(stAddress)) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x00555780 */
bool clInternetSocket::FUN_00555780(const struct sockaddr *p_stAddress, int iSize)
{
    bool bError = false;

    m_iError = 0;
    if (connect(m_hSocket, p_stAddress, iSize) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x005557C0 */
bool clInternetSocket::FUN_005557C0(const tString &r_oAddress, unsigned short uwPort)
{
    struct sockaddr_in stAddress;
    fd_set             stSet;
    struct timeval     stTime;
    int                iError = 0;
    int                iSize = sizeof(iError);
    bool               bError = false;

    m_iError = 0;
    if (FUN_00556630(r_oAddress.c_str(), uwPort, &stAddress))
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
                    && FUN_00556290(SOL_SOCKET, SO_ERROR, (char *)&iError, &iSize) && iError == 0)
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
    return bError ? false : true;
}

/* 0x005558C0 */
int clInternetSocket::FUN_005558C0(const char *p_cData, int iSize, int iFlags)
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

/* 0x00555900 */
int clInternetSocket::FUN_00555900(const tBytes &r_oData, int iFlags)
{
    char *p_cData;
    int   iSent;
    int   iError;

    p_cData = (char *)NET_fn_p_vMalloc(r_oData.size());
    std::copy(r_oData.begin(), r_oData.end(), p_cData);
    iSent = send(m_hSocket, p_cData, r_oData.size(), iFlags);
    if (iSent == NET_C_iSocketError)
    {
        iError = NET_fn_iGetSocketError();
        if (!NET_fn_bIsWaiting(iError))
            m_iError = iError;
    }
    NET_fn_vFree(p_cData);
    return iSent;
}

/* 0x00555970 */
int clInternetSocket::FUN_00555970(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort, int iFlags)
{
    struct sockaddr_in stAddress;
    int                iSent = 0;

    if (FUN_00556630(szAddress, uwPort, &stAddress))
    {
        iSent = sendto(m_hSocket, p_cData, iSize, iFlags, (struct sockaddr *)&stAddress, sizeof(stAddress));
        if (iSent == NET_C_iSocketError)
            m_iError = NET_fn_iGetSocketError();
        else
            m_iError = NET_fn_iGetSocketError();
    }
    return iSent;
}

/* 0x005559D0 */
int clInternetSocket::FUN_005559D0(const char *p_cData, int iSize, const struct sockaddr *p_stAddress, int iAddressSize, int iFlags)
{
    int iSent;

    iSent = sendto(m_hSocket, p_cData, iSize, iFlags, p_stAddress, iAddressSize);
    if (iSent == NET_C_iSocketError)
        m_iError = NET_fn_iGetSocketError();
    return iSent;
}

/* 0x00555A10 */
int clInternetSocket::FUN_00555A10(const tBytes &r_oData, const tString &r_oAddress, unsigned short uwPort, int iFlags)
{
    struct sockaddr_in stAddress;
    char              *p_cData;
    int                iSent;

    if (FUN_00556630(r_oAddress.c_str(), uwPort, &stAddress))
    {
        p_cData = (char *)NET_fn_p_vMalloc(r_oData.size());
        std::copy(r_oData.begin(), r_oData.end(), p_cData);
        iSent = sendto(m_hSocket, p_cData, r_oData.size(), iFlags, (struct sockaddr *)&stAddress, sizeof(stAddress));
        if (iSent == NET_C_iSocketError)
            m_iError = NET_fn_iGetSocketError();
        NET_fn_vFree(p_cData);
        return iSent;
    }
    m_iError = NET_fn_iGetSocketError();
    return NET_C_iSocketError;
}

/* 0x00555AB0 */
int clInternetSocket::FUN_00555AB0(const tBytes &r_oData, const struct sockaddr *p_stAddress, int iAddressSize, int iFlags)
{
    char *p_cData;
    int   iSent;

    p_cData = (char *)NET_fn_p_vMalloc(r_oData.size());
    std::copy(r_oData.begin(), r_oData.end(), p_cData);
    iSent = sendto(m_hSocket, p_cData, r_oData.size(), iFlags, p_stAddress, iAddressSize);
    if (iSent == NET_C_iSocketError)
        m_iError = NET_fn_iGetSocketError();
    NET_fn_vFree(p_cData);
    return iSent;
}

/* 0x00555B20 */
int clInternetSocket::FUN_00555B20(char *p_cData, int iSize, int iFlags)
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

/* 0x00555BF0 */
int clInternetSocket::FUN_00555BF0(tBytes &r_oData, int iFlags)
{
    char a1000_cData[1000];
    int  iRead;

    iRead = recv(m_hSocket, a1000_cData, sizeof(a1000_cData), iFlags);
    if (iRead != NET_C_iSocketError)
    {
        r_oData.clear();
        r_oData.insert(r_oData.begin(), a1000_cData, a1000_cData + iRead);
    }
    else
        m_iError = NET_fn_iGetSocketError();
    return iRead;
}

/* 0x00555C90 */
int clInternetSocket::FUN_00555C90(char *p_cData, int iSize, struct sockaddr *p_stAddress, int *p_iAddressSize, int iFlags)
{
    int iRead;

    iRead = recvfrom(m_hSocket, p_cData, iSize, iFlags, p_stAddress, (socklen_t *)p_iAddressSize);
    if (iRead == NET_C_iSocketError)
        m_iError = NET_fn_iGetSocketError();
    return iRead;
}

/* 0x00555CD0 */
int clInternetSocket::FUN_00555CD0(char *p_cData, int iSize, tString &r_oAddress, unsigned short *p_uwPort, int iFlags)
{
    int                iAddressSize = sizeof(struct sockaddr_in);
    struct sockaddr_in stAddress;
    char               a128_cAddress[128];
    int                iRead;

    iRead = recvfrom(m_hSocket, p_cData, iSize, iFlags, (struct sockaddr *)&stAddress, (socklen_t *)&iAddressSize);
    if (iRead != NET_C_iSocketError)
    {
        if (FUN_005566D0(&stAddress, a128_cAddress, sizeof(a128_cAddress), p_uwPort))
            r_oAddress = a128_cAddress;
    }
    else
        m_iError = NET_fn_iGetSocketError();
    return iRead;
}

/* 0x00555DF0 */
int clInternetSocket::FUN_00555DF0(tBytes &r_oData, struct sockaddr *p_stAddress, int *p_iAddressSize, int iFlags)
{
    char a1000_cData[1000];
    int  iRead;

    iRead = recvfrom(m_hSocket, a1000_cData, sizeof(a1000_cData), iFlags, p_stAddress, (socklen_t *)p_iAddressSize);
    if (iRead != NET_C_iSocketError)
    {
        r_oData.clear();
        r_oData.insert(r_oData.begin(), a1000_cData, a1000_cData + iRead);
    }
    else
        m_iError = NET_fn_iGetSocketError();
    return iRead;
}

/* 0x00555E90 */
int clInternetSocket::FUN_00555E90(tBytes &r_oData, tString &r_oAddress, unsigned short *p_uwPort, int iFlags)
{
    int                iAddressSize = sizeof(struct sockaddr_in);
    struct sockaddr_in stAddress;
    char               a128_cAddress[128];
    char               a1000_cData[1000];
    int                iRead;

    iRead = recvfrom(m_hSocket, a1000_cData, sizeof(a1000_cData), iFlags, (struct sockaddr *)&stAddress, (socklen_t *)&iAddressSize);
    if (iRead != NET_C_iSocketError)
    {
        r_oData.clear();
        r_oData.insert(r_oData.begin(), a1000_cData, a1000_cData + iRead);
        if (FUN_005566D0(&stAddress, a128_cAddress, sizeof(a128_cAddress), p_uwPort))
            r_oAddress = a128_cAddress;
    }
    else
        m_iError = NET_fn_iGetSocketError();
    return iRead;
}

/* 0x00555FF0 */
bool clInternetSocket::FUN_00555FF0(tString &r_oAddress, unsigned short *p_uwPort)
{
    bool               bError = false;
    int                iSize = sizeof(struct sockaddr_in);
    struct sockaddr_in stAddress;
    char               a128_cAddress[128];

    if (getpeername(m_hSocket, (struct sockaddr *)&stAddress, (socklen_t *)&iSize) == NET_C_iSocketError || !FUN_005566D0(&stAddress, a128_cAddress, sizeof(a128_cAddress), p_uwPort))
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    else
        r_oAddress = a128_cAddress;
    return bError ? false : true;
}

/* 0x00556100 */
bool clInternetSocket::FUN_00556100(struct sockaddr *p_stAddress, int *p_iSize)
{
    bool bError = false;

    if (getpeername(m_hSocket, p_stAddress, (socklen_t *)p_iSize) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x00556140 */
bool clInternetSocket::FUN_00556140(tString &r_oAddress, unsigned short *p_uwPort)
{
    bool               bError = false;
    int                iSize = sizeof(struct sockaddr_in);
    struct sockaddr_in stAddress;
    char               a128_cAddress[128];

    if (getsockname(m_hSocket, (struct sockaddr *)&stAddress, (socklen_t *)&iSize) == NET_C_iSocketError || !FUN_005566D0(&stAddress, a128_cAddress, sizeof(a128_cAddress), p_uwPort))
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    else
        r_oAddress = a128_cAddress;
    return bError ? false : true;
}

/* 0x00556250 */
bool clInternetSocket::FUN_00556250(struct sockaddr *p_stAddress, int *p_iSize)
{
    bool bError = false;

    if (getsockname(m_hSocket, p_stAddress, (socklen_t *)p_iSize) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x00556290 */
bool clInternetSocket::FUN_00556290(int iLevel, int iName, char *p_cValue, int *p_iSize)
{
    bool bError = false;

    if (getsockopt(m_hSocket, iLevel, iName, p_cValue, (socklen_t *)p_iSize) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x005562D0 */
bool clInternetSocket::FUN_005562D0(int iLevel, int iName, const char *p_cValue, int iSize)
{
    bool bError = false;

    if (setsockopt(m_hSocket, iLevel, iName, p_cValue, iSize) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x00556310 */
int clInternetSocket::FUN_00556310(int iUnknown0, int iUnknown1)
{
    return -1;
}

/* 0x00556320 */
bool clInternetSocket::FUN_00556320(long lCommand, unsigned long *p_ulValue)
{
    bool bError = false;

    if (NET_fn_iControlSocket(m_hSocket, lCommand, p_ulValue) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x00556360 */
bool clInternetSocket::FUN_00556360(void)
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
    return bError ? false : true;
}

/* 0x005563A0 */
bool clInternetSocket::FUN_005563A0(void)
{
    ExtAlloc::vector<char> oData;

    if (FUN_00556560(NET_C_iBothWays))
    {
        tdSocketClosed *p_stClosed = (tdSocketClosed *)NET_fn_p_vMalloc(sizeof(tdSocketClosed));

        p_stClosed->m_hSocket = m_hSocket;
        p_stClosed->m_iTime = time(NULL) + 30;
        if (!g_poSocketsClosed)
            g_poSocketsClosed = new clPointerList<tdSocketClosed *>;
        g_poSocketsClosed->push_back(p_stClosed);
        return true;
    }
    else
    {
        struct linger stLinger;

        stLinger.l_onoff = 1;
        stLinger.l_linger = 0;
        FUN_005562D0(SOL_SOCKET, SO_LINGER, (const char *)&stLinger, sizeof(stLinger));
        FUN_00556360();
        return false;
    }
}

/* 0x00556560 */
bool clInternetSocket::FUN_00556560(int iHow)
{
    bool bError = false;

    if (shutdown(m_hSocket, iHow) == NET_C_iSocketError)
    {
        m_iError = NET_fn_iGetSocketError();
        bError = true;
    }
    return bError ? false : true;
}

/* 0x00556590 */
bool clInternetSocket::FUN_00556590(unsigned int uiSeconds, int iWhat)
{
    bool           bError = false;
    struct timeval stTime;
    fd_set         stSet;
    int            iNb;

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
    return bError ? false : true;
}

/* 0x00556630 */
bool clInternetSocket::FUN_00556630(const char *szAddress, unsigned short uwPort, struct sockaddr_in *p_stAddress)
{
    bool            bError = false;
    unsigned long   ulAddress;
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
            gethostbyname(szAddress);
            p_stHost = gethostbyname(szAddress);
            if (p_stHost)
                p_stAddress->sin_addr.s_addr = *(unsigned long *)p_stHost->h_addr_list[0];
            else
                bError = true;
        }
    }
    return bError ? false : true;
}

/* 0x005566D0 */
bool clInternetSocket::FUN_005566D0(const struct sockaddr_in *p_stAddress, char *szAddress, unsigned int uiSize, unsigned short *p_uwPort)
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
    return bError ? false : true;
}

extern "C" void FUN_00576520(const char *szFormat, ...)
{
}
