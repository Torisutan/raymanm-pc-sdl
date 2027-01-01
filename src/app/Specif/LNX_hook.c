/* app/Specif/LNX_hook.c -- test only: the harness (app/regress.c) at the C library's functions of the game, for Linux and macOS. The
 * game's code stays as it is: on Linux the linker sends its calls of these functions here (--wrap in CMakeLists.txt), on macOS a function
 * of the program comes before one of the system with the same name. Windows: tools/ref/hook.c */
#ifndef _WIN32

#include <dlfcn.h>
#include <errno.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_timer.h>
#include "app/regress.h"

int REGRESS_fn_bEngine(void)
{
    return SDL_IsMainThread();
}

#ifdef __APPLE__
#define __wrap_time         time
#define __wrap_getifaddrs   getifaddrs
#define __wrap_recvfrom     recvfrom

static time_t __real_time(time_t *p)
{
    static time_t (*s_pfn)(time_t *);

    if (s_pfn == NULL)
        *(void **)&s_pfn = dlsym(RTLD_NEXT, "time");
    return s_pfn(p);
}

static int __real_getifaddrs(struct ifaddrs **d_st)
{
    static int (*s_pfn)(struct ifaddrs **);

    if (s_pfn == NULL)
        *(void **)&s_pfn = dlsym(RTLD_NEXT, "getifaddrs");
    return s_pfn(d_st);
}

static ssize_t __real_recvfrom(int iSocket, void *p_v, size_t ulSize, int iFlags, struct sockaddr *p_stAddress, socklen_t *p_ulLength)
{
    static ssize_t (*s_pfn)(int, void *, size_t, int, struct sockaddr *, socklen_t *);

    if (s_pfn == NULL)
        *(void **)&s_pfn = dlsym(RTLD_NEXT, "recvfrom");
    return s_pfn(iSocket, p_v, ulSize, iFlags, p_stAddress, p_ulLength);
}
#else
time_t  __real_time(time_t *p);
int     __real_getifaddrs(struct ifaddrs **d_st);
ssize_t __real_recvfrom(int iSocket, void *p_v, size_t ulSize, int iFlags, struct sockaddr *p_stAddress, socklen_t *p_ulLength);
#endif

time_t __wrap_time(time_t *p)
{
    time_t t = REGRESS_fn_bActive() ? (time_t)(1007121600 + REGRESS_fn_ulClock(0) / 1000) : __real_time(NULL);

    if (p != NULL)
        *p = t;
    return t;
}

/* ---- network: each instance has an address of its own on the loopback; a broadcast reaches them all ---- */

int __wrap_getifaddrs(struct ifaddrs **d_st)
{
    struct ifaddrs *p_st;
    int             iResult = __real_getifaddrs(d_st);
    bool            bFound = false;

    if (iResult != 0 || REGRESS_fn_ulNetAddress() == 0)
        return iResult;
    for (p_st = *d_st; p_st != NULL; p_st = p_st->ifa_next)
        if (p_st->ifa_addr != NULL && p_st->ifa_addr->sa_family == AF_INET && (p_st->ifa_flags & IFF_LOOPBACK)
            && !bFound)     /* the loopback can have more than one address */
        {
            bFound = true;
            ((struct sockaddr_in *)p_st->ifa_addr)->sin_addr.s_addr = REGRESS_fn_ulNetAddress();
            ((struct sockaddr_in *)p_st->ifa_netmask)->sin_addr.s_addr = htonl(0xFF000000);
            p_st->ifa_flags &= ~IFF_LOOPBACK;
        }
        else
            p_st->ifa_flags &= ~IFF_UP;
    return iResult;
}

ssize_t __wrap_recvfrom(int iSocket, void *p_v, size_t ulSize, int iFlags, struct sockaddr *p_stAddress, socklen_t *p_ulLength)
{
    ssize_t lRead;

    do
    {
        lRead = __real_recvfrom(iSocket, p_v, ulSize, iFlags, p_stAddress, p_ulLength);
        if (lRead >= 0 && p_stAddress != NULL && !REGRESS_fn_bOtherGroup(((struct sockaddr_in *)p_stAddress)->sin_addr.s_addr) && REGRESS_fn_bLine())
            REGRESS_fn_vPutPacket(iSocket, p_v, (int)lRead, p_stAddress, *p_ulLength);
    }
    while (lRead >= 0 && p_stAddress != NULL && (REGRESS_fn_bLine() || REGRESS_fn_bOtherGroup(((struct sockaddr_in *)p_stAddress)->sin_addr.s_addr)));
    if (lRead < 0 && p_stAddress != NULL && REGRESS_fn_bLine() && (lRead = REGRESS_fn_iGetPacket(iSocket, p_v, (int)ulSize, p_stAddress)) < 0)
        errno = EWOULDBLOCK;
    return lRead;
}

/* what the end of the process does to its connections: the other side gets a reset */
void REGRESS_fn_vResetSockets(void)
{
    struct linger stLinger = { 1, 0 };
    int           i, iType;
    socklen_t     ulSize;

    for (i = 3; i < 1024; i++)
    {
        ulSize = sizeof(iType);
        if (getsockopt(i, SOL_SOCKET, SO_TYPE, &iType, &ulSize) != 0)
            continue;
        setsockopt(i, SOL_SOCKET, SO_LINGER, &stLinger, sizeof(stLinger));
        close(i);
    }
    SDL_Delay(50); /* until it has arrived */
}

#endif
