#include "NET/netsharedserver.hpp"

/* 0x00548C80 */
tdstServerSlotDescription::tdstServerSlotDescription(unsigned long ulType) : m_ulType(ulType), m_ulKind(0), m_ulNbBits(0)
{
}

/* 0x00548CA0 */
tdstServerSlot::tdstServerSlot(void) : m_ulOwner(0), m_ulNbBits(0)
{
    fn_vClear();
}

/* 0x00548E40 */
tdstServerSlot::~tdstServerSlot()
{
    NET_fn_vFree(m_p_ucData);
    NET_fn_vFree(m_p_ucVars);
}

/* 0x00548F90 */
CSlotServerPort::CSlotServerPort(void) : m_oLast(0)
{
}

/* 0x0054A7F0 */
void CSlotServerPort::fv_vReceive(unsigned long ulPlayer, CBitReader *po_Bits)
{
    switch (NET_fn_ulReadBits(po_Bits, 3))
    {
    case 0:
        fn_vReadType(ulPlayer, po_Bits);
        break;
    case 1:
        fn_vReadNewSlot(ulPlayer, po_Bits);
        break;
    case 2:
        fn_vReadNamedSlot(ulPlayer, po_Bits);
        break;
    case 3:
        fn_vReadSection(ulPlayer, po_Bits);
        break;
    case 4:
        fn_vReadDelete(ulPlayer, po_Bits);
        break;
    case 5:
        fn_vReadOwner(ulPlayer, po_Bits);
        break;
    }
}

/* 0x0054AC50 */
void CSlotClientGroups::fn_vSetGroups(CClientGroups *po_Old, CNetGroups *po_New)
{
    m_ulFlags = po_New->m_ulFlags;
}

/* 0x00549560 */
void CSlotServerPort::fn_vGetClients(CNetSet<unsigned long> &r_oPlayers, tdstServerSlot *p_stObject, unsigned char ucHas)
{
    for (CNetMap<unsigned long, CSlotClientGroups *>::iterator oIt = m_oClients.begin(); oIt != m_oClients.end(); ++oIt)
    {
        if (((p_stObject->m_oClients.find((*oIt).first) != p_stObject->m_oClients.end()) ? 1 : 0) == ucHas && (*(*oIt).second & p_stObject->m_oFlags).m_ulFlags)
            r_oPlayers.insert((*oIt).first);
    }
}

/* 0x00549670 */
void CSlotServerPort::fn_vSendNewSlot(unsigned long ulSlot, tdstServerSlot *p_stObject)
{
    CNetSet<unsigned long> oPlayers;

    fn_vGetClients(oPlayers, p_stObject, false);
    fn_vSendToAll(oPlayers, tdstNewSlotMessage(ulSlot, p_stObject));
    p_stObject->m_oClients.insert(oPlayers.begin(), oPlayers.end());
}

/* 0x005499B0 */
void CSlotServerPort::fn_vReadNewSlot(unsigned long ulPlayer, CBitReader *po_Bits)
{
    unsigned long ulSlot = ++m_oLast;

    std::unique_ptr<tdstServerSlot> oObject(new tdstServerSlot);
    CNetNumber                    oType;
    CBitNumber<32>             oId;

    oId.m_ulValue = po_Bits->fn_ulRead(32);

    CBitNumber<8> oLocal = po_Bits->fn_ulRead(8);

    oType.m_ulNumber = po_Bits->fn_ulRead(8);
    oObject->m_oMode.m_ulNumber = po_Bits->fn_ulRead(8);
    NET_fn_poReadGroups(po_Bits, oObject->m_oFlags);
    oObject->m_ulNbBits = NET_fn_ulReadLongPieces(po_Bits, 6);

    CNetMap<unsigned long, tdstServerSlotDescription *>::iterator oIt = m_oDescriptions.find(oType.m_ulNumber);

    if (oIt == m_oDescriptions.end())
        return;
    oObject->m_p_stDescription = (*oIt).second;

    unsigned long ulNbBitsLeft = po_Bits->m_iNbBits;

    if (oObject->m_ulNbBits > ulNbBitsLeft || oObject->m_p_stDescription->m_ulNbBits > ulNbBitsLeft - oObject->m_ulNbBits)
        NET_fn_vThrowError("Slot longer than its message");
    oObject->m_p_ucData = (unsigned char *)NET_fn_p_vMalloc(oObject->m_ulNbBits);
    NET_fn_vReadData(po_Bits, oObject->m_p_ucData, oObject->m_ulNbBits);
    oObject->m_p_ucVars = (unsigned char *)NET_fn_p_vMalloc(oObject->m_p_stDescription->fn_ulGetNbBytes());
    NET_fn_vReadData(po_Bits, oObject->m_p_ucVars, oObject->m_p_stDescription->m_ulNbBits);

    std::pair<CNetMap<unsigned long, tdstServerSlot *>::iterator, bool> oResult = m_oSlots.insert(std::pair<const unsigned long, tdstServerSlot *>(ulSlot, oObject.get()));

    if (!oResult.second)
        return;

    tdstServerSlot *p_stObject = oObject.release();

    p_stObject->m_oTime.m_ulNumber = oId;
    p_stObject->m_ulOwner = (p_stObject->m_oMode.m_ulNumber & 1) ? ulPlayer : 0;
    fn_vSendSlotAccepted(ulPlayer, ulSlot, oLocal, p_stObject);
    fn_vSendNewSlot(ulSlot, p_stObject);
}

