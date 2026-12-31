#include "NET/netshared.hpp"

/* 0x005450F0 */
CSlot::CSlot(void)
    : m_ulId(0), m_iState(0), m_lOwner(0), m_bDeleteWhenAccepted(false), m_ulTime(NET_g_poClientSession->fv_lGetTime()), m_ulType(0), m_p_stDescription(NULL), m_iUnread(0), m_bOwnerWaits(false)
{
}

/* 0x00545130 */
CSlot::CSlot(unsigned long ulType, unsigned long ulId)
    : m_ulId(ulId), m_iState(0), m_lOwner(0), m_bDeleteWhenAccepted(false), m_ulTime(0), m_ulType(ulType), m_p_stDescription(NULL), m_iUnread(0), m_bOwnerWaits(false)
{
}

/* 0x00545160 */
void CSlot::fn_vDelete(void)
{
    if (m_iState == 0)
    {
        m_bDeleteWhenAccepted = fv_bDelete(true);
        m_iState = 4;
    }
    else
    {
        fn_vSendDelete();
        if (fv_bDelete(true))
            delete this;
        else
            m_iState = 4;
    }
}

/* 0x005451A0 */
void CSlot::fn_vSendDelete(void)
{
    CBitWriter *po_Bits = new CBitWriter(19);
    unsigned long     ulId = m_ulId;

    NET_fn_vWriteBits(po_Bits, 4, 3);
    NET_fn_vWriteBits(po_Bits, ulId, 16);
    NET_g_poSlotPort->fn_vSendReliable(po_Bits);
    NET_g_poSlotPort->fn_vRemoveSlot(CBitNumber<16>(m_ulId));
}

/* 0x00545240 */
void CSlot::fn_vCreateNamed(CNetNumber oType, CNetNumber oMode, CNetGroups &r_oFlags, const char *szName)
{
    m_ulType = oType.m_ulNumber;

    CNetNumber  oRank = NET_g_poSlotPort->fn_oAddWaitingSlot(this);
    CBitWriter *po_Bits = new CBitWriter(strlen(szName) * 8 + 91);
    unsigned long     ulTime = m_ulTime;

    NET_fn_vWriteBits(po_Bits, 2, 3);
    NET_fn_vWriteLong(po_Bits, ulTime);
    NET_fn_vWriteBits(po_Bits, oRank.m_ulNumber, 8);
    NET_fn_vWriteBits(po_Bits, oType.m_ulNumber, 8);
    NET_fn_vWriteBits(po_Bits, oMode.m_ulNumber, 8);
    NET_fn_poWriteGroups(po_Bits, r_oFlags);
    NET_fn_vWriteText(po_Bits, szName, 8);
    fn_vWriteAllSections(po_Bits);
    NET_g_poSlotPort->fn_vSendReliable(po_Bits);
}

/* 0x00545340 */
void CSlot::fn_vCreate(CNetNumber oType, CNetNumber oMode, CNetGroups &r_oFlags, CBitWriter *po_Data)
{
    m_ulType = oType.m_ulNumber;

    CNetNumber  oRank = NET_g_poSlotPort->fn_oAddWaitingSlot(this);
    CBitWriter *po_Bits = new CBitWriter(385);
    unsigned long     ulNbBits = NET_fn_uiGetNbBits(po_Data);
    unsigned long     ulTime = m_ulTime;

    NET_fn_vWriteBits(po_Bits, 1, 3);
    NET_fn_vWriteLong(po_Bits, ulTime);
    NET_fn_vWriteBits(po_Bits, oRank.m_ulNumber, 8);
    NET_fn_vWriteBits(po_Bits, oType.m_ulNumber, 8);
    NET_fn_vWriteBits(po_Bits, oMode.m_ulNumber, 8);
    NET_fn_vWritePieces(NET_fn_poWriteGroups(po_Bits, r_oFlags), ulNbBits, 6);
    NET_fn_vAppendBits(po_Bits, po_Data);
    fn_vWriteAllSections(po_Bits);
    NET_g_poSlotPort->fn_vSendReliable(po_Bits);
}

/* 0x00545470 */
void CSlot::fn_vWriteAllSections(CBitWriter *po_Bits)
{
    tdstSlotDescription *p_stType = fn_p_stGetDescription();

    for (unsigned int ui = 0; ui < p_stType->m_oSections.size(); ui++)
        fv_vWriteSection(ui, po_Bits);
}

/* 0x005454E0 */
void CSlot::fn_vSendSection(CNetNumber oVar)
{
    CBitWriter *po_Bits = new CBitWriter(280);
    unsigned long     ulId = m_ulId;

    NET_fn_vWriteBits(po_Bits, 3, 3);
    NET_fn_vWriteBits(po_Bits, ulId, 16);
    NET_fn_vWriteBits(po_Bits, oVar.m_ulNumber, 5);
    fv_vWriteSection(oVar, po_Bits);

    tdstSlotDescription *p_stType = fn_p_stGetDescription();

    if (p_stType && !(p_stType->m_oSections[oVar.m_ulNumber].m_ulFlags & 1))
        NET_g_poSlotPort->fn_vSendUnreliable(po_Bits, p_stType->m_oSections[oVar.m_ulNumber].m_ulPriority, 0);
    else
        NET_g_poSlotPort->fn_vSendReliable(po_Bits);
}

/* 0x005455D0 */
void CSlot::fn_vTakeOwnership(void)
{
    CBitWriter *po_Bits = new CBitWriter(20);
    unsigned long     ulId = m_ulId;

    NET_fn_vWriteBits(po_Bits, 5, 3);
    NET_fn_vWriteBits(po_Bits, ulId, 16);
    NET_fn_vWriteBits(po_Bits, 1, 1);
    NET_g_poSlotPort->fn_vSendReliable(po_Bits);
}

/* 0x00545660 */
void CSlot::fn_vGiveUpOwnership(void)
{
    CBitWriter *po_Bits = new CBitWriter(21);
    unsigned long     ulId = m_ulId;

    NET_fn_vWriteBits(po_Bits, 5, 3);
    NET_fn_vWriteBits(po_Bits, ulId, 16);
    NET_fn_vWriteBits(po_Bits, 0, 1);
    NET_g_poSlotPort->fn_vSendReliable(po_Bits);
    m_iState = 3;
    fv_vOwnerChanged();
}

/* 0x00545700 */
int CSlot::fn_iSetOwner(long lPlayer)
{
    m_lOwner = lPlayer;
    if (lPlayer == 0)
        return m_iState = 3;
    return m_iState = lPlayer != NET_g_poSlotPort->m_poSession->fv_lGetClientID() ? 2 : 1;
}

/* what came just before is not read yet by the scripts, and an owner writes over it at once: the object is ours one update later */
void CSlot::fn_vOwnerReceived(long lPlayer)
{
    m_bOwnerWaits = m_iUnread != 0 && lPlayer == NET_g_poSlotPort->m_poSession->fv_lGetClientID();
    if (m_bOwnerWaits)
        return;
    fn_iSetOwner(lPlayer);
    fv_vOwnerChanged();
}

void CSlot::fn_vUpdateOwner(void)
{
    if (m_iUnread != 0 && --m_iUnread == 0 && m_bOwnerWaits)
        fn_vOwnerReceived(NET_g_poSlotPort->m_poSession->fv_lGetClientID());
}

/* 0x00545740 */
tdstSlotDescription *CSlot::fn_p_stGetDescription(void)
{
    if (!m_p_stDescription)
        m_p_stDescription = NET_g_poSlotPort->fn_p_stGetDescriptionOf(m_ulType);
    return m_p_stDescription;
}
