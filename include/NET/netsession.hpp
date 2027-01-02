#ifndef NET_NETSESSION_HPP
#define NET_NETSESSION_HPP

#include <stddef.h>

#include <math.h>
#include "NET/netbits.hpp"

extern "C"
{
#include "GAM.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/Actions/MSNet.h"
#include "HMU.h"
}

/* the network objects live in the memory of the network code */
struct tdstClientNumber
{
    tdstClientNumber(unsigned int ulValue) : m_ulValue(ulValue) {}
    unsigned int m_ulValue;
};

class CNetOptions
{
public:
    CNetOptions(void);
    ~CNetOptions();
    int   fn_iGetFramesToSkip(void);
    void  fn_vSetAddress(const char *szText);
    char *fn_szGetAddress(void);
    int   fn_iGetPort(void);
    void  fn_vSetMaxPlayers(char cValue);
    char  fn_cGetMaxPlayers(void);
    char *fn_szGetPlayerName(void);
    void  fn_vSetPlayerName(const char *szText);
    void  fn_vSetHost(char cValue);
    int   fn_iGetMode(void);
    void  fn_vSetMode(int iMode);
    void  fn_vReset(void);
    void  fn_vCloseMode(int iMode);
    void  fn_vOpenMode(int iMode);
    bool  fn_bOpenSession(void);
    void  fn_vNewSession(void);
    bool  fn_bWaitForSession(void);
    void  fn_vCloseSession(void);
    void  fn_vSetSessionChosen(int iChosen);
    void  fn_vSetPort(int iPort);
    int  m_iMode;
    char m_cMaxPlayers;
    char m_szAddress[35];
    int  m_iPort;
    char m_szPlayerName[128];
    int  m_iFramesToSkip;
    char m_cHost;
    char m_cSessionChosen;
    char m_szOwnAddress[1];
};
CNetOptions *NET_fn_poGetOptions(void);

class CLanGame
{
public:
    NET_M_NewDelete
    bool fn_bGetParameter(const char *szName, tdNetString &r_oValue);
    char *fn_szGetAddress(void) { return (char *)m_oAddress.c_str(); }
    tdNetString m_oName;
    int         m_iNbMaxPlayers;
    int         m_iNbPlayers;
    tdNetString m_oAddress;
    tdNetString m_oHost;
    tdNetString m_oParameters;
    int         m_iPort;
    unsigned int m_ulTimeHeard;
};

struct tdstGameParameter
{
    NET_M_NewDelete
    tdNetString m_oName;
    tdNetString m_oValue;
};

extern class CNetService *NET_g_poService;

class CNetService
{
public:
    NET_M_NewDelete
    CNetService(void) { NET_g_poService = this; }
    virtual ~CNetService() { NET_g_poService = NULL; }
    virtual void fv_vUpdate(void) = 0;
    virtual void fv_vConnect(char *szAddress, unsigned short uwPort, char *szName, char *szPassword) = 0;
    virtual void fv_vDisconnect(void) = 0;
    virtual void fv_vSessionOpening(void) = 0;
    virtual void fv_vSessionClosed(void) = 0;
    virtual bool fv_bGetEvent(int *p_iType, int *p_iValue, tdNetString *p_oText) = 0;
};

