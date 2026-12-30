#ifndef NET_NETGAMEAPI_HPP
#define NET_NETGAMEAPI_HPP

extern "C"
{
bool NET_fn_bLibraryInit(char *szText);
bool NET_fn_bLibraryClose(void);
bool NET_fn_bOnlineUpdateLogin(void);
bool NET_fn_bOnlineConnect(const char *szAddress, unsigned short uwPort);
bool NET_fn_bOnlineDisconnect(void);
bool NET_fn_bOnlineLogin(char *szName, char *szPassword, char *szVersion);
bool NET_fn_bOnlineLoginWaitModule(char *szName);
bool NET_fn_bOnlineJoinWaitModule(void);
bool NET_fn_bOnlineSetPlayerInfo(void (*pf_vCallback)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int));
bool NET_fn_bOnlineSetJoinWaitModule(void (*pf_vCallback)(unsigned char, char *, unsigned short, int));
bool NET_fn_bOnlineSetLogin(void (*pf_vCallback)(unsigned char, int));
bool NET_fn_bOnlineSetLoginWaitModule(void (*pf_vCallback)(unsigned char, int));
bool NET_fn_bOnlineSetSystemPage(void (*pf_vCallback)(int, char *));
bool NET_fn_bOnlineSetDisconnected(void (*pf_vCallback)(void));
bool NET_fn_bOnlineSetNewUserRequest(void (*pf_vCallback)(unsigned char, int));
bool NET_fn_bOnlineSetModifyUser(void (*pf_vCallback)(unsigned char, int));
bool NET_fn_bOnlineUpdateSession(void);
bool NET_fn_bOnlineStartSession(void);
bool NET_fn_bOnlineStopSession(void);
bool NET_fn_bOnlineLoginSession(char *szGame);
bool NET_fn_bOnlineSetBeginGame(void (*pf_vCallback)(unsigned char, int, int));
bool NET_fn_bOnlineSetCreateSession(void (*pf_vCallback)(unsigned char, int, char *, int));
bool NET_fn_bOnlineSetDeleteBasicGroup(void (*pf_vCallback)(int));
bool NET_fn_bOnlineSetGroupData(void (*pf_vCallback)(int, char *, int));
bool NET_fn_bOnlineSetGroupInfo(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *));
bool NET_fn_bOnlineSetJoinFailed(void (*pf_vCallback)(int, int));
bool NET_fn_bOnlineSetJoinSession(void (*pf_vCallback)(unsigned char, int, int));
bool NET_fn_bOnlineSetLoginSession(void (*pf_vCallback)(unsigned char, int));
bool NET_fn_bOnlineSetMasterChanged(void (*pf_vCallback)(int, char *));
bool NET_fn_bOnlineSetPlayerKick(void (*pf_vCallback)(int, char *, char *));
bool NET_fn_bOnlineSetNewBasicGroup(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *));
bool NET_fn_bOnlineSetMessage183(void (*pf_vCallback)(int, int));
bool NET_fn_bOnlineSetJoinNew(void (*pf_vCallback)(char *, int, unsigned char));
bool NET_fn_bOnlineSetJoinLeave(void (*pf_vCallback)(char *, int));
bool NET_fn_bOnlineSetFindGroup(void (*pf_vCallback)(int, char *));
bool NET_fn_bOnlineSetSessionNew(void (*pf_vCallback)(char *, int, int, int, int, int, char *, int, char *, char *, int));
bool NET_fn_bOnlineSetUpdateSessionState(void (*pf_vCallback)(int, int));
bool NET_fn_bOnlineSetSessionRemove(void (*pf_vCallback)(int));
bool NET_fn_bOnlineSetMessage147(void (*pf_vCallback)(unsigned char, int, int));
bool NET_fn_bOnlineSetStartGame(void (*pf_vCallback)(int, char *, int, char *));
bool NET_fn_bOnlineSetUpdatePlayerPing(void (*pf_vCallback)(char *, int, unsigned char));
bool NET_fn_bOnlineSetUpdateGroupPing(void (*pf_vCallback)(int, unsigned char));
bool NET_fn_bOnlineSetUpdateGroupSize(void (*pf_vCallback)(int, int));
bool NET_fn_bOnlineSetArenasLost(void (*pf_vCallback)(void));
void NET_fn_vOnlineCreate(void);
bool NET_fn_bOnlineDelete(void);

typedef void (*tdfnLanGame)(char *szHost, char *szSessionName, char *szGameName, char *szAddress, unsigned short uwPort, char *szParameters, int iNbPlayers, int iReserved1, int iNbMaxPlayers, int iReserved2);
int NET_fn_iLanInit(unsigned short uwPort);
int NET_fn_iLanClose(void);
int NET_fn_iLanUpdate(void);
int NET_fn_iLanStartAnnouncing(const char *szGameName, const char *szSessionName, const char *szParameters, int iNbMaxPlayers, int iReserved, unsigned short uwPort, int iInterval);
int NET_fn_iLanStopAnnouncing(void);
int NET_fn_iLanSetGame(const char *szGameName, const char *szSessionName, const char *szParameters, int iNbMaxPlayers, int iReserved);
int NET_fn_iLanSetNbPlayers(int iNbPlayers);
int NET_fn_iLanAskForGames(void);
int NET_fn_iLanAskAddress(const char *szAddress);
int NET_fn_iLanSetGameFound(tdfnLanGame pfnGameFound);
int NET_fn_iLanSendGame(void);
}

#endif
