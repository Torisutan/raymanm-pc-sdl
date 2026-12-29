#include "ORB/ORB.hpp"

/* 0x00550E90 */
CORBMenu::CORBMenu(void)
{
    m_poPage = NULL;
    m_poOrbit = NULL;
    m_poDisc = NULL;
    m_poButtonSet = NULL;
    m_poButton = NULL;
    m_poWindow = NULL;
    m_hPointed = NULL;
    m_hSelected = NULL;
    m_hSelectedPointed = NULL;
    m_lModifier4 = 0;
    m_lModifier5 = 0;
    m_ulFrame = 22;
}

/* 0x00551400 */
CORBMenu::~CORBMenu()
{
    CUnknownMap<long, CORBPage *>::iterator oPage;
    CUnknownMap<long, CORBPage *>::iterator oPageEnd = m_oPages.end();

    for (oPage = m_oPages.begin(); oPage != oPageEnd; ++oPage)
        delete (*oPage).second;

    CUnknownMap<long, CORBWindow *>::iterator oWindow;
    CUnknownMap<long, CORBWindow *>::iterator oWindowEnd = m_oWindows.end();

    for (oWindow = m_oWindows.begin(); oWindow != oWindowEnd; ++oWindow)
        delete (*oWindow).second;
}

/* 0x00551630 */
bool CORBMenu::fn_bAddPage(long lId, long lBackPage)
{
    CUnknownMap<long, CORBPage *>::iterator oIt = m_oPages.find(lId);

    if (oIt != m_oPages.end())
        return false;

    CORBPage *po_Page = new CORBPage(lId, lBackPage);

    m_poPage = po_Page;
    m_oPages[lId] = po_Page;
    return true;
}

/* 0x00551730 */
bool CORBMenu::fn_bRemovePage(long lId)
{
    CUnknownMap<long, CORBPage *>::iterator oIt = m_oPages.find(lId);

    if (oIt != m_oPages.end())
    {
        CORBPage *po_Page = (*oIt).second;

        if (po_Page->m_poOrbit)
            fn_bRemoveOrbit(po_Page->m_poOrbit->m_lId);
        if (po_Page == m_poPage)
            m_poPage = NULL;
        m_oPages.erase(oIt);
        delete po_Page;
        return true;
    }
    return false;
}

/* 0x005517C0 */
bool CORBMenu::fn_bAddWindow(long lId)
{
    CUnknownMap<long, CORBWindow *>::iterator oIt = m_oWindows.find(lId);

    if (oIt == m_oWindows.end())
    {
        CORBWindow *po_New = new CORBWindow(lId);

        m_poWindow = po_New;
        m_oWindows[lId] = po_New;
        return true;
    }
    return false;
}

/* 0x005518C0 */
bool CORBMenu::fn_bRemoveWindow(long lId)
{
    CUnknownMap<long, CORBWindow *>::iterator oIt = m_oWindows.find(lId);

    if (oIt != m_oWindows.end())
    {
        CORBWindow *po_Window = (*oIt).second;

        if (po_Window == m_poWindow)
            m_poWindow = NULL;
        m_oWindows.erase(oIt);
        if (po_Window)
            delete po_Window;
        return true;
    }
    return false;
}

/* 0x00551940 */
bool CORBMenu::fn_bAddOrbit(long lId)
{
    CUnknownMap<long, CORBOrbit *>::iterator oIt = m_oOrbits.find(lId);

    if (oIt == m_oOrbits.end())
    {
        CORBOrbit *po_New = m_poPage->fn_poAddOrbit(lId);

        if (po_New)
        {
            m_poOrbit = po_New;
            m_oOrbits[lId] = po_New;
            return true;
        }
    }
    return false;
}

/* 0x00551A10 */
bool CORBMenu::fn_bRemoveOrbit(long lId)
{
    CUnknownMap<long, CORBOrbit *>::iterator oIt = m_oOrbits.find(lId);

    if (oIt != m_oOrbits.end())
    {
        CORBOrbit *po_Element = (*oIt).second;
        CORBDisc *po_First;

        while ((po_First = po_Element->fn_poGetFirstDisc()) != NULL)
            fn_bRemoveDisc(po_First->m_lId);

        CUnknownMap<long, CORBPage *>::iterator oParent = m_oPages.find(po_Element->m_lPage);

        if (oParent != m_oPages.end() && (*oParent).second->fn_bRemoveOrbit(lId))
        {
            if (po_Element == m_poOrbit)
                m_poOrbit = NULL;
            m_oOrbits.erase(oIt);
            return true;
        }
    }
    return false;
}

