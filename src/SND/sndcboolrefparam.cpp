#include "SND/sndclink.hpp"

/* 0x0046CCE0 */
CBoolRefParam::CBoolRefParam(void)
{
    uiRefType = 1;
    m_uValue.p_iValue = &m_uiValue;
    m_uiValue = 0;
}

CBoolRefParam::CBoolRefParam(int *p_iValue) : uiRefType(1)
{
    m_uValue.p_iValue = p_iValue;
}

/* 0x0046CD00 */
void CBoolRefParam::f_vSetValue(char bValue)
{
    switch (uiRefType)
    {
    case 1:
        *m_uValue.p_iValue = bValue;
        break;
    case 2:
        m_uValue.poVar->f_vSetValue(bValue);
        break;
    }
}

/* 0x0046CD30 */
char CBoolRefParam::f_bGetValue(void)
{
    switch (uiRefType)
    {
    case 1:
        return *m_uValue.p_iValue ? 1 : 0;
    case 2:
        return m_uValue.poVar->f_oGetValue();
    }
    return 0;
}
