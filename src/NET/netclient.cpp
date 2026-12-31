#include "NET/netshared.hpp"
#include <stdlib.h>

CClientSession *NET_g_poClientSession = NULL;

/* 0x005479E0 */
bool CPort::fn_bIsTimeToUpdate(unsigned int ulTime)
{
    if (abs((int)(ulTime - m_ulLastUpdate)) >= m_ulPeriod)
    {
        m_ulLastUpdate = ulTime;
        return true;
    }
    return false;
}

/* 0x00547A10 */
CClientSession::CClientSession(CWay *po_Way) : CSession(po_Way)
{
    NET_g_poClientSession = this;
}

/* 0x00547B20 */
CClientSession::~CClientSession()
{
    fn_vDeleteAll(m_oPorts);
    NET_g_poClientSession = NULL;
}

/* 0x00547AD0 */
int CClientSession::fv_lGetTime(void)
{
    return fn_ulGetTime();
}

/* 0x00547AE0 */
int CClientSession::fv_lGetPing(void)
{
    return fn_ulGetPing();
}

/* 0x00547D00 */
CClient *CClientSession::fv_poNewClient(unsigned int ulPlayer, const char *szName)
{
    return new CClient(szName);
}

/* 0x00547E40 */
void CClientSession::fn_vAddPort(unsigned int ulType, CPort *po_Message)
{
    m_oPorts.insert(std::pair<const unsigned int, CPort *>(ulType, po_Message));
    po_Message->fn_vSetSession(this);
    po_Message->fn_vSetPortID(ulType);
}

/* 0x00547E80 */
void CClientSession::fv_vUpdate(unsigned int ulTime, bool bSend)
{
    if (bSend)
    {
        for (CNetMap<unsigned int, CPort *>::iterator oIt = m_oPorts.begin(); oIt != m_oPorts.end(); ++oIt)
        {
            if ((*oIt).second->fn_bIsTimeToUpdate(ulTime))
                (*oIt).second->fv_vUpdate(ulTime);
        }
        fn_vSendMessages();
    }
    CSession::fv_vUpdate(ulTime, bSend);
}

/* 0x00547F00 */
void CClientSession::fv_vSendPacket(CBitWriter *po_Bits)
{
    m_poWay->fv_vSend(po_Bits);
}

/* 0x00547F10 */
void CClientSession::fv_vSendGuaranteedPacket(CBitWriter *po_Bits)
{
    m_poWay->fv_vSendGuaranteed(po_Bits);
}

/* 0x00547F20 */
void CClientSession::fv_vReceiveMessage(unsigned int ulType, CBitReader *po_Bits)
{
    CNetMap<unsigned int, CPort *>::iterator oIt = m_oPorts.find(ulType);

    if (oIt == m_oPorts.end())
        NET_fn_vThrowError("Unknown port ID received");
    (*oIt).second->fv_vReceive(po_Bits);
}

/* 0x00547F80 */
void CClientSession::fv_vReceive(unsigned int ulPlayer, CBitReader *po_Bits)
{
    fn_vReadPacket(po_Bits);
}

/* the others were known through the host: nobody is there any more */
void CClientSession::fv_vConnectionLost(void)
{
    fn_vDeleteAll(m_oClients);
    m_oClients.clear();
}

/* 0x00547F90 */
void CClientSession::fv_vClear(void)
{
    for (CNetMap<unsigned int, CPort *>::iterator oIt = m_oPorts.begin(); oIt != m_oPorts.end(); ++oIt)
        (*oIt).second->fv_vReset();
    fn_vReset();
    CSession::fv_vClear();
}
