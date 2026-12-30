#ifndef NET_NETGAMEPLAYERSAPI_HPP
#define NET_NETGAMEPLAYERSAPI_HPP

typedef void (*tdfnConnected)(unsigned short uwPlayer, unsigned short uwNbPlayers, unsigned short uwNbMaxPlayers);
typedef void (*tdfnPlayer)(unsigned short uwPlayer, const char *szName);
typedef void (*tdfnPlayerId)(unsigned short uwPlayer);
typedef void (*tdfnVoid)(void);
typedef void (*tdfnData)(unsigned short uwPlayer, void *p_vData, int iSize);

int NET_fn_iClientInit(void);
int NET_fn_iClientClose(void);
int NET_fn_iClientConnect(const char *szAddress, unsigned int uiPort);
int NET_fn_iClientDisconnect(void);
int NET_fn_iClientUpdate(void);
int NET_fn_iClientRegister(const char *szName, unsigned char ucInvisible);
int NET_fn_iClientSend(unsigned char ucType, unsigned char ucMode, const void *p_vData, int iSize);
int NET_fn_iClientSetConnected(tdfnConnected pfnConnected);
int NET_fn_iClientSetNewPlayer(tdfnPlayer pfnPlayer);
int NET_fn_iClientSetPlayerLeft(tdfnPlayerId pfnPlayer);
int NET_fn_iClientSetDisconnected(tdfnVoid pfnDisconnected);
int NET_fn_iClientSetData(tdfnData pfnData, unsigned char ucType);
int NET_fn_iClientRemoveData(unsigned char ucType);
int NET_fn_iClientStopServerTime(void);

#endif
