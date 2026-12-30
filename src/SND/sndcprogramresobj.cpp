#include "SND/sndproginstrs.hpp"

using namespace usnd;

/* 0x00480E70 */
usnd::CTimers::CTimers(void) : m_uiNextId(1)
{
}

/* 0x00480EC0 */
usnd::CTimers::~CTimers()
{
}

/* 0x00480F60 */
void usnd::CTimers::f_vRemoveTimers(unsigned int uiId)
{
    m_oTimers.erase(uiId);
    if (uiId < m_uiNextId)
        m_uiNextId = uiId;
}

/* 0x004810E0 */
unsigned int usnd::CTimers::f_vAddTimer(unsigned int uiDelay, CNotifTarget *po_Target)
{
    unsigned int uiId = m_uiNextId;
    spair<CTimerMap::iterator, bool> oResult;
    CTimerMap::iterator it;

    oResult = m_oTimers.insert(CTimerMap::V(uiId, CTimer()));
    (*oResult.first).second.f_bSet(uiDelay, uiDelay, po_Target, 0, true);
    it = m_oTimers.end();
    --it;
    m_uiNextId = (*it).first + 1;
    return uiId;
}

/* 0x00481200 */
usnd::CProgramResObj::CProgramResObj(CProgramResData &ro_ResData)
    : CResObj(ro_ResData, CProgramResType::fs_roGetInst()), m_pfnGetFn(CProgInstrs::fs_poGetFn), m_bUnknown34(false), m_bInitialised(false), m_poContext(0)
{
    unsigned char *p_ucProgram = ((CProgramResData &)f_roGetResData()).f_pcGetDataPtr();

    if (m_oGlobals.f_bInit(ro_ResData.m_oHdr, p_ucProgram, this))
    {
        m_bInitialised = true;

        CPrgDbgCtrl &ro_Ctrl = CPrgDbgCtrl::fs_roGetInst();

        ro_Ctrl.f_roGetInterf().fv_vNewPrgObj(this);
    }
}

/* 0x004812E0 */
usnd::CProgramResObj::~CProgramResObj()
{
    CProgramResData *po_Data = (CProgramResData *)&f_roGetResData();

    if (po_Data)
        f_bInterpretDestr(m_poContext, po_Data->m_oHdr);
}

/* 0x00481370 */
void usnd::CProgramResObj::f_vStartConstr(CProgramContext *po_Context)
{
    m_poContext = po_Context;
    f_bInterpretConstr(m_poContext, ((CProgramResData &)f_roGetResData()).m_oHdr);
}

/* 0x004813A0 */
bool usnd::CProgramResObj::f_vCallHandler(const sstring &ro_Name, void *pv_Params)
{
    CProgHdlr *po_Handler = f_roGetGlobals().f_roGetHdlrMgr().fv_poGetHdlr(ro_Name);

    if (!po_Handler)
        return false;
    f_vInterpretHdlr(*po_Handler, pv_Params, ro_Name);
    return true;
}

