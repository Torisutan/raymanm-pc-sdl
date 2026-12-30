#include "NET/netshared.hpp"

extern "C"
{
}

CPersoPort *NET_g_poPersoPort = NULL;

/* 0x004A1580 */
CPersoPort::CPersoPort(void) : m_poVars(NULL), m_hPerso(NULL), m_poNewAlways(NULL), m_bLevelClosed(false), m_bDeaf(false)
{
    NET_g_poPersoPort = this;
    fn_vAddFactory(0, new CAlwaysSlotFactory);
}

/* 0x004A16B0 */
CPersoPort::~CPersoPort()
{
    NET_g_poPersoPort = NULL;
}

void CPersoPort::fv_vReceive(CBitReader *po_Bits)
{
    if (!m_bDeaf)
        CSlotPort::fv_vReceive(po_Bits);
}

/* Rayman Arena, 0x005670D0: the shared objects of the level are forgotten before it ends. Arena shares again at once what its scripts still
 * describe; here nothing is before the actors of the next level start */
void CPersoPort::fn_vCloseLevel(void)
{
    fv_vReset();
    m_bLevelClosed = true;
    m_bDeaf = true;
}

/* everyone has forgotten the old level: what comes from now on belongs to the next one */
void CPersoPort::fn_vNextLevel(void)
{
    m_bDeaf = false;
}

/* the level starts again, and its shared objects with it: they are deleted for everybody, and whoever starts describes them anew. Kept, they would
 * have no owner any more, because the scripts have given them up since, and nobody would lead the race */
void CPersoPort::fn_vRestartLevel(void)
{
    for (CNetMap<unsigned long, CSlot *>::iterator oIt = m_oSlots.begin(), oNext = oIt; oIt != m_oSlots.end(); oIt = oNext)
    {
        CPersoSlot       *po_Shared = (CPersoSlot *)(*oIt).second;
        tdstEngineObject *p_stObject = po_Shared->fn_p_stGetObject();

        ++oNext;
        if (p_stObject && !fn_ucIsAnAlwaysObject(p_stObject))
        {
            /* the last thing a script sets before it starts the level again is what tells the others to do the same */
            if (po_Shared->m_iState == 1 && po_Shared->fn_bIsDescribed())
                po_Shared->m_poVars->fn_vSendLastChanges(po_Shared);
            po_Shared->fn_vDelete();
        }
    }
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

    if (!p_stObject->h_Net || m_bLevelClosed)
        return false;

    CPersoSlot *po_Shared = (CPersoSlot *)p_stObject->h_Net->p_vSharedSlot;

    if (po_Shared && po_Shared->fn_bIsDescribed())
        return false;
    if (m_poVars || m_hPerso)
        return false;
    unsigned long ulType = p_stObject->h_StandardGame->otObjectModelType;

    m_poVars = new CSharedVarList(ulType, !fn_ucIsAnAlwaysObject(p_stObject));
    m_hPerso = hPerso;
    if (p_stObject->h_Net->cSharePosition || p_stObject->h_Net->cShareRotation)
    {
        int iType;

        if (p_stObject->h_Net->cSharePosition)
            iType = p_stObject->h_Net->cShareRotation ? 3 : 1;
        else
            iType = 2;
        fn_vAddVar(hPerso, new CMatrixVar((unsigned long)-1, hPerso, iType));
    }
    if (p_stObject->h_Net->lFlags & 2)
        fn_vAddVar(hPerso, new CChangedVar(new CIntegerValue(32, (long *)&p_stObject->h_StandardGame->ulCustomBits), (unsigned long)-2, 0, 0, 0));
    if (p_stObject->h_Net->lFlags & 4)
        fn_vAddVar(hPerso, new CChangedVar(new CIntegerValue(32, (long *)&p_stObject->h_StandardGame->ulAICustomBits), (unsigned long)-3, 0, 0, 0));
    return true;
}

/* 0x004A1A00 */
void CPersoPort::fn_vAddVar(HIE_tdstSuperObject *hPerso, CSharedVar *po_Var)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Net)
        return;

    CPersoSlot *po_Shared = (CPersoSlot *)p_stObject->h_Net->p_vSharedSlot;

    if (po_Shared && po_Shared->fn_bIsDescribed())
        return;
    if (m_poVars && m_hPerso == hPerso)
        m_poVars->fn_vAdd(po_Var);
}

/* 0x004A1A70 */
CSharedVar *CPersoPort::fn_poGetVar(HIE_tdstSuperObject *hPerso, unsigned char ucVarId)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Net)
        return NULL;
    if (m_poVars && m_hPerso == hPerso)
        return m_poVars->fn_poGetVar(ucVarId);
    return NULL;
}

/* 0x004A1B50 */
void CPersoPort::fn_vEndDescription(HIE_tdstSuperObject *hPerso)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (!p_stObject->h_Net)
        return;

    CPersoSlot *po_Shared = (CPersoSlot *)p_stObject->h_Net->p_vSharedSlot;

    if (po_Shared && po_Shared->fn_bIsDescribed())
        return;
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
}

/* 0x004A1C20 */
void CPersoPort::fn_vNewSlot(HIE_tdstSuperObject *hPerso, CSharedVarList *po_Vars)
{
    tdstEngineObject *p_stObject = hPerso->hLinkedObject.p_stCharacter;

    if (p_stObject->h_Net->p_vSharedSlot)
        return;
    try
    {
        CPersoSlot *po_Shared;

        if (fn_ucIsAnAlwaysObject(p_stObject))
            po_Shared = new CAlwaysSlot(po_Vars, hPerso);
        else
            po_Shared = new CNamedPersoSlot(po_Vars, hPerso);
        p_stObject->h_Net->p_vSharedSlot = po_Shared;
    }
    catch (int iError)
    {
    }
}

/* 0x004A1D00 */
void CPersoPort::fn_vInitPerso(HIE_tdstSuperObject *hPerso, bool bAlways)
{
    if (!bAlways && !m_bDeaf)
        m_bLevelClosed = false;
    if ((hPerso->hLinkedObject.p_stCharacter->h_Net->lFlags & 1) && fn_bStartDescription(hPerso))
        fn_vEndDescription(hPerso);
}

/* 0x004A1D60 */
CSlot *CAlwaysSlotFactory::fv_poNewSlot(unsigned long ulType, unsigned long ulId, CBitReader *po_Bits)
{
    return new CAlwaysSlot(ulType, ulId, po_Bits);
}
