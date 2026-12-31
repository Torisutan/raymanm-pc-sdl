#include "SND/sndproginstrs.hpp"

using namespace usnd;

usnd::CIntPtr::CIntPtr(CProgExecContext &ro_Context) : CValuePtr(ro_Context), m_p_iValue(0)
{
}

/* 0x00492D10 */
bool usnd::CIntPtr::f_bWriteAccess(void)
{
    int         iOffset;

    switch (m_roContext.f_uwGetCode())
    {
        case eOperandLocal:
            m_p_iValue = (int *)(m_roContext.m_p_ucStack - m_roContext.f_iGetOperand() + m_roContext.m_uiStackPos);
            m_roContext.m_uiCodePos += 6;
            m_bIsVar = false;
            return true;
        case eOperandProgGlobal:
            m_p_iValue = (int *)&m_roContext.m_p_ucGlobals[m_roContext.f_iGetOperand()];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
        Ok:
            return true;
        case eOperandOutParam:
            iOffset = m_roContext.f_iGetOperand();
            m_roContext.m_uiCodePos += 6;
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_iValue = (int *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
                    m_bIsVar = false;
                    return m_p_iValue ? true : false;
                case 2:
                    m_poVar = (TTypedVar<int> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eInt)
                    {
                        m_bIsVar = true;
                        return true;
                    }
                    return false;
            }
            return false;
        case 9:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess4C;
            int         iOffset = m_roContext.f_iGetOperand();

            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_p_iValue = 0;
                return false;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);
            if (m_poVar)
            {
                if (m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType)
                {
                    if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eInt)
                        goto Ok;
                }
                m_poVar = 0;
            }
            return false;
        }
        case 11:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess50;
            int         iOffset = m_roContext.f_iGetOperand();

            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_p_iValue = 0;
                return false;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eInt)
            {
                m_poVar = 0;
                return false;
            }
            goto Ok;
        }
        default:
            m_p_iValue = 0;
            m_bIsVar = false;
            return false;
    }
}

/* 0x00492EB0 */
bool usnd::CIntPtr::f_bReadWriteAccess(int &ri_Value)
{
    int  iOffset;
    bool bResult;

    switch (m_roContext.f_uwGetCode())
    {
        case eOperandLocal:
            iOffset = m_roContext.f_iGetOperand();
            m_p_iValue = (int *)(m_roContext.m_uiStackPos - iOffset + m_roContext.m_p_ucStack);
            bResult = true;
            ri_Value = fn_oGetValue<int>(&m_roContext.m_p_ucStack[m_roContext.m_uiStackPos - iOffset]);
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            break;
        case eOperandProgGlobal:
            iOffset = m_roContext.f_iGetOperand();
            m_p_iValue = (int *)&m_roContext.m_p_ucGlobals[iOffset];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            if (m_p_iValue)
                ri_Value = fn_oGetValue<int>(m_p_iValue);
            bResult = true;
            ri_Value = fn_oGetValue<int>(&m_roContext.m_p_ucGlobals[iOffset]);
            break;
        case eOperandOutParam:
            iOffset = m_roContext.f_iGetOperand();
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_iValue = (int *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
                    m_bIsVar = false;
                    if (m_p_iValue)
                        ri_Value = fn_oGetValue<int>(m_p_iValue);
                    else
                        ri_Value = 0;
                    m_roContext.m_uiCodePos += 6;
                    bResult = m_p_iValue != 0;
                    break;
                case 2:
                    m_poVar = (TTypedVar<int> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
                    m_roContext.m_uiCodePos += 6;
                    m_bIsVar = false;
                    m_p_iValue = 0;
                    bResult = false;
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eInt)
                    {
                        m_bIsVar = true;
                        bResult = true;
                    }
                    break;
                default:
                    bResult = false;
                    break;
            }
            break;
        case 9:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess4C;
            int         iOffset = m_roContext.f_iGetOperand();

            m_roContext.m_uiCodePos += 6;
            ri_Value = 0;
            bResult = false;
            if (!poAccess)
            {
                m_p_iValue = 0;
                break;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                break;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                break;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eInt)
            {
                m_poVar = 0;
                break;
            }
            bResult = true;
            ri_Value = m_poVar->f_oGetValue();
            break;
        }
        case 11:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess50;
            int         iOffset = m_roContext.f_iGetOperand();

            m_roContext.m_uiCodePos += 6;
            ri_Value = 0;
            bResult = false;
            if (!poAccess)
            {
                m_p_iValue = 0;
                break;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<int> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                break;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                break;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eInt)
            {
                m_poVar = 0;
                break;
            }
            ri_Value = m_poVar->f_oGetValue();
            bResult = true;
            break;
        }
        default:
            m_p_iValue = 0;
            ri_Value = 0;
            m_bIsVar = false;
            bResult = false;
            break;
    }
    return bResult;
}

/* 0x00493140 */
void usnd::CIntPtr::f_vWrite(int iValue)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(iValue);
    }
    else if (m_p_iValue)
        fn_vSetValue<int>(m_p_iValue, iValue);
}