class CLanService : public CNetService
{
public:
    NET_M_NewDelete
    CLanService(void);
    virtual ~CLanService();
    virtual void fv_vUpdate(void);
    virtual void fv_vConnect(char *szAddress, unsigned short uwPort, char *szName, char *szPassword) {}
    virtual void fv_vDisconnect(void) {}
    virtual void fv_vSessionOpening(void) {}
    virtual void fv_vSessionClosed(void) {}
    virtual bool fv_bGetEvent(int *p_iType, int *p_iValue, tdNetString *p_oText);
    void                 fn_vAddGame(CLanGame *po_Game) { m_oGames.push_back(po_Game); }
    void                 fn_vRemoveGame(CLanGame *po_Game);
    void                 fn_vGetOwnGame(CLanGame *po_Game);
    void                 fn_vClear(void);
    int                  fn_iSearchGames(void);
    void                 fn_vAskAddresses(void);
    CLanGame    *fn_poFindGame(const char *szName);
    int                  fn_iStopAnnouncing(void);
    void                 fn_vAnnounce(char *szText1, char *szText2, int iNbPlayers);
    void                 fn_vSetParameter(char *szName, char *szValue);
    void                 fn_vSendParameters(void);
    bool                 fn_bIsFar(CLanGame *po_Game);
    void                 fn_vSetJoinedParameters(const char *szParameters);
    tdstGameParameter *fn_p_stFindParameter(const char *szName);
    tdNetString                           m_oOwnAddress;
    tdNetString                           m_oAddresses;    /* of the settings */
    unsigned int                          m_ulTimeAsked;
    int                                   m_iPort;
    CNetVector<CLanGame *>    m_oGames;
    tdNetString                           m_oSessionName;
    tdNetString                           m_oGameName;
    tdNetString                           m_oParametersText;
    CNetVector<tdstGameParameter *> m_oParameters;
    bool                                  m_bAnnounced;
    tdNetString                           m_oJoined;       /* the address in the list of the game joined */
    int                                   m_iNbMaxPlayers;
};

class CNetNumber
{
public:
    CNetNumber(void) : m_ulNumber(0) {}
    CNetNumber(unsigned int ulFlag);
    operator unsigned int() const { return m_ulNumber; }
    unsigned int m_ulNumber;
};

class CSlotType
{
public:
    CSlotType(unsigned int ulNumber) : m_ulType(ulNumber) {}
    operator unsigned int() const { return m_ulType; }
    unsigned int m_ulType;
};

struct tdstReliableMessage
{
    tdstReliableMessage(const CNetNumber &r_oType, class CBitWriter *po_Bits) : m_oType(r_oType), m_po_Bits(po_Bits) {}
    CNetNumber        m_oType;
    class CBitWriter *m_po_Bits;
    void fn_vCopyBits(void);
};

struct tdstUnreliableMessage
{
    tdstUnreliableMessage(const CNetNumber &r_oType, class CBitWriter *po_Bits, const CNetNumber &r_oPriority, unsigned int ulLife)
        : m_oType(r_oType), m_po_Bits(po_Bits), m_oPriority(r_oPriority), m_oLife(ulLife)
    {
    }
    CNetNumber        m_oType;
    class CBitWriter *m_po_Bits;
    CNetNumber        m_oPriority;
    CBitNumber<4>  m_oLife;
    void fn_vCopyBits(void);
};

typedef CBitNumber<24> CMessageNumber;

/* messages of one packet; a longer message is never sent */
enum { NET_C_ulMaxPacketBits = 0x2000 };

