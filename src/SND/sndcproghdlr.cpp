#include "SND/sndproginstrs.hpp"

using namespace usnd;

/* 0x0049A440 */
usnd::CProgHdlr::CProgHdlr(tdstNamedHandlerHdr &ro_Hdr, CResObj *po_ResObj, const char *sz_Name) : CHandler(po_ResObj), m_p_stHdr(&ro_Hdr), m_szName(sz_Name)
{
}

/* 0x0049A490 */
usnd::CProgHdlr::~CProgHdlr()
{
}

/* 0x0049A4A0 */
void usnd::CProgHdlr::fv_vNotify(void *pv_Sender, void *pv_Param)
{
    CResObj *po_ResObj = f_poGetResObj();

    if (!po_ResObj)
        return;

    sstring         oName(m_szName);
    tdstHandlerCall stCall;

    stCall.m_poName = &oName;
    stCall.m_pvParams = pv_Param;
    po_ResObj->fv_vExecCmd(5, &stCall);
    po_ResObj->fv_vExecCmd(0x3EC, 0);
}

/* 0x0049A5A0 */
void usnd::CProgHdlr::fv_vNotCalled(void *pv_Sender, void *pv_Param)
{
    CResObj *po_ResObj = f_poGetResObj();

    if (po_ResObj)
        po_ResObj->fv_vExecCmd(0x3EC, 0);
}
