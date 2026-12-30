#ifndef NET_NETGAMEHOSTLISTS_HPP
#define NET_NETGAMEHOSTLISTS_HPP

#include "NET/netgamesocket.hpp"

class clGroup : public clPointerList<unsigned short *>
{
public:
    clGroup(unsigned char ucId);
    bool fn_bAdd(unsigned short uwId);
    bool fn_bRemove(unsigned short uwId);
    unsigned short fn_uwGetId(unsigned short uwIndex);
    bool fn_bHas(unsigned short uwId);
    void fn_vPrint(void);
    bool fn_bEmpty(void);
    unsigned char m_ucId;
};

class clPlayer : public clPointerList<clGroup *>
{
public:
    clPlayer(const char *szName, unsigned short uwId, bool bInvisible);
    ~clPlayer();
    bool fn_bCreateGroup(unsigned char ucGroup);
    bool fn_bAddToGroup(unsigned char ucGroup, unsigned short uwId);
    bool fn_bRemoveFromGroup(unsigned char ucGroup, unsigned short uwId);
    bool fn_bEmptyGroup(unsigned char ucGroup);
    unsigned short fn_uwGetGroupId(unsigned char ucGroup, unsigned short uwIndex);
    clGroup *fn_poFindGroup(unsigned char ucGroup);
    void fn_vPrintGroups(void);
    char           m_a16_cName[16];
    unsigned short m_uwId;
    char          *m_p_cUnknown20;
    int            m_iUnknown24;
    char          *m_p_cUnknown28;
    int            m_iUnknown2C;
    bool           m_bInvisible;
};

class clPlayerList : public clConnectList
{
public:
    clPlayerList(int iFlags, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout) : clConnectList(iFlags, iKeepAliveTime, ucSender, ucReceiver, iTimeout) { m_uwNb = 0; }
    typedef clPointerList<clPlayer *> tPlayers;
    unsigned short fn_uwListen(unsigned short uwPort);
    bool fn_bSendToPlayer(unsigned short uwPlayer, unsigned char ucType, unsigned short uwSender, unsigned char ucPriority, const char *p_cData, int iSize);
    bool fn_bForwardToPlayer(unsigned short uwPlayer, clGameMessage *po_Message);
    bool fn_bSendToAll(unsigned short uwSender, unsigned char ucType, unsigned char ucPriority, const char *p_cData, int iSize);
    bool fn_bForwardToOthers(unsigned short uwSender, clGameMessage *po_Message);
    bool fn_bSendToGroup(unsigned short uwSender, unsigned char ucGroup, unsigned char ucType, unsigned char ucPriority, const char *p_cData, int iSize);
    bool fn_bAddPlayer(const char *szName, unsigned short uwId, bool bInvisible);
    bool fn_bRemovePlayer(unsigned short uwId);
    bool fn_bGetPlayer(int iPlayer, char *szName, unsigned short *p_uwId);
    bool fn_bGetPlayerName(unsigned short uwId, char *szName);
    bool fn_bGetPlayerId(const char *szName, unsigned short *p_uwId);
    bool fn_bHasPlayer(unsigned short uwId);
    bool fn_bIsInvisible(unsigned short uwId);
    unsigned short fn_uwGetFirstPlayer(void);
    bool fn_bCreateGroup(unsigned short uwId, unsigned char ucGroup);
    bool fn_bAddToGroup(unsigned short uwId, unsigned char ucGroup, unsigned short uwOther);
    bool fn_bRemoveFromGroup(unsigned short uwId, unsigned char ucGroup, unsigned short uwOther);
    bool fn_bEmptyGroup(unsigned short uwId, unsigned char ucGroup);
    clPlayer *fn_poFindPlayer(unsigned short uwId);
    clPlayer *fn_poFindPlayerNamed(const char *szName);
    void fn_vPrintGroups(unsigned short uwId);
    tPlayers       m_oPlayers;
    unsigned short m_uwPort;
    unsigned short m_uwNb;
};

class clProcArg : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clProcArg(int iType, int iSize) { m_iType = iType; m_iSize = iSize; }
    void fn_vPrint(void);
    int m_iType;
    int m_iSize;
};

class clProcArgList : public clPointerList<clProcArg *>
{
public:
    clProcArgList(void) {}
    void fn_vAdd(int iType, int iSize);
    void fn_vPrint(void);
};

class clStoredProc : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clStoredProc(const char *szName);
    ~clStoredProc()
    {
        if (m_poArgs)
            delete m_poArgs;
    }
    void fn_vAddArg(int iType, int iSize);
    void fn_vPrint(void);
    char           m_a32_cName[32];
    int            m_iNbArgs;
    clProcArgList *m_poArgs;
};

class clStoredProcList : public clPointerList<clStoredProc *>
{
public:
    clStoredProcList(void) {}
    clStoredProc *fn_poAdd(const char *szName);
    void fn_vPrint(void);
};

class clScore : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clScore(unsigned short uwId, const char *p_cData, int iSize);
    ~clScore();
    void fn_vSet(const char *p_cData, int iSize);
    unsigned short m_uwId;
    char          *m_p_cData;
    int            m_iSize;
};

class clPlayerInfo : public clPointerList<clScore *>
{
public:
    clPlayerInfo(unsigned short uwId, const char *szName);
    bool  fn_bSetScore(unsigned short uwId, const char *p_cData, int iSize);
    bool  fn_bRemoveScore(unsigned short uwId);
    char *fn_p_cGetAgreedScore(int *p_iSize);
    unsigned short m_uwId;
    char           m_a16_cName[16];
    int            m_iTime;
};

class CUnknown00561340
{
public:
    CUnknown00561340(void) {}
    ~CUnknown00561340() {}
};

class clScoreList : public clPointerList<clPlayerInfo *>
{
public:
    clScoreList(void);
    bool  fn_bAddPlayer(unsigned short uwId, const char *szName);
    bool  fn_bPlayerLeft(unsigned short uwId);
    bool  fn_bSetScore(unsigned short uwPlayer, unsigned short uwId, const char *p_cData, int iSize);
    bool  fn_bEmpty(void);
    char *fn_p_cGetFinishedPlayer(char *szName, int *p_iSize);
    char *fn_p_cGetScore(unsigned short uwId, int *p_iSize);
    clPlayerInfo *fn_poFindPlayer(unsigned short uwId);
    void  FUN_00402EA0(void);
    CUnknown00561340 m_oUnknownC;
    int m_iNb;
};

class clExpectedPlayer : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clExpectedPlayer(const char *szName);
    char m_a16_cName[16];
    int  m_iUnknown14;
};

class clExpectedPlayers : public clPointerList<clExpectedPlayer *>
{
public:
    clExpectedPlayers(void) {}
    bool fn_bIsExpected(const char *szName);
};

#endif
