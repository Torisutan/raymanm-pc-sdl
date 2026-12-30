#ifndef NET_NETSHAREDSERVER_HPP
#define NET_NETSHAREDSERVER_HPP

#include <set>
#include "NET/netserver.hpp"

template <class T> class CNetSet : public std::set<T, std::less<T>, CNetAllocator<T> >
{
};

struct tdstServerSection
{
    unsigned long m_ulFirstBit;
    unsigned long m_ulFlags;
    unsigned long m_ulPriority;
};

struct tdstServerSlotDescription
{
    NET_M_NewDelete
    tdstServerSlotDescription(unsigned long ulType);
    unsigned long m_ulType;
    unsigned long m_ulKind;
    unsigned long m_ulUnused;
    unsigned long m_ulNbBits;
    void fn_vAddSection(unsigned long ulFirstBit, unsigned long ulFlags, unsigned long ulPriority)
    {
        tdstServerSection stElement;

        stElement.m_ulFirstBit = ulFirstBit;
        stElement.m_ulFlags = ulFlags;
        stElement.m_ulPriority = ulPriority;
        m_oSections.push_back(stElement);
    }
    unsigned long fn_ulGetNbBytes(void) { return (m_ulNbBits + 7) >> 3; }
    CNetVector<tdstServerSection> m_oSections;
};

struct tdstServerSlot
{
    NET_M_NewDelete
    tdstServerSlot(void);
    unsigned long fn_ulGetOwner(void) { return m_ulOwner; }
    void          fn_vChangeOwner(CBitNumber<8> oOwner) { m_ulOwner = oOwner; }
    void fn_vClear(void)
    {
        m_ulOwner = 0;
        m_p_stDescription = NULL;
        m_p_ucData = NULL;
        m_p_ucVars = NULL;
        m_bDeleted = false;
    }
    ~tdstServerSlot();
    void fn_vSetMode(CBitNumber<8> oMode) { m_oMode.m_ulNumber = oMode; }
    unsigned long              m_ulOwner;
    CNetNumber           m_oMode;
    tdstServerSlotDescription       *m_p_stDescription;
    CNetGroups           m_oFlags;
    unsigned char             *m_p_ucData;
    unsigned long              m_ulNbBits;
    unsigned char             *m_p_ucVars;
    tdNetString                m_oName;
    bool                       m_bDeleted;
    CNetSet<unsigned long> m_oClients;
    CNetSet<unsigned long> m_oChangedSections;
    CNetNumber           m_oTime;
};

struct tdstNewSlotMessage
{
    tdstNewSlotMessage(unsigned long ulSlot, tdstServerSlot *p_stObject) : m_ulSlot(ulSlot), m_p_stObject(p_stObject) {}
    /* 0x005498C0 */
    CMessageBits *fn_po_Bits(void) const
    {
        CMessageBits *po_Bits = new CMessageBits(m_p_stObject->m_ulNbBits + 0x61);
        unsigned long     ulOwner = m_p_stObject->fn_ulGetOwner();

        po_Bits->fn_vWrite(1, 3);
        po_Bits->fn_vWrite(m_p_stObject->m_oTime.m_ulNumber, 32);
        po_Bits->fn_vWrite(m_ulSlot, 16);
        po_Bits->fn_vWrite(m_p_stObject->m_p_stDescription->m_ulType, 8);
        po_Bits->fn_vWrite(m_p_stObject->m_p_stDescription->m_ulKind, 8);
        po_Bits->fn_vWrite(ulOwner, 8);
        if (!m_p_stObject->m_oName.empty())
            NET_fn_vWriteText(po_Bits, m_p_stObject->m_oName.c_str(), 8);
        else if (m_p_stObject->m_p_ucData)
            NET_fn_vWriteData(po_Bits, m_p_stObject->m_p_ucData, m_p_stObject->m_ulNbBits);
        return po_Bits;
    }
    unsigned long        m_ulSlot;
    tdstServerSlot *m_p_stObject;
};

struct tdstSlotAcceptedMessage
{
    tdstSlotAcceptedMessage(unsigned long ulSlot, unsigned long ulLocal, tdstServerSlot *p_stObject) : m_oSlot(ulSlot), m_oLocal(ulLocal), m_p_stObject(p_stObject) {}
    /* 0x0054A180 */
    CMessageBits *fn_po_Bits(void) const
    {
        CMessageBits *po_Bits = new CMessageBits(0x43);

        po_Bits->fn_vWrite(2, 3);
        po_Bits->fn_vWrite(m_p_stObject->m_oTime, 32);
        po_Bits->fn_vWrite(m_oSlot, 16);
        po_Bits->fn_vWrite(m_oLocal, 8);
        po_Bits->fn_vWrite(m_p_stObject->fn_ulGetOwner(), 8);
        return po_Bits;
    }
    CBitNumber<16> m_oSlot;
    CBitNumber<8>  m_oLocal;
    tdstServerSlot    *m_p_stObject;
};

