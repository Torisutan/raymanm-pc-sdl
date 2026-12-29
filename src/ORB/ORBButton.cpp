#include "ORB/ORB.hpp"

/* 0x00554000 */
CUnknown00554000::CUnknown00554000(long lId, long lButtonSet)
{
    m_lId = lId;
    m_lButtonSet = lButtonSet;
    m_ucUnknownC = 0;
    m_xUnknown10 = 0.0f;
    m_xAngle = 0.0f;
    m_xStartAngle = 0.0f;
    m_xUnknown1C = 0.0f;
    m_xUnknown20 = 0.0f;
    m_lFirstPart = 0;
    m_lNbParts = 0;
    m_xPartAngle = 0.0f;
    m_szName = NULL;
    m_szDescription = NULL;
    m_lType = 0;
    m_lUnknown38 = 0;
    m_ucStatus = 0;
    m_lData = 0;
    m_hUnknown48 = NULL;
    m_hUnknown4C = NULL;
    m_stIconBasePoint.xX = 0.0f;
    m_stIconBasePoint.xY = 0.0f;
    m_stIconBasePoint.xZ = 0.0f;
}

/* 0x00554090 */
CUnknown00554000::~CUnknown00554000()
{
}

/* 0x005540A0 */
void CUnknown00554000::FUN_005540A0(unsigned char ucFlag)
{
    m_ucStatus |= ucFlag;
}

/* 0x005540B0 */
void CUnknown00554000::FUN_005540B0(unsigned char ucFlag)
{
    m_ucStatus &= ~ucFlag;
}

/* 0x005540D0 */
bool CUnknown00554000::FUN_005540D0(unsigned char ucFlag)
{
    return (m_ucStatus & ucFlag) != 0;
}