/* 0x004813E0 */
void usnd::CProgramResObj::fv_vExecCmd(unsigned int uiCmd, void *pv_Param)
{
    static const sstring so_Name("StdHandler");
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();
    CProgHdlr *po_Handler;

    switch (uiCmd)
    {
    case 4:
        po_Handler = f_roGetGlobals().f_roGetHdlrMgr().f_poGetCmdHdlr(4);
        if (po_Handler)
            f_vInterpretHdlr(*po_Handler, pv_Param, so_Name);
        else
            ((CBoolRefParam *)pv_Param)->f_vSetValue(true);
        break;
    case 5:
        g_oPlayCritSect.f_vEnter();
        f_vCallHandler(*((tdstHandlerCall *)pv_Param)->m_poName, ((tdstHandlerCall *)pv_Param)->m_pvParams);
        g_oPlayCritSect.f_vLeave();
        break;
    case 14:
        po_Handler = f_roGetGlobals().f_roGetHdlrMgr().f_poGetCmdHdlr(14);
        if (po_Handler)
            f_vInterpretHdlr(*po_Handler, pv_Param, so_Name);
        else
        {
            float *p_fParams = (float *)pv_Param;

            po_Handler = f_roGetGlobals().f_roGetHdlrMgr().f_poGetCmdHdlr(6);
            if (po_Handler)
                f_vInterpretHdlr(*po_Handler, &p_fParams[2], so_Name);
            po_Handler = f_roGetGlobals().f_roGetHdlrMgr().f_poGetCmdHdlr(9);
            if (po_Handler)
                f_vInterpretHdlr(*po_Handler, &p_fParams[1], so_Name);
            po_Handler = f_roGetGlobals().f_roGetHdlrMgr().f_poGetCmdHdlr(12);
            if (po_Handler)
                f_vInterpretHdlr(*po_Handler, p_fParams, so_Name);
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
    case 9:
        po_Handler = f_roGetGlobals().f_roGetHdlrMgr().f_poGetCmdHdlr(uiCmd);
        if (po_Handler)
            f_vInterpretHdlr(*po_Handler, pv_Param, so_Name);
        break;
    case 0x3E8:
        g_oPlayCritSect.f_vEnter();
        f_vStartConstr((CProgramContext *)pv_Param);
        g_oPlayCritSect.f_vLeave();
        break;
    case 0x3E9:
        g_oPlayCritSect.f_vEnter();
        f_vRunMain(m_poContext, ro_Data.m_oHdr);
        g_oPlayCritSect.f_vLeave();
        break;
    case 0x3EA:
        {
            tdstParentCmd *p_stCmd = (tdstParentCmd *)pv_Param;
            CBoolRefParam *po_Done = (CBoolRefParam *)p_stCmd->m_pvParam;

            po_Done->f_vSetValue(f_roGetGlobals().f_roGetHdlrMgr().f_poGetCmdHdlr(*p_stCmd->m_p_uiCmd) != 0);
        }
        break;
    case 0x3EB:
        f_vCallHandler(*((tdstHandlerCall *)pv_Param)->m_poName, ((tdstHandlerCall *)pv_Param)->m_pvParams);
        break;
    case 0x3EC:
        g_oPlayCritSect.f_vEnter();
        m_poContext->fv_vReleaseRunningObjRef(*this);
        g_oPlayCritSect.f_vLeave();
        break;
    case 0x3EF:
        g_oPlayCritSect.f_vEnter();
        f_bInterpretWithoutStack(m_poContext, ro_Data.m_oHdr);
        g_oPlayCritSect.f_vLeave();
        break;
    case 0x3ED:
        {
            g_oPlayCritSect.f_vEnter();

            tdstStartTimer *p_stStart = (tdstStartTimer *)pv_Param;
            unsigned int uiIdType = p_stStart->m_uiIdType;
            unsigned int *p_uiId = p_stStart->m_p_uiId;
            unsigned int uiDelay = p_stStart->m_uiDelay;
            CNotifTarget *po_Target = p_stStart->m_poTarget;
            unsigned int uiId = m_oTimers.f_vAddTimer(uiDelay, po_Target);

            if (uiIdType == 1 && p_uiId)
                *p_uiId = uiId;
            g_oPlayCritSect.f_vLeave();
        }
        break;
    case 0x3EE:
        g_oPlayCritSect.f_vEnter();
        {
            unsigned int uiId = *(unsigned int *)pv_Param;

            m_oTimers.f_vRemoveTimers(uiId);
        }
        g_oPlayCritSect.f_vLeave();
        break;
    }
}

/* 0x004817B0 */
void usnd::CProgramResObj::f_vInterpretHdlr(CProgHdlr &ro_Handler, void *pv_Params, const sstring &ro_Name)
{
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (ro_Handler.f_poGetResObj() == this && oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, (unsigned char *)pv_Params))
    {
        oContext.f_vSetProgramContext(*m_poContext);
        if (oContext.f_bSetForHdlr(ro_Handler))
        {
            CPrgDbgCtrl &ro_Ctrl = CPrgDbgCtrl::fs_roGetInst();

            ro_Ctrl.f_roGetInterf().fv_vHdlrCall(oContext, ro_Name);
            f_vInterpret(oContext);
        }
    }
}

/* 0x00481890 */
bool usnd::CProgramResObj::f_vRunMain(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    bool bOk = true;
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.f_vSetProgramContext(*po_Context);
    if (oContext.f_bSetForMain(ro_Hdr))
    {
        if (!f_vInterpret(oContext))
            bOk = false;
    }
    return bOk;
}

/* 0x00481970 */
bool usnd::CProgramResObj::f_bInterpretConstr(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.f_vSetProgramContext(*po_Context);
    if (!oContext.f_bSetForConstr(ro_Hdr))
        return false;
    return f_vInterpret(oContext);
}

/* 0x00481A70 */
bool usnd::CProgramResObj::f_bInterpretDestr(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.f_vSetProgramContext(*po_Context);
    if (!oContext.f_bSetForDestr(ro_Hdr))
        return false;
    return f_vInterpret(oContext);
}

/* 0x00481B70 */
bool usnd::CProgramResObj::f_bInterpretWithoutStack(CProgramContext *po_Context, CProgramHdr &ro_Hdr)
{
    CProgExecContext oContext(*this, m_pfnGetFn);
    CProgramResData &ro_Data = (CProgramResData &)f_roGetResData();

    if (!oContext.f_bInit(ro_Data.m_oHdr, ro_Data.f_pcGetDataPtr(), m_oGlobals, 0))
        return false;
    oContext.f_vSetProgramContext(*po_Context);
    if (!oContext.f_bSetWithoutStack(ro_Hdr))
        return false;
    return f_vInterpret(oContext);
}

/* 0x00481C70 */
bool usnd::CProgramResObj::f_vInterpret(CProgExecContext &ro_Context)
{
    while (true)
    {
        if (ro_Context.m_uiCodePos >= ro_Context.m_uiCodeSize)
            break;

        unsigned short uwInstr = *(unsigned short *)&ro_Context.m_p_ucCode[ro_Context.m_uiCodePos];
        tdpfn_vProgInstr pfn_vInstr = ro_Context.m_ro_pfnGetFn(uwInstr);

        pfn_vInstr(ro_Context);
    }
    return true;
}

/* 0x00481CA0 */
CProgGlobals &usnd::CProgramResObj::f_roGetGlobals(void)
{
    return m_oGlobals;
}
