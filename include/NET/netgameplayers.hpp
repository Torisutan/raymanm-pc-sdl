#ifndef NET_NETGAMEPLAYERS_HPP
#define NET_NETGAMEPLAYERS_HPP

#include "NET/netgamesocket.hpp"
#include "NET/netgameplayersapi.hpp"

class CData : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CData(unsigned short uwUnknown4, unsigned char ucUnknown6, const char *p_cData, int iSize);
    ~CData();
    unsigned short m_uwUnknown4;
    unsigned char  m_ucUnknown6;
    char          *m_p_cData;
    int            m_iSize;
};

class CPlayer : public clPointerList<CData *>
{
public:
    CPlayer(const char *szName, unsigned short uwId);
    virtual ~CPlayer();
    char          *m_szName;
    unsigned short m_uwId;
    int            m_iUnknown14;
    int            m_iUnknown18;
    int            m_iUnknown1C;
};

class CPlayerList : public clPointerList<CPlayer *>
{
public:
    CPlayerList(void) {}
    bool     fn_bAdd(const char *szName, unsigned short uwId);
    bool     fn_bRemove(unsigned short uwId);
    CPlayer *fn_poFind(const char *szName);
};

class CGroup : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    virtual ~CGroup() {}
};

class CGroupList : public clPointerList<CGroup *>
{
public:
    CGroupList(void) {}
};

class CCallback : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CCallback(unsigned char ucType, tdfnData pfnData);
    tdfnData      m_pfnData;
    unsigned char m_ucType;
};

class CCallbackList : public clPointerList<CCallback *>
{
public:
    CCallbackList(void) {}
    bool     fn_bAdd(unsigned char ucType, tdfnData pfnData);
    bool     fn_bRemove(unsigned char ucType);
    tdfnData fn_pfnFind(unsigned char ucType);
};

struct tdstServerTime
{
    int m_iSeconds;
    int m_iMilliseconds;
};

class CGameClient : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    CGameClient(void);
    ~CGameClient();
    int fn_iConnect(const char *szAddress, unsigned int uiPort);
    int fn_iDisconnect(void);
    int fn_iSendToServer(unsigned char ucType, unsigned char ucFlags, bool bLastOnly, const void *p_vData, int iSize);
    int fn_iReceive(void);
    int fn_iUpdate(void);
    int fn_iOwnIdEvent(const unsigned char *p_ucData, int iSize);
    int fn_iNewPlayerEvent(const unsigned char *p_ucData, int iSize);
    int fn_iPlayerLeftEvent(const unsigned char *p_ucData, int iSize);
    int fn_iNewMasterEvent(const unsigned char *p_ucData, int iSize);
    int fn_iServerTimeEvent(const unsigned char *p_ucData, int iSize);
    int fn_iPlayerInfosEvent(const unsigned char *p_ucData, int iSize);
    int fn_iDataEvent(unsigned short uwPlayer, unsigned char ucType, unsigned char *p_ucData, int iSize);
    int fn_iSendHello(void);
    int fn_iRegister(const char *szName, unsigned char ucInvisible);
    int fn_iAskServerTime(void);
    int fn_iStopServerTime(void);
    int fn_iSetConnected(tdfnConnected pfnConnected);
    int fn_iSetNewPlayer(tdfnPlayer pfnPlayer);
    int fn_iSetPlayerLeft(tdfnPlayerId pfnPlayer);
    int fn_iSetData(tdfnData pfnData, unsigned char ucType);
    int fn_iSetDisconnected(tdfnVoid pfnDisconnected);
    int fn_iRemoveData(unsigned char ucType);
    clConnectElem          *m_poConnection;
    CPlayerList             m_oPlayers;
    CGroupList              m_oGroups;
    CCallbackList           m_oCallbacks;
    unsigned short          m_uwId;
    bool                    m_bConnected;
    char                    m_a17_cName[17];
    tdstServerTime          m_stTime;
    int                     m_iTimeReceived;
    int                     m_iTimeAsked;
    bool                    m_bTimeWanted;
    bool                    m_bTimeAsked;
    bool                    m_bTimeKnown;
    int                     m_iHelloTime;
    int                     m_iDelays;
    int                     m_iNbDelays;
    tdstServerTime          m_stLastTime;
    int                     m_iTimePeriod;
    clPointerList<tdfnData *> m_oUnknown6C;
    tdfnConnected           m_pfnConnected;
    tdfnPlayer              m_pfnNewPlayer;
    tdfnPlayerId            m_pfnPlayerLeft;
    tdfnVoid                m_pfnDisconnected;
    tdfnPlayerId            m_pfnNewMaster;
    tdfnData                m_pfnPlayerInfos;
};

#endif
