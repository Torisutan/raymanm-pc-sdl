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

int NET_fn_iControlSocket(NET_tdhSocket hSocket, int lCommand, unsigned int *p_ulValue)
{
    u_long ulValue = *p_ulValue;
    int    iResult = ioctlsocket(hSocket, lCommand, &ulValue);

    *p_ulValue = ulValue;
    return iResult;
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

int NET_fn_iGetNetworks(tdstNetwork *a_stNetworks, int iMax)
{
    INTERFACE_INFO a_stInterfaces[64];
    DWORD          ulSize = 0;
    int            iNb = 0;
    SOCKET         hSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (hSocket == INVALID_SOCKET)
        return 0;
    if (WSAIoctl(hSocket, SIO_GET_INTERFACE_LIST, NULL, 0, a_stInterfaces, sizeof(a_stInterfaces), &ulSize, NULL, NULL) != 0)
        ulSize = 0;
    closesocket(hSocket);
    for (unsigned int i = 0; i < ulSize / sizeof(INTERFACE_INFO) && iNb < iMax; i++)
    {
        if (!(a_stInterfaces[i].iiFlags & IFF_UP) || (a_stInterfaces[i].iiFlags & IFF_LOOPBACK) || a_stInterfaces[i].iiAddress.AddressIn.sin_addr.s_addr == 0)
            continue;
        a_stNetworks[iNb].m_ulAddress = a_stInterfaces[i].iiAddress.AddressIn.sin_addr.s_addr;
        a_stNetworks[iNb++].m_ulMask = a_stInterfaces[i].iiNetmask.AddressIn.sin_addr.s_addr;
    }
    return iNb;
}

int NET_fn_iPing(unsigned int ulAddress, unsigned int ulTimeout)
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
