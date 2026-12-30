#include "NET/netgamelan.hpp"
#include <string.h>
#include "NET/netsession.h"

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
    if (m_poReceive != NULL)
    {
        delete m_poReceive;
        m_poReceive = NULL;
    }
    if (m_poReceiveBroadcast != NULL)
    {
        delete m_poReceiveBroadcast;
        m_poReceiveBroadcast = NULL;
    }
    if (m_poBroadcast != NULL)
    {
        delete m_poBroadcast;
        m_poBroadcast = NULL;
    }
    if (m_poSend != NULL)
    {
        delete m_poSend;
        m_poSend = NULL;
    }
}

/* 0x004B0D00 */
int clLobbyLanSockets::fn_iOpen(const char *szBroadcast, const char *szAddress, unsigned short uwPort)
{
    strncpy(m_a129_cBroadcast, szBroadcast, 128);
    strncpy(m_a129_cAddress, szAddress, 128);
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
    if (m_poReceive->fn_bOpenShared(uwPort, m_a129_cAddress) && m_poBroadcast->fn_bConnectBroadcast(m_a129_cBroadcast, uwPort))
        return 1;
    return 0;
}

/* 0x004B0DC0 */
char *clLobbyLanSockets::fn_p_cReceive(void)
{
    if (m_poReceive->m_iState != 0)
    {
        int            iSize = 0;
        unsigned short uwPort = 0;
        unsigned long  ulAddress = 0;
        char          *p_cReceived;
        char          *p_cData;

        p_cReceived = m_poReceive->fn_p_cReceive(&ulAddress, &uwPort, &iSize);
        if (p_cReceived == NULL)
            p_cReceived = m_poReceiveBroadcast->fn_p_cReceive(&ulAddress, &uwPort, &iSize);
        if (p_cReceived != NULL)
        {
            p_cData = (char *)NET_fn_p_vMalloc(iSize);
            memcpy(p_cData, p_cReceived, iSize);
            NET_fn_vFree(p_cReceived);
            return p_cData;
        }
    }
    return NULL;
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

/* 0x004B0EA0 */
int clLobbyLanSockets::fn_iBroadcast(const char *p_cData, int iSize)
{
    if (m_poBroadcast->m_iState == 0)
        return 0;
    return m_poBroadcast->fn_bSend(p_cData, iSize, 0, 0) ? 1 : 0;
}