class CReliableLink
{
public:
    void fn_vAddMessage(const tdstReliableMessage &r_stMessage) { m_oReliable.push_back(r_stMessage); }
    void fn_vAddMessage(const tdstUnreliableMessage &r_stMessage) { m_oUnreliable.push_back(r_stMessage); }
    CReliableLink(void);
    virtual ~CReliableLink();
    virtual void fv_vSendPacket(class CBitWriter *po_Bits) = 0;
    virtual void fv_vSendGuaranteedPacket(class CBitWriter *po_Bits) = 0;
    virtual void fv_vReceiveMessage(unsigned int ulType, class CBitReader *po_Bits) = 0;
    unsigned int  fn_ulGetTime(void);
    void          fn_vReset(void);
    void          fn_vSendMessages(void);
    void          fn_vCountSentBits(class CBitWriter *po_Bits);
    void          fn_vRemoveReceived(CMessageNumber oNumber);
    void          fn_vReadPacket(class CBitReader *po_Bits);
    unsigned int  fn_ulGetPing(void);
    double fn_dGetReceiveRate(void);
    double fn_dGetRepeatedPercent(void);
    double fn_dGetSendRate(void);
    CNetVector<tdstReliableMessage>  m_oReliable;
    CNetVector<tdstUnreliableMessage>  m_oUnreliable;
    CMessageNumber m_oNbAcknowledged;
    CMessageNumber m_oNbReceived;
    unsigned int m_ulLastTimeReceived;
    unsigned int m_ulClockOffset;
    unsigned int m_ulRoundTrip;
    unsigned int m_ulSendPeriod;
    unsigned int m_ulLastSend;
    unsigned int m_ulPingSum;
    unsigned int m_ulNbPings;
    unsigned int m_ulPingStart;
    unsigned int m_ulNbBitsReceived;
    unsigned int m_ulNbBitsRepeated;
    unsigned int  m_ulReceiveStart;
    double        m_dReceiveRate;
    unsigned int  m_ulReceiveLastRead;
    unsigned int m_ulSendLastRead;
    unsigned int m_ulNbBitsSent;
    unsigned int  m_ulSendStart;
    double        m_dSendRate;
};

struct tdstDeleteSecond
{
    template <class T> void operator()(T &r_oPair) { delete r_oPair.second; }
};

template <class M> inline void fn_vDeleteAll(M &r_oMap)
{
    std::for_each(r_oMap.begin(), r_oMap.end(), tdstDeleteSecond());
}

class CClient
{
public:
    NET_M_NewDelete
    CClient(const char *szName) : m_oName(szName), m_ulClient(0), m_ulPlayer(0) {}
    virtual ~CClient() {}
    void fn_vSetNumbers(unsigned int ulClient, unsigned int ulPlayer);
    tdNetString  m_oName;
    unsigned int m_ulClient;
    unsigned int m_ulPlayer;
};

class CSession;

class CWay
{
public:
    NET_M_NewDelete
    CWay(void) : m_poSession(NULL) {}
    virtual ~CWay() {}
    virtual void fv_vOpen(CSession *po_Session) { m_poSession = po_Session; }
    virtual void fv_vClose(void) { m_poSession = NULL; }
    virtual void fv_vStartConnection(void) = 0;
    virtual bool fv_bConnect(void) = 0;
    virtual void fv_vUpdate(void) = 0;
    virtual void fv_vDisconnect(void) = 0;
    virtual void fv_vRemoveClient(unsigned int ulPlayer) {}
    virtual void fv_vSend(class CBitWriter *po_Bits) {}
    virtual void fv_vSendGuaranteed(class CBitWriter *po_Bits) {}
    virtual void fv_vSendTo(unsigned int ulPlayer, class CBitWriter *po_Bits) {}
    virtual void fv_vSendGuaranteedTo(unsigned int ulPlayer, class CBitWriter *po_Bits) {}
    void fn_vReceive(unsigned int ulPlayer, class CBitReader *po_Bits);
    void fn_vSetName(const char *szName) { m_oName = szName; }
    CSession *m_poSession;
    tdNetString      m_oName;
};

