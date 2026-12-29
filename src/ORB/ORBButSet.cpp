#include "ORB/ORB.hpp"

/* 0x00553C10 */
CORBButtonSet::CORBButtonSet(long lId, long lDisc)
{
    m_lId = lId;
    m_lDisc = lDisc;
    m_xAngle = 0.0f;
    m_xStartAngle = 0.0f;
    m_lUnknown14 = 0;
    m_hSeparator = NULL;
}

/* 0x00553C90 */
CORBButtonSet::~CORBButtonSet()
{
    CUnknownList<CORBButton *>::iterator oIt;

    for (oIt = m_oButtons.begin(); oIt != m_oButtons.end(); ++oIt)
        delete *oIt;
}

/* 0x00553D90 */
CORBButton *CORBButtonSet::fn_poAddButton(long lId)
{
    CUnknownList<CORBButton *>::iterator oEnd = m_oButtons.end();
    CUnknownList<CORBButton *>::iterator oIt = std::find_if(m_oButtons.begin(), oEnd, CORBSameId(lId));

    CORBButton *po_New;

    if (oIt == oEnd)
    {
        po_New = new CORBButton(lId, m_lId);
        m_oButtons.push_back(po_New);
        return po_New;
    }
    return NULL;
}

/* 0x00553EA0 */
bool CORBButtonSet::fn_bRemoveButton(long lId)
{
    CUnknownList<CORBButton *>::iterator oEnd = m_oButtons.end();
    CUnknownList<CORBButton *>::iterator oIt = std::find_if(m_oButtons.begin(), oEnd, CORBSameId(lId));

    if (oIt != oEnd)
    {
        if (*oIt)
            delete *oIt;
        m_oButtons.erase(oIt);
        return true;
    }
    return false;
}

/* 0x00553F50 */
CORBButton *CORBButtonSet::fn_poGetFirstButton(void)
{
    m_oIt = m_oButtons.begin();
    if (m_oIt == m_oButtons.end())
        return NULL;
    return *m_oIt;
}

/* 0x00553F70 */
CORBButton *CORBButtonSet::fn_poGetNextButton(void)
{
    CUnknownList<CORBButton *>::iterator oEnd = m_oButtons.end();

    if (m_oIt == oEnd)
        return NULL;
    ++m_oIt;
    if (m_oIt == oEnd)
        return NULL;
    return *m_oIt;
}

/* 0x00553FA0 */
CORBButton *CORBButtonSet::fn_poGetPreviousButton(void)
{
    if (m_oIt == m_oButtons.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}

/* 0x00553FC0 */
CORBButton *CORBButtonSet::fn_poGetCurrentButton(void)
{
    if (m_oIt == m_oButtons.end())
        return NULL;
    return *m_oIt;
}

/* 0x00553FE0 */
CORBButton *CORBButtonSet::fn_poGetLastButton(void)
{
    m_oIt = m_oButtons.end();
    if (m_oIt == m_oButtons.begin())
        return NULL;
    --m_oIt;
    return *m_oIt;
}
