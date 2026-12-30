#ifndef NET_NETGAMEHOST_HPP
#define NET_NETGAMEHOST_HPP

#include "NET/netgamedb.hpp"
#include "NET/netgamehostlists.hpp"
#include "NET/netgamelog.hpp"
#include "NET/netgamemoduleapi.hpp"

bool FUN_00567AC0(void);
bool FUN_00567AF0(void);
bool FUN_00567B90(char *szName);
bool FUN_00567BB0(char *szName);
bool FUN_00567A70(void);

class clServerMessage : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clServerMessage(unsigned short uwPlayer, unsigned char ucType, const char *p_cData, int iSize);
    ~clServerMessage();
    unsigned short m_uwPlayer;
    unsigned char  m_ucType;
    char          *m_p_cData;
    int            m_iSize;
};

class clGameModule : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clGameModule(const char *szGame, const char *szName, int iId, const char *szArenaAddress, int iArenaPort, bool bMessages, const char *szConfig, int iIdOffset);
    clGameModule(const char *szGame, const char *szName, const char *szAddress, int iPort, int iTimeout, const char *szLog, int iLevel, bool bMessages, int iIdOffset);
    ~clGameModule();
    bool fn_bUpdate(void);
    void fn_vArenaRefused(unsigned char ucReason, const char *szReason);
    void fn_vArenaLost(void);
    void fn_vSetMaster(const char *szMaster);
    void fn_vExpectPlayer(const char *szName);
    bool fn_bIsExpected(const char *szName);
    int  fn_iCheckEnd(void);
    bool fn_bAddQuery(clAsyncDBQuery *po_Query);
    bool fn_bAddResult(clSimpleResultSet *po_Result);
    bool fn_bUpdatePlayers(void);
    bool fn_bReadMessage(unsigned short uwPlayer, clGameMessage *po_Message);
    char *fn_p_cGetMessage(unsigned short *p_uwPlayer, unsigned char *p_ucType, int *p_iSize);
    void fn_vFreeMessage(char *p_cData);
    void fn_vAddMessage(unsigned short uwPlayer, unsigned char ucType, const char *p_cData, int iSize);
    bool fn_bForwardToPlayer(unsigned short uwPlayer, clGameMessage *po_Message);
    bool fn_bForwardToGroup(unsigned short uwPlayer, clGameMessage *po_Message);
    bool fn_bSendToPlayer(unsigned char ucType, unsigned short uwPlayer, unsigned char ucFlags, bool bLastOnly, const void *p_vData, int iSize);
    bool fn_bSendToAll(unsigned char ucType, unsigned short uwSender, unsigned char ucFlags, bool bLastOnly, const void *p_vData, int iSize);
    bool fn_bGetPlayer(int iPlayer, char *szName, unsigned short *p_uwId);
    bool fn_bRemovePlayer(int iPlayer);
    bool fn_bRegisterPlayer(unsigned short uwPlayer, const char *p_cData, int iSize);
    bool fn_bReadCreateGroup(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool fn_bReadEmptyGroup(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool fn_bReadAddToGroup(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool fn_bReadRemoveFromGroup(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool fn_bReadPlayerInfos(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool fn_bReadEmptyInfos(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize);
    bool fn_bAnswerHello(unsigned short uwPlayer);
    bool fn_bSendOwnId(unsigned short uwPlayer);
    bool fn_bSendPlayer(unsigned short uwPlayer, unsigned short uwId, const char *szName);
    bool fn_bSendServerTime(unsigned short uwPlayer);
    bool fn_bSendMaster(unsigned short uwPlayer, unsigned short uwMaster);
    bool fn_bSendPlayerInfos(unsigned short uwPlayer, unsigned short uwId);
    bool fn_bSendNewPlayer(unsigned short uwId, const char *szName);
    bool fn_bSendPlayerLeft(unsigned short uwId);
    bool fn_bSendNewMaster(unsigned short uwId);
    bool fn_bUpdateBases(void);
    bool fn_bUpdateProcQueries(void);
    bool fn_bUpdateScoreQueries(void);
    char           m_a33_cName[33];
    char           m_a33_cGame[33];
    char           m_a128_cDirectory[128];
    unsigned short m_uwPort;
    clPlayerList  *m_poPlayers;
    clBaseList    *m_poBases;
    CUnknown00560D60 *m_poValues;
    clScoreList   *m_poScores;
    clStoredProcList *m_poProcs;
    unsigned short m_uwMaster;
    char           m_a18_cMaster[18];
    clPointerList<clServerMessage *> m_oMessages;
    bool           m_bKeepMessages;
    clExpectedPlayers m_oExpected;
    clPointerList<clAsyncDBQuery *>    m_oQueries;
    clPointerList<clAsyncDBQuery *>    m_oProcQueries;
    clPointerList<clSimpleResultSet *> m_oResults;
    int            m_iUnknown130;
    int            m_iFlags;
    unsigned short m_uwNbMax;
    unsigned short m_uwNb;
    int            m_iArenaEnd;
    int            m_iPlayersEnd;
    int            m_iUnknown144;
    int            m_iIdOffset;
    int            m_iArenaId;
};

#endif
