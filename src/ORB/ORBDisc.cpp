#include "ORB/ORB.hpp"

/* 0x005533E0 */
CORBDisc::CORBDisc(long lId, long lOrbit)
{
    m_lId = lId;
    m_lOrbit = lOrbit;
    m_lUnknownC = 0;
    m_xStartAngle = 0.0f;
    m_hSkin = NULL;
    m_szName = NULL;
    m_poCenter = new CORBButton(0, 0);
    m_poCenter->m_bCenter = 1;
    m_poCenter->m_ucStatus = 1;
}

/* 0x005534D0 */
CORBDisc::~CORBDisc()
{
    CUnknownList<CORBButtonSet *>::iterator oIt;

    delete m_poCenter;
    for (oIt = m_oButtonSets.begin(); oIt != m_oButtonSets.end(); ++oIt)
        delete *oIt;
}

/* 0x00553590 */
CORBButtonSet *CORBDisc::fn_poAddButtonSet(long lId)
{
    CUnknownList<CORBButtonSet *>::iterator oEnd = m_oButtonSets.end();
    CUnknownList<CORBButtonSet *>::iterator oIt = std::find_if(m_oButtonSets.begin(), oEnd, CORBSameId(lId));

    CORBButtonSet *po_New;

    if (oIt == oEnd)
    {
        po_New = new CORBButtonSet(lId, m_lId);
        m_oButtonSets.push_back(po_New);
        return po_New;
    }
    return NULL;
}

/* 0x005536A0 */
bool CORBDisc::fn_bRemoveButtonSet(long lId)
{
    CUnknownList<CORBButtonSet *>::iterator oEnd = m_oButtonSets.end();
    CUnknownList<CORBButtonSet *>::iterator oIt = std::find_if(m_oButtonSets.begin(), oEnd, CORBSameId(lId));

    if (oIt != oEnd)
    {
        if (*oIt)
            delete *oIt;
        m_oButtonSets.erase(oIt);
        return true;
    }
    return false;
}

/* 0x00553750 */
CORBButtonSet *CORBDisc::fn_poGetFirstButtonSet(void)
{
    m_oIt = m_oButtonSets.begin();
    if (m_oIt == m_oButtonSets.end())
        return NULL;
    return *m_oIt;
}

/* 0x00553770 */
CORBButtonSet *CORBDisc::fn_poGetNextButtonSet(void)
{
    CUnknownList<CORBButtonSet *>::iterator oEnd = m_oButtonSets.end();

    if (m_oIt == oEnd)
        return NULL;
    ++m_oIt;
    if (m_oIt == oEnd)
        return NULL;
    return *m_oIt;
}