struct tdstAllSectionsMessage
{
    tdstAllSectionsMessage(unsigned long ulSlot, tdstServerSlot *p_stObject) : m_ulSlot(ulSlot), m_p_stObject(p_stObject) {}
    /* 0x0054A220 */
    CMessageBits *fn_po_Bits(void) const
    {
        CMessageBits *po_Bits = new CMessageBits(m_p_stObject->m_p_stDescription->m_ulNbBits + 0x18);
        unsigned long     ulLast = m_p_stObject->m_p_stDescription->m_oSections.size() - 1;

        po_Bits->fn_vWrite(3, 3);
        po_Bits->fn_vWrite(m_ulSlot, 16);
        po_Bits->fn_vWrite(ulLast, 5);
        NET_fn_vWriteData(po_Bits, m_p_stObject->m_p_ucVars, m_p_stObject->m_p_stDescription->m_ulNbBits);
        return po_Bits;
    }
    unsigned long        m_ulSlot;
    tdstServerSlot *m_p_stObject;
};

struct tdstDeleteSlotMessage
{
    tdstDeleteSlotMessage(unsigned long ulSlot) : m_ulSlot(ulSlot) {}
    /* 0x0054A670 */
    CMessageBits *fn_po_Bits(void) const
    {
        CMessageBits *po_Bits = new CMessageBits(0x13);

        po_Bits->fn_vWrite(5, 3);
        po_Bits->fn_vWrite(m_ulSlot, 16);
        return po_Bits;
    }
    unsigned long     m_ulSlot;
};

struct tdstOwnerMessage
{
    tdstOwnerMessage(unsigned long ulSlot, unsigned long ulOwner) : m_ulSlot(ulSlot), m_ulOwner(ulOwner) {}
    CMessageBits *fn_po_Bits(void) const
    {
        CMessageBits *po_Bits = new CMessageBits(0x1B);

        po_Bits->fn_vWrite(6, 3);
        po_Bits->fn_vWrite(m_ulSlot, 16);
        po_Bits->fn_vWrite(m_ulOwner, 8);
        return po_Bits;
    }
    unsigned long m_ulSlot;
    unsigned long m_ulOwner;
};

struct tdstSectionMessage
{
    tdstSectionMessage(unsigned long ulSlot, tdstServerSlot *p_stObject, CBitNumber<5> oSection)
        : m_ulSlot(ulSlot), m_p_stObject(p_stObject), m_ulSection(oSection)
    {
        m_p_stSection = &m_p_stObject->m_p_stDescription->m_oSections[m_ulSection];
    }
    CMessageBits           *fn_po_Bits(void) const;
    CMessageBits           *fn_po_NewBits(void) const
    {
        unsigned long     ulFirst = m_p_stSection[0].m_ulFirstBit;
        unsigned long     ulNbBits = m_p_stSection[1].m_ulFirstBit - ulFirst;
        CMessageBits *po_Bits = new CMessageBits(ulNbBits + 0x18);

        po_Bits->fn_vWrite(4, 3);
        po_Bits->fn_vWrite(m_ulSlot, 16);
        po_Bits->fn_vWrite(m_ulSection, 5);
        po_Bits->fn_vWriteFrom(m_p_stObject->m_p_ucVars, ulFirst, ulNbBits);
        return po_Bits;
    }
    unsigned long               m_ulSlot;
    tdstServerSlot        *m_p_stObject;
    unsigned long               m_ulSection;
    tdstServerSection *m_p_stSection;
};

class CSlotClientGroups : public CNetGroups
{
public:
    CSlotClientGroups(void) {}
    void fn_vSet(CClientGroups *po_Old, CNetGroups *po_New) { fn_vSetGroups(po_Old, po_New); }
    void fn_vSetGroups(CClientGroups *po_Old, CNetGroups *po_New);
};