/* 0x00549C60 */
void CSlotServerPort::fn_vReadNamedSlot(unsigned long ulPlayer, CBitReader *po_Bits)
{
    unsigned long           ulSlot = ++m_oLast;
    CNetNumber        oType;
    CNetGroups        oFlags;
    CBitNumber<32> oId;

    oId.m_ulValue = po_Bits->fn_ulRead(32);

    CBitNumber<8> oLocal = po_Bits->fn_ulRead(8);

    oType.m_ulNumber = po_Bits->fn_ulRead(8);

    unsigned long ulMode = po_Bits->fn_ulRead(8);
    char          a256_cName[260];

    NET_fn_poReadGroups(po_Bits, oFlags);
    NET_fn_uiReadText(po_Bits, a256_cName, sizeof(a256_cName), 8);

    CNetMap<unsigned long, tdstServerSlotDescription *>::iterator oIt = m_oDescriptions.find(oType.m_ulNumber);

    if (oIt == m_oDescriptions.end())
        return;
    if ((*oIt).second->m_ulNbBits > (unsigned long)po_Bits->m_iNbBits)
        NET_fn_vThrowError("Slot longer than its message");

    std::pair<CNetMap<tdNetString, unsigned long>::iterator, bool> oName = m_oNames.insert(std::pair<const tdNetString, unsigned long>(a256_cName, ulSlot));

    if (oName.second)
    {
        tdstServerSlot *p_stObject = new tdstServerSlot;

        std::pair<CNetMap<unsigned long, tdstServerSlot *>::iterator, bool> oResult = m_oSlots.insert(std::pair<const unsigned long, tdstServerSlot *>(ulSlot, p_stObject));

        if (!oResult.second)
        {
            delete p_stObject;
            m_oNames.erase(oName.first);
            return;
        }
        p_stObject->m_oTime.m_ulNumber = oId;
        p_stObject->m_p_stDescription = (*oIt).second;
        p_stObject->fn_vSetMode(ulMode);
        p_stObject->m_oName = a256_cName;
        p_stObject->m_oFlags = oFlags;
        p_stObject->m_p_ucVars = (unsigned char *)NET_fn_p_vMalloc(p_stObject->m_p_stDescription->fn_ulGetNbBytes());
        NET_fn_vReadData(po_Bits, p_stObject->m_p_ucVars, p_stObject->m_p_stDescription->m_ulNbBits);
        p_stObject->m_ulOwner = (ulMode & 1) ? ulPlayer : 0;
        fn_vSendSlotAccepted(ulPlayer, ulSlot, oLocal, p_stObject);

        unsigned long ulServer = NET_g_poServerSession->m_ulAdministrator;

        if (ulServer)
        {
            fn_vSendSlotTo(ulServer, ulSlot, p_stObject);
            fn_vSendAllSections(ulServer, ulSlot, p_stObject);
        }
    }
    else
    {
        NET_fn_vSkipBits(po_Bits, (*oIt).second->m_ulNbBits);
        ulSlot = (*oName.first).second;

        tdstServerSlot *p_stObject = (*m_oSlots.find(ulSlot)).second;

        if ((ulMode & 1) && p_stObject->m_ulOwner == 0)
            fn_vSetOwner(ulSlot, p_stObject, ulPlayer, ulPlayer);
        fn_vSendSlotAccepted(ulPlayer, ulSlot, oLocal, p_stObject);
        if (!(ulMode & 4))
            fn_vSendAllSections(ulPlayer, ulSlot, p_stObject);
    }
}