/* 0x005537A0 */
CORBButtonSet *CORBDisc::fn_poGetPreviousButtonSet(void)
{
    if (m_oIt == m_oButtonSets.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

/* 0x005537C0 */
CORBButtonSet *CORBDisc::fn_poGetCurrentButtonSet(void)
{
    if (m_oIt == m_oButtonSets.end())
        return NULL;
    return *m_oIt;
}

/* 0x005537E0 */
CORBButtonSet *CORBDisc::fn_poGetLastButtonSet(void)
{
    m_oIt = m_oButtonSets.end();
    if (m_oIt == m_oButtonSets.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

/* 0x00553800 */
void CORBDisc::fn_vUpdate(void)
{
    CUnknownList<CORBButtonSet *>::iterator oSet;
    CUnknownList<CORBButton *>::iterator oIt;
    double                                     xAngle = m_xStartAngle;
    double                                     xSum = 0.0f;
    float                                      xScale;
    double                                     xButton;
    long                                       lButton;
    long                                       l = 0;
    long                                       lFirst = 0;
    long                                       lPoint = 1;
    long                                       lIcon = 4;

    for (oSet = m_oButtonSets.begin(); oSet != m_oButtonSets.end(); ++oSet)
    {
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
            xSum += (*oIt)->m_xWeight;
    }
    xScale = 2.0 * MTH_C_Pi / xSum;
    for (oSet = m_oButtonSets.begin(); oSet != m_oButtonSets.end(); ++oSet)
    {
        (*oSet)->m_xStartAngle = xAngle;
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            (*oIt)->m_xStartAngle = xAngle;
            xButton = (double)xScale * (*oIt)->m_xWeight;
            (*oIt)->m_xAngle = xButton;
            lButton = (long)(xButton * (float)(26.0f / (2.0 * MTH_C_Pi)));
            xAngle += xButton;
            (*oIt)->m_lNbParts = lButton;
            l += lButton;
        }
        (*oSet)->m_xAngle = xAngle - (*oSet)->m_xStartAngle;
    }
    for (oSet = m_oButtonSets.begin(); oSet != m_oButtonSets.end() && l < 26; ++oSet)
    {
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end() && l < 26; ++oIt)
        {
            (*oIt)->m_lNbParts++;
            l++;
        }
    }
    m_a53_stPoint[0].xX = 0.0f;
    m_a53_stPoint[0].xY = 0.0f;
    m_a53_stTexture[0].xX = 0.5f;
    m_a53_stTexture[0].xY = 0.5f;
    m_a108_stIcon[0].xX = -m_poCenter->m_xIconSize;
    m_a108_stIcon[0].xY = m_poCenter->m_xIconSize;
    m_a108_stIcon[1].xX = m_poCenter->m_xIconSize;
    m_a108_stIcon[1].xY = m_poCenter->m_xIconSize;
    m_a108_stIcon[2].xX = m_poCenter->m_xIconSize;
    m_a108_stIcon[2].xY = -m_poCenter->m_xIconSize;
    m_a108_stIcon[3].xX = -m_poCenter->m_xIconSize;
    m_a108_stIcon[3].xY = -m_poCenter->m_xIconSize;
    m_poCenter->m_stIconBasePoint.xX = 0.0f;
    m_poCenter->m_stIconBasePoint.xY = -m_poCenter->m_xIconSize;
    for (oSet = m_oButtonSets.begin(); oSet != m_oButtonSets.end(); ++oSet)
    {
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            double xPart;
            float xMiddle;
            float xRadius;
            double xX;
            double xY;

            (*oIt)->m_lFirstPart = lFirst;
            (*oIt)->m_xPartAngle = (double)(*oIt)->m_xAngle / (*oIt)->m_lNbParts;
            xPart = (*oIt)->m_xStartAngle;
            xMiddle = (double)(*oIt)->m_xAngle * 0.5f + xPart;
            xRadius = (double)(*oIt)->m_xIconPosition * (float)(1.35f - 0.4f) + 0.4f;
            xX = sin(xMiddle);
            xX *= xRadius;
            xY = cos(xMiddle);
            xY *= xRadius;
            m_a108_stIcon[lIcon].xX = xX - (*oIt)->m_xIconSize;
            m_a108_stIcon[lIcon].xY = xY + (*oIt)->m_xIconSize;
            lIcon++;
            m_a108_stIcon[lIcon].xX = xX + (*oIt)->m_xIconSize;
            m_a108_stIcon[lIcon].xY = xY + (*oIt)->m_xIconSize;
            lIcon++;
            m_a108_stIcon[lIcon].xX = xX + (*oIt)->m_xIconSize;
            m_a108_stIcon[lIcon].xY = xY - (*oIt)->m_xIconSize;
            lIcon++;
            m_a108_stIcon[lIcon].xX = xX - (*oIt)->m_xIconSize;
            m_a108_stIcon[lIcon].xY = xY - (*oIt)->m_xIconSize;
            lIcon++;
            (*oIt)->m_stIconBasePoint.xX = xX;
            (*oIt)->m_stIconBasePoint.xY = xY - (*oIt)->m_xIconSize;
            for (l = 0; l < (*oIt)->m_lNbParts; l++)
            {
                double xSin = sin(xPart);
                double xCos = cos(xPart);

                m_a53_stPoint[lPoint].xX = xSin * 0.4f;
                m_a53_stPoint[lPoint].xY = xCos * 0.4f;
                if ((lFirst + l) / 2 * 2 == lFirst + l)
                {
                    m_a53_stTexture[lPoint].xX = 0.0f;
                    m_a53_stTexture[lPoint].xY = 1.0f;
                }
                else
                {
                    m_a53_stTexture[lPoint].xX = 1.0f;
                    m_a53_stTexture[lPoint].xY = 1.0f;
                }
                lPoint++;
                m_a53_stPoint[lPoint].xX = xSin * 1.35f;
                m_a53_stPoint[lPoint].xY = xCos * 1.35f;
                if ((lFirst + l) / 2 * 2 == lFirst + l)
                {
                    m_a53_stTexture[lPoint].xX = 0.0f;
                    m_a53_stTexture[lPoint].xY = 0.0f;
                }
                else
                {
                    m_a53_stTexture[lPoint].xX = 1.0f;
                    m_a53_stTexture[lPoint].xY = 0.0f;
                }
                lPoint++;
                xPart += (*oIt)->m_xPartAngle;
            }
            lFirst += (*oIt)->m_lNbParts;
        }
    }
}
