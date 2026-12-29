#include "ORB/ORB.hpp"

/* 0x00552F40 */
CUnknown00552F40::CUnknown00552F40(long lId)
{
    m_lId = lId;
    m_szName = NULL;
    m_ucStatus = 0;
}

/* 0x00552F90 */
CUnknown00552F40::~CUnknown00552F40()
{
}

/* 0x00552FA0 */
void CUnknown00552F40::FUN_00552FA0(unsigned char ucFlag)
{
    m_ucStatus |= ucFlag;
}

/* 0x00552FB0 */
void CUnknown00552F40::FUN_00552FB0(unsigned char ucFlag)
{
    m_ucStatus &= ~ucFlag;
}
