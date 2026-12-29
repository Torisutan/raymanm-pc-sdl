#include "ORB/ORB.hpp"

/* 0x00552F40 */
CORBWindow::CORBWindow(long lId)
{
    m_lId = lId;
    m_szName = NULL;
    m_ucStatus = 0;
}

/* 0x00552F90 */
CORBWindow::~CORBWindow()
{
}

/* 0x00552FA0 */
void CORBWindow::fn_vSetStatusFlag(unsigned char ucFlag)
{
    m_ucStatus |= ucFlag;
}

/* 0x00552FB0 */
void CORBWindow::fn_vResetStatusFlag(unsigned char ucFlag)
{
    m_ucStatus &= ~ucFlag;
}
