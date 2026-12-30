#ifndef NET_NETGAMEAPI_HPP
#define NET_NETGAMEAPI_HPP

extern "C"
{
bool FUN_004A3E60(char *szText);
bool FUN_004A3EB0(void);
bool FUN_004A3EE0(void);
bool FUN_004A3EF0(const char *szAddress, unsigned short uwPort);
bool FUN_004A3F10(void);
bool FUN_004A3F20(char *szUnknown0, char *szUnknown1, char *szUnknown2);
bool FUN_004A3F30(char *szName);
bool FUN_004A3F40(void);
bool FUN_004A3F50(void (*pf_vUnknown)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
bool FUN_004A3F60(void (*pf_vUnknown)(unsigned char, char *, unsigned short, int));
bool FUN_004A3F70(void (*pf_vUnknown)(unsigned char, int));
bool FUN_004A3F80(void (*pf_vUnknown)(unsigned char, int));
bool FUN_004A3F90(void (*pf_vUnknown)(int, char *));
bool FUN_004A3FA0(void (*pf_vUnknown)(void));
bool FUN_004A3FB0(void (*pf_vUnknown)(unsigned char, int));
bool FUN_004A3FC0(void (*pf_vUnknown)(unsigned char, int));
bool FUN_004A3FD0(void);
bool FUN_004A3FE0(void);
bool FUN_004A3FF0(void);
bool FUN_004A4000(char *szUnknown);
bool FUN_004A4010(void (*pf_vUnknown)(unsigned char, int, int));
bool FUN_004A4020(void (*pf_vUnknown)(unsigned char, int, char *, int));
bool FUN_004A4030(void (*pf_vUnknown)(int));
bool FUN_004A4040(void (*pf_vUnknown)(int, char *, int));
bool FUN_004A4050(void (*pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *));
bool FUN_004A4060(void (*pf_vUnknown)(int, int));
bool FUN_004A4070(void (*pf_vUnknown)(unsigned char, int, int));
bool FUN_004A4080(void (*pf_vUnknown)(unsigned char, int));
bool FUN_004A4090(void (*pf_vUnknown)(int, char *));
bool FUN_004A40A0(void (*pf_vUnknown)(int, char *, char *));
bool FUN_004A40B0(void (*pf_vUnknown)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
bool FUN_004A40C0(void (*pf_vUnknown)(int, int));
bool FUN_004A40D0(void (*pf_vUnknown)(char *, int, unsigned char));
bool FUN_004A40E0(void (*pf_vUnknown)(char *, int));
bool FUN_004A40F0(void (*pf_vUnknown)(int, char *));
bool FUN_004A4100(void (*pf_vUnknown)(char *, int, int, int, int, int, char *, int, char *, char *, int));
bool FUN_004A4110(void (*pf_vUnknown)(int, int));
bool FUN_004A4120(void (*pf_vUnknown)(int));
bool FUN_004A4130(void (*pf_vUnknown)(unsigned char, int, int));
bool FUN_004A4140(void (*pf_vUnknown)(int, char *, int, char *));
bool FUN_004A4150(void (*pf_vUnknown)(char *, int, unsigned char));
bool FUN_004A4160(void (*pf_vUnknown)(int, unsigned char));
bool FUN_004A4170(void (*pf_vUnknown)(int, int));
bool FUN_004A4180(void (*pf_vUnknown)(void));
void FUN_004A4190(void);
bool FUN_004A41C0(void);

typedef void (*tdfnLanGame)(char *szSessionName, char *szGameName, char *szAddress, unsigned short uwPort, char *szParameters, int iNbPlayers, int iReserved1, int iNbMaxPlayers, int iReserved2);
int NET_fn_iLanInit(char *p_cAddress, unsigned short uwPort, const char *szAddress, const char *szMask);
int NET_fn_iLanClose(void);
int NET_fn_iLanUpdate(void);
int NET_fn_iLanStartAnnouncing(const char *szGameName, const char *szSessionName, const char *szParameters, int iNbMaxPlayers, int iReserved, unsigned short uwPort, int iInterval);
int NET_fn_iLanStopAnnouncing(void);
int NET_fn_iLanSetGame(const char *szGameName, const char *szSessionName, const char *szParameters, int iNbMaxPlayers, int iReserved);
int NET_fn_iLanAskForGames(void);
int NET_fn_iLanSetGameFound(tdfnLanGame pfnGameFound);
int NET_fn_iLanSendGame(void);
}

#endif
