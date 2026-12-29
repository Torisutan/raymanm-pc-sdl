#include "ORB/ORB.hpp"

/* 0x005540F0 */
CORBPage::CORBPage(long lId, long lBackPage)
{
    m_lId = lId;
    m_lBackPage = lBackPage;
    m_lUnknown10 = 0;
    m_poOrbit = NULL;
    m_szName = NULL;
}

/* 0x00554150 */
CORBPage::~CORBPage()
{
    if (m_poOrbit)
        delete m_poOrbit;
}

/* 0x00554170 */
CORBOrbit *CORBPage::fn_poAddOrbit(long lId)
{
    if (m_poOrbit == NULL)
    {
        m_poOrbit = new CORBOrbit(lId, m_lId);
        return m_poOrbit;
    }
    return NULL;
}

/* 0x00554200 */
bool CORBPage::fn_bRemoveOrbit(long lId)
{
    if (m_poOrbit)
    {
        delete m_poOrbit;
        m_poOrbit = NULL;
        return true;
    }
    return false;
}

/* 0x00554230 */
void CORBPage::fn_vUpdate(void)
{
    if (m_poOrbit)
        m_poOrbit->fn_vUpdate();
}
