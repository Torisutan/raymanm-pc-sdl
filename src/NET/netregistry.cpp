#include "NET/netshared.hpp"
#include <stdlib.h>

CSlotPort *NET_g_poSlotPort = NULL;

/* 0x00545770 */
CSlotPort::CSlotPort(int iUnused) : m_iUnused(iUnused)
{
    NET_g_poSlotPort = this;
}

/* 0x00545B10 */
CSlotPort::~CSlotPort()
{
    fn_vDeleteAll(m_oSlots);
    fn_vDeleteAll(m_oFactories);
    fn_vDeleteAll(m_oDescriptions);
    NET_g_poSlotPort = NULL;
}

/* 0x00545DA0 */
void CSlotPort::fv_vReset(void)
{
    fn_vDeleteAll(m_oSlots);
    fn_vDeleteAll(m_oWaitingSlots);
    fn_vDeleteAll(m_oDescriptions);
    m_oSlots.clear();
    m_oWaitingSlots.clear();
    m_oDescriptions.clear();
}

/* 0x00545F30 */
void CSlotPort::fn_vAddSlot(unsigned long ulId, CSlot *po_Object)
{
    std::pair<CNetMap<unsigned long, CSlot *>::iterator, bool> oResult = m_oSlots.insert(std::pair<const unsigned long, CSlot *>(ulId, po_Object));

    if (!oResult.second)
    {
        delete (*oResult.first).second;
        (*oResult.first).second = po_Object;
    }
}

/* 0x00545F80 */
CNetNumber CSlotPort::fn_oAddWaitingSlot(CSlot *po_Object)
{
    CNetNumber oNumber;

    m_oLastNumber.m_ulNumber = (m_oLastNumber.m_ulNumber + 1) & 0xFF;
    oNumber = m_oLastNumber;
    m_oWaitingSlots[oNumber] = po_Object;
    return oNumber;
}

/* 0x00546010 */
void CSlotPort::fn_vRemoveSlot(CBitNumber<16> oId)
{
    m_oSlots.erase(oId.m_ulValue);
}

/* 0x00546160 */
void CSlotPort::fv_vReceive(CBitReader *po_Bits)
{
    switch (NET_fn_ulReadBits(po_Bits, 3))
    {
    case 1:
        fn_vReadNewSlot(po_Bits);
        break;
    case 2:
        fn_vReadSlotAccepted(po_Bits);
        break;
    case 3:
        fn_vReadAllSections(po_Bits);
        break;
    case 4:
        fn_vReadSection(po_Bits);
        break;
    case 5:
        fn_vReadDelete(po_Bits);
        break;
    case 0:
        fn_vReadType(po_Bits);
        break;
    case 6:
        fn_vReadOwner(po_Bits);
        break;
    }
}

/* 0x00546200 */
void CSlotPort::fn_vAddFactory(CNetNumber oKind, CSlaveSlotFactory *po_Factory)
{
    m_oFactories.insert(std::pair<const unsigned long, CSlaveSlotFactory *>(oKind.m_ulNumber, po_Factory));
}

/* 0x00546320 */
void CSlotPort::fv_vUpdate(unsigned long ulTime)
{
    for (CNetMap<unsigned long, CSlot *>::iterator oIt = m_oSlots.begin(); oIt != m_oSlots.end(); ++oIt)
        (*oIt).second->fv_vUpdate(ulTime);
}

/* 0x00546420 */
bool CSlotPort::fn_bIsNewType(CSlotType oType)
{
    return m_oDescriptions.find(oType) == m_oDescriptions.end();
}

/* 0x00546460 */
void CSlotPort::fn_vAddType(CSlotType oType, tdstSlotDescription *p_stType)
{
    m_oDescriptions[oType] = p_stType;

    CMessageBits *po_Bits = new CMessageBits(p_stType->m_oSections.size() * 48 + 66);
    unsigned long     ulNb = p_stType->m_oSections.size();

    NET_fn_vWriteBits(po_Bits, 0, 3);
    NET_fn_vWriteByte(po_Bits, oType);
    NET_fn_vWritePieces(po_Bits, ulNb, 5);
    NET_fn_vWriteByte(po_Bits, p_stType->m_ulKind);
    for (tdstSection *p_stElement = p_stType->m_oSections.data(); p_stElement != p_stType->m_oSections.data() + ulNb; ++p_stElement)
    {
        NET_fn_vWritePieces(po_Bits, p_stElement->m_oNbBits.m_ulNumber, 6);
        NET_fn_vWriteByte(po_Bits, p_stElement->m_ulFlags);
        NET_fn_vWriteBits(po_Bits, p_stElement->m_ulPriority, 2);
    }
    fn_vSendReliable(po_Bits);
}

/* 0x00546630 */
tdstSlotDescription *CSlotPort::fn_p_stGetDescriptionOf(unsigned long ulType)
{
    CNetMap<CSlotType, tdstSlotDescription *>::iterator oIt = m_oDescriptions.find(ulType);

    if (oIt != m_oDescriptions.end())
        return (*oIt).second;
    return NULL;
}

