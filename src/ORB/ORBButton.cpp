#include "ORB/ORB.hpp"

/* 0x00554000 */
CORBButton::CORBButton(long lId, long lButtonSet)
{
    m_lId = lId;
    m_lButtonSet = lButtonSet;
    m_bCenter = 0;
    m_xWeight = 0.0f;
    m_xAngle = 0.0f;
    m_xStartAngle = 0.0f;
    m_xIconSize = 0.0f;
    m_xIconPosition = 0.0f;
    m_lFirstPart = 0;
    m_lNbParts = 0;
    m_xPartAngle = 0.0f;
    m_szName = NULL;
    m_szDescription = NULL;
    m_lType = 0;
    m_lUnknown38 = 0;
    m_ucStatus = 0;
    m_lData = 0;
    m_hIcon = NULL;
    m_hInactiveIcon = NULL;
    m_stIconBasePoint.xX = 0.0f;
    m_stIconBasePoint.xY = 0.0f;
    m_stIconBasePoint.xZ = 0.0f;
}

/* 0x00554090 */
CORBButton::~CORBButton()
{
}

/* 0x005540A0 */
void CORBButton::fn_vSetStatusFlag(unsigned char ucFlag)
{
    m_ucStatus |= ucFlag;
}

/* 0x005540B0 */
void CORBButton::fn_vResetStatusFlag(unsigned char ucFlag)
{
    m_ucStatus &= ~ucFlag;
}

/* 0x005540D0 */
bool CORBButton::fn_bGetStatusFlag(unsigned char ucFlag)
{
    return (m_ucStatus & ucFlag) != 0;
}
