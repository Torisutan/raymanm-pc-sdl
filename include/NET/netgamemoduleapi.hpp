#ifndef NET_NETGAMEMODULEAPI_HPP
#define NET_NETGAMEMODULEAPI_HPP

bool           NET_fn_bModuleStartForArena(const char *szGame, const char *szName, int iId, const char *szArenaAddress, int iArenaPort, bool bMessages, const char *szConfig, int iIdOffset);
unsigned short NET_fn_uwModuleStart(const char *szGame, const char *szName, const char *szAddress, int iPort, int iTimeout, const char *szLog, int iLevel, bool bMessages, int iIdOffset);
bool           NET_fn_bModuleUpdate(void);
bool           NET_fn_bModuleStop(void);
bool           NET_fn_bModuleGetPlayer(int iPlayer, char *szName, unsigned short *p_uwId);
bool           NET_fn_bModuleRemovePlayer(unsigned long ulPlayer);
bool           NET_fn_bModuleSendToPlayer(int iChannel, unsigned long ulPlayer, unsigned char ucMode, const unsigned char *p_ucData, unsigned long ulNbBytes);
unsigned char *NET_fn_p_ucModuleGetMessage(unsigned short *p_uwPlayer, unsigned char *p_ucType, unsigned long *p_ulNbBytes);
void           NET_fn_vModuleFreeMessage(unsigned char *p_ucData);

#endif
