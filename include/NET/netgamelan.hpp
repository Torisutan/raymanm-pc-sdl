#ifndef NET_NETGAMELAN_HPP
#define NET_NETGAMELAN_HPP

#include "NET/netgamesocket.hpp"

/* a network of this computer; both in network order */
struct tdstNetwork
{
    unsigned int m_ulAddress;
    unsigned int m_ulMask;
};

#define NET_C_iMaxNetworks 16

int  NET_fn_iGetNetworks(tdstNetwork *a_stNetworks, int iMax);  /* those in use, without the computer itself */
bool NET_fn_bGetNetwork(unsigned int *p_ulAddress, unsigned int *p_ulMask);
void NET_fn_vGetOwnAddress(char *p_cAddress);
void NET_fn_vGetAddressFor(const char *szPeer, char *p_cAddress);

/* the sockets of the list in one network */
class clLobbyLanSockets : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clLobbyLanSockets(void);
    ~clLobbyLanSockets();
    int   fn_iOpen(const tdstNetwork *p_stNetwork, unsigned short uwPort);
    int   fn_iOpenPort(unsigned short uwPort);
    char *fn_p_cReceive(int *p_iSize, unsigned int *p_ulAddress, unsigned short *p_uwPort);
    int   fn_iSend(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort);
    int   fn_iSendFromPort(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort);
    int   fn_iBroadcast(const char *p_cData, int iSize);

    char              m_a129_cBroadcast[129];
    char              m_a129_cAddress[129];
    unsigned short    m_uwPort;
    clUDPSocket      *m_poReceive;
    clUDPSocket      *m_poReceiveBroadcast;     /* if NET_C_bBroadcastSocket */
    clUDPSocket      *m_poBroadcast;
    clUDPSocket      *m_poSend;
};

/* messages of the LAN list */
enum
{
    eLan_AskForGames = 4,
    eLan_AskForGames2 = 5,
    eLan_Game = 6
};

class clLobbyLan : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clLobbyLan(void);
    ~clLobbyLan();
    int            fn_iOpenSockets(void);
    int            fn_iAskForGames(void);
    int            fn_iAskAddress(const char *szAddress);
    clDataList    *fn_poMakeAsk(const char *szAddress, unsigned short uwPort);
    clDataList    *fn_poMakeGame(const char *szAddress);
    void           fn_vSendTo(clDataList *po_Message, const char *szAddress, unsigned short uwPort);
    void           fn_vBroadcast(clDataList *po_Message, int iNetwork);
    int            fn_iSendGame(const char *szAddress, unsigned short uwPort);
    int            fn_iSendWaiting(void);
    int            fn_iSendFrom(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort);
    int            fn_iReceive(void);
    int            fn_iReadMessage(clDataList *po_Message, char *szHost, char *szFrom, unsigned short uwFromPort);
    int            fn_iReadGame(clDataList *po_Message, char *szHost, char *szFrom);
    int            fn_iStartAnnouncing(unsigned short uwPort, int iInterval);
    int            fn_iStopAnnouncing(void);
    int            fn_iSetGame(const char *szGameName, const char *szSessionName, const char *szParameters, int iNbMaxPlayers, int iReserved);
    int            fn_iSetGameFound(tdfnLanGame pfnGameFound);
    int            fn_iAnnounce(void);
    int            fn_iIsTimeToAnnounce(void);
    void           fn_vSetBroadcastPort(unsigned short uwPort);
    long long      fn_llMakeId(char *p_cId, const char *szAddress);
    char          *fn_p_cWriteList(clDataList *po_List, int *p_iSize);
    bool           fn_bReadList(const char *p_cData, int iSize, clDataList *po_List);

    clDataSerialize            *m_poSerialize;
    clLobbyLanSockets          *m_a_poSockets[NET_C_iMaxNetworks];
    int                         m_iNbNetworks;
    unsigned int                m_uiHost;       /* by chance: the same host in all its networks */
    clPointerList<clDataList *> m_oToSend;
    clPointerList<clDataList *> m_oToBroadcast;
    char                        m_a33_cSessionName[33];
    char                        m_a33_cGameName[33];
    unsigned short              m_uwGamePort;
    char                        m_a1025_cParameters[1025];
    int                         m_iNbPlayers;
    int                         m_iReserved1;
    int                         m_iNbMaxPlayers;
    int                         m_iReserved2;
    long long                   m_llNbIds;
    tdfnLanGame                 m_pfnGameFound;
    unsigned short              m_uwPort;
    unsigned short              m_uwBroadcastPort;
    unsigned short              m_uwOnline;
    long long                   m_llInterval;
    long long                   m_llElapsed;
    long long                   m_llTime;
    int                         m_bInterval;
};

#endif