/* 0x00551AE0 */
bool CORBMenu::fn_bAddDisc(long lId)
{
    CUnknownMap<long, CORBDisc *>::iterator oIt = m_oDiscs.find(lId);

    if (oIt == m_oDiscs.end())
    {
        CORBDisc *po_New = m_poOrbit->fn_poAddDisc(lId);

        if (po_New)
        {
            m_poDisc = po_New;
            m_oDiscs[lId] = po_New;
            return true;
        }
    }
    return false;
}

/* 0x00551BB0 */
bool CORBMenu::fn_bRemoveDisc(long lId)
{
    CUnknownMap<long, CORBDisc *>::iterator oIt = m_oDiscs.find(lId);

    if (oIt != m_oDiscs.end())
    {
        CORBDisc *po_Element = (*oIt).second;
        CORBButtonSet *po_First;

        while ((po_First = po_Element->fn_poGetFirstButtonSet()) != NULL)
            fn_bRemoveButtonSet(po_First->m_lId);
        fn_bRemoveCenterButton(po_Element->m_poCenter->m_lId);
        if (po_Element->m_hSkin)
            m_oKilled.push_back(po_Element->m_hSkin);

        CUnknownMap<long, CORBOrbit *>::iterator oParent = m_oOrbits.find(po_Element->m_lOrbit);

        if (oParent != m_oOrbits.end() && (*oParent).second->fn_bRemoveDisc(lId))
        {
            if (po_Element == m_poDisc)
                m_poDisc = NULL;
            m_oDiscs.erase(oIt);
            return true;
        }
    }
    return false;
}

/* 0x00551CD0 */
bool CORBMenu::fn_bAddButtonSet(long lId)
{
    CUnknownMap<long, CORBButtonSet *>::iterator oIt = m_oButtonSets.find(lId);

    if (oIt == m_oButtonSets.end())
    {
        CORBButtonSet *po_New = m_poDisc->fn_poAddButtonSet(lId);

        if (po_New)
        {
            m_poButtonSet = po_New;
            m_oButtonSets[lId] = po_New;
            return true;
        }
    }
    return false;
}

/* 0x00551DA0 */
bool CORBMenu::fn_bRemoveButtonSet(long lId)
{
    CUnknownMap<long, CORBButtonSet *>::iterator oIt = m_oButtonSets.find(lId);

    if (oIt != m_oButtonSets.end())
    {
        CORBButtonSet *po_Element = (*oIt).second;
        CORBButton *po_First;

        while ((po_First = po_Element->fn_poGetFirstButton()) != NULL)
            fn_bRemoveButton(po_First->m_lId);
        if (po_Element->m_hSeparator)
            m_oKilled.push_back(po_Element->m_hSeparator);

        CUnknownMap<long, CORBDisc *>::iterator oParent = m_oDiscs.find(po_Element->m_lDisc);

        if (oParent != m_oDiscs.end() && (*oParent).second->fn_bRemoveButtonSet(lId))
        {
            if (po_Element == m_poButtonSet)
                m_poButtonSet = NULL;
            m_oButtonSets.erase(oIt);
            return true;
        }
    }
    return false;
}

/* 0x00551EB0 */
bool CORBMenu::fn_bAddButton(long lId)
{
    CUnknownMap<long, CORBButton *>::iterator oIt = m_oButtons.find(lId);

    if (oIt == m_oButtons.end())
    {
        CORBButton *po_New = m_poButtonSet->fn_poAddButton(lId);

        if (po_New)
        {
            m_poButton = po_New;
            m_oButtons[lId] = po_New;
            return true;
        }
    }
    return false;
}

/* 0x00551F80 */
bool CORBMenu::fn_bRemoveButton(long lId)
{
    CUnknownMap<long, CORBButton *>::iterator oIt = m_oButtons.find(lId);

    if (oIt != m_oButtons.end())
    {
        CORBButton *po_Element = (*oIt).second;

        CUnknownMap<long, CORBButtonSet *>::iterator oParent = m_oButtonSets.find(po_Element->m_lButtonSet);

        if (oParent != m_oButtonSets.end() && (*oParent).second->fn_bRemoveButton(lId))
        {
            if (po_Element == m_poButton)
                m_poButton = NULL;
            m_oButtons.erase(oIt);
            return true;
        }
    }
    return false;
}

/* 0x00552030 */
bool CORBMenu::fn_bAddCenterButton(long lId)
{
    CORBButton *po_Button = m_poDisc->m_poCenter;

    if (m_oButtons.find(lId) == m_oButtons.end())
    {
        m_oButtons[lId] = po_Button;
        po_Button->m_lId = lId;
        po_Button->m_lButtonSet = m_poDisc->m_lId;
        po_Button->m_ucStatus = 0;
        return true;
    }
    return false;
}

