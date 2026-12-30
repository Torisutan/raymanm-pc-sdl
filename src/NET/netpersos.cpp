#include "NET/netshared.hpp"

extern "C"
{
#include "GAM/Actions/StdGame.h"
#include "GAM/Always.h"
#include "ERM/Specif/cpaer.h"
}

CPersoPort *NET_g_poPersoPort = NULL;

/* 0x004A1580 */
CPersoPort::CPersoPort(void) : CSlotPort(0), m_poVars(NULL), m_hPerso(NULL), m_poNewAlways(NULL)
{
    NET_g_poPersoPort = this;
    fn_vAddFactory(0, new CAlwaysSlotFactory);
}

/* 0x004A16B0 */
CPersoPort::~CPersoPort()
{
    NET_g_poPersoPort = NULL;
}

/* 0x004A16D0 */
CPersoSlot *CPersoPort::fn_poGetPersoSlot(unsigned long ulId)
{
    CNetMap<unsigned long, CSlot *>::iterator oIt = m_oSlots.find(ulId);

    if (oIt == m_oSlots.end())
        return NULL;
    return (CPersoSlot *)(*oIt).second;
}

/* 0x004A1720 */
bool CPersoPort::fn_bStartDescription(HIE_tdstSuperObject *hPerso)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Unknown_2C)
    {
        FUN_00402EA0(hPerso, 3);
        return false;
    }

    CPersoSlot *po_Shared = (CPersoSlot *)p_stObject->h_Unknown_2C->hUnknown14;

    if (po_Shared && po_Shared->fn_bIsDescribed())
    {
        FUN_00402EA0(hPerso, 6);
        return false;
    }
    if (m_poVars || m_hPerso)
    {
        FUN_00402EA0(hPerso, 8);
        return false;
    }
    unsigned long ulType = p_stObject->h_StandardGame->otObjectModelType;

    m_poVars = new CSharedVarList(ulType, !fn_ucIsAnAlwaysObject(p_stObject));
    m_hPerso = hPerso;
    if (p_stObject->h_Unknown_2C->cUnknown05 || p_stObject->h_Unknown_2C->cUnknown07)
    {
        int iType;

        if (p_stObject->h_Unknown_2C->cUnknown05)
            iType = p_stObject->h_Unknown_2C->cUnknown07 ? 3 : 1;
        else
            iType = 2;
        fn_vAddVar(hPerso, new CMatrixVar((unsigned long)-1, hPerso, iType));
    }
    if (p_stObject->h_Unknown_2C->lUnknown00 & 2)
        fn_vAddVar(hPerso, new CChangedVar(new CIntegerValue(32, (long *)&p_stObject->h_StandardGame->ulCustomBits), (unsigned long)-2, 0, 0, 0, 0));
    if (p_stObject->h_Unknown_2C->lUnknown00 & 4)
        fn_vAddVar(hPerso, new CChangedVar(new CIntegerValue(32, (long *)&p_stObject->h_StandardGame->ulAICustomBits), (unsigned long)-3, 0, 0, 0, 0));
    return true;
}

/* 0x004A1A00 */
void CPersoPort::fn_vAddVar(HIE_tdstSuperObject *hPerso, CSharedVar *po_Var)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Unknown_2C)
    {
        FUN_00402EA0(hPerso, 3);
        return;
    }

    CPersoSlot *po_Shared = (CPersoSlot *)p_stObject->h_Unknown_2C->hUnknown14;

    if (po_Shared && po_Shared->fn_bIsDescribed())
    {
        FUN_00402EA0(hPerso, 6);
        return;
    }
    if (m_poVars && m_hPerso == hPerso)
        m_poVars->fn_vAdd(po_Var);
    else
        FUN_00402EA0(hPerso, 7);
}

/* 0x004A1A70 */
CSharedVar *CPersoPort::fn_poGetVar(HIE_tdstSuperObject *hPerso, unsigned char ucVarId)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Unknown_2C)
    {
        FUN_00402EA0(hPerso, 3);
        return NULL;
    }
    if (m_poVars && m_hPerso == hPerso)
        return m_poVars->fn_poGetVar(ucVarId);
    FUN_00402EA0(hPerso, 7);
    return NULL;
}

/* 0x004A1B50 */
void CPersoPort::fn_vEndDescription(HIE_tdstSuperObject *hPerso)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Unknown_2C)
    {
        FUN_00402EA0(hPerso, 3);
        return;
    }

    CPersoSlot *po_Shared = (CPersoSlot *)p_stObject->h_Unknown_2C->hUnknown14;

    if (po_Shared && po_Shared->fn_bIsDescribed())
    {
        FUN_00402EA0(hPerso, 6);
        return;
    }
    if (m_poVars && m_hPerso == hPerso)
    {
        CSharedVarList *po_Vars = m_poVars;

        if (m_poNewAlways)
        {
            po_Shared = m_poNewAlways;
            m_poNewAlways = NULL;
        }
        if (po_Shared)
            po_Shared->fv_vAttach(po_Vars, p_stObject);
        else
        {
            if (fn_bIsNewType(po_Vars->m_oType))
                fn_vAddType(po_Vars->m_oType, po_Vars->m_p_stDescription.release());
            fn_vNewSlot(m_hPerso, m_poVars);
        }
        m_hPerso = NULL;
        m_poVars = NULL;
    }
    else
        FUN_00402EA0(hPerso, 7);
}

/* 0x004A1C20 */
void CPersoPort::fn_vNewSlot(HIE_tdstSuperObject *hPerso, CSharedVarList *po_Vars)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (p_stObject->h_Unknown_2C->hUnknown14)
    {
        FUN_00402EA0(hPerso, 6);
        return;
    }
    try
    {
        CPersoSlot *po_Shared;

        if (fn_ucIsAnAlwaysObject(p_stObject))
            po_Shared = new CAlwaysSlot(po_Vars, hPerso);
        else
            po_Shared = new CNamedPersoSlot(po_Vars, hPerso);
        p_stObject->h_Unknown_2C->hUnknown14 = po_Shared;
    }
    catch (int iError)
    {
        FUN_00402EA0(hPerso, iError);
    }
}

/* 0x004A1D00 */
void CPersoPort::fn_vInitPerso(HIE_tdstSuperObject *hPerso, bool bAlways)
{
    if ((hPerso->hLinkedObject.p_stCharacter->h_Unknown_2C->lUnknown00 & 1) && fn_bStartDescription(hPerso))
        fn_vEndDescription(hPerso);
}

/* 0x004A1D60 */
CSlot *CAlwaysSlotFactory::fv_poNewSlot(unsigned long ulType, unsigned long ulId, CBitReader *po_Bits)
{
    return new CAlwaysSlot(ulType, ulId, po_Bits);
}
