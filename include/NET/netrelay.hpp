/* netrelay.hpp -- games over the internet through a server (OnlineServer in Ubi.ini; docs/NETWORK.md, "The relay") */
#ifndef NETRELAY_HPP
#define NETRELAY_HPP

#define NET_C_lCodeSize     6       /* of a game on the server */

class CLanService;

/* netlanlist.cpp: a game for the list */
void        NET_fn_vLanGameFound(char *szHost, char *szGame, char *szName, char *szAddress, unsigned short uwPort, char *szSettings, int iNbPlayers, int, int iNbMaxPlayers, int);

/* does nothing without a server in the settings; szLocal: the address of the game's sockets */
void        NET_fn_vStartOnline(const char *szLocal);
void        NET_fn_vStopOnline(void);
/* tells the server the own game, puts the games of the server into the list */
void        NET_fn_vUpdateOnline(CLanService *po_Lan);
/* opens the way to a game of the server; it is then at this address */
bool        NET_fn_bJoinOnline(const char *szCode, char *szAddress, int iSize, int *p_iPort);
#endif
