#ifndef NET_NETGAMESOCKET_HPP
#define NET_NETGAMESOCKET_HPP

#include "NET/netgame.hpp"
#include <time.h>


class clInternetSocket : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clInternetSocket(void);
    virtual ~clInternetSocket() {}
    virtual bool fv_bCreate(int iType, int iProtocol, int iFamily);
    virtual bool fv_bBind(unsigned short uwPort, const tString &r_oAddress);
    virtual bool fv_bBindAddress(const struct sockaddr *p_stAddress, int iSize);
    virtual bool FUN_00555490(unsigned short uwPort, const char *szAddress);
    virtual bool fv_bListen(int iBacklog);
    virtual bool fv_bAccept(clInternetSocket *po_Socket, tString *po_Address, unsigned short *p_uwPort);
    virtual bool FUN_005555B0(clInternetSocket *po_Socket, struct sockaddr *p_stAddress, int *p_iSize);
    virtual bool fv_bConnect(const tString &r_oAddress, unsigned short uwPort);
    virtual bool FUN_00555780(const struct sockaddr *p_stAddress, int iSize);
    virtual bool FUN_00555720(const char *szAddress, unsigned short uwPort);
    virtual int  FUN_00555900(const tBytes &r_oData, int iFlags);
    virtual int  fv_iSend(const char *p_cData, int iSize, int iFlags);
    virtual int  FUN_00555AB0(const tBytes &r_oData, const struct sockaddr *p_stAddress, int iAddressSize, int iFlags);
    virtual int  FUN_00555A10(const tBytes &r_oData, const tString &r_oAddress, unsigned short uwPort, int iFlags);
    virtual int  fv_iSendToAddress(const char *p_cData, int iSize, const struct sockaddr *p_stAddress, int iAddressSize, int iFlags);
    virtual int  FUN_00555970(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort, int iFlags);
    virtual int  FUN_00555BF0(tBytes &r_oData, int iFlags);
    virtual int  fv_iReceive(char *p_cData, int iSize, int iFlags);
    virtual int  FUN_00555E90(tBytes &r_oData, tString &r_oAddress, unsigned short *p_uwPort, int iFlags);
    virtual int  FUN_00555DF0(tBytes &r_oData, struct sockaddr *p_stAddress, int *p_iAddressSize, int iFlags);
    virtual int  FUN_00555CD0(char *p_cData, int iSize, tString &r_oAddress, unsigned short *p_uwPort, int iFlags);
    virtual int  fv_iReceiveFromAddress(char *p_cData, int iSize, struct sockaddr *p_stAddress, int *p_iAddressSize, int iFlags);
    virtual bool FUN_00556100(struct sockaddr *p_stAddress, int *p_iSize);
    virtual bool fv_bGetPeer(tString &r_oAddress, unsigned short *p_uwPort);
    virtual bool FUN_00556250(struct sockaddr *p_stAddress, int *p_iSize);
    virtual bool fv_bGetLocal(tString &r_oAddress, unsigned short *p_uwPort);
    virtual bool fv_bGetOption(int iLevel, int iName, char *p_cValue, int *p_iSize);
    virtual bool fv_bSetOption(int iLevel, int iName, const char *p_cValue, int iSize);
    virtual int  FUN_00556310(int iUnknown0, int iTime);
    virtual bool fv_bControl(long lCommand, unsigned long *p_ulValue);
    virtual bool fv_bClose(void);
    virtual bool FUN_005563A0(void);
    virtual bool fv_bShutdown(int iHow);
    virtual int  fv_iGetError(void) { return m_iError; }
    bool fn_bSetSocket(NET_tdhSocket hSocket);
    bool fn_bWait(unsigned int uiSeconds, int iWhat);
    NET_tdhSocket fn_hGetSocketInlined(void) { return m_hSocket; }
    static bool fn_bMakeAddress(const char *szAddress, unsigned short uwPort, struct sockaddr_in *p_stAddress);
    static bool fn_bReadAddress(const struct sockaddr_in *p_stAddress, char *szAddress, unsigned int uiSize, unsigned short *p_uwPort);
    static bool fn_bUpdateClosedSockets(void);
    NET_tdhSocket m_hSocket;
    int    m_iError;
};

struct tdSocketClosed
{
    NET_tdhSocket m_hSocket;
    int    m_iTime;
};

