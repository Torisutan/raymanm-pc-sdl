#include <SDL3/SDL_stdinc.h>
#include "NET/netgamelobby.hpp"

extern clLobbyServer *NET_g_poLobbyServer;

/* 0x005684D0 */
bool clArenaConnection::fn_bConnectTo(const char *szAddress, int iPort)
{
    SDL_strlcpy(m_a132_cServer, szAddress, sizeof(m_a132_cServer));
    m_iServerPort = iPort;
    return fn_bConnect(m_a132_cServer, m_iServerPort);
}

/* 0x00568510 */
bool clArenaConnection::fn_bSendData(unsigned char ucType, clDataList *po_Data)
{
    clGSMessage *po_Message = new clGSMessage(ucType, 0, 9, 2, po_Data);

    if (NET_g_poLobbyServer->m_poLog)
        NET_g_poLobbyServer->m_poLog->fn_bTraceMessage(5, "ARENA", "DEBUG", "SEND", po_Message);
    fn_bSendMessage(po_Message);
    delete po_Message;
    return true;
}
