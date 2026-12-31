#include "SND/sndproginstrs.hpp"

using namespace usnd;

usnd::CEnumPtr::CEnumPtr(CProgExecContext &ro_Context) : CValuePtr(ro_Context), m_p_uwValue(0)
{
}

/* 0x00493B90 */
bool usnd::CEnumPtr::f_bWriteAccess(void)
{
    int  iOffset;
    bool bResult;

    switch (m_roContext.f_uwGetCode())
    {
        case eOperandLocal:
            m_p_uwValue = (unsigned short *)(m_roContext.m_p_ucStack - m_roContext.f_iGetOperand() + m_roContext.m_uiStackPos);
            m_roContext.m_uiCodePos += 6;
            m_bIsVar = false;
            bResult = true;
            break;
        case eOperandProgGlobal:
            m_p_uwValue = (unsigned short *)&m_roContext.m_p_ucGlobals[m_roContext.f_iGetOperand()];
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            bResult = true;
            break;
        case eOperandOutParam:
            iOffset = m_roContext.f_iGetOperand();
            switch (((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->m_eType)
            {
                case 1:
                    m_p_uwValue = (unsigned short *)((tdstOutParam *)&m_roContext.m_p_ucParams[iOffset])->f_pvGetValue();
                    m_bIsVar = false;
                    m_roContext.m_uiCodePos += 6;
                    bResult = m_p_uwValue != 0;
                    break;
                default:
                    m_bIsVar = false;
                    m_p_uwValue = 0;
                    m_roContext.m_uiCodePos += 6;
                    bResult = false;
                    break;
            }
            break;
        default:
            m_p_uwValue = 0;
            m_bIsVar = false;
            m_roContext.m_uiCodePos += 6;
            bResult = false;
            break;
    }
    return bResult;
}

/* 0x00493C50 */
void usnd::CEnumPtr::f_vWrite(unsigned short uwValue)
{
    if (m_p_uwValue)
        fn_vSetValue<unsigned short>(m_p_uwValue, uwValue);
}
