#ifndef NET_NETGAMEPLAYERSAPI_HPP
#define NET_NETGAMEPLAYERSAPI_HPP

typedef void (*tdfnConnected)(unsigned short uwPlayer, unsigned short uwUnknown1, unsigned short uwUnknown2);
typedef void (*tdfnPlayer)(unsigned short uwPlayer, const char *szName);
typedef void (*tdfnPlayerId)(unsigned short uwPlayer);
typedef void (*tdfnVoid)(void);
typedef void (*tdfnData)(unsigned short uwPlayer, void *p_vData, int iSize);

int FUN_0055A020(void);
int FUN_0055A0C0(void);
int FUN_0055A0F0(const char *szAddress, unsigned int uiPort);
int FUN_0055A100(void);
int FUN_0055A110(void);
int FUN_0055A120(const char *szName, unsigned char ucUnknown);
int FUN_0055A140(unsigned char ucType, unsigned char ucMode, const void *p_vData, int iSize);
int FUN_0055A200(tdfnConnected pfnConnected);
int FUN_0055A210(tdfnPlayer pfnPlayer);
int FUN_0055A220(tdfnPlayerId pfnPlayer);
int FUN_0055A230(tdfnVoid pfnDisconnected);
int FUN_0055A240(tdfnData pfnData, unsigned char ucType);
int FUN_0055A260(unsigned char ucType);
int FUN_0055A280(void);

#endif