/* 0x00552100 */
bool CORBMenu::fn_bRemoveCenterButton(long lId)
{
    CUnknownMap<long, CORBButton *>::iterator oIt = m_oButtons.find(lId);

    if (oIt != m_oButtons.end())
    {
        CORBButton *po_Button = (*oIt).second;

        if (po_Button == m_poButton)
            m_poButton = NULL;
        m_oButtons.erase(oIt);
        po_Button->m_lId = 0;
        po_Button->m_lButtonSet = 0;
        po_Button->m_ucStatus = 1;
        return true;
    }
    return false;
}

/* 0x00552190 */
bool CORBMenu::fn_bSetCurrentPage(long lId)
{
    CUnknownMap<long, CORBPage *>::iterator oIt = m_oPages.find(lId);

    if (oIt != m_oPages.end())
    {
        m_poPage = (*oIt).second;
        return true;
    }
    return false;
}

/* 0x005521E0 */
bool CORBMenu::fn_bSetCurrentWindow(long lId)
{
    CUnknownMap<long, CORBWindow *>::iterator oIt = m_oWindows.find(lId);

    if (oIt != m_oWindows.end())
    {
        m_poWindow = (*oIt).second;
        return true;
    }
    return false;
}

/* 0x00552230 */
bool CORBMenu::fn_bSetCurrentOrbit(long lId)
{
    CUnknownMap<long, CORBOrbit *>::iterator oIt = m_oOrbits.find(lId);

    if (oIt != m_oOrbits.end())
    {
        m_poOrbit = (*oIt).second;
        return true;
    }
    return false;
}

/* 0x00552280 */
bool CORBMenu::fn_bSetCurrentDisc(long lId)
{
    CUnknownMap<long, CORBDisc *>::iterator oIt = m_oDiscs.find(lId);

    if (oIt != m_oDiscs.end())
    {
        m_poDisc = (*oIt).second;
        return true;
    }
    return false;
}

/* 0x005522D0 */
bool CORBMenu::fn_bSetCurrentButtonSet(long lId)
{
    CUnknownMap<long, CORBButtonSet *>::iterator oIt = m_oButtonSets.find(lId);

    if (oIt != m_oButtonSets.end())
    {
        m_poButtonSet = (*oIt).second;
        return true;
    }
    return false;
}

/* 0x00552320 */
bool CORBMenu::fn_bSetCurrentButton(long lId)
{
    CUnknownMap<long, CORBButton *>::iterator oIt = m_oButtons.find(lId);

    if (oIt != m_oButtons.end())
    {
        m_poButton = (*oIt).second;
        return true;
    }
    return false;
}

/* 0x00552370 */
HIE_tdxHandleToSuperObject CORBMenu::fn_hGetRemovedObject(void)
{
    HIE_tdxHandleToSuperObject                         hSuperObject = NULL;
    CUnknownList<HIE_tdxHandleToSuperObject>::iterator oIt = m_oKilled.begin();

    if (oIt != m_oKilled.end())
    {
        hSuperObject = *oIt;
        m_oKilled.erase(oIt);
    }
    return hSuperObject;
}

/* 0x005523B0 */
CORBWindow *CORBMenu::fn_poGetFirstWindow(void)
{
    CUnknownMap<long, CORBWindow *>::iterator oIt = m_oWindows.begin();

    if (oIt != m_oWindows.end())
        return m_poWindow = (*oIt).second;
    return NULL;
}

/* 0x005523D0 */
CORBWindow *CORBMenu::fn_poGetNextWindow(void)
{
    CUnknownMap<long, CORBWindow *>::iterator oIt = m_oWindows.find(m_poWindow->m_lId);

    if (oIt != m_oWindows.end())
    {
        ++oIt;
        if (oIt != m_oWindows.end())
            return m_poWindow = (*oIt).second;
    }
    return NULL;
}

/* 0x00552420 */
CORBWindow *CORBMenu::fn_poGetPreviousWindow(void)
{
    CUnknownMap<long, CORBWindow *>::iterator oIt = m_oWindows.find(m_poWindow->m_lId);

    if (oIt != m_oWindows.end() && oIt != m_oWindows.begin())
        return m_poWindow = (*--oIt).second;
    return NULL;
}

/* 0x00552470 */
CORBWindow *CORBMenu::fn_poGetLastWindow(void)
{
    CUnknownMap<long, CORBWindow *>::iterator oIt = m_oWindows.end();

    if (oIt != m_oWindows.begin())
        return m_poWindow = (*--oIt).second;
    return NULL;
}
