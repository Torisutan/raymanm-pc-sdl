#include "NET/netgamelan.hpp"
#include <string.h>

extern char *NET_g_szLocalAddress;

/* 0x005542A0 */
bool NET_fn_bGetNetwork(unsigned long *p_ulAddress, unsigned long *p_ulMask)
{
    tdstNetwork stNetwork;

    if (NET_fn_iGetNetworks(&stNetwork, 1) == 0)
        return false;
    *p_ulAddress = stNetwork.m_ulAddress;
    *p_ulMask = stNetwork.m_ulMask;
    return true;
}

/* the address of the game's sockets: that of the network, with several networks (or none) 0.0.0.0, which is all */
void NET_fn_vGetOwnAddress(char *p_cAddress)
{
    tdstNetwork    a_stNetworks[2];
    struct in_addr stAddress;

    stAddress.s_addr = NET_fn_iGetNetworks(a_stNetworks, 2) == 1 ? a_stNetworks[0].m_ulAddress : 0;
    strcpy(p_cAddress, inet_ntoa(stAddress));
}

/* the address under which another computer reaches this one: with several networks the system knows the way there */
void NET_fn_vGetAddressFor(const char *szPeer, char *p_cAddress)
{
    struct sockaddr_in stAddress;
    socklen_t          iSize = sizeof(stAddress);
    NET_tdhSocket      hSocket;

    NET_fn_vGetOwnAddress(p_cAddress);
    if (inet_addr(p_cAddress) != 0)
        return;
    hSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (hSocket == NET_C_hNoSocket)
        return;
    memset(&stAddress, 0, sizeof(stAddress));
    stAddress.sin_family = AF_INET;
    stAddress.sin_addr.s_addr = inet_addr(szPeer);
    stAddress.sin_port = htons(1);      /* any: nothing is sent */
    if (connect(hSocket, (struct sockaddr *)&stAddress, sizeof(stAddress)) == 0 && getsockname(hSocket, (struct sockaddr *)&stAddress, &iSize) == 0)
        strcpy(p_cAddress, inet_ntoa(stAddress.sin_addr));
    NET_fn_iCloseSocket(hSocket);
}

/* the address of the sockets, if the options gave none */
void NET_fn_vInitLocalAddress(void)
{
    if (NET_g_szLocalAddress != NULL)
        return;
    NET_g_szLocalAddress = (char *)NET_fn_p_vMalloc(129);
    NET_fn_vGetOwnAddress(NET_g_szLocalAddress);
}
