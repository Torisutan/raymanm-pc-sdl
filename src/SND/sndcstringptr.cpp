#include "SND/sndproginstrs.hpp"

using namespace usnd;

usnd::CStringPtr::CStringPtr(CProgExecContext &ro_Context) : CValuePtr(ro_Context), m_ppoValue(0)
{
}

/* 0x00493170 */
bool usnd::CStringPtr::f_bWriteAccess(void)
{
    int         iOffset;

    switch (m_roContext.f_uwGetCode())
    {
        case eOperandLocal:
            m_ppoValue = (sstring **)(m_roContext.m_p_ucStack - m_roContext.f_iGetOperand() + m_roContext.m_uiStackPos);
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandProgGlobal:
            m_ppoValue = (sstring **)&m_roContext.m_p_ucGlobals[m_roContext.f_iGetOperand()];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return true;
        case eOperandOutParam:
            iOffset = m_roContext.f_iGetOperand();
            m_roContext.m_uiCodePos += 6;
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_ppoValue = (sstring **)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
                    m_bIsVar = false;
                    return fn_oGetValue<sstring *>(m_ppoValue) != 0;
                case 2:
                    m_poVar = (TTypedVar<sstring> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
                    if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eString)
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
                m_ppoValue = 0;
                return false;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
            {
                m_poVar = 0;
                return false;
            }
            return true;
        }
        case 11:
        {
            CVarAccess *poAccess = m_roContext.m_poVarAccess50;
            int         iOffset = m_roContext.f_iGetOperand();

            m_roContext.m_uiCodePos += 6;
            if (!poAccess)
            {
                m_ppoValue = 0;
                return false;
            }
            m_bIsVar = true;

            const char *czName = m_roContext.m_czStrings + iOffset;

            m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
            if (!m_poVar)
                return false;
            if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
            {
                m_poVar = 0;
                return false;
            }
            if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
            {
                m_poVar = 0;
                return false;
            }
            return true;
        }
        default:
            m_ppoValue = 0;
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            return false;
    }
}

/* 0x004932F0 */
bool usnd::CStringPtr::f_bReadWriteAccess(sstring &ro_Value)
{
    unsigned short uwOperand;

    switch (uwOperand = m_roContext.f_uwGetCode())
    {
    case eOperandLocal:
    {
        int iOffset = m_roContext.f_iGetOperand();

        m_ppoValue = (sstring **)(m_roContext.m_p_ucStack - iOffset + m_roContext.m_uiStackPos);
        if (m_ppoValue)
        {
            if (fn_oGetValue<sstring *>(m_ppoValue))
                ro_Value = *fn_oGetValue<sstring *>(m_ppoValue);
            else
                ro_Value = "";
        }
        else
            ro_Value = "";
        m_bIsVar = false;
        m_roContext.f_vNextOperand();
        return true;
    }
    case eOperandProgGlobal:
    {
        int iOffset = m_roContext.f_iGetOperand();

        m_ppoValue = (sstring **)&m_roContext.m_p_ucGlobals[iOffset];
        if (m_ppoValue)
        {
            if (fn_oGetValue<sstring *>(m_ppoValue))
                ro_Value = *fn_oGetValue<sstring *>(m_ppoValue);
            else
                ro_Value = "";
        }
        else
            ro_Value = "";
        m_bIsVar = false;
        m_roContext.f_vNextOperand();
        return true;
    }
    case eOperandOutParam:
    {
        int iOffset = m_roContext.f_iGetOperand();

        switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
        {
        case 1:
            m_ppoValue = (sstring **)&m_roContext.m_p_ucParams[iOffset + 4];
            m_bIsVar = false;
            if (m_ppoValue)
                ro_Value = *fn_oGetValue<sstring *>(m_ppoValue);
            else
                ro_Value = "";
            m_roContext.m_uiCodePos += 6;
            return fn_oGetValue<sstring *>(m_ppoValue) != 0;
        case 2:
            m_poVar = (TTypedVar<sstring> *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
            m_roContext.f_vNextOperand();
            m_bIsVar = false;
            m_ppoValue = 0;
            if (m_poVar && m_poVar->m_poType->f_eGetType() == CSndVarType::eBaseType && ((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() == CBaseVarType::eString)
            {
                m_bIsVar = true;
                return true;
            }
            return false;
        }
        return false;
    }
    case 9:
    {
        CVarAccess *poAccess = m_roContext.m_poVarAccess4C;
        int iOffset = m_roContext.f_iGetOperand();

        m_roContext.m_uiCodePos += 6;
        if (!poAccess)
        {
            m_ppoValue = 0;
            return false;
        }
        m_bIsVar = true;

        const char *czName = m_roContext.m_czStrings + iOffset;

        m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
        if (!m_poVar)
            return false;
        if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
        {
            m_poVar = 0;
            return false;
        }
        if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
        {
            m_poVar = 0;
            return false;
        }
        ro_Value = m_poVar->f_oGetValue();
        return true;
    }
    case 11:
    {
        CVarAccess *poAccess = m_roContext.m_poVarAccess50;
        int iOffset = m_roContext.f_iGetOperand();

        m_roContext.m_uiCodePos += 6;
        if (!poAccess)
        {
            m_ppoValue = 0;
            return false;
        }
        m_bIsVar = true;

        const char *czName = m_roContext.m_czStrings + iOffset;

        m_poVar = (TTypedVar<sstring> *)poAccess->fv_poGetVar(czName);
        if (!m_poVar)
            return false;
        if (m_poVar->m_poType->f_eGetType() != CSndVarType::eBaseType)
        {
            m_poVar = 0;
            return false;
        }
        if (((const CBaseVarType *)m_poVar->m_poType)->f_eGetBaseType() != CBaseVarType::eString)
        {
            m_poVar = 0;
            return false;
        }
        ro_Value = m_poVar->f_oGetValue();
        return true;
    }
    default:
        m_ppoValue = 0;
        m_bIsVar = false;
        m_roContext.m_uiCodePos += 6;
        ro_Value = "";
        return false;
    }
}

/* 0x004937B0 */
void usnd::CStringPtr::f_vWrite(const sstring &ro_Value)
{
    if (m_bIsVar)
    {
        if (m_poVar)
            m_poVar->f_vSetValue(ro_Value);
    }
    else if (m_ppoValue && fn_oGetValue<sstring *>(m_ppoValue))
        *fn_oGetValue<sstring *>(m_ppoValue) = ro_Value;
}