class CSession
{
public:
    NET_M_NewDelete
    CSession(CWay *po_Way);
    virtual ~CSession();
    virtual int fv_lGetRank(unsigned int ulPlayer);
    virtual CClient *fv_poGetClient(unsigned int ulPlayer);
    virtual bool fv_bIsConnected(unsigned int ulPlayer);
    virtual int fv_lGetClientID(void) { return m_ulClientID; }
    virtual int fv_lGetPlayerID(void);
    virtual void fv_vSetPlayerID(unsigned int ulPlayer);
    virtual int fv_lGetPlayerOfClient(unsigned int ulPlayer);
    virtual int fv_lGetClientOfPlayer(unsigned int ulPlayer);
    virtual bool fv_bIsMaster(void) { return m_bMaster; }
    virtual int fv_lGetPing(void) { return 0; }
    virtual int fv_iConnect(void);
    virtual bool fv_bDisconnect(void);
    virtual void fv_vUpdate(unsigned int ulTime, bool bSend);
    virtual int fv_lGetTime(void) = 0;
    virtual void fv_vAddClient(unsigned int ulPlayer, const char *szName);
    virtual CClient *fv_poNewClient(unsigned int ulPlayer, const char *szName);
    virtual void fv_vRemoveClient(unsigned int ulPlayer);
    virtual void fv_vConnectionLost(void);
    virtual void fv_vReceive(unsigned int ulPlayer, class CBitReader *po_Bits) = 0;
    virtual void fv_vAddAdministrator(unsigned int ulPlayer) {}
    virtual void fv_vRemoveAdministrator(unsigned int ulPlayer) {}
    virtual void fv_vDisconnecting(void) {}
    virtual void fv_vClear(void);
    void fn_vAddNumberedClient(unsigned int ulClient, unsigned int ulPlayer, const char *szName);
    CWay *fn_poGetWay(void) { return m_poWay; }
    int               m_iState;
    unsigned int      m_ulClientID;
    unsigned int      m_ulPlayerID;
    bool              m_bMaster;
    CWay *m_poWay;
    CNetMap<unsigned int, CClient *> m_oClients;
};

class CPort;

class CClientSession : public CSession, public CReliableLink
{
public:
    CClientSession(CWay *po_Way);
    virtual ~CClientSession();
    virtual int fv_lGetPing(void);
    virtual void fv_vUpdate(unsigned int ulTime, bool bSend);
    virtual int fv_lGetTime(void);
    virtual CClient *fv_poNewClient(unsigned int ulPlayer, const char *szName);
    virtual void fv_vReceive(unsigned int ulPlayer, class CBitReader *po_Bits);
    virtual void fv_vConnectionLost(void);
    virtual void fv_vClear(void);
    virtual void fv_vSendPacket(class CBitWriter *po_Bits);
    virtual void fv_vSendGuaranteedPacket(class CBitWriter *po_Bits);
    virtual void fv_vReceiveMessage(unsigned int ulType, class CBitReader *po_Bits);
    void fn_vAddPort(unsigned int ulType, CPort *po_Message);
    CNetMap<unsigned int, CPort *> m_oPorts;
};

struct tdstSection
{
    tdstSection(const CNetNumber &r_oNbBits, unsigned int ulFlags, unsigned int ulPriority)
        : m_oNbBits(r_oNbBits), m_ulFlags(ulFlags), m_ulPriority(ulPriority)
    {
    }
    CNetNumber m_oNbBits;
    unsigned int     m_ulFlags;
    unsigned int     m_ulPriority;
};

class CNetGroups
{
public:
    NET_M_NewDelete
    CNetGroups(void);
    CNetGroups(unsigned int ulFlags) : m_ulFlags(ulFlags) {}
    CNetGroups operator&(const CNetGroups &r_oOther) const
    {
        CNetGroups oFlags(m_ulFlags & r_oOther.m_ulFlags);

        return oFlags;
    }
    void fn_vRemoveDefault(void)
    {
        CNetGroups oDefault;

        oDefault.m_ulFlags = ~oDefault.m_ulFlags;
        m_ulFlags &= oDefault.m_ulFlags;
    }
    unsigned int m_ulFlags;
};

struct tdstSlotDescription
{
    NET_M_NewDelete
    tdstSlotDescription(unsigned int ulKind, CNetGroups oFlags);
    int fn_iAddSection(unsigned int ulNbBits, unsigned int ulFlags, unsigned int ulPriority);
    unsigned int                             m_ulKind;
    CNetGroups                         m_oFlags;
    CNetVector<tdstSection> m_oSections;
};

