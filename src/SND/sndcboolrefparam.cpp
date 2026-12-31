#include "SND/sndclink.hpp"
#include <stddef.h>

/* 0x0046CCE0 */
CBoolRefParam::CBoolRefParam(void)
{
    uiRefType = 1;
    m_xValue = fn_xGetProgPointer(&m_uiValue);
    m_uiValue = 0;
}

CBoolRefParam::CBoolRefParam(int *p_iValue) : uiRefType(1)
{
    m_xValue = fn_xGetProgPointer(p_iValue);
}

/* 0x0046CD00 */
void CBoolRefParam::fs_vSetValue(void *pv_Param, char bValue)
{
    const unsigned char *p_ucParam = (const unsigned char *)pv_Param;
    const unsigned char *p_ucValue = p_ucParam + offsetof(CBoolRefParam, m_xValue);

    switch (fn_oGetValue<int>(p_ucParam + offsetof(CBoolRefParam, uiRefType)))
    {
    case 1:
        fn_vSetValue<int>(fn_oGetValue<int *>(p_ucValue), bValue);
        break;
    case 2:
        fn_oGetValue<TTypedVar<char> *>(p_ucValue)->f_vSetValue(bValue);
        break;
    }
}

/* 0x0046CD30 */
char CBoolRefParam::f_bGetValue(void)
{
    switch (uiRefType)
    {
    case 1:
        return *(int *)fn_pvGetPointer(m_xValue) ? 1 : 0;
    case 2:
        return ((TTypedVar<char> *)fn_pvGetPointer(m_xValue))->f_oGetValue();
    }
    return 0;
}
