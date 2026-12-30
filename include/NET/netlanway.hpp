#ifndef NET_NETLANWAY_HPP
#define NET_NETLANWAY_HPP

#include "NET/netserver.hpp"
#include "NET/netgameplayersapi.hpp"

class CClientWay : public CWay
{
public:
    CClientWay(const char *szAddress, unsigned long ulPort, const char *szName);
    virtual ~CClientWay();
    virtual void fv_vOpen(CSession *po_Session);
    virtual void fv_vClose(void);
    virtual void fv_vStartConnection(void) {}
    virtual bool fv_bConnect(void);
    virtual void fv_vUpdate(void);
    virtual void fv_vDisconnect(void);
    virtual void fv_vSend(CBitWriter *po_Bits);
    virtual void fv_vSendGuaranteed(CBitWriter *po_Bits);
    virtual void fv_vConnected(unsigned short uwPlayer, unsigned char ucUnused, bool bMaster);
    virtual void fv_vClientJoined(unsigned short uwPlayer, const char *szName);
    virtual void fv_vClientLeft(unsigned short uwPlayer);
    virtual void fv_vConnectionLost(void);
    virtual void fv_vDataReceived(unsigned short uwPlayer, unsigned char *p_ucData, unsigned long ulNbBytes);
    unsigned long m_ulAdmin;
    tdNetString   m_oAddress;
    unsigned long m_ulPort;
};

#endif