class CSlot
{
public:
    NET_M_NewDelete
    CSlot(void);
    CSlot(unsigned int ulType, unsigned int ulId);
    virtual ~CSlot() {}
    virtual void fv_vCreated(void) = 0;
    virtual void fv_vReadSection(CNetNumber oVar, class CBitReader *po_Bits) = 0;
    virtual bool fv_bDelete(bool bByOwner) = 0;
    virtual void fv_vOwnerChanged(void) = 0;
    virtual void fv_vUpdate(unsigned int ulTime) = 0;
    virtual void fv_vWriteSection(CNetNumber oVar, class CBitWriter *po_Bits) = 0;
    void fn_vDelete(void);
    void fn_vSendDelete(void);
    void fn_vCreateNamed(CNetNumber oType, CNetNumber oMode, class CNetGroups &r_oFlags, const char *szName);
    void fn_vWriteAllSections(class CBitWriter *po_Bits);
    void fn_vCreate(CNetNumber oType, CNetNumber oMode, class CNetGroups &r_oFlags, class CBitWriter *po_Bits);
    void fn_vSendSection(CNetNumber oVar);
    void fn_vTakeOwnership(void);
    void fn_vGiveUpOwnership(void);
    int  fn_iSetOwner(int lPlayer);
    void fn_vOwnerReceived(int lPlayer);
    void fn_vUpdateOwner(void);
    tdstSlotDescription *fn_p_stGetDescription(void);
    unsigned int         m_ulId;
    int                  m_iState;
    int                  m_lOwner;
    bool                 m_bDeleteWhenAccepted;
    unsigned int         m_ulTime;
    unsigned int         m_ulType;
    tdstSlotDescription *m_p_stDescription;
    int                  m_iUnread;             /* updates until the scripts have seen what was received last */
    bool                 m_bOwnerWaits;
};

class CSharedVarList
{
public:
    NET_M_NewDelete
    CSharedVarList(unsigned int ulType, unsigned int ulKind) : m_oType(ulType), m_p_stDescription(new tdstSlotDescription(ulKind, 0)) {}
    unsigned int fn_ulGetNbBits(void);
    void fn_vWrite(class CBitWriter *po_Bits);
    void fn_vRead(class CBitReader *po_Bits);
    void fn_vSendChanged(CSlot *po_Object, unsigned int ulTime);
    void fn_vSendLastChanges(CSlot *po_Object);
    void fn_vUpdate(void);
    void fn_vAdd(class CSharedVar *po_Var);
    void fn_vSetSectionOf(unsigned int ulVarId, unsigned int ulIndex) { m_oSectionOf[ulVarId] = ulIndex; }
    class CSharedVar *fn_poGetVar(unsigned int ulVarId);
    CSlotType                        m_oType;
    std::unique_ptr<tdstSlotDescription>     m_p_stDescription;
    CNetVector<class CSharedVar *>  m_oVars;
    CNetMap<unsigned int, unsigned int> m_oSectionOf;
};

class CPersoSlot : public CSlot
{
public:
    CPersoSlot(CSharedVarList *po_Vars, HIE_tdxHandleToSuperObject hPerso);
    CPersoSlot(unsigned int ulType, unsigned int ulId, class CBitReader *po_Bits);
    virtual ~CPersoSlot();
    virtual void fv_vCreated(void) {}
    virtual void fv_vReadSection(CNetNumber oVar, class CBitReader *po_Bits);
    virtual void fv_vOwnerChanged(void) {}
    virtual void fv_vUpdate(unsigned int ulTime);
    virtual void fv_vWriteSection(CNetNumber oVar, class CBitWriter *po_Bits);
    virtual void fv_vAttach(CSharedVarList *po_Vars, struct tdstEngineObject_ *p_stObject);
    bool                     fn_bWasVarUpdated(int lVarId);
    void                     fn_vReadVars(class CBitReader *po_Bits);
    class CDeadReckoningVar  *fn_poGetDeadReckoning(unsigned int ulVarId);
    void                     fn_vRelease(void);
    bool                     fn_bIsDescribed(void) { return m_p_stObject && m_poVars; }
    struct tdstEngineObject_ *fn_p_stGetObject(void);
    CSharedVarList         *m_poVars;
    struct tdstEngineObject_ *m_p_stObject;
    bool                      m_bUpdated;
};

