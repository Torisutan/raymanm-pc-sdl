#include "NET/netshared.hpp"

CReckonedVector::operator MTH3D_tdstVector *(void)
{
    return (MTH3D_tdstVector *)this;
}

inline void fn_vCopyVector(MTH3D_tdstVector *p_stDest, MTH3D_tdstVector *p_stSource)
{
    MTH3D_M_vCopyVector(p_stDest, p_stSource);
}

/* 0x004A3520 */
void CReckonedVector::fn_vCopy(CReckonedVector oVector)
{
    m_fX = oVector.m_fX;
    m_fY = oVector.m_fY;
    m_fZ = oVector.m_fZ;
}

/* 0x004A3540 */
CReceivedMovement::CReceivedMovement(void) : m_iIsNew(0)
{
}

/* 0x004A3570 */
int CReceivedMovement::fn_iIsNew(void)
{
    return m_iIsNew;
}

/* 0x004A3580 */
void CReceivedMovement::fn_vSetUsed(void)
{
    m_iIsNew = 0;
}

/* 0x004A3590 */
void CReceivedMovement::fn_vSet(CVectorPointer oPosition, CVectorPointer oSpeed, CVectorPointer oDirection, unsigned long ulTimeSent, unsigned long ulTimeReceived)
{
    fn_vCopyVector(m_oPosition, oPosition.m_p_stVector);
    fn_vCopyVector(m_oSpeed, oSpeed.m_p_stVector);
    fn_vCopyVector(m_oDirection, oDirection.m_p_stVector);
    m_ulTimeSent = ulTimeSent;
    m_ulTimeReceived = ulTimeReceived;
    m_iIsNew = 1;
}

/* 0x004A3600 */
void CReceivedMovement::fn_vAdvance(void)
{
    double dTime = m_ulTimeReceived > m_ulTimeSent ? (m_ulTimeReceived - m_ulTimeSent) * 0.001 : 0.0;

    m_oPosition.m_fX += m_oSpeed.m_fX * dTime;
    m_oPosition.m_fY += m_oSpeed.m_fY * dTime;
    m_oPosition.m_fZ += m_oSpeed.m_fZ * dTime;
}

/* 0x004A3660 */
void CDeadReckoning::fn_vGet(CVectorPointer oPosition, CVectorPointer oDirection)
{
    fn_vCopyVector(oPosition.m_p_stVector, fn_oGetPosition());
    fn_vCopyVector(oDirection.m_p_stVector, fn_oGetDirection());
}

/* 0x004A36E0 */
void CDeadReckoning::fn_vReceive(CVectorPointer oPosition, CVectorPointer oSpeed, CVectorPointer oDirection, unsigned long ulTimeSent, unsigned long ulTimeReceived)
{
    m_oReceived.fn_vSet(oPosition, oSpeed, oDirection, ulTimeSent, ulTimeReceived);
    fn_vAdvanceReceived();
}

/* 0x004A3740 */
void CDeadReckoning::fn_vSetType(unsigned char ucMode)
{
    if (ucMode < 4)
        m_iType = ucMode;
}

/* 0x004A3760 */
void CDeadReckoning::fn_vAdvanceReceived(void)
{
    m_oReceived.fn_vAdvance();
}

/* 0x004A3770 */
void CDeadReckoning::fn_vUpdate(unsigned long ulTime)
{
    switch (m_iType)
    {
    case 0:
        fn_vUpdateAsReceived(ulTime);
        break;
    case 1:
        fn_vUpdateLinear(ulTime);
        break;
    case 2:
        fn_vStay(ulTime);
        break;
    case 3:
        fn_vUpdateType3(ulTime);
        break;
    }
}

/* 0x004A37B0 */
void CDeadReckoning::fn_vUpdateAsReceived(unsigned long ulTime)
{
    if (m_oReceived.fn_iIsNew())
    {
        m_oPosition.fn_vCopy(m_oReceived.m_oPosition);
        m_oDirection.fn_vCopy(m_oReceived.m_oDirection);
        m_oReceived.fn_vSetUsed();
    }
}

/* 0x004A3810 */
void CDeadReckoning::fn_vUpdateLinear(unsigned long ulTime)
{
    if (m_oReceived.fn_iIsNew())
    {
        m_oPosition.fn_vCopy(m_oReceived.m_oPosition);
        m_oDirection.fn_vCopy(m_oReceived.m_oDirection);
        m_oReceived.fn_vSetUsed();
    }
    else
    {
        double dTime = ((double)ulTime - (double)m_oReceived.m_ulTimeReceived) * 0.001;

        m_oPosition.m_fX = m_oReceived.m_oSpeed.m_fX * dTime + m_oReceived.m_oPosition.m_fX;
        m_oPosition.m_fY = m_oReceived.m_oSpeed.m_fY * dTime + m_oReceived.m_oPosition.m_fY;
        m_oPosition.m_fZ = m_oReceived.m_oSpeed.m_fZ * dTime + m_oReceived.m_oPosition.m_fZ;
    }
}

void CDeadReckoning::fn_vStay(unsigned long ulTime)
{
}

void CDeadReckoning::fn_vUpdateType3(unsigned long ulTime)
{
}
