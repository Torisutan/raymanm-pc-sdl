/* NET/Specif/LNX_Socket.cpp -- sockets on Linux */
#ifdef __linux__

#include <SDL3/SDL_timer.h>
#include "NET/netgamelan.hpp"
#include "NET/Specif/Socket.h"
#include <errno.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/ip_icmp.h>
#include <poll.h>
#include <signal.h>
#include <string.h>
#include "TMR/Specif/SDL_Timer.h"

bool NET_fn_bStartSockets(void)
{
    signal(SIGPIPE, SIG_IGN); /* a send to a closed connection is an error, not the end of the program */
    return true;
}

bool NET_fn_bStopSockets(void)
{
    return true;
}

int NET_fn_iCloseSocket(NET_tdhSocket hSocket)
{
    return close(hSocket);
}

int NET_fn_iControlSocket(NET_tdhSocket hSocket, long lCommand, unsigned long *p_ulValue)
{
    int iValue = (int)*p_ulValue;
    int iResult = ioctl(hSocket, lCommand, &iValue);

    *p_ulValue = iValue;
    return iResult;
}

int NET_fn_iGetSocketError(void)
{
    return errno;
}

bool NET_fn_bIsWaiting(int iError)
{
    return iError == EWOULDBLOCK || iError == EINPROGRESS;
}

bool NET_fn_bIsConnectionLost(int iError)
{
    return iError == ENETDOWN || iError == ENETRESET || iError == ECONNRESET || iError == ENOTCONN || iError == ESHUTDOWN
        || iError == EPIPE || iError == ETIMEDOUT;
}

/* the first network that is not the computer itself, as NET_fn_bGetNetwork of PC_Socket.cpp */
/* 0x005542A0 */
bool NET_fn_bGetNetwork(unsigned long *p_ulAddress, unsigned long *p_ulMask)
{
    struct ifaddrs *p_stFirst;
    struct ifaddrs *p_st;
    bool            bFound = false;

    if (getifaddrs(&p_stFirst) != 0)
        return false;
    for (p_st = p_stFirst; p_st != NULL && !bFound; p_st = p_st->ifa_next)
    {
        if (p_st->ifa_addr == NULL || p_st->ifa_addr->sa_family != AF_INET || p_st->ifa_netmask == NULL
            || !(p_st->ifa_flags & IFF_UP) || (p_st->ifa_flags & IFF_LOOPBACK))
            continue;
        *p_ulAddress = ((struct sockaddr_in *)p_st->ifa_addr)->sin_addr.s_addr;
        *p_ulMask = ((struct sockaddr_in *)p_st->ifa_netmask)->sin_addr.s_addr;
        bFound = true;
    }
    freeifaddrs(p_stFirst);
    return bFound;
}

int NET_fn_iPing(unsigned long ulAddress, unsigned long ulTimeout)
{
    struct sockaddr_in stAddress;
    struct icmphdr     stEcho;
    struct pollfd      stPoll;
    unsigned long      ulStart;
    int                iResult = -2;

    stPoll.fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_ICMP);
    if (stPoll.fd < 0)
        return -3;
    memset(&stAddress, 0, sizeof(stAddress));
    stAddress.sin_family = AF_INET;
    stAddress.sin_addr.s_addr = ulAddress;
    memset(&stEcho, 0, sizeof(stEcho)); /* the system fills in the number and the checksum */
    stEcho.type = ICMP_ECHO;
    stPoll.events = POLLIN;
    ulStart = SDL_GetTicks();
    if (sendto(stPoll.fd, &stEcho, sizeof(stEcho), 0, (struct sockaddr *)&stAddress, sizeof(stAddress)) == sizeof(stEcho)
        && poll(&stPoll, 1, ulTimeout) == 1 && recv(stPoll.fd, &stEcho, sizeof(stEcho), 0) == sizeof(stEcho)
        && stEcho.type == ICMP_ECHOREPLY)
        iResult = (int)(SDL_GetTicks() - ulStart);
    close(stPoll.fd);
    return iResult;
}

#endif
