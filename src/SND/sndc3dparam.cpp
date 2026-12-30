#include "SND/sndc3dparam.hpp"
#include <math.h>

/* 0x0047F670 */
float usnd::C3DParam::f_fGetObjectPan(const V3Ds &ro_Pos) const
{
    /* right = front ^ top; of all this retail rounds only fX */
    double dRightX = (double)m_oDir.m_oFront.fY * m_oDir.m_oTop.fZ - (double)m_oDir.m_oFront.fZ * m_oDir.m_oTop.fY;
    double dRightY = (double)m_oDir.m_oFront.fZ * m_oDir.m_oTop.fX - (double)m_oDir.m_oFront.fX * m_oDir.m_oTop.fZ;
    double dRightZ = (double)m_oDir.m_oFront.fX * m_oDir.m_oTop.fY - (double)m_oDir.m_oFront.fY * m_oDir.m_oTop.fX;
    float  fX = ro_Pos.fX - m_oPos.fX;
    double dY = (double)ro_Pos.fY - m_oPos.fY;
    double dZ = (double)ro_Pos.fZ - m_oPos.fZ;
    double dDist = sqrt(dZ * dZ + dY * dY + (double)fX * fX);

    if (dDist == 0.0)
        return 0.5f;
    return ((dRightZ * dZ + dRightX * fX + dRightY * dY) / dDist + 1.0) * 0.5;
}

/* 0x0047F730 */
float usnd::C3DParam::f_fGetObjectSpace(const V3Ds &ro_Pos) const
{
    float  fX = ro_Pos.fX - m_oPos.fX;
    double dY = (double)ro_Pos.fY - m_oPos.fY;
    double dZ = (double)ro_Pos.fZ - m_oPos.fZ;
    double dDist = sqrt(dZ * dZ + dY * dY + (double)fX * fX);

    if (dDist == 0.0)
        return 0.5f;
    return ((m_oDir.m_oFront.fZ * dZ + m_oDir.m_oFront.fY * dY + (double)m_oDir.m_oFront.fX * fX) / dDist + 1.0) * 0.5;
}

/* 0x0048E4B0 */
void usnd::C3DDirection::operator=(const C3DDirection &ro_Dir)
{
    m_oFront = ro_Dir.m_oFront;
    m_oTop = ro_Dir.m_oTop;
}
