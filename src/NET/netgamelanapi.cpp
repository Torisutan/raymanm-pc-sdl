#include "NET/netgamelan.hpp"
#include "NET/netgamesocket.h"
#include <string.h>

clLobbyLan *NET_g_poLobbyLan;

/* 0x004AEF20 */
int NET_fn_iLanInit(char *p_cAddress, unsigned short uwPort, const char *szAddress, const char *szMask)
{
    NET_fn_bLibraryInit(NULL);
    if (uwPort > 0x401)
    {
        if (NET_g_poLobbyLan == NULL)
            NET_g_poLobbyLan = new clLobbyLan;
        NET_g_poLobbyLan->fn_vSetBroadcastPort(uwPort);
        if (NET_g_poLobbyLan->fn_bSetNetwork(szAddress, szMask) && NET_g_poLobbyLan->fn_iOpenSockets())
        {
            NET_fn_vPrintDebug("\nLobbyLan library initialised successfully.\nLocal ip: %s\nBroadcast ip: %s:%hd\nNetmask: %s\n", NET_g_poLobbyLan->fn_p_cGetAddress(),
                NET_g_poLobbyLan->fn_p_cGetBroadcast(), NET_g_poLobbyLan->fn_uwGetBroadcastPort(), NET_g_poLobbyLan->fn_p_cGetMask());
            strncpy(p_cAddress, NET_g_poLobbyLan->fn_p_cGetAddress(), 128);
            return 1;
        }
        NET_fn_vPrintDebug("\nLobbyLan library initialisation failure.\n");
        delete NET_g_poLobbyLan;
        NET_g_poLobbyLan = NULL;
    }
    return 0;
}

/* 0x004AF030 */
int NET_fn_iLanClose(void)
{
    NET_fn_vPrintDebug("\nLobbyLan library uninitialized.\n");
    delete NET_g_poLobbyLan;
    NET_g_poLobbyLan = NULL;
    return 1;
}

/* 0x004AF070 */
int NET_fn_iLanUpdate(void)
{
    if (NET_g_poLobbyLan == NULL)
        return 0;
    NET_g_poLobbyLan->fn_iSendWaiting();
    NET_g_poLobbyLan->fn_iReceive();
    NET_g_poLobbyLan->fn_iAnnounce();
    return 1;
}

/* 0x004AF0A0 */
int NET_fn_iLanStartAnnouncing(const char *szGameName, const char *szSessionName, const char *szParameters, int iNbMaxPlayers, int iReserved, unsigned short uwPort, int iInterval)
{
    if (NET_g_poLobbyLan != NULL && uwPort > 0x400 && NET_g_poLobbyLan->fn_iStartAnnouncing(uwPort, iInterval)
        && NET_g_poLobbyLan->fn_iSetGame(szGameName, szSessionName, szParameters, iNbMaxPlayers, iReserved))
        return 1;
    return 0;
}

/* 0x004AF100 */
int NET_fn_iLanStopAnnouncing(void)
{
    if (NET_g_poLobbyLan == NULL)
        return 0;
    return NET_g_poLobbyLan->fn_iStopAnnouncing();
}

/* 0x004AF120 */
int NET_fn_iLanSetGame(const char *szGameName, const char *szSessionName, const char *szParameters, int iNbMaxPlayers, int iReserved)
{
    if (NET_g_poLobbyLan == NULL)
        return 0;
    return NET_g_poLobbyLan->fn_iSetGame(szGameName, szSessionName, szParameters, iNbMaxPlayers, iReserved);
}

/* 0x004AF140 */
int NET_fn_iLanAskForGames(void)
{
    if (NET_g_poLobbyLan == NULL)
        return 0;
    return NET_g_poLobbyLan->fn_iAskForGames();
}

/* Rayman Arena, 0x004C4E20 */
int NET_fn_iLanSetNbPlayers(int iNbPlayers)
{
    if (NET_g_poLobbyLan == NULL)
        return 0;
    NET_g_poLobbyLan->m_iNbPlayers = iNbPlayers;
    return 1;
}

/* 0x004AF160 */
int NET_fn_iLanSetGameFound(tdfnLanGame pfnGameFound)
{
    if (NET_g_poLobbyLan == NULL)
        return 0;
    return NET_g_poLobbyLan->fn_iSetGameFound(pfnGameFound);
}

/* 0x004AF180 */
int NET_fn_iLanSendGame(void)
{
    if (NET_g_poLobbyLan == NULL)
        return 0;
    return NET_g_poLobbyLan->fn_iSendGame(NULL, 0);
}
