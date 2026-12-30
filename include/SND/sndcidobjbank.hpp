#ifndef SND_SNDCIDOBJBANK_HPP
#define SND_SNDCIDOBJBANK_HPP

#include "SND/sndcidobjsource.hpp"

namespace usnd
{
class CIdObjBank
{
public:
    SND_M_UsndNewDelete
    CIdObjBank(const char *szName, CIdObjSource &ro_Source) : m_roSource(ro_Source), m_oName(szName) {}
    ~CIdObjBank();
    CIdObj *f_poLoadIdObj(const CUUID &ro_Id);
    typedef sset_class<CUUID, less<CUUID> > tdoIds;
    tdoIds            m_oIds;
    CIdObjSource &m_roSource;
    sstring           m_oName;
};

class CIdObjBankMgr
{
public:
    CIdObjBankMgr(void) {}
    ~CIdObjBankMgr();
    static CIdObjBankMgr &fs_roGetInst(void)
    {
        static CIdObjBankMgr o_Inst;

        return o_Inst;
    }
    CIdObjBank *f_poGetBank(const char *szName);
    bool f_bDeleteBank(const char *szName);
    bool f_bDeleteAllBanks(void);
    typedef smap<sstring, CIdObjBank *, less<sstring> > tdoBanks;
    tdoBanks         m_oBanks;
    CIdObjSource m_oSource;
};
}

#endif