/* 0x0054A310 */
void CSlotServerPort::fn_vReadSection(unsigned long ulPlayer, CBitReader *po_Bits)
{
    CNetNumber oSlot;

    oSlot.m_ulNumber = NET_fn_ulReadBits(po_Bits, 16);

    CBitNumber<5> oSection = NET_fn_ulReadBits(po_Bits, 5);
    CNetMap<unsigned long, tdstServerSlot *>::iterator oIt = m_oSlots.find(oSlot.m_ulNumber);

    if (oIt == m_oSlots.end())
    {
        po_Bits->m_iNbBits = 0;     /* deleted since it was sent; an error would have a guaranteed message sent again for ever */
        return;
    }

    tdstServerSlot *p_stObject = (*oIt).second;
    tdstServerSlotDescription *p_stType = p_stObject->m_p_stDescription;

    if (oSection + 1 >= p_stType->m_oSections.size())
        NET_fn_vThrowError("Update received with invalid section ID");
    po_Bits->fn_vReadAt(p_stObject->m_p_ucVars, p_stType->m_oSections[oSection].m_ulFirstBit, p_stType->m_oSections[oSection + 1].m_ulFirstBit - p_stType->m_oSections[oSection].m_ulFirstBit);
    p_stObject->m_oChangedSections.insert(oSection);
}

/* 0x0054A450 */
void CSlotServerPort::fn_vReadDelete(unsigned long ulPlayer, CBitReader *po_Bits)
{
    CNetNumber oSlot;

    oSlot.m_ulNumber = NET_fn_ulReadBits(po_Bits, 16);

    CNetMap<unsigned long, tdstServerSlot *>::iterator oObject = m_oSlots.find(oSlot.m_ulNumber);

    if (oObject != m_oSlots.end())
    {
        tdstServerSlot *p_stObject = (*oObject).second;

        fn_vSendChangedSections(oSlot.m_ulNumber, p_stObject);     /* the last ones come with the deletion */
        p_stObject->m_oClients.erase(ulPlayer);

        CNetSet<unsigned long> oPlayers;

        fn_vGetClients(oPlayers, p_stObject, true);
        fn_vSendToAll(oPlayers, tdstDeleteSlotMessage(oSlot.m_ulNumber));
        for (CNetSet<unsigned long>::iterator oIt = oPlayers.begin(); oIt != oPlayers.end(); oIt++)
            p_stObject->m_oClients.erase(*oIt);
        fn_vDeleteUnused(oObject);
    }
}

/* 0x0054A6E0 */
void CSlotServerPort::fn_vDeleteUnused(CNetMap<unsigned long, tdstServerSlot *>::iterator oObject)
{
    unsigned long        ulSlot = (*oObject).first;
    tdstServerSlot *p_stObject = (*oObject).second;
    unsigned long        ulPlayer = NET_g_poServerSession->m_ulAdministrator;

    if (p_stObject->m_oClients.size() == 1 && p_stObject->m_oClients.find(ulPlayer) != p_stObject->m_oClients.end())
    {
        tdstDeleteSlotMessage stMessage(ulSlot);

        fn_vSendReliableTo(ulPlayer, stMessage.fn_po_Bits());
        p_stObject->m_oClients.clear();
    }
    if (p_stObject->m_oClients.size() == 0)
    {
        m_oNames.erase(p_stObject->m_oName);
        m_oSlots.erase(oObject);
        delete p_stObject;
    }
    else
        p_stObject->m_bDeleted = true;
}

void CSlotServerPort::fn_vClear(void)
{
    fn_vDeleteAll(m_oSlots);
    m_oSlots.clear();
    fn_vDeleteAll(m_oDescriptions);
    m_oDescriptions.clear();
    m_oNames.clear();
}

void CSlotServerPort::fv_vRemoveClient(unsigned long ulPlayer)
{
    for (CNetMap<unsigned long, tdstServerSlot *>::iterator oIt = m_oSlots.begin(), oNext = oIt; oIt != m_oSlots.end(); oIt = oNext)
    {
        ++oNext;

        unsigned long        ulSlot = (*oIt).first;
        tdstServerSlot *p_stObject = (*oIt).second;

        p_stObject->m_oClients.erase(ulPlayer);
        if (ulPlayer == p_stObject->fn_ulGetOwner())
        {
            if (p_stObject->m_oMode.m_ulNumber & 2)
                fn_vDeleteUnused(oIt);
            else
                fn_vSetOwner(ulSlot, p_stObject, 0, ulPlayer);
        }
    }
    CServerPortOfClients<CSlotClientGroups>::fv_vRemoveClient(ulPlayer);
    if (m_oClients.size() == 0)
    {
        fn_vClear();
        NET_g_poServerSession->fn_vClearNumbers();
    }
}