struct CAlwaysSlot : public CPersoSlot
{
public:
    CAlwaysSlot(CSharedVarList *po_Vars, HIE_tdxHandleToSuperObject hPerso);
    CAlwaysSlot(unsigned int ulType, unsigned int ulId, class CBitReader *po_Bits);
    virtual ~CAlwaysSlot();
    virtual bool fv_bDelete(bool bByOwner);
    virtual void fv_vAttach(CSharedVarList *po_Vars, struct tdstEngineObject_ *p_stObject);
    unsigned char *m_p_ucData;
    unsigned int   m_uiNbBytes;
    int            m_lAlways;
};

class CNamedPersoSlot : public CPersoSlot
{
public:
    CNamedPersoSlot(CSharedVarList *po_Vars, HIE_tdxHandleToSuperObject hPerso);
    virtual bool fv_bDelete(bool bByOwner);
};

/* a slot that cannot be made here: it is left out */
class CSlaveSlotFactoryException
{
};

class CPort
{
public:
    void fn_vSetSession(CClientSession *po_Session) { m_poSession = po_Session; }
    void fn_vSetPortID(unsigned int ulType) { m_iPortID = ulType; }
    NET_M_NewDelete
    CPort(void) : m_poSession(NULL), m_ulLastUpdate(0), m_ulPeriod(100) {}
    virtual void fv_vUpdate(unsigned int ulTime) {}
    virtual void fv_vReceive(class CBitReader *po_Bits) = 0;
    virtual void fv_vReset(void) = 0;
    virtual ~CPort() {}
    bool fn_bIsTimeToUpdate(unsigned int ulTime);
    void fn_vSendUnreliable(class CBitWriter *po_Bits, unsigned int ulPriority, unsigned int ulLife);
    void fn_vSendReliable(class CBitWriter *po_Bits);
    int               m_iPortID;
    CClientSession *m_poSession;
    unsigned int      m_ulLastUpdate;
    unsigned int      m_ulPeriod;
};

class CSlaveSlotFactory
{
public:
    NET_M_NewDelete
    virtual ~CSlaveSlotFactory() {}
    virtual CSlot *fv_poNewSlot(unsigned int ulType, unsigned int ulId, class CBitReader *po_Bits) = 0;
};

class CAlwaysSlotFactory : public CSlaveSlotFactory
{
public:
    virtual CSlot *fv_poNewSlot(unsigned int ulType, unsigned int ulId, class CBitReader *po_Bits);
};

