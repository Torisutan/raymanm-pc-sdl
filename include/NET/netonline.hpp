#ifndef NET_NETONLINE_HPP
#define NET_NETONLINE_HPP

#include "NET/netsession.hpp"
#include "NET/netgameapi.hpp"

struct tdstOnlineEvent
{
    NET_M_NewDelete
    tdstOnlineEvent(int iType, int iValue) : m_iType(iType), m_iValue(iValue) {}
    int         m_iType;
    int         m_iValue;
    tdNetString m_oText;
};

struct tdstOnlineSession
{
    NET_M_NewDelete
    tdstOnlineSession(void) {}
    int         m_iId;
    tdNetString m_oName;
};

class COnlineService : public CNetService
{
public:
    NET_M_NewDelete
    COnlineService(void);
    virtual ~COnlineService();
    virtual void fv_vUpdate(void);
    virtual void fv_vConnect(char *szAddress, unsigned short uwPort, char *szName, char *szPassword);
    virtual void fv_vDisconnect(void);
    virtual void fv_vSessionOpening(void) {}
    virtual void fv_vSessionClosed(void) {}
    virtual bool fv_bGetEvent(int *p_iType, int *p_iValue, tdNetString *p_oText);
    void fn_vAddEvent(tdstOnlineEvent *p_stEvent);
    static COnlineService *fn_poGet(void) { return (COnlineService *)NET_g_poService; }
    void fn_vDeleteSession(CNetMap<long, tdstOnlineSession *>::iterator oIt)
    {
        tdstOnlineSession *p_stSession = (*oIt).second;

        m_oById.erase(oIt);

        CNetVector<tdstOnlineSession *>::iterator oIt2 = std::find(m_oSessions.begin(), m_oSessions.end(), p_stSession);

        if (oIt2 != m_oSessions.end())
            m_oSessions.erase(oIt2);
        delete p_stSession;
        m_bChanged = true;
    }
    void fn_vSetChanged(void) { m_bChanged = true; }
    void fn_vSetConnected(bool bConnected) { m_bConnected = bConnected; }
    tdNetString                             m_oName;
    tdNetString                             m_oPassword;
    CNetVector<tdstOnlineSession *>   m_oSessions;
    CNetMap<long, tdstOnlineSession *> m_oById;
    CNetQueue<tdstOnlineEvent *>    m_oEvents;
    bool                                    m_bChanged;
    bool                                    m_bConnected;
};

#endif
