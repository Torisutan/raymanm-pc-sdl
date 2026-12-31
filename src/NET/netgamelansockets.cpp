#include "NET/netgamelan.hpp"
#include <string.h>

/* 0x004B0B90 */
clLobbyLanSockets::clLobbyLanSockets(void)
{
    memset(m_a129_cBroadcast, 0, sizeof(m_a129_cBroadcast));
    memset(m_a129_cAddress, 0, sizeof(m_a129_cAddress));
    m_poReceive = new clUDPSocket;
    m_poReceiveBroadcast = new clUDPSocket;
    m_poBroadcast = new clUDPSocket;
    m_poSend = new clUDPSocket;
    m_uwPort = 0;
}

/* 0x004B0C90 */
clLobbyLanSockets::~clLobbyLanSockets()
{
    delete m_poReceive;
    delete m_poReceiveBroadcast;
    delete m_poBroadcast;
    delete m_poSend;
}

/* 0x004B0D00 */
int clLobbyLanSockets::fn_iOpen(const tdstNetwork *p_stNetwork, unsigned short uwPort)
{
    struct in_addr stAddress;

    stAddress.s_addr = p_stNetwork->m_ulAddress;
    strncpy(m_a129_cAddress, inet_ntoa(stAddress), 128);
    stAddress.s_addr = p_stNetwork->m_ulAddress | ~p_stNetwork->m_ulMask;
    strncpy(m_a129_cBroadcast, inet_ntoa(stAddress), 128);
    m_uwPort = uwPort;
    return fn_iOpenPort(uwPort) != 0;
}

/* 0x004B0D50 */
int clLobbyLanSockets::fn_iOpenPort(unsigned short uwPort)
{
    if (m_poReceive->m_iState != 0)
        m_poReceive->fn_bClose();
    if (m_poReceiveBroadcast->m_iState != 0)
        m_poReceiveBroadcast->fn_bClose();
    if (NET_C_bBroadcastSocket && !m_poReceiveBroadcast->fn_bOpenShared(uwPort, m_a129_cBroadcast))
        return 0;
    if (m_poBroadcast->m_iState != 0)
        m_poBroadcast->fn_bClose();
    if (m_poReceive->fn_bOpenShared(uwPort, m_a129_cAddress) && m_poBroadcast->fn_bConnectBroadcast(m_a129_cBroadcast, uwPort, m_a129_cAddress))
        return 1;
    return 0;
}

/* 0x004B0DC0 */
char *clLobbyLanSockets::fn_p_cReceive(int *p_iSize)
{
    unsigned short uwPort = 0;
    unsigned long  ulAddress = 0;
    char          *p_cReceived;

    if (m_poReceive->m_iState == 0)
        return NULL;
    p_cReceived = m_poReceive->fn_p_cReceive(&ulAddress, &uwPort, p_iSize);
    if (p_cReceived == NULL)
        p_cReceived = m_poReceiveBroadcast->fn_p_cReceive(&ulAddress, &uwPort, p_iSize);
    return p_cReceived;
}

/* 0x004B0E40 */
int clLobbyLanSockets::fn_iSend(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort)
{
    if (m_poSend->fn_bConnect(szAddress, uwPort) && m_poSend->fn_bSend(p_cData, iSize, 0, 0))
    {
        m_poSend->fn_bClose();
        return 1;
    }
    return 0;
}

/* from the port of the list: a firewall that lets only answers in then takes the other computer's message for the answer */
int clLobbyLanSockets::fn_iSendFromPort(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort)
{
    return m_poReceive->fn_bSend(p_cData, iSize, ntohl(inet_addr(szAddress)), uwPort) ? 1 : 0;
}

/* 0x004B0EA0 */
int clLobbyLanSockets::fn_iBroadcast(const char *p_cData, int iSize)
{
    if (m_poBroadcast->m_iState == 0)
        return 0;
    return m_poBroadcast->fn_bSend(p_cData, iSize, 0, 0) ? 1 : 0;
}
