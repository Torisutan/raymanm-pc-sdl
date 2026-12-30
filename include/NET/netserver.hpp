#ifndef NET_NETSERVER_HPP
#define NET_NETSERVER_HPP

#include "NET/netshared.hpp"


class CControlListener
{
public:
    virtual void fv_vConnected(void) = 0;
    virtual void fv_vStillConnected(void) = 0;
};

class CControlPort : public CPort
{
public:
    CControlPort(class CControlListener *po_Listener);
    virtual void fv_vUpdate(unsigned long ulTime);
    virtual void fv_vReceive(CBitReader *po_Bits);
    virtual void fv_vReset(void);
    virtual ~CControlPort();
    void fn_vSetGroups(const CNetGroups &r_oFlags);
    CNetGroups        m_oFlags;
    class CControlListener *m_poListener;
    bool                    m_bConnected;
};

class CServerPort;

class CServerSession : public CSession
{
public:
    CServerSession(CWay *po_Way);
    virtual ~CServerSession();
    virtual void fv_vUpdate(unsigned long ulTime, bool bSend);
    virtual long fv_lGetTime(void);
    virtual void fv_vAddClient(unsigned long ulPlayer, const char *szName);
    virtual CClient *fv_poNewClient(unsigned long ulPlayer, const char *szName);
    virtual void fv_vRemoveClient(unsigned long ulPlayer);
    virtual void fv_vConnectionLost(void);
    virtual void fv_vReceive(unsigned long ulPlayer, CBitReader *po_Bits);
    virtual void fv_vAddAdministrator(unsigned long ulPlayer);
    virtual void fv_vRemoveAdministrator(unsigned long ulPlayer);
    long fn_lGiveNumber(unsigned long ulPlayer);
    void fn_vTakeNumberBack(unsigned long ulPlayer);
    void fn_vShareNumbers(void);
    void fn_vAddServerPort(unsigned long ulType, CServerPort *po_Handler);
    void fn_vSendUnreliable(unsigned long ulType, unsigned long ulPlayer, CBitWriter *po_Bits, unsigned long ulPriority, unsigned long ulLife);
    void fn_vSendReliable(unsigned long ulType, unsigned long ulPlayer, CBitWriter *po_Bits);
    CServerPort *fn_poGetServerPort(unsigned long ulType);
    CNetMap<unsigned long, CServerPort *> m_oPorts;
    unsigned long m_ulAdministrator;
    short         m_awClientOfPlayer[4];
    void fn_vClearNumbers(void)
    {
        for (long i = 0; i < 4; i++)
            m_awClientOfPlayer[i] = -1;
    }
};

class CServerClient : public CClient, public CReliableLink
{
public:
    CServerClient(unsigned long ulPlayer, const char *szName, CServerSession *po_Server, CWay *po_Way);
    virtual ~CServerClient();
    virtual void fv_vSendPacket(CBitWriter *po_Bits);
    virtual void fv_vSendGuaranteedPacket(CBitWriter *po_Bits);
    virtual void fv_vReceiveMessage(unsigned long ulType, CBitReader *po_Bits);
    CServerSession *m_poServer;
    unsigned long     m_ulNumber;
    CWay *m_poWay;
};

class CLocalWay : public CWay
{
public:
    CLocalWay(void);
    virtual ~CLocalWay();
    virtual void fv_vOpen(CSession *po_Session);
    virtual void fv_vStartConnection(void) {}
    virtual bool fv_bConnect(void) { return true; }
    virtual void fv_vUpdate(void);
    virtual void fv_vDisconnect(void) {}
    virtual void fv_vSend(CBitWriter *po_Bits);
    virtual void fv_vSendTo(unsigned long ulPlayer, CBitWriter *po_Bits);
    void fn_vPutData(unsigned char *p_ucData, unsigned int uiNbBytes);
    void fn_vSetOther(CLocalWay *po_Other) { m_poOther = po_Other; }
    CNetVector<unsigned char> m_oData;
    CLocalWay           *m_poOther;
};

class CHostSession : public CServerSession
{
public:
    CHostSession(CWay *po_Way);
    virtual ~CHostSession();
    virtual long fv_lGetRank(unsigned long ulPlayer);
    virtual CClient *fv_poGetClient(unsigned long ulPlayer);
    virtual bool fv_bIsConnected(unsigned long ulPlayer);
    virtual long fv_lGetClientID(void);
    virtual long fv_lGetPlayerID(void);
    virtual void fv_vSetPlayerID(unsigned long ulPlayer);
    virtual long fv_lGetPlayerOfClient(unsigned long ulPlayer);
    virtual long fv_lGetClientOfPlayer(unsigned long ulPlayer);
    virtual bool fv_bIsMaster(void);
    virtual long fv_lGetPing(void);
    virtual int fv_iConnect(void);
    virtual bool fv_bDisconnect(void);
    virtual void fv_vUpdate(unsigned long ulTime, bool bSend);
    virtual void fv_vAddClient(unsigned long ulPlayer, const char *szName);
    virtual void fv_vRemoveClient(unsigned long ulPlayer);
    virtual CClient *fv_poNewClient(unsigned long ulPlayer, const char *szName);
    void fn_vAddPorts(unsigned long ulType, CServerPort *po_Handler, CPort *po_Message);
    CClientSession m_oSession;
    CLocalWay m_oWay;
};

