/* NET/Specif/LNX_Socket.cpp -- sockets on Linux and macOS */
#ifndef _WIN32

#include <SDL3/SDL_atomic.h>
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

int NET_fn_iControlSocket(NET_tdhSocket hSocket, int lCommand, unsigned int *p_ulValue)
{
    int iValue = (int)*p_ulValue;
    int iResult = ioctl(hSocket, (unsigned int)lCommand, &iValue); /* the highest bit is set on macOS: no sign in 64 bits */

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

int NET_fn_iGetNetworks(tdstNetwork *a_stNetworks, int iMax)
{
    struct ifaddrs *p_stFirst;
    struct ifaddrs *p_st;
    int             iNb = 0;

    if (getifaddrs(&p_stFirst) != 0)
        return 0;
    for (p_st = p_stFirst; p_st != NULL && iNb < iMax; p_st = p_st->ifa_next)
    {
        if (p_st->ifa_addr == NULL || p_st->ifa_addr->sa_family != AF_INET || p_st->ifa_netmask == NULL
            || !(p_st->ifa_flags & IFF_UP) || (p_st->ifa_flags & IFF_LOOPBACK))
            continue;
        a_stNetworks[iNb].m_ulAddress = ((struct sockaddr_in *)p_st->ifa_addr)->sin_addr.s_addr;
        a_stNetworks[iNb++].m_ulMask = ((struct sockaddr_in *)p_st->ifa_netmask)->sin_addr.s_addr;
    }
    freeifaddrs(p_stFirst);
    return iNb;
}

#ifdef __APPLE__
/* every program that waits gets every answer here: ours is known by its sender and by the number of the question */
static bool fn_bIsAnswer(const unsigned char *p_ucPacket, int iSize, unsigned int ulAddress, unsigned short uwNumber)
{
    int         iHead = (p_ucPacket[0] & 15) * 4;
    struct icmp stEcho;

    if (iSize < 20 || iSize < iHead + ICMP_MINLEN || memcmp(p_ucPacket + 12, &ulAddress, 4) != 0)
        return false;
    memcpy(&stEcho, p_ucPacket + iHead, ICMP_MINLEN);
    return stEcho.icmp_type == ICMP_ECHOREPLY && stEcho.icmp_id == (unsigned short)getpid() && stEcho.icmp_seq == uwNumber;
}
#endif

int NET_fn_iPing(unsigned int ulAddress, unsigned int ulTimeout)
{
    struct sockaddr_in stAddress;
    struct pollfd      stPoll;
    unsigned int       ulStart;
    int                iResult = -2;
#ifdef __APPLE__
    unsigned char      a_ucAnswer[60 + ICMP_MINLEN]; /* the head of IP, up to 60 bytes, comes with it */
    struct icmp        stEcho;
    const int          iSize = ICMP_MINLEN;
    static SDL_AtomicInt s_stNumber;
    unsigned int       ulSum;
    int                iRead, iLeft;
#else
    struct icmphdr     stEcho;
    const int          iSize = sizeof(stEcho);
#endif

    stPoll.fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_ICMP);
    if (stPoll.fd < 0)
        return -3;
    memset(&stAddress, 0, sizeof(stAddress));
    stAddress.sin_family = AF_INET;
    stAddress.sin_addr.s_addr = ulAddress;
    memset(&stEcho, 0, sizeof(stEcho));
#ifdef __APPLE__
    stEcho.icmp_type = ICMP_ECHO;
    stEcho.icmp_id = (unsigned short)getpid();
    stEcho.icmp_seq = (unsigned short)SDL_AddAtomicInt(&s_stNumber, 1);
    ulSum = htons(ICMP_ECHO << 8) + stEcho.icmp_id + stEcho.icmp_seq;
    ulSum = (ulSum & 0xFFFF) + (ulSum >> 16);
    stEcho.icmp_cksum = (unsigned short)~(ulSum + (ulSum >> 16));
#else
    stEcho.type = ICMP_ECHO; /* the system fills in the number and the checksum */
#endif
    stPoll.events = POLLIN;
    ulStart = SDL_GetTicks();
    if (sendto(stPoll.fd, &stEcho, iSize, 0, (struct sockaddr *)&stAddress, sizeof(stAddress)) == iSize)
    {
#ifdef __APPLE__
        while (iResult < 0 && (iLeft = (int)(ulStart + ulTimeout - (unsigned int)SDL_GetTicks())) > 0 && poll(&stPoll, 1, iLeft) == 1)
        {
            iRead = (int)recv(stPoll.fd, a_ucAnswer, sizeof(a_ucAnswer), 0);
            if (fn_bIsAnswer(a_ucAnswer, iRead, ulAddress, stEcho.icmp_seq))
                iResult = (int)((unsigned int)SDL_GetTicks() - ulStart);
        }
#else
        if (poll(&stPoll, 1, ulTimeout) == 1 && recv(stPoll.fd, &stEcho, iSize, 0) == iSize && stEcho.type == ICMP_ECHOREPLY)
            iResult = (int)(SDL_GetTicks() - ulStart);
#endif
    }
    close(stPoll.fd);
    return iResult;
}

#endif
