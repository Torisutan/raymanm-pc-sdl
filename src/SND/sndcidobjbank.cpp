#include "SND/sndcidobjbank.hpp"

using namespace usnd;

static CIdObjPtrMgr &gs_roIdObjPtrMgr = CIdObjPtrMgr::fs_roGetInst();

/* 0x0046BF00 */
CIdObj *usnd::CIdObjBank::f_poLoadIdObj(const CUUID &ro_Id)
{
    if (m_oIds.find(ro_Id) == m_oIds.end())
        m_oIds.insert(ro_Id);

    CIdObj *po_Obj = gs_roIdObjPtrMgr.f_poGetIdObj(ro_Id);

    if (po_Obj)
        return po_Obj;
    po_Obj = m_roSource.fv_poLoadIdObj(ro_Id);
    if (po_Obj)
    {
        for (int i = 0; i < 10; i++)
        {
            tdoIds o_Ids;

            gs_roIdObjPtrMgr.f_vGetMissingIds(o_Ids);
            m_roSource.fv_vLoadIdObjs(o_Ids);
            if (o_Ids.size() == 0)
                break;
        }
    }
    return po_Obj;
}

/* 0x0046C070 */
usnd::CIdObjBank::~CIdObjBank()
{
    for (tdoIds::iterator o_It = m_oIds.begin(); o_It != m_oIds.end(); o_It++)
        delete gs_roIdObjPtrMgr.f_poGetIdObj(*o_It);
}
