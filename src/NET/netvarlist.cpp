#include "NET/netshared.hpp"
#include <stdlib.h>

/* 0x004A1F30 */
unsigned long CSharedVarList::fn_ulGetNbBits(void)
{
    unsigned long ulNbBits = 0;

    for (CSharedVar **p_poVar = m_oVars.data(), **p_poEnd = p_poVar + m_oVars.size(); p_poVar != p_poEnd; ++p_poVar)
        ulNbBits += (*p_poVar)->fv_iGetNbBits();
    return ulNbBits;
}

/* 0x004A1F60 */
void CSharedVarList::fn_vWrite(CBitWriter *po_Bits)
{
    for (CSharedVar **p_poVar = m_oVars.data(), **p_poEnd = p_poVar + m_oVars.size(); p_poVar != p_poEnd; ++p_poVar)
        (*p_poVar)->fv_vWrite(po_Bits);
}

/* 0x004A1F90 */
void CSharedVarList::fn_vRead(CBitReader *po_Bits)
{
    for (CSharedVar **p_poVar = m_oVars.data(), **p_poEnd = p_poVar + m_oVars.size(); p_poVar != p_poEnd; ++p_poVar)
    {
        CSharedVar *po_Var = *p_poVar;

        po_Var->fv_vRead(po_Bits);
        po_Var->m_bUpdated = true;
    }
}

/* 0x004A1FC0 */
void CSharedVarList::fn_vSendChanged(CSlot *po_Object, unsigned long ulTime)
{
    for (CSharedVar **p_poVar = m_oVars.data(); p_poVar != m_oVars.data() + m_oVars.size(); ++p_poVar)
    {
        CSharedVar *po_Var = *p_poVar;

        if (abs((int)(ulTime - po_Var->m_iLastTime)) >= po_Var->m_iTimeOut)
        {
            po_Var->m_iLastTime = ulTime;
            if (po_Var->fv_bHasChanged())
                po_Object->fn_vSendSection(po_Var->fn_ulGetSection());
        }
    }
}

/* those whose time has not come too: the object is about to be deleted */
void CSharedVarList::fn_vSendLastChanges(CSlot *po_Object)
{
    for (CSharedVar **p_poVar = m_oVars.data(); p_poVar != m_oVars.data() + m_oVars.size(); ++p_poVar)
    {
        if ((*p_poVar)->fv_bHasChanged())
            po_Object->fn_vSendSection((*p_poVar)->fn_ulGetSection());
    }
}

/* 0x004A2040 */
void CSharedVarList::fn_vUpdate(void)
{
    for (CSharedVar **p_poVar = m_oVars.data(), **p_poEnd = p_poVar + m_oVars.size(); p_poVar != p_poEnd; ++p_poVar)
        (*p_poVar)->fv_vUpdate();
}

/* 0x004A1DD0 */
void CSharedVarList::fn_vAdd(CSharedVar *po_Var)
{
    tdstSlotDescription *p_stType = m_p_stDescription.get();
    unsigned long        ulIndex = p_stType->fn_iAddSection(po_Var->fv_iGetNbBits(), po_Var->m_oFlag.m_ulNumber, po_Var->m_iPriority);

    po_Var->m_iSection = ulIndex;
    fn_vSetSectionOf(po_Var->m_ulVarId, ulIndex);
    m_oVars.push_back(po_Var);
}
