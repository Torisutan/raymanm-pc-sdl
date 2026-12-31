#ifndef NET_NETSHAREDSERVER_HPP
#define NET_NETSHAREDSERVER_HPP

#include <set>
#include "NET/netserver.hpp"

template <class T> class CNetSet : public std::set<T, std::less<T>, CNetAllocator<T> >
{
};

struct tdstServerSection
{
    unsigned int m_ulFirstBit;
    unsigned int m_ulFlags;
    unsigned int m_ulPriority;
};

struct tdstServerSlotDescription
{
    NET_M_NewDelete
    tdstServerSlotDescription(unsigned int ulType);
    unsigned int m_ulType;
    unsigned int m_ulKind;
    unsigned int m_ulNbBits;
    void fn_vAddSection(unsigned int ulFirstBit, unsigned int ulFlags, unsigned int ulPriority)
    {
        tdstServerSection stElement;

        stElement.m_ulFirstBit = ulFirstBit;
        stElement.m_ulFlags = ulFlags;
        stElement.m_ulPriority = ulPriority;
        m_oSections.push_back(stElement);
    }
    unsigned int fn_ulGetNbBytes(void) { return (m_ulNbBits + 7) >> 3; }
    CNetVector<tdstServerSection> m_oSections;
};

struct tdstServerSlot
{
    NET_M_NewDelete
    tdstServerSlot(void);
    unsigned int  fn_ulGetOwner(void) { return m_ulOwner; }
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
    unsigned int               m_ulOwner;
    CNetNumber           m_oMode;
    tdstServerSlotDescription       *m_p_stDescription;
    CNetGroups           m_oFlags;
    unsigned char             *m_p_ucData;
    unsigned int               m_ulNbBits;
    unsigned char             *m_p_ucVars;
    tdNetString                m_oName;
    bool                       m_bDeleted;
    CNetSet<unsigned int> m_oClients;
    CNetSet<unsigned int> m_oChangedSections;
    CNetNumber           m_oTime;
};

