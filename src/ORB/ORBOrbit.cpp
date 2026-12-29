#include "ORB/ORB.hpp"

/* 0x00552FD0 */
CORBOrbit::CORBOrbit(long lId, long lPage)
{
    m_lId = lId;
    m_lPage = lPage;
    m_lData = 0;
    m_xData = 0.0f;
    m_oIt = m_oDiscs.begin();
}

/* 0x00553090 */
CORBOrbit::~CORBOrbit()
{
    CUnknownList<CORBDisc *>::iterator oIt;

    for (oIt = m_oDiscs.begin(); oIt != m_oDiscs.end(); ++oIt)
        delete *oIt;
}

/* 0x00553140 */
CORBDisc *CORBOrbit::fn_poAddDisc(long lId)
{
    CUnknownList<CORBDisc *>::iterator oEnd = m_oDiscs.end();
    CUnknownList<CORBDisc *>::iterator oIt = std::find_if(m_oDiscs.begin(), oEnd, CORBSameId(lId));

    CORBDisc *po_New;

    if (oIt == oEnd)
    {
        po_New = new CORBDisc(lId, m_lId);
        m_oDiscs.push_back(po_New);
        return po_New;
    }
    return NULL;
}

/* 0x00553250 */
bool CORBOrbit::fn_bRemoveDisc(long lId)
{
    CUnknownList<CORBDisc *>::iterator oEnd = m_oDiscs.end();
    CUnknownList<CORBDisc *>::iterator oIt = std::find_if(m_oDiscs.begin(), oEnd, CORBSameId(lId));

    if (oIt != oEnd)
    {
        if (*oIt)
            delete *oIt;
        m_oDiscs.erase(oIt);
        return true;
    }
    return false;
}

/* 0x00553300 */
CORBDisc *CORBOrbit::fn_poGetFirstDisc(void)
{
    m_oIt = m_oDiscs.begin();
    if (m_oIt == m_oDiscs.end())
        return NULL;
    return *m_oIt;
}

/* 0x00553320 */
CORBDisc *CORBOrbit::fn_poGetNextDisc(void)
{
    CUnknownList<CORBDisc *>::iterator oEnd = m_oDiscs.end();

    if (m_oIt == oEnd)
        return NULL;
    ++m_oIt;
    if (m_oIt == oEnd)
        return NULL;
    return *m_oIt;
}

/* 0x00553350 */
CORBDisc *CORBOrbit::fn_poGetPreviousDisc(void)
{
    if (m_oIt == m_oDiscs.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

/* 0x00553370 */
CORBDisc *CORBOrbit::fn_poGetCurrentDisc(void)
{
    if (m_oIt == m_oDiscs.end())
        return NULL;
    return *m_oIt;
}

/* 0x00553390 */
CORBDisc *CORBOrbit::fn_poGetLastDisc(void)
{
    m_oIt = m_oDiscs.end();
    if (m_oIt == m_oDiscs.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

/* 0x005533B0 */
void CORBOrbit::fn_vUpdate(void)
{
    for (CUnknownList<CORBDisc *>::iterator oIt = m_oDiscs.begin(); oIt != m_oDiscs.end(); ++oIt)
        (*oIt)->fn_vUpdate();
}
