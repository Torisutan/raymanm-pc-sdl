/* NET/Specif/WII_Socket.cpp -- sockets on the Wii: one network, the one of the system's settings */
#ifdef GEKKO

#include "NET/netgamelan.hpp"
#include "NET/Specif/Socket.h"
#include <errno.h>
#include <wiisocket.h>

extern "C" unsigned int net_gethostip(void);  /* its header, network.h, has the types of the others again */

bool NET_fn_bStartSockets(void)
{
    return wiisocket_get_status() == 1 || wiisocket_init() == 0;
}

bool NET_fn_bStopSockets(void)
{
    wiisocket_deinit();
    return true;
}

int NET_fn_iCloseSocket(NET_tdhSocket hSocket)
{
    return close(hSocket);
}

int NET_fn_iControlSocket(NET_tdhSocket hSocket, int lCommand, unsigned int *p_ulValue)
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
    return iError == ENETDOWN || iError == ENETRESET || iError == ECONNRESET || iError == ENOTCONN || iError == EPIPE || iError == ETIMEDOUT;
}

/* the system does not tell its mask: the usual one of a home */
int NET_fn_iGetNetworks(tdstNetwork *a_stNetworks, int iMax)
{
    unsigned int ulAddress = net_gethostip();

    if (ulAddress == 0 || iMax < 1)
        return 0;
    a_stNetworks[0].m_ulAddress = htonl(ulAddress);
    a_stNetworks[0].m_ulMask = htonl(0xFFFFFF00);
    return 1;
}

int NET_fn_iPing(unsigned int ulAddress, unsigned int ulTimeout)
{
    return -3;
}

#endif