struct tdstNewSlotMessage
{
    tdstNewSlotMessage(unsigned int ulSlot, tdstServerSlot *p_stObject) : m_ulSlot(ulSlot), m_p_stObject(p_stObject) {}
    /* 0x005498C0 */
    CBitWriter *fn_po_Bits(void) const
    {
        CBitWriter *po_Bits = new CBitWriter(m_p_stObject->m_ulNbBits + 0x61);
        unsigned int      ulOwner = m_p_stObject->fn_ulGetOwner();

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
    unsigned int         m_ulSlot;
    tdstServerSlot *m_p_stObject;
};

struct tdstSlotAcceptedMessage
{
    tdstSlotAcceptedMessage(unsigned int ulSlot, unsigned int ulLocal, tdstServerSlot *p_stObject) : m_oSlot(ulSlot), m_oLocal(ulLocal), m_p_stObject(p_stObject) {}
    /* 0x0054A180 */
    CBitWriter *fn_po_Bits(void) const
    {
        CBitWriter *po_Bits = new CBitWriter(0x43);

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
    tdstAllSectionsMessage(unsigned int ulSlot, tdstServerSlot *p_stObject) : m_ulSlot(ulSlot), m_p_stObject(p_stObject) {}
    /* 0x0054A220 */
    CBitWriter *fn_po_Bits(void) const
    {
        CBitWriter *po_Bits = new CBitWriter(m_p_stObject->m_p_stDescription->m_ulNbBits + 0x18);
        unsigned int      ulLast = m_p_stObject->m_p_stDescription->m_oSections.size() - 1;

        po_Bits->fn_vWrite(3, 3);
        po_Bits->fn_vWrite(m_ulSlot, 16);
        po_Bits->fn_vWrite(ulLast, 5);
        NET_fn_vWriteData(po_Bits, m_p_stObject->m_p_ucVars, m_p_stObject->m_p_stDescription->m_ulNbBits);
        return po_Bits;
    }
    unsigned int         m_ulSlot;
    tdstServerSlot *m_p_stObject;
};

struct tdstDeleteSlotMessage
{
    tdstDeleteSlotMessage(unsigned int ulSlot) : m_ulSlot(ulSlot) {}
    /* 0x0054A670 */
    CBitWriter *fn_po_Bits(void) const
    {
        CBitWriter *po_Bits = new CBitWriter(0x13);

        po_Bits->fn_vWrite(5, 3);
        po_Bits->fn_vWrite(m_ulSlot, 16);
        return po_Bits;
    }
    unsigned int      m_ulSlot;
};

struct tdstOwnerMessage
{
    tdstOwnerMessage(unsigned int ulSlot, unsigned int ulOwner) : m_ulSlot(ulSlot), m_ulOwner(ulOwner) {}
    CBitWriter *fn_po_Bits(void) const
    {
        CBitWriter *po_Bits = new CBitWriter(0x1B);

        po_Bits->fn_vWrite(6, 3);
        po_Bits->fn_vWrite(m_ulSlot, 16);
        po_Bits->fn_vWrite(m_ulOwner, 8);
        return po_Bits;
    }
    unsigned int m_ulSlot;
    unsigned int m_ulOwner;
};

struct tdstSectionMessage
{
    tdstSectionMessage(unsigned int ulSlot, tdstServerSlot *p_stObject, CBitNumber<5> oSection)
        : m_ulSlot(ulSlot), m_p_stObject(p_stObject), m_ulSection(oSection)
    {
        m_p_stSection = &m_p_stObject->m_p_stDescription->m_oSections[m_ulSection];
    }
    CBitWriter           *fn_po_Bits(void) const;
    unsigned int                m_ulSlot;
    tdstServerSlot        *m_p_stObject;
    unsigned int                m_ulSection;
    tdstServerSection *m_p_stSection;
};

class CSlotClientGroups : public CNetGroups
{
public:
    CSlotClientGroups(void) {}
    void fn_vSetGroups(CClientGroups *po_Old, CNetGroups *po_New);
};

class CSlotServerPort : public CServerPortOfClients<CSlotClientGroups>
{
public:
    CSlotServerPort(void);
    virtual void fv_vUpdate(unsigned int ulTime);
    virtual void fv_vReceive(unsigned int ulPlayer, CBitReader *po_Bits);
    virtual void fv_vRemoveClient(unsigned int ulPlayer);
    virtual void fv_vAddAdministrator(unsigned int ulPlayer);
    virtual void fv_vRemoveAdministrator(unsigned int ulPlayer) { fv_vRemoveClient(ulPlayer); }
    virtual void fv_vSetGroups(unsigned int ulPlayer, CClientGroups *po_Old, CNetGroups *po_New);
    void fn_vReadNewSlot(unsigned int ulPlayer, CBitReader *po_Bits);
    void fn_vReadNamedSlot(unsigned int ulPlayer, CBitReader *po_Bits);
    void fn_vReadSection(unsigned int ulPlayer, CBitReader *po_Bits);
    void fn_vReadDelete(unsigned int ulPlayer, CBitReader *po_Bits);
    bool fn_bIsNewType(const unsigned int &r_ulType) { return m_oDescriptions.find(r_ulType) == m_oDescriptions.end(); }
    void fn_vAddType(const unsigned int &r_ulType, tdstServerSlotDescription *p_stType) { m_oDescriptions[r_ulType] = p_stType; }
    void fn_vReadType(unsigned int ulPlayer, CBitReader *po_Bits);
    void fn_vReadOwner(unsigned int ulPlayer, CBitReader *po_Bits);
    void fn_vClear(void);
    void fn_vGetClients(CNetSet<unsigned int> &r_oPlayers, tdstServerSlot *p_stObject, unsigned char ucHas);
    void fn_vSendNewSlot(unsigned int ulSlot, tdstServerSlot *p_stObject);
    void fn_vDeleteUnused(CNetMap<unsigned int, tdstServerSlot *>::iterator oObject);
    void fn_vSendChangedSections(unsigned int ulSlot, tdstServerSlot *p_stObject);
    void fn_vSetOwner(unsigned int ulSlot, tdstServerSlot *p_stObject, unsigned int ulOwner, unsigned int ulPlayer);
    void fn_vSendSection(unsigned int ulPlayer, unsigned int ulSlot, CNetNumber oSection, tdstServerSlot *p_stObject);
    void fn_vSendSlotTo(unsigned int ulPlayer, unsigned int ulSlot, tdstServerSlot *p_stObject)
    {
        fn_vSendReliableTo(ulPlayer, tdstNewSlotMessage(ulSlot, p_stObject).fn_po_Bits());
        p_stObject->m_oClients.insert(ulPlayer);
    }
    void fn_vSendSlotAccepted(unsigned int ulPlayer, unsigned int ulSlot, unsigned int ulLocal, tdstServerSlot *p_stObject)
    {
        fn_vSendReliableTo(ulPlayer, tdstSlotAcceptedMessage(ulSlot, ulLocal, p_stObject).fn_po_Bits());
        p_stObject->m_oClients.insert(ulPlayer);
    }
    void fn_vSendAllSections(unsigned int ulPlayer, unsigned int ulSlot, tdstServerSlot *p_stObject)
    {
        fn_vSendReliableTo(ulPlayer, tdstAllSectionsMessage(ulSlot, p_stObject).fn_po_Bits());
    }
    template <class M> void fn_vSendToAll(CNetSet<unsigned int> &r_oPlayers, const M &r_stMessage)
    {
        CBitWriter *po_Bits = NULL;

        for (CNetSet<unsigned int>::iterator oIt = r_oPlayers.begin(); oIt != r_oPlayers.end(); ++oIt)
        {
            if (po_Bits == NULL)
                po_Bits = r_stMessage.fn_po_Bits();
            else
                po_Bits = new CBitWriter(*po_Bits);
            fn_vSendReliableTo(*oIt, po_Bits);
        }
    }
    template <class M> void fn_vSendToAll(CNetSet<unsigned int> &r_oPlayers, const M &r_stMessage, unsigned int ulPriority)
    {
        CBitWriter *po_Bits = NULL;

        for (CNetSet<unsigned int>::iterator oIt = r_oPlayers.begin(); oIt != r_oPlayers.end(); ++oIt)
        {
            if (po_Bits == NULL)
                po_Bits = r_stMessage.fn_po_Bits();
            else
                po_Bits = new CBitWriter(*po_Bits);
            fn_vSendUnreliableTo(*oIt, po_Bits, ulPriority, 0);
        }
    }
    CBitNumber<16>                            m_oLast;
    CNetMap<unsigned int, tdstServerSlotDescription *>  m_oDescriptions;
    CNetMap<unsigned int, tdstServerSlot *>  m_oSlots;
    CNetMap<tdNetString, unsigned int>            m_oNames;
};

#endif