class clUDPSocket : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clUDPSocket(void);
    ~clUDPSocket();
    bool  fn_bOpen(unsigned short uwPort);
    bool  fn_bOpenShared(unsigned short uwPort, const char *szAddress);
    bool  fn_bConnect(const char *szAddress, unsigned short uwPort);
    bool  fn_bConnectBroadcast(const char *szAddress, unsigned short uwPort);
    bool  fn_bClose(void);
    bool  fn_bSend(const char *p_cData, int iSize, unsigned long ulAddress, unsigned short uwPort);
    int   fn_iGetErrorInlined(void) { return m_oSocket.fv_iGetError(); }
    void  fn_vSetStateInlined(int iState) { m_iState = iState; }
    int   fn_iGetStateInlined(void) { return m_iState; }
    char *fn_p_cReceive(unsigned long *p_ulAddress, unsigned short *p_uwPort, int *p_iSize);
    clInternetSocket   m_oSocket;
    int                m_iState;
    struct sockaddr_in m_stRemote;
    struct sockaddr_in m_stLocal;
    int                m_iError;
};

class clMemoryElement : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    enum { C_iSize = 0x400 };
    clMemoryElement(void);
    ~clMemoryElement();
    bool fn_bWrite(const char *p_cData, int *p_iSize);
    bool fn_bPeek(int *p_iSize, char *p_cData);
    bool fn_bRead(int *p_iSize, char *p_cData);
    bool fn_bIsRead(void);
    char *m_p_cBuffer;
    int   m_iRead;
    int   m_iWrite;
    bool  m_bError;
};

class clFifo : public clPointerList<clMemoryElement *>
{
public:
    clFifo(void);
    bool fn_bWrite(const char *p_cData, int iSize);
    bool fn_bRead(int iSize, char *p_cData);
    bool fn_bPeek(int iSize, char *p_cData);
    bool fn_bEmpty(void);
    int m_iSize;
};

class clTCPProtocol : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clTCPProtocol(void);
    virtual ~clTCPProtocol();
    bool fn_bSetTimeout(int iTimeout);
    bool fn_bReceive(void);
    bool fn_bSendWaiting(void);
    bool fn_bSend(const char *p_cData, int iSize);
    bool fn_bClose(void);
    int  fn_iGetErrorInlined(void) { return m_oSocket.fv_iGetError(); }
    int  fn_iGetIdleTimeInlined(void) { return time(NULL) - m_iSendTime; }
    clFifo           m_oReceived;
    clFifo           m_oToSend;
    clInternetSocket m_oSocket;
    int              m_iError;
    bool             m_bConnected;
    int              m_iSendTime;
    int              m_iReceiveTime;
    int              m_iTimeout;
};

class clTCPClient : public clTCPProtocol
{
public:
    clTCPClient(void) {}
    clTCPClient(const clInternetSocket &r_oSocket, const tString &r_oAddress, unsigned short uwPort);
    bool fn_bConnect(const tString &r_oAddress, unsigned short uwPort);
    tString        m_oRemoteAddress;
    unsigned short m_uwRemotePort;
    tString        m_oLocalAddress;
    unsigned short m_uwLocalPort;
};

class clTCPServer : public clTCPProtocol
{
public:
    clTCPServer(void) {}
    bool fn_bListen(unsigned short uwPort);
    clTCPClient *fn_poAccept(void);
    tString        m_oAddress;
    unsigned short m_uwPort;
};

class clRcvElement : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clRcvElement(unsigned char ucKind, unsigned char ucPriority, short wSender, clMessage *po_Message);
    ~clRcvElement();
    unsigned char m_ucKind;
    unsigned char m_ucPriority;
    short         m_wSender;
    clMessage    *m_poMessage;
};

class clSendElement : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clSendElement(unsigned char ucKind, unsigned char ucPriority, short wSender, char *p_cData, int iSize);
    ~clSendElement();
    unsigned char m_ucKind;
    unsigned char m_ucPriority;
    short         m_wSender;
    char         *m_p_cData;
    int           m_iSize;
};

class clRcvMsgQueue : public clPointerList<clRcvElement *>
{
public:
    clRcvMsgQueue(void);
    bool fn_bAddMessage(short wSender, const char *p_cData);
    clMessage *fn_poGetMessage(void);
    short m_wNb;
};

class clSendMsgQueue : public clPointerList<clSendElement *>
{
public:
    clSendMsgQueue(void);
    bool  fn_bAddMessage(short wSender, clMessage *po_Message);
    char *fn_p_cGetData(int iMaxSize, int *p_iSize);
    bool  fn_bRemoveData(int iSize);
    short m_wNb;
};

