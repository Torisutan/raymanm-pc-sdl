#include "SND/sndcidobjbank.hpp"

using namespace usnd;

/* 0x0046A600 */
usnd::CIdObjBankMgr::~CIdObjBankMgr()
{
    f_bDeleteAllBanks();
    m_oSource.f_vClearObjs();
}

/* 0x0046A6C0 */
CIdObjBank *usnd::CIdObjBankMgr::f_poGetBank(const char *szName)
{
    CIdObjBank  *po_Bank;
    tdoBanks::iterator o_It;
    sstring            o_Name(szName);

    o_It = m_oBanks.find(o_Name);
    if (o_It == m_oBanks.end())
    {
        po_Bank = new CIdObjBank(szName, m_oSource);
        m_oBanks.insert(tdoBanks::V(o_Name, po_Bank));
    }
    else
        po_Bank = (*o_It).second;
    return po_Bank;
}

/* 0x0046A800 */
bool usnd::CIdObjBankMgr::f_bDeleteBank(const char *szName)
{
    bool               bAnswer = false;
    tdoBanks::iterator o_It;

    o_It = m_oBanks.find(szName);

    if (o_It != m_oBanks.end())
    {
        CIdObjBank *po_Bank = (*o_It).second;

        if (po_Bank)
        {
            m_oBanks.erase(o_It);
            delete po_Bank;
            bAnswer = true;
        }
    }
    return bAnswer;
}

/* 0x0046A900 */
bool usnd::CIdObjBankMgr::f_bDeleteAllBanks(void)
{
    for (tdoBanks::iterator o_It = m_oBanks.begin(); o_It != m_oBanks.end(); o_It++)
        delete (*o_It).second;
    m_oBanks.clear();
    return true;
}
