#include "NET/netserver.hpp"

struct tdstChangeGroups
{
    tdstChangeGroups(unsigned int ulPlayer, CClientGroups *po_Old, CNetGroups *po_New) : m_ulPlayer(ulPlayer), m_poOld(po_Old), m_poNew(po_New) {}
    void operator()(std::pair<const unsigned int, CServerPort *> &r_oPair) { r_oPair.second->fv_vSetGroups(m_ulPlayer, m_poOld, m_poNew); }
    unsigned int      m_ulPlayer;
    CClientGroups *m_poOld;
    CNetGroups *m_poNew;
};

/* 0x005474C0 */
void CControlServerPort::fv_vReceive(unsigned int ulPlayer, CBitReader *po_Bits)
{
    switch (po_Bits->fn_ulRead(3))
    {
        case 1:
        {
            CNetGroups oFlags;

            NET_fn_poReadGroups(po_Bits, oFlags);

            CNetMap<unsigned int, CServerPort *> &r_oHandlers = NET_g_poServerSession->m_oPorts;

            std::for_each(r_oHandlers.begin(), r_oHandlers.end(), tdstChangeGroups(ulPlayer, fn_poGetClient(ulPlayer), &oFlags));
            break;
        }
        case 4:
        {
            unsigned int      ulTarget = NET_fn_lReadLong(po_Bits);
            unsigned int      ulClient = NET_fn_lReadLong(po_Bits);
            unsigned int      ulNumber = NET_fn_lReadLong(po_Bits);
            char              a256_cText[256];
            CBitWriter *po_New;

            NET_fn_vReadLongText(po_Bits, a256_cText, sizeof(a256_cText));
            po_New = new CBitWriter(72);
            po_New->fn_vWrite(4, 3);
            po_New->fn_vWrite(ulClient, 32);
            po_New->fn_vWrite(ulNumber, 32);
            NET_fn_vWriteLongText(po_New, a256_cText);
            if (m_oClients.find(ulTarget) != m_oClients.end())      /* it may have left */
                fn_vSendReliableTo(ulTarget, po_New);
            else
                delete po_New;
            break;
        }
    }
}

/* 0x00547680 */
void CControlServerPort::fv_vUpdate(unsigned int ulTime)
{
    CBitWriter *po_Bits = new CBitWriter(8);

    po_Bits->fn_vWrite(0, 3);
    fn_vSendUnreliableTo(0, po_Bits, 1, 0);
}

/* 0x00547710 */
void CControlServerPort::fv_vAddClient(unsigned int ulPlayer, unsigned int ulNumber)
{
    CServerPortOfClients<CClientGroups>::fv_vAddClient(ulPlayer, ulNumber);

    CBitWriter *po_Bits = new CBitWriter(8);

    po_Bits->fn_vWrite(2, 3);
    fn_vSendReliableTo(ulPlayer, po_Bits);
    po_Bits = new CBitWriter(72);
    po_Bits->fn_vWrite(3, 3);
    po_Bits->fn_vWrite(ulPlayer, 32);
    po_Bits->fn_vWrite(ulNumber, 32);
    fn_vSendReliableTo(0, po_Bits);
}

/* 0x00547850 */
void CControlServerPort::fv_vAddAdministrator(unsigned int ulPlayer)
{
    fv_vAddClient(ulPlayer, 0);
}
