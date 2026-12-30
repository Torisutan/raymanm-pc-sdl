#ifndef NET_NETGAMELAN_HPP
#define NET_NETGAMELAN_HPP

#include "NET/netgamesocket.hpp"


bool NET_fn_bGetNetwork(unsigned long *p_ulAddress, unsigned long *p_ulMask);
bool NET_fn_bGetNetworkText(char *p_cAddress, char *p_cMask);
bool NET_fn_bMakeBroadcast(unsigned long ulAddress, unsigned long ulMask, char *p_cBroadcast);
bool NET_fn_bMakeBroadcastText(const char *szAddress, const char *szMask, char *p_cBroadcast);

class clLobbyLanSockets : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clLobbyLanSockets(void);
    ~clLobbyLanSockets();
    int   fn_iOpen(const char *szBroadcast, const char *szAddress, unsigned short uwPort);
    int   fn_iOpenPort(unsigned short uwPort);
    char *fn_p_cReceive(void);
    int   fn_iSend(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort);
    int   fn_iBroadcast(const char *p_cData, int iSize);

    char              m_a129_cBroadcast[129];
    char              m_a129_cAddress[129];
    unsigned short    m_uwPort;
    int               m_iUnknown108;
    clUDPSocket *m_poReceive;
    clUDPSocket *m_poReceiveBroadcast;     /* if NET_C_bBroadcastSocket */
    clUDPSocket *m_poBroadcast;
    clUDPSocket *m_poSend;
};

class clLobbyLan : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clLobbyLan(void);
    ~clLobbyLan();
    int            fn_iOpenSockets(void);
    bool           fn_bSetNetwork(const char *szAddress, const char *szMask);
    int            fn_iAskForGames(void);
    int            fn_iSendGame(const char *szAddress, unsigned short uwPort);
    int            fn_iSendWaiting(void);
    int            fn_iReceive(void);
    int            fn_iReadMessage(clDataList *po_Message);
    int            fn_iReadGame(clDataList *po_Message);
    int            fn_iStartAnnouncing(unsigned short uwPort, int iInterval);
    int            fn_iStopAnnouncing(void);
    int            fn_iSetGame(const char *szGameName, const char *szSessionName, const char *szParameters, int iNbMaxPlayers, int iReserved);
    int            fn_iSetGameFound(tdfnLanGame pfnGameFound);
    int            fn_iAnnounce(void);
    int            fn_iIsTimeToAnnounce(void);
    void           fn_vSetPort(unsigned short uwPort);
    void           fn_vSetBroadcastPort(unsigned short uwPort);
    char          *fn_p_cGetAddress(void);
    char          *fn_p_cGetMask(void);
    char          *fn_p_cGetBroadcast(void);
    unsigned short fn_uwGetPort(void);
    unsigned short fn_uwGetBroadcastPort(void);
    long long        fn_llMakeId(char *p_cId);
    char          *fn_p_cWriteList(clDataList *po_List, int *p_iSize);
    bool           fn_bReadList(const char *p_cData, clDataList *po_List);
    void           fn_vSetHeadSize(char *p_cHead, int iSize);
    unsigned short fn_uwGetHeadSize(const char *p_cHead);
    void           fn_vSetOnlineInlined(unsigned short uwOnline) { m_uwOnline = uwOnline; }

    clDataSerialize            *m_poSerialize;
    clLobbyLanSockets           *m_poSockets;
    clDataList                  m_oUnknown10;
    clPointerList<clDataList *> m_oToSend;
    clPointerList<clDataList *> m_oToBroadcast;
    char                        m_a33_cSessionName[33];
    char                        m_a33_cGameName[33];
    char                        m_a129_cGameAddress[129];
    unsigned short              m_uwGamePort;
    char                        m_a1025_cParameters[1025];
    int                         m_iNbPlayers;
    int                         m_iReserved1;
    int                         m_iNbMaxPlayers;
    int                         m_iReserved2;
    long long                     m_llNbIds;
    tdfnLanGame         m_pfnGameFound;
    char                        m_a129_cUnknown524[129];
    char                        m_a129_cAddress[129];
    char                        m_a129_cBroadcast[129];
    unsigned short              m_uwPort;
    unsigned short              m_uwBroadcastPort;
    char                        m_a129_cMask[129];
    unsigned short              m_uwOnline;
    long long                     m_llInterval;
    long long                     m_llElapsed;
    long long                     m_llTime;
    int                         m_bInterval;
};

#endif