/* 0x0054AA90 */
void CSlotServerPort::fv_vSetGroups(unsigned long ulPlayer, CClientGroups *po_Old, CNetGroups *po_New)
{
    CNetGroups oNew = *po_New;

    oNew.fn_vRemoveDefault();

    if (oNew.m_ulFlags)
    {
        for (CNetMap<unsigned long, tdstServerSlot *>::iterator oIt = m_oSlots.begin(); oIt != m_oSlots.end();)
        {
            CNetMap<unsigned long, tdstServerSlot *>::iterator oObject = oIt++;
            unsigned long        ulSlot = (*oObject).first;
            tdstServerSlot *p_stObject = (*oObject).second;

            if (p_stObject->m_oName.empty() && (p_stObject->m_oFlags & oNew).m_ulFlags)
            {
                int iHas = (p_stObject->m_oClients.find(ulPlayer) != p_stObject->m_oClients.end()) ? 1 : 0;

                if (!p_stObject->m_bDeleted)
                {
                    if (!iHas)
                        fn_vSendSlotTo(ulPlayer, ulSlot, p_stObject);
                    fn_vSendAllSections(ulPlayer, ulSlot, p_stObject);
                }
                else if (iHas)
                {
                    fn_vSendReliableTo(ulPlayer, tdstDeleteSlotMessage(ulSlot).fn_po_Bits());
                    p_stObject->m_oClients.erase(ulPlayer);
                    fn_vDeleteUnused(oObject);
                }
            }
        }
    }

    CServerPortOfClients<CSlotClientGroups>::fv_vSetGroups(ulPlayer, po_Old, po_New);
}

/* 0x0054AC60 */
void CSlotServerPort::fn_vReadType(unsigned long ulPlayer, CBitReader *po_Bits)
{
    CNetNumber oType;

    oType.m_ulNumber = po_Bits->fn_ulRead(8);

    unsigned long ulNbElements = NET_fn_ulReadLongPieces(po_Bits, 5);

    if (fn_bIsNewType(oType.m_ulNumber))
    {
        std::unique_ptr<tdstServerSlotDescription> p_stType(new tdstServerSlotDescription(oType.m_ulNumber));
        unsigned long        ulBit = 0;

        p_stType->m_ulKind = NET_fn_ulReadBits(po_Bits, 8);
        for (unsigned long ulElement = 0; ulElement < ulNbElements; ulElement++)
        {
            unsigned long ulNbBits = NET_fn_ulReadLongPieces(po_Bits, 6);
            unsigned long ulFlags = NET_fn_ulReadBits(po_Bits, 8);
            unsigned long ulPriority = NET_fn_ulReadBits(po_Bits, 2);

            /* all sections come in one message when a slot is created */
            if (po_Bits->m_iNbBits == 0 || ulNbBits > NET_C_ulMaxPacketBits - ulBit)
                NET_fn_vThrowError("Invalid slot description received");
            p_stType->fn_vAddSection(ulBit, ulFlags, ulPriority);
            ulBit += ulNbBits;
        }
        p_stType->m_ulNbBits = ulBit;
        p_stType->fn_vAddSection(ulBit, 0, 0);
        fn_vAddType(oType.m_ulNumber, p_stType.release());
    }
    else
    {
        NET_fn_vSkipBits(po_Bits, 8);
        for (unsigned long ulElement = 0; ulElement < ulNbElements && po_Bits->m_iNbBits; ulElement++)
        {
            NET_fn_ulReadLongPieces(po_Bits, 6);
            NET_fn_ulReadBits(po_Bits, 8);
            NET_fn_ulReadBits(po_Bits, 2);
        }
    }
}

