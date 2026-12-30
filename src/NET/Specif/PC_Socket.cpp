/* NET/Specif/PC_Socket.cpp -- sockets on Windows */
#ifdef _WIN32

#include "NET/netgamelan.hpp"
#include "NET/Specif/Socket.h"
#include <iphlpapi.h>
#include <icmpapi.h>
#include <string.h>

bool NET_fn_bStartSockets(void)
{
    WSADATA stData;

    return WSAStartup(2, &stData) == 0;
}

bool NET_fn_bStopSockets(void)
{
    return WSACleanup() == 0;
}

int NET_fn_iCloseSocket(NET_tdhSocket hSocket)
{
    return closesocket(hSocket);
}

int NET_fn_iControlSocket(NET_tdhSocket hSocket, long lCommand, unsigned long *p_ulValue)
{
    return ioctlsocket(hSocket, lCommand, p_ulValue);
}

int NET_fn_iGetSocketError(void)
{
    return WSAGetLastError();
}

bool NET_fn_bIsWaiting(int iError)
{
    return iError == WSAEWOULDBLOCK;
}

bool NET_fn_bIsConnectionLost(int iError)
{
    return iError == WSAEINPROGRESS || iError == WSAENETDOWN || iError == WSAENETRESET || iError == WSAECONNRESET
        || iError == WSAENOTCONN || iError == WSAESHUTDOWN || iError == WSAETIMEDOUT || iError == WSANOTINITIALISED;
}

/* 0x005542A0 */
bool NET_fn_bGetNetwork(unsigned long *p_ulAddress, unsigned long *p_ulMask)
{
    SOCKET          hSocket;
    INTERFACE_INFO *a_stInterfaces;
    int             iNb;
    int             iResult;
    int             iError;
    unsigned long   ulSize;
    bool            bFound;

    hSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (hSocket == INVALID_SOCKET)
        return false;
    iNb = 2;
    a_stInterfaces = NULL;
    do
    {
        if (a_stInterfaces != NULL)
            delete [] a_stInterfaces;
        iNb *= 2;
        a_stInterfaces = new INTERFACE_INFO[iNb];
        iResult = WSAIoctl(hSocket, SIO_GET_INTERFACE_LIST, NULL, 0, a_stInterfaces, iNb * sizeof(INTERFACE_INFO), &ulSize, NULL, NULL);
        iError = WSAGetLastError();
    } while (iError == WSAENOBUFS);
    if (iError == 0 && iResult == 0)
    {
        *p_ulAddress = a_stInterfaces[0].iiAddress.AddressIn.sin_addr.s_addr;
        if (*p_ulAddress == 0x0100007F)
        {
            *p_ulAddress = a_stInterfaces[1].iiAddress.AddressIn.sin_addr.s_addr;
            *p_ulMask = a_stInterfaces[1].iiNetmask.AddressIn.sin_addr.s_addr;
        }
        else
            *p_ulMask = a_stInterfaces[0].iiNetmask.AddressIn.sin_addr.s_addr;
        bFound = true;
    }
    else
        bFound = false;
    if (a_stInterfaces != NULL)
        delete [] a_stInterfaces;
    closesocket(hSocket);
    return bFound;
}

int NET_fn_iPing(unsigned long ulAddress, unsigned long ulTimeout)
{
    IP_OPTION_INFORMATION stOptions;
    ICMP_ECHO_REPLY       a_stReply[180 / sizeof(ICMP_ECHO_REPLY) + 1];
    char                  a20_cData[20];
    HANDLE                hIcmp = IcmpCreateFile();
    int                   iSum = 0;
    int                   iNb;

    if (hIcmp == INVALID_HANDLE_VALUE)
        return -3;
    stOptions.Ttl = 32;
    stOptions.Tos = 8;
    stOptions.Flags = 2;
    stOptions.OptionsSize = 0;
    stOptions.OptionsData = NULL;
    memset(a20_cData, 0, sizeof(a20_cData));
    iNb = IcmpSendEcho(hIcmp, ulAddress, a20_cData, sizeof(a20_cData), &stOptions, a_stReply, sizeof(a_stReply), ulTimeout);
    for (int iReply = 0; iReply < iNb; iReply++)
        iSum += a_stReply[iReply].RoundTripTime;
    IcmpCloseHandle(hIcmp);
    return iNb != 0 ? iSum / iNb : -2;
}

#endif