class clConnectSocket : public virtual ExtAlloc::OverrideAllocOperators
{
public:
    clConnectSocket(int iFlags, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout);
    void fn_vSetTimeInlined(void) { m_iTime = time(NULL); }
    int  fn_iGetErrorInlined(void) { return m_poProtocol->m_iError; }
    clConnectSocket(int iFlags, clTCPClient *po_Client, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout);
    ~clConnectSocket();
    bool fn_bConnect(const char *szAddress, unsigned short uwPort);
    int  fn_iListen(unsigned short uwPort, int iMode);
    clTCPClient *fn_poAccept(void);
    bool fn_bClose(void);
    bool fn_bSendByTCP(clMessage *po_Message);
    bool fn_bSendByUDP(clMessage *po_Message, int iTime, int iPeerTime, unsigned long ulAddress, unsigned short uwPort);
    clMessage *fn_poReceiveByTCP(unsigned char *p_ucKind);
    clMessage *fn_poReceiveByUDP(int *p_iPeerTime, int *p_iOwnTime, unsigned long *p_ulAddress, unsigned short *p_uwPort);
    bool fn_bUpdate(void);
    bool fn_bReadMessages(void);
    bool fn_bWriteMessages(void);
    bool fn_bEmptyQueues(void);
    static bool fn_bIsAddress(const char *szAddress);
    void fn_vGetAddress(char *szAddress);
    clTCPProtocol    *m_poProtocol;
    clSendMsgQueue    m_oToSend;
    clRcvMsgQueue     m_oReceived;
    clUDPSocket *m_poUDP;
    int               m_iFlags;
    int               m_iTime;
    int               m_iKeepAliveTime;
    unsigned char     m_ucSender;
    unsigned char     m_ucReceiver;
    int               m_iUnknown3C;
    bool              m_bKeepAlive;
};

class clConnectList : public clPointerMap<int, clConnectElem *>
{
public:
    clConnectList(int iFlags, int iKeepAliveTime, unsigned char ucSender, unsigned char ucReceiver, int iTimeout);
    virtual ~clConnectList();
    int  fn_iListen(unsigned short uwPort, int iMode);
    int  fn_iAccept(int iIdOffset);
    int  fn_iUpdate(void);
    bool fn_bRemove(int iId);
    bool fn_bGetAddress(int iId, char *szAddress);
    clMessage *fn_poReceiveByTCP(int *p_iId);
    clMessage *fn_poReceiveByUDP(int *p_iId);
    clMessage *fn_poReceive(int *p_iId, unsigned char *p_ucWay);
    bool fn_bSendGameMessage(int iId, clGameMessage *po_Message);
    clConnectElem *fn_poFind(unsigned long ulAddress, unsigned short uwPort);
    clConnectSocket *m_poSocket;
    int               m_iKeepAliveTime;
    unsigned char     m_ucSender;
    unsigned char     m_ucReceiver;
    int               m_iTimeout;
    int               m_iFlags;
};

bool NET_fn_bInitClock(void);
int  NET_fn_iGetClock(void);
void NET_fn_vGetTimeOfDay(struct timeval *p_stTime);
int  NET_fn_iGetTime(void);

unsigned char NET_fn_ucGetHeadKind(const char *p_cHead);
unsigned char NET_fn_ucGetHeadPriority(const char *p_cHead);
unsigned char NET_fn_ucGetHeadType(const char *p_cHead);
unsigned char NET_fn_ucGetHeadSender(const char *p_cHead);
unsigned char NET_fn_ucGetHeadReceiver(const char *p_cHead);
short         NET_fn_wGetHeadPlayer(const char *p_cHead);
void NET_fn_vXorData(char *p_cData, int iSize);
void NET_fn_vCryptData(char *p_cData, int iSize);
void NET_fn_vDecryptData(char *p_cData, int iSize);
void NET_fn_vSetHeadSize(char *p_cHead, int iSize);
void NET_fn_vSetHeadKind(char *p_cHead, unsigned char ucKind);
void NET_fn_vSetHeadPriority(char *p_cHead, unsigned char ucPriority);
void NET_fn_vSetHeadType(char *p_cHead, unsigned char ucType);
void NET_fn_vSetHeadSender(char *p_cHead, unsigned char ucSender);
void NET_fn_vSetHeadReceiver(char *p_cHead, unsigned char ucReceiver);
void NET_fn_vSetHeadPlayer(char *p_cHead, short wSender);
bool NET_fn_bIsHeadValid(const char *p_cHead, int iSize);
int  NET_fn_iGetHeadSize(const char *p_cHead);
clGSMessage   *NET_fn_poReadGSMessage(char *p_cData);
clGameMessage *NET_fn_poReadGameMessage(char *p_cData);

#endif