/* 0x0054AEC0 */
void CSlotServerPort::fv_vAddAdministrator(unsigned long ulPlayer)
{
    fv_vAddClient(ulPlayer, 0);
    for (CNetMap<unsigned long, tdstServerSlot *>::iterator oIt = m_oSlots.begin(); oIt != m_oSlots.end(); ++oIt)
    {
        tdstServerSlot *p_stObject = (*oIt).second;

        if (!p_stObject->m_oName.empty())
        {
            unsigned long ulServer = NET_g_poServerSession->m_ulAdministrator;

            fn_vSendSlotTo(ulServer, (*oIt).first, p_stObject);
            fn_vSendAllSections(ulServer, (*oIt).first, (*oIt).second);
        }
    }
}

/* 0x0054AFB0 */
void CSlotServerPort::fn_vReadOwner(unsigned long ulPlayer, CBitReader *po_Bits)
{
    CNetNumber oSlot;

    oSlot.m_ulNumber = NET_fn_ulReadBits(po_Bits, 16);

    bool bTake = NET_fn_ulReadBits(po_Bits, 1) != 0;
    CNetMap<unsigned long, tdstServerSlot *>::iterator oIt = m_oSlots.find(oSlot.m_ulNumber);

    if (oIt != m_oSlots.end())
    {
        tdstServerSlot *p_stObject = (*oIt).second;

        if (bTake)
        {
            if (p_stObject->fn_ulGetOwner() == 0)
            {
                fn_vSendChangedSections(oSlot.m_ulNumber, p_stObject);     /* later the new owner would not get them */
                fn_vSetOwner(oSlot.m_ulNumber, p_stObject, ulPlayer, 0);
            }
        }
        else if (p_stObject->fn_ulGetOwner() == ulPlayer)
            fn_vSetOwner(oSlot.m_ulNumber, p_stObject, 0, ulPlayer);
    }
}

/* 0x0054B040 */
void CSlotServerPort::fn_vSetOwner(unsigned long ulSlot, tdstServerSlot *p_stObject, unsigned long ulOwner, unsigned long ulPlayer)
{
    CNetSet<unsigned long> oPlayers;

    fn_vGetClients(oPlayers, p_stObject, true);
    if (ulPlayer)
        oPlayers.erase(ulPlayer);
    fn_vSendToAll(oPlayers, tdstOwnerMessage(ulSlot, ulOwner));
    p_stObject->fn_vChangeOwner(ulOwner);
}

/* 0x0054B230 */
void CSlotServerPort::fv_vUpdate(unsigned long ulTime)
{
    for (CNetMap<unsigned long, tdstServerSlot *>::iterator oIt = m_oSlots.begin(); oIt != m_oSlots.end(); ++oIt)
        fn_vSendChangedSections((*oIt).first, (*oIt).second);
}

void CSlotServerPort::fn_vSendChangedSections(unsigned long ulSlot, tdstServerSlot *p_stObject)
{
    for (CNetSet<unsigned long>::iterator oSection = p_stObject->m_oChangedSections.begin(); oSection != p_stObject->m_oChangedSections.end(); ++oSection)
        fn_vSendSection(p_stObject->fn_ulGetOwner(), ulSlot, *oSection, p_stObject);
    p_stObject->m_oChangedSections.clear();
}

/* 0x0054B330 */
void CSlotServerPort::fn_vSendSection(unsigned long ulPlayer, unsigned long ulSlot, CNetNumber oSection, tdstServerSlot *p_stObject)
{
    CNetSet<unsigned long> oPlayers;

    fn_vGetClients(oPlayers, p_stObject, true);
    oPlayers.erase(ulPlayer);

    tdstSectionMessage stMessage(ulSlot, p_stObject, oSection.m_ulNumber);

    if (stMessage.m_p_stSection->m_ulFlags & 1)
        fn_vSendToAll(oPlayers, stMessage);
    else
        fn_vSendToAll(oPlayers, stMessage, stMessage.m_p_stSection->m_ulPriority);
}

/* 0x0054B640 */
CBitWriter *tdstSectionMessage::fn_po_Bits(void) const
{
    unsigned long     ulFirst = m_p_stSection[0].m_ulFirstBit;
    unsigned long     ulNbBits = m_p_stSection[1].m_ulFirstBit - ulFirst;
    CBitWriter *po_Bits = new CBitWriter(ulNbBits + 0x18);

    po_Bits->fn_vWrite(4, 3);
    po_Bits->fn_vWrite(m_ulSlot, 16);
    po_Bits->fn_vWrite(m_ulSection, 5);
    po_Bits->fn_vWriteFrom(m_p_stObject->m_p_ucVars, ulFirst, ulNbBits);
    return po_Bits;
}

