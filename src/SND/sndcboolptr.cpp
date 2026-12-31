#include "SND/sndproginstrs.hpp"

using namespace usnd;

usnd::CBoolPtr::CBoolPtr(CProgExecContext &ro_Context) : CValuePtr(ro_Context), m_p_bValue(0)
{
}

/* 0x00493940 */
bool usnd::CBoolPtr::f_bWriteAccess(void)
{
    int  iOffset;
    bool bResult;

    switch (m_roContext.f_uwGetCode())
    {
        case eOperandLocal:
            m_p_bValue = (bool *)(m_roContext.m_p_ucStack - m_roContext.f_iGetOperand() + m_roContext.m_uiStackPos);
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            bResult = true;
            break;
        case eOperandProgGlobal:
            m_p_bValue = (bool *)&m_roContext.m_p_ucGlobals[m_roContext.f_iGetOperand()];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            bResult = true;
            break;
        case 9:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess4C;
            int         iOffset = m_roContext.f_iGetOperand();

            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_p_bValue = 0;
                bResult = false;
                break;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<bool> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
            {
                bResult = false;
                break;
            }
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                bResult = false;
                break;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eBool)
            {
                m_poVar = 0;
                bResult = false;
                break;
            }
            bResult = true;
            break;
        }
        case eOperandOutParam:
            iOffset = m_roContext.f_iGetOperand();
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_bValue = (bool *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
                    m_bIsVar = false;
                    m_roContext.m_uiCodePos += 6;
                    bResult = m_p_bValue != 0;
                    break;
                case 2:
                    m_poVar = (TTypedVar<bool> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
                    m_roContext.m_uiCodePos += 6;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eBool)
                    {
                        m_bIsVar = true;
                        bResult = true;
                        break;
                    }
                    bResult = false;
                    break;
                default:
                    m_roContext.m_uiCodePos += 6;
                    m_bIsVar = false;
                    m_p_bValue = 0;
                    bResult = false;
                    break;
            }
            break;
        case 11:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess50;
            int         iOffset = m_roContext.f_iGetOperand();

            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_p_bValue = 0;
                bResult = false;
                break;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<bool> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
            {
                bResult = false;
                break;
            }
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                bResult = false;
                break;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eBool)
            {
                m_poVar = 0;
                bResult = false;
                break;
            }
            bResult = true;
            break;
        }
        default:
            m_p_bValue = 0;
            m_bIsVar = false;
            bResult = false;
            break;
    }
    return bResult;
}

void usnd::CBoolPtr::f_vWrite(bool bValue)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(bValue);
    }
    else if (m_p_bValue)
        *m_p_bValue = bValue;
}
