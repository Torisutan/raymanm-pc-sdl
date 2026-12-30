#ifndef NET_NETGAMELOBBY_HPP
#define NET_NETGAMELOBBY_HPP

#include "NET/netgamelog.hpp"

class clArenaConnection : public clConnectElem
{
public:
    clArenaConnection(void) : clConnectElem(2, 45, 2, 9, 90) {}
    bool fn_bConnectTo(const char *szAddress, int iPort);
    bool fn_bSendData(unsigned char ucType, clDataList *po_Data);
    char m_a132_cServer[132];
    int  m_iServerPort;
};

typedef void (*tdfnArenaRefused)(unsigned char ucReason, const char *szReason);
typedef void (*tdfnArenaLost)(void);
typedef void (*tdfnLobbyPlayer)(const char *szName);

class clLobbyServer : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clLobbyServer(clTraces *po_Log);
    ~clLobbyServer()
    {
        if (m_poConnect)
            delete m_poConnect;
    }
    void fn_vInit(const char *szName, int iId);
    bool fn_bConnect(const char *szAddress, int iPort, int iPlayersPort);
    bool fn_bDisconnect(void);
    bool fn_bUpdate(void);
    bool fn_bPlayerNew(char *szName);
    bool fn_bPlayerLeft(char *szName);
    bool fn_bReceive(void);
    bool fn_bRefusedEvent(unsigned char ucReason, const char *szReason);
    bool fn_bPlayerNewEvent(clDataList *po_Data);
    bool fn_bMasterChangedEvent(clDataList *po_Data);
    bool fn_bSendConnection(int iPlayersPort);
    bool fn_bSendPlayerNew(char *szName);
    bool fn_bSendPlayerLeft(char *szName);
    int               m_iId;
    char              m_a33_cName[33];
    clArenaConnection *m_poConnect;
    tdfnArenaRefused     m_pfnRefused;
    tdfnArenaLost     m_pfnLost;
    tdfnLobbyPlayer     m_pfnPlayerNew;
    tdfnLobbyPlayer     m_pfnMasterChanged;
    clTraces *m_poLog;
};

bool NET_fn_bLobbyInit(const char *szName, int iId, clTraces *po_Log);
bool NET_fn_bLobbyConnect(const char *szAddress, int iPort, int iPlayersPort);
bool NET_fn_bLobbySetRefused(tdfnArenaRefused pfnCallback);
bool NET_fn_bLobbySetLost(tdfnArenaLost pfnCallback);
bool NET_fn_bLobbySetPlayerNew(tdfnLobbyPlayer pfnCallback);
bool NET_fn_bLobbySetMasterChanged(tdfnLobbyPlayer pfnCallback);

#endif