class CSlotServerPort : public CServerPortOfClients<CSlotClientGroups>
{
public:
    CSlotServerPort(void);
    virtual void fv_vUpdate(unsigned long ulTime);
    virtual void fv_vReceive(unsigned long ulPlayer, CBitReader *po_Bits);
    virtual void fv_vRemoveClient(unsigned long ulPlayer);
    virtual void fv_vAddAdministrator(unsigned long ulPlayer);
    virtual void fv_vRemoveAdministrator(unsigned long ulPlayer) { fv_vRemoveClient(ulPlayer); }
    virtual void fv_vSetGroups(unsigned long ulPlayer, CClientGroups *po_Old, CNetGroups *po_New);
    void fn_vReadNewSlot(unsigned long ulPlayer, CBitReader *po_Bits);
    void fn_vReadNamedSlot(unsigned long ulPlayer, CBitReader *po_Bits);
    void fn_vReadSection(unsigned long ulPlayer, CBitReader *po_Bits);
    void fn_vReadDelete(unsigned long ulPlayer, CBitReader *po_Bits);
    bool fn_bIsNewType(const unsigned long &r_ulType) { return m_oDescriptions.find(r_ulType) == m_oDescriptions.end(); }
    void fn_vAddType(const unsigned long &r_ulType, tdstServerSlotDescription *p_stType) { m_oDescriptions[r_ulType] = p_stType; }
    void fn_vReadType(unsigned long ulPlayer, CBitReader *po_Bits);
    void fn_vReadOwner(unsigned long ulPlayer, CBitReader *po_Bits);
    void fn_vGetClients(CNetSet<unsigned long> &r_oPlayers, tdstServerSlot *p_stObject, unsigned char ucHas);
    void fn_vSendNewSlot(unsigned long ulSlot, tdstServerSlot *p_stObject);
    void fn_vDeleteUnused(CNetMap<unsigned long, tdstServerSlot *>::iterator oObject);
    void fn_vSetOwner(unsigned long ulSlot, tdstServerSlot *p_stObject, unsigned long ulOwner, unsigned long ulPlayer);
    void fn_vSendSection(unsigned long ulPlayer, unsigned long ulSlot, CNetNumber oSection, tdstServerSlot *p_stObject);
    void fn_vSendSlotTo(unsigned long ulPlayer, unsigned long ulSlot, tdstServerSlot *p_stObject)
    {
        fn_vSendReliableTo(ulPlayer, tdstNewSlotMessage(ulSlot, p_stObject).fn_po_Bits());
        p_stObject->m_oClients.insert(ulPlayer);
    }
    void fn_vSendSlotAccepted(unsigned long ulPlayer, unsigned long ulSlot, unsigned long ulLocal, tdstServerSlot *p_stObject)
    {
        fn_vSendReliableTo(ulPlayer, tdstSlotAcceptedMessage(ulSlot, ulLocal, p_stObject).fn_po_Bits());
        p_stObject->m_oClients.insert(ulPlayer);
    }
    void fn_vSendAllSections(unsigned long ulPlayer, unsigned long ulSlot, tdstServerSlot *p_stObject)
    {
        fn_vSendReliableTo(ulPlayer, tdstAllSectionsMessage(ulSlot, p_stObject).fn_po_Bits());
    }
    template <class M> void fn_vSendToAll(CNetSet<unsigned long> &r_oPlayers, const M &r_stMessage)
    {
        CMessageBits *po_Bits = NULL;

        for (CNetSet<unsigned long>::iterator oIt = r_oPlayers.begin(); oIt != r_oPlayers.end(); ++oIt)
        {
            if (po_Bits == NULL)
                po_Bits = r_stMessage.fn_po_Bits();
            else
                po_Bits = new CMessageBits(*po_Bits);
            fn_vSendReliableTo(*oIt, po_Bits);
        }
    }
    template <class M> void fn_vSendToAll(CNetSet<unsigned long> &r_oPlayers, const M &r_stMessage, unsigned long ulPriority)
    {
        CBitWriter *po_Bits = NULL;

        for (CNetSet<unsigned long>::iterator oIt = r_oPlayers.begin(); oIt != r_oPlayers.end(); ++oIt)
        {
            if (po_Bits == NULL)
                po_Bits = r_stMessage.fn_po_NewBits();
            else
                po_Bits = new CBitWriter(*po_Bits);
            fn_vSendUnreliableTo(*oIt, po_Bits, ulPriority, 0);
        }
    }
    CBitNumber<16>                            m_oLast;
    CNetMap<unsigned long, tdstServerSlotDescription *>  m_oDescriptions;
    CNetMap<unsigned long, tdstServerSlot *>  m_oSlots;
    CNetMap<tdNetString, unsigned long>            m_oNames;
    CNetSet<unsigned long>                         m_oUnused;
};

#endif