class CSlotPort : public CPort
{
public:
    CSlotPort(void);
    virtual void fv_vUpdate(unsigned int ulTime);
    virtual void fv_vReceive(class CBitReader *po_Bits);
    virtual void fv_vReset(void);
    virtual ~CSlotPort();
    void                 fn_vAddSlot(unsigned int ulId, CSlot *po_Object);
    CNetNumber     fn_oAddWaitingSlot(CSlot *po_Object);
    void                 fn_vRemoveSlot(CBitNumber<16> oId);
    CNetMap<unsigned int, CSlot *>::iterator fn_oFindSlot(const CNetNumber &r_oId) { return m_oSlots.find(r_oId.m_ulNumber); }
    CNetMap<unsigned int, CSlaveSlotFactory *>::iterator fn_oFindFactory(const CNetNumber &r_oId) { return m_oFactories.find(r_oId.m_ulNumber); }
    CNetMap<CNetNumber, CSlot *>::iterator fn_oFindWaitingSlot(const CNetNumber &r_oId) { return m_oWaitingSlots.find(r_oId); }
    void                 fn_vAddFactory(CNetNumber oKind, CSlaveSlotFactory *po_Factory);
    bool                 fn_bIsNewType(CSlotType oType);
    void                 fn_vAddType(CSlotType oType, tdstSlotDescription *p_stType);
    tdstSlotDescription *fn_p_stGetDescriptionOf(unsigned int ulType);
    void                 fn_vReadNewSlot(class CBitReader *po_Bits);
    void                 fn_vReadSlotAccepted(class CBitReader *po_Bits);
    void                 fn_vReadAllSections(class CBitReader *po_Bits);
    void                 fn_vReadSection(class CBitReader *po_Bits);
    void                 fn_vReadDelete(class CBitReader *po_Bits);
    void                 fn_vReadType(class CBitReader *po_Bits);
    void                 fn_vReadOwner(class CBitReader *po_Bits);
    CNetMap<unsigned int, CSlot *>    m_oSlots;
    CNetMap<unsigned int, CSlaveSlotFactory *>    m_oFactories;
    CNetMap<CNetNumber, CSlot *>    m_oWaitingSlots;
    CNetMap<CSlotType, tdstSlotDescription *> m_oDescriptions;
    CNetNumber                                m_oLastNumber;
};

class CPersoPort : public CSlotPort
{
public:
    CPersoPort(void);
    virtual ~CPersoPort();
    virtual void fv_vReceive(class CBitReader *po_Bits);
    void  fn_vCloseLevel(void);
    void  fn_vNextLevel(void);
    void  fn_vRestartLevel(void);
    CPersoSlot *fn_poGetPersoSlot(unsigned int ulId);
    bool  fn_bStartDescription(HIE_tdstSuperObject *hPerso);
    void  fn_vAddVar(HIE_tdstSuperObject *hPerso, class CSharedVar *po_Var);
    class CSharedVar *fn_poGetVar(HIE_tdstSuperObject *hPerso, unsigned char ucVarId);
    void  fn_vEndDescription(HIE_tdstSuperObject *hPerso);
    void  fn_vNewSlot(HIE_tdstSuperObject *hPerso, CSharedVarList *po_Vars);
    void  fn_vInitPerso(HIE_tdstSuperObject *hPerso, bool bAlways);
    CSharedVarList    *m_poVars;
    HIE_tdstSuperObject *m_hPerso;
    CPersoSlot    *m_poNewAlways;
    bool           m_bLevelClosed;  /* nothing is shared before the next level begins */
    bool           m_bDeaf;         /* what comes still belongs to the old one */
};

class CTextPort : public CPort
{
public:
    CTextPort(void);
    virtual void fv_vUpdate(unsigned int ulTime) {}
    virtual void fv_vReset(void) {}
    virtual ~CTextPort();
    virtual void fv_vSendText(char *szText);
};

class CChatPort : public CTextPort
{
public:
    CChatPort(void);
    virtual void fv_vReceive(class CBitReader *po_Bits);
    virtual ~CChatPort();
    virtual void fv_vSendText(char *szText);
};

inline CSharedVar *CSharedVarList::fn_poGetVar(unsigned int ulVarId)
{
    return m_oVars[m_oSectionOf[ulVarId]];
}

extern CPersoPort *NET_g_poPersoPort;
extern CChatPort *NET_g_poChatPort;
extern CSession *NET_g_poSession;
extern CSlotPort *NET_g_poSlotPort;
extern CClientSession *NET_g_poClientSession;

extern CNetOptions *NET_g_poOptions;

unsigned int NET_fn_ulGetTicks(void);
void NET_fn_vThrowError(const char *szText);
void NET_fn_vThrowErrorNumber(int iError);
void NET_fn_vThrowError(const char *szText);
extern "C" bool NET_fn_bLibraryInit(char *szText);
extern "C" bool NET_fn_bLibraryClose(void);

#endif