/* 0x00546680 */
void CSlotPort::fn_vReadNewSlot(CBitReader *po_Bits)
{
    CNetNumber oType;
    unsigned long ulTime = NET_fn_lReadLong(po_Bits);
    unsigned long ulId = NET_fn_ulReadBits(po_Bits, 16);
    unsigned long ulKind = NET_fn_ulReadBits(po_Bits, 8);

    oType.m_ulNumber = NET_fn_ulReadBits(po_Bits, 8);

    long                                                    lPlayer = NET_fn_ulReadBits(po_Bits, 8);
    CNetMap<unsigned long, CSlaveSlotFactory *>::iterator oIt = fn_oFindFactory(oType);

    if (oIt == m_oFactories.end())
        NET_fn_vThrowError("No factory registered for this slot type");

    CSlaveSlotFactory *po_Factory = (*oIt).second;

    try
    {
        CSlot *po_Object = po_Factory->fv_poNewSlot(ulKind, ulId, po_Bits);

        po_Object->m_ulTime = ulTime;
        po_Object->fn_iSetOwner(lPlayer);
        po_Object->fv_vCreated();
        fn_vAddSlot(ulId, po_Object);
    }
    catch (CSlaveSlotFactoryException &r_oError)
    {
        r_oError.fv_vReport();
    }
}

/* 0x00546770 */
void CSlotPort::fn_vReadSlotAccepted(CBitReader *po_Bits)
{
    CNetNumber oNumber;
    unsigned long ulTime = NET_fn_lReadLong(po_Bits);
    unsigned long ulId = NET_fn_ulReadBits(po_Bits, 16);

    oNumber.m_ulNumber = NET_fn_ulReadBits(po_Bits, 8);

    long                                                    lPlayer = NET_fn_ulReadBits(po_Bits, 8);
    CNetMap<CNetNumber, CSlot *>::iterator oIt = fn_oFindWaitingSlot(oNumber);

    if (oIt != m_oWaitingSlots.end())
    {
        CSlot *po_Object = (*oIt).second;

        m_oWaitingSlots.erase(oIt);
        if (po_Object->m_iState == 4)
        {
            if (po_Object->m_ulId == 0)
                po_Object->m_ulId = ulId;
            po_Object->fn_vSendDelete();
            if (po_Object->m_bDeleteWhenAccepted)
                delete po_Object;
        }
        else
        {
            po_Object->m_ulTime = ulTime;
            po_Object->m_ulId = ulId;
            po_Object->fn_iSetOwner(lPlayer);
            po_Object->fv_vCreated();
            fn_vAddSlot(ulId, po_Object);
        }
    }
}

/* 0x00546870 */
void CSlotPort::fn_vReadAllSections(CBitReader *po_Bits)
{
    CNetNumber oId;

    oId.m_ulNumber = NET_fn_ulReadBits(po_Bits, 16);

    CNetMap<unsigned long, CSlot *>::iterator oIt = fn_oFindSlot(oId);

    if (oIt == m_oSlots.end())
        NET_fn_vThrowError("Received update for non-existing slot");

    unsigned long     ulNbVars = NET_fn_ulReadBits(po_Bits, 5);
    CSlot *po_Object = (*oIt).second;

    for (unsigned long ulVar = 0; ulVar < ulNbVars; ulVar++)
        po_Object->fv_vReadSection(ulVar, po_Bits);
}

/* 0x00546900 */
void CSlotPort::fn_vReadSection(CBitReader *po_Bits)
{
    CNetNumber oId;

    oId.m_ulNumber = NET_fn_ulReadBits(po_Bits, 16);

    CNetMap<unsigned long, CSlot *>::iterator oIt = fn_oFindSlot(oId);

    if (oIt == m_oSlots.end())
        NET_fn_vThrowError("Received update for non-existing slot");

    CNetNumber oVar;

    oVar.m_ulNumber = NET_fn_ulReadBits(po_Bits, 5);
    (*oIt).second->fv_vReadSection(oVar, po_Bits);
}

/* 0x00546970 */
void CSlotPort::fn_vReadDelete(CBitReader *po_Bits)
{
    CNetNumber oId;

    oId.m_ulNumber = NET_fn_ulReadBits(po_Bits, 16);

    CNetMap<unsigned long, CSlot *>::iterator oIt = fn_oFindSlot(oId);

    if (oIt != m_oSlots.end())
    {
        CSlot *po_Object = (*oIt).second;

        if (po_Object->fv_bDelete(false))
            delete po_Object;
        else
            po_Object->m_iState = 4;
        m_oSlots.erase(oIt);
    }
}

/* 0x00546A10 */
void CSlotPort::fn_vReadOwner(CBitReader *po_Bits)
{
    CNetNumber oId;

    oId.m_ulNumber = NET_fn_ulReadBits(po_Bits, 16);

    long                                                    lPlayer = NET_fn_ulReadBits(po_Bits, 8);
    CNetMap<unsigned long, CSlot *>::iterator oIt = fn_oFindSlot(oId);

    if (oIt != m_oSlots.end())
    {
        CSlot *po_Object = (*oIt).second;

        po_Object->fn_iSetOwner(lPlayer);
        po_Object->fv_vOwnerChanged();
    }
}

/* 0x00546370 */
tdstSlotDescription::tdstSlotDescription(unsigned long ulKind, CNetGroups oFlags) : m_ulKind(ulKind), m_oFlags(oFlags)
{
}

/* 0x00546390 */
int tdstSlotDescription::fn_iAddSection(unsigned long ulNbBits, unsigned long ulFlags, unsigned long ulPriority, int iUnused)
{
    m_oSections.push_back(tdstSection(ulNbBits, ulFlags, ulPriority));
    return m_oSections.size() - 1;
}

void CSlotPort::fn_vReadType(CBitReader *po_Bits)
{
}
