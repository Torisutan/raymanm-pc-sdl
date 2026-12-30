#ifndef NET_NETSERVERWAY_HPP
#define NET_NETSERVERWAY_HPP

#include "NET/netserver.hpp"

class CServerWay : public CWay
{
public:
    CServerWay(const char *szGame, const char *szSessionName, int iSession, const char *szAddress, int iPort, const char *szName, bool bOnline, int iMasterPort);
    virtual ~CServerWay();
    virtual void fv_vOpen(CSession *po_Session);
    virtual void fv_vClose(void);
    virtual void fv_vStartConnection(void) {}
    virtual bool fv_bConnect(void);
    virtual void fv_vUpdate(void);
    virtual void fv_vDisconnect(void) {}
    virtual void fv_vRemoveClient(unsigned long ulPlayer);
    virtual void fv_vSendTo(unsigned long ulPlayer, CBitWriter *po_Bits);
    virtual void fv_vSendGuaranteedTo(unsigned long ulPlayer, CBitWriter *po_Bits);
    void fn_vClientJoined(unsigned long ulPlayer);
    void fn_vClientLeft(unsigned long ulPlayer);
    tdNetString   m_oGame;
    tdNetString   m_oSessionName;
    int           m_iSession;
    tdNetString   m_oAddress;
    int           m_iPort;
    int           m_iUnused;
    tdNetString   m_oMaster;
    int           m_iMasterPort;
    unsigned long m_ulAdmin;
    bool          m_bOnline;
};

#endif