class CClientGroups : public CNetGroups
{
public:
    CClientGroups(void) {}
    void fn_vSetGroups(CClientGroups *po_Old, CNetGroups *po_New) { m_ulFlags = po_New->m_ulFlags; }
};

extern CServerSession *NET_g_poServerSession;

class CServerPort
{
public:
    NET_M_NewDelete
    CServerPort(void) : m_ulLastUpdate(0), m_ulPeriod(100) {}
    void fn_vSetPortID(unsigned long ulType) { m_ulPortID = ulType; }
    virtual void fv_vUpdate(unsigned long ulTime) {}
    virtual void fv_vReceive(unsigned long ulPlayer, CBitReader *po_Bits) = 0;
    virtual void fv_vAddClient(unsigned long ulPlayer, unsigned long ulNumber) = 0;
    virtual void fv_vRemoveClient(unsigned long ulPlayer) = 0;
    virtual void fv_vAddAdministrator(unsigned long ulPlayer) = 0;
    virtual void fv_vRemoveAdministrator(unsigned long ulPlayer) = 0;
    virtual void fv_vSetGroups(unsigned long ulPlayer, CClientGroups *po_Old, CNetGroups *po_New) {}
    virtual ~CServerPort() {}
    bool fn_bIsTimeToUpdate(unsigned long ulTime);
    void fn_vSendReliableTo(unsigned long ulPlayer, CBitWriter *po_Bits) { NET_g_poServerSession->fn_vSendReliable(m_ulPortID, ulPlayer, po_Bits); }
    void fn_vSendUnreliableTo(unsigned long ulPlayer, CBitWriter *po_Bits, unsigned long ulPriority, unsigned long ulLife) { NET_g_poServerSession->fn_vSendUnreliable(m_ulPortID, ulPlayer, po_Bits, ulPriority, ulLife); }
    unsigned long m_ulPortID;
    unsigned long m_ulLastUpdate;
    unsigned long m_ulPeriod;
};

template <class T> class CServerPortOfClients : public CServerPort
{
public:
    virtual void fv_vAddClient(unsigned long ulPlayer, unsigned long ulNumber) { m_oClients.insert(std::pair<const unsigned long, T *>(ulPlayer, new T)); }
    virtual void fv_vRemoveClient(unsigned long ulPlayer)
    {
        typename CNetMap<unsigned long, T *>::iterator oIt = m_oClients.find(ulPlayer);

        if (oIt != m_oClients.end())
        {
            delete (*oIt).second;
            m_oClients.erase(oIt);
        }
    }
    virtual void fv_vSetGroups(unsigned long ulPlayer, CClientGroups *po_Old, CNetGroups *po_New) { fn_poGetClient(ulPlayer)->fn_vSetGroups(po_Old, po_New); }
    T *fn_poGetClient(unsigned long ulPlayer)
    {
        typename CNetMap<unsigned long, T *>::iterator oIt = m_oClients.find(ulPlayer);

        if (oIt == m_oClients.end())
            NET_fn_vThrowError("Client invalid or disconnected");
        return (*oIt).second;
    }
    CNetMap<unsigned long, T *> m_oClients;
};

class CControlServerPort : public CServerPortOfClients<CClientGroups>
{
public:
    virtual void fv_vUpdate(unsigned long ulTime);
    virtual void fv_vReceive(unsigned long ulPlayer, CBitReader *po_Bits);
    virtual void fv_vAddClient(unsigned long ulPlayer, unsigned long ulNumber);
    virtual void fv_vAddAdministrator(unsigned long ulPlayer);
    virtual void fv_vRemoveAdministrator(unsigned long ulPlayer) { fv_vRemoveClient(ulPlayer); }
};

class CTextServerPort : public CServerPort
{
public:
    CTextServerPort(void);
    virtual void fv_vReceive(unsigned long ulPlayer, CBitReader *po_Bits);
    virtual void fv_vAddClient(unsigned long ulPlayer, unsigned long ulNumber) {}
    virtual void fv_vRemoveClient(unsigned long ulPlayer) {}
    virtual void fv_vAddAdministrator(unsigned long ulPlayer) {}
    virtual void fv_vRemoveAdministrator(unsigned long ulPlayer) {}
};

extern CControlPort *NET_g_poControlPort;

CBitWriter *NET_fn_poWriteGroups(CBitWriter *po_Bits, const CNetGroups &r_oFlags);

#endif
