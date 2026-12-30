#include "NET/netsession.hpp"

/* 0x00547FE0 */
void CPort::fn_vSendUnreliable(CBitWriter *po_Bits, unsigned long ulPriority, unsigned long ulLife)
{
    m_poSession->m_oUnreliable.push_back(tdstUnreliableMessage(m_iPortID, po_Bits, ulPriority, ulLife));
}

/* 0x00548080 */
void CPort::fn_vSendReliable(CBitWriter *po_Bits)
{
    m_poSession->m_oReliable.push_back(tdstReliableMessage(m_iPortID, po_Bits));
}
