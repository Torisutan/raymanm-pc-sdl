#include "ORB/ORB.hpp"
extern "C"
{
#include "AGO/AGO.h"
}
#include "ORB/ORBApi.h"

CORBMenu *ORB_g_poMenu;

/* 0x0054F7D0 */
extern "C" void ORB_fn_vMenuInit(void)
{
    ORB_g_poMenu = new CORBMenu;
}

/* 0x0054F800 */
extern "C" void ORB_fn_vMenuDestroy(void)
{
    if (ORB_g_poMenu)
    {
        delete ORB_g_poMenu;
        ORB_g_poMenu = NULL;
    }
}

/* 0x0054F820 */
extern "C" void ORB_fn_vMenuAddPage(long lId, long lBackPage)
{
    ORB_g_poMenu->fn_bAddPage(lId, lBackPage);
}

/* 0x0054F840 */
extern "C" void ORB_fn_vMenuRemovePage(long lId)
{
    ORB_g_poMenu->fn_bRemovePage(lId);
}

/* 0x0054F860 */
extern "C" void ORB_fn_vMenuAddWindow(long lId)
{
    ORB_g_poMenu->fn_bAddWindow(lId);
}

/* 0x0054F880 */
extern "C" void ORB_fn_vMenuRemoveWindow(long lId)
{
    ORB_g_poMenu->fn_bRemoveWindow(lId);
}

/* 0x0054F8A0 */
extern "C" void ORB_fn_vMenuSetCurrentPage(long lId)
{
    ORB_g_poMenu->fn_bSetCurrentPage(lId);
}

/* 0x0054F8C0 */
extern "C" void ORB_fn_vMenuSetCurrentWindow(long lId)
{
    ORB_g_poMenu->fn_bSetCurrentWindow(lId);
}

/* 0x0054F8E0 */
extern "C" void ORB_fn_vMenuSetCurrentOrbit(long lId)
{
    ORB_g_poMenu->fn_bSetCurrentOrbit(lId);
}

/* 0x0054F900 */
extern "C" void ORB_fn_vMenuSetCurrentDisc(long lId)
{
    ORB_g_poMenu->fn_bSetCurrentDisc(lId);
}

/* 0x0054F920 */
extern "C" void ORB_fn_vMenuSetCurrentButtonSet(long lId)
{
    ORB_g_poMenu->fn_bSetCurrentButtonSet(lId);
}

/* 0x0054F940 */
extern "C" void ORB_fn_vMenuSetCurrentButton(long lId)
{
    ORB_g_poMenu->fn_bSetCurrentButton(lId);
}

/* 0x0054F960 */
extern "C" long ORB_fn_lMenuGetCurrentPage(void)
{
    CORBPage *po_Element = ORB_g_poMenu->m_poPage;

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054F980 */
extern "C" long ORB_fn_lMenuGetCurrentWindow(void)
{
    CORBWindow *po_Element = ORB_g_poMenu->m_poWindow;

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054F9A0 */
extern "C" long ORB_fn_lMenuGetCurrentOrbit(void)
{
    CORBOrbit *po_Element = ORB_g_poMenu->m_poOrbit;

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054F9C0 */
extern "C" long ORB_fn_lMenuGetCurrentDisc(void)
{
    CORBDisc *po_Element = ORB_g_poMenu->m_poDisc;

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054F9E0 */
extern "C" long ORB_fn_lMenuGetCurrentButtonSet(void)
{
    CORBButtonSet *po_Element = ORB_g_poMenu->m_poButtonSet;

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FA00 */
extern "C" long ORB_fn_lMenuGetCurrentButton(void)
{
    CORBButton *po_Element = ORB_g_poMenu->m_poButton;

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FA20 */
extern "C" long ORB_fn_lMenuGetFirstWindow(void)
{
    CORBWindow *po_Element = ORB_g_poMenu->fn_poGetFirstWindow();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FA40 */
extern "C" long ORB_fn_lMenuGetNextWindow(void)
{
    CORBWindow *po_Element = ORB_g_poMenu->fn_poGetNextWindow();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FA60 */
extern "C" long ORB_fn_lMenuGetPreviousWindow(void)
{
    CORBWindow *po_Element = ORB_g_poMenu->fn_poGetPreviousWindow();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FA80 */
extern "C" long ORB_fn_lMenuGetLastWindow(void)
{
    CORBWindow *po_Element = ORB_g_poMenu->fn_poGetLastWindow();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FAA0 */
extern "C" long ORB_fn_lMenuGetNumberOfWindows(void)
{
    return ORB_g_poMenu->m_oWindows.size();
}

/* 0x0054FAB0 */
extern "C" void ORB_fn_vPageAddOrbit(long lId)
{
    ORB_g_poMenu->fn_bAddOrbit(lId);
}

/* 0x0054FAD0 */
extern "C" void ORB_fn_vMenuRemoveOrbit(long lId)
{
    ORB_g_poMenu->fn_bRemoveOrbit(lId);
}

/* 0x0054FAF0 */
extern "C" long ORB_fn_lPageGetOrbit(void)
{
    CORBOrbit *po_Element = ORB_g_poMenu->m_poPage->m_poOrbit;

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FB10 */
extern "C" long ORB_fn_lPageGetBackPage(void)
{
    return ORB_g_poMenu->m_poPage->m_lBackPage;
}

/* 0x0054FB20 */
extern "C" void ORB_fn_vWindowSetStatusFlag(unsigned char ucFlag)
{
    ORB_g_poMenu->m_poWindow->fn_vSetStatusFlag(ucFlag);
}

/* 0x0054FB40 */
extern "C" void ORB_fn_vWindowResetStatusFlag(unsigned char ucFlag)
{
    ORB_g_poMenu->m_poWindow->fn_vResetStatusFlag(ucFlag);
}

/* 0x0054FB60 */
extern "C" long ORB_fn_lWindowGetStatus(void)
{
    return ORB_g_poMenu->m_poWindow->m_ucStatus;
}

/* 0x0054FB70 */
extern "C" void ORB_fn_vOrbitAddDisc(long lId)
{
    ORB_g_poMenu->fn_bAddDisc(lId);
}

/* 0x0054FB90 */
extern "C" void ORB_fn_vMenuRemoveDisc(long lId)
{
    ORB_g_poMenu->fn_bRemoveDisc(lId);
}

/* 0x0054FBB0 */
extern "C" long ORB_fn_lOrbitGetFirstDisc(void)
{
    CORBDisc *po_Element = ORB_g_poMenu->m_poOrbit->fn_poGetFirstDisc();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FBD0 */
extern "C" long ORB_fn_lOrbitGetNextDisc(void)
{
    CORBDisc *po_Element = ORB_g_poMenu->m_poOrbit->fn_poGetNextDisc();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FBF0 */
extern "C" long ORB_fn_lOrbitGetPreviousDisc(void)
{
    CORBDisc *po_Element = ORB_g_poMenu->m_poOrbit->fn_poGetPreviousDisc();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FC10 */
extern "C" long ORB_fn_lOrbitGetLastDisc(void)
{
    CORBDisc *po_Element = ORB_g_poMenu->m_poOrbit->fn_poGetLastDisc();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FC30 */
extern "C" long ORB_fn_lOrbitGetCurrentDisc(void)
{
    CORBDisc *po_Element = ORB_g_poMenu->m_poOrbit->fn_poGetCurrentDisc();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FC50 */
extern "C" long ORB_fn_lOrbitGetNumberOfDiscs(void)
{
    CORBOrbit *po_Orbit = ORB_g_poMenu->m_poOrbit;

    return po_Orbit ? po_Orbit->m_oDiscs.size() : 0;
}

/* 0x0054FC70 */
extern "C" void ORB_fn_vDiscAddButtonSet(long lId)
{
    ORB_g_poMenu->fn_bAddButtonSet(lId);
}

/* 0x0054FC90 */
extern "C" void ORB_fn_vMenuRemoveButtonSet(long lId)
{
    ORB_g_poMenu->fn_bRemoveButtonSet(lId);
}

/* 0x0054FCB0 */
extern "C" long ORB_fn_lDiscGetFirstButtonSet(void)
{
    CORBButtonSet *po_Element = ORB_g_poMenu->m_poDisc->fn_poGetFirstButtonSet();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FCD0 */
extern "C" long ORB_fn_lDiscGetNextButtonSet(void)
{
    CORBButtonSet *po_Element = ORB_g_poMenu->m_poDisc->fn_poGetNextButtonSet();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FCF0 */
extern "C" long ORB_fn_lDiscGetPreviousButtonSet(void)
{
    CORBButtonSet *po_Element = ORB_g_poMenu->m_poDisc->fn_poGetPreviousButtonSet();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FD10 */
extern "C" long ORB_fn_lDiscGetLastButtonSet(void)
{
    CORBButtonSet *po_Element = ORB_g_poMenu->m_poDisc->fn_poGetLastButtonSet();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FD30 */
extern "C" long ORB_fn_lDiscGetCurrentButtonSet(void)
{
    CORBButtonSet *po_Element = ORB_g_poMenu->m_poDisc->fn_poGetCurrentButtonSet();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FD50 */
extern "C" long ORB_fn_lDiscGetNumberOfButtonSets(void)
{
    return ORB_g_poMenu->m_poDisc->m_oButtonSets.size();
}

/* 0x0054FD70 */
extern "C" bool ORB_fn_bButtonSetAddButton(long lId)
{
    return ORB_g_poMenu->fn_bAddButton(lId);
}

/* 0x0054FD90 */
extern "C" void ORB_fn_vMenuRemoveButton(long lId)
{
    ORB_g_poMenu->fn_bRemoveButton(lId);
}

/* 0x0054FDB0 */
extern "C" long ORB_fn_lButtonSetGetFirstButton(void)
{
    CORBButton *po_Element = ORB_g_poMenu->m_poButtonSet->fn_poGetFirstButton();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FDD0 */
extern "C" long ORB_fn_lButtonSetGetNextButton(void)
{
    CORBButton *po_Element = ORB_g_poMenu->m_poButtonSet->fn_poGetNextButton();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FDF0 */
extern "C" long ORB_fn_lButtonSetGetPreviousButton(void)
{
    CORBButton *po_Element = ORB_g_poMenu->m_poButtonSet->fn_poGetPreviousButton();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FE10 */
extern "C" long ORB_fn_lButtonSetGetLastButton(void)
{
    CORBButton *po_Element = ORB_g_poMenu->m_poButtonSet->fn_poGetLastButton();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FE30 */
extern "C" long ORB_fn_lButtonSetGetCurrentButton(void)
{
    CORBButton *po_Element = ORB_g_poMenu->m_poButtonSet->fn_poGetCurrentButton();

    return po_Element ? po_Element->m_lId : 0;
}

/* 0x0054FE50 */
extern "C" long ORB_fn_lButtonSetGetNumberOfButtons(void)
{
    return ORB_g_poMenu->m_poButtonSet->m_oButtons.size();
}

/* 0x0054FE70 */
extern "C" void ORB_fn_vButtonSetStatusFlag(unsigned char ucFlag)
{
    ORB_g_poMenu->m_poButton->fn_vSetStatusFlag(ucFlag);
}

/* 0x0054FE90 */
extern "C" void ORB_fn_vButtonResetStatusFlag(unsigned char ucFlag)
{
    ORB_g_poMenu->m_poButton->fn_vResetStatusFlag(ucFlag);
}

/* 0x0054FEB0 */
extern "C" void ORB_fn_vPageSetData(char *szName, void *hCamera, void *hTarget, void *hCenter, void *hSide)
{
    ORB_g_poMenu->m_poPage->m_szName = szName;
    ORB_g_poMenu->m_poPage->m_hCamera = hCamera;
    ORB_g_poMenu->m_poPage->m_hTarget = hTarget;
    ORB_g_poMenu->m_poPage->m_hCenter = hCenter;
    ORB_g_poMenu->m_poPage->m_hSide = hSide;
}

/* 0x0054FF00 */
extern "C" void ORB_fn_vOrbitSetData(long lData, float xData)
{
    ORB_g_poMenu->m_poOrbit->m_lData = lData;
    ORB_g_poMenu->m_poOrbit->m_xData = xData;
}

/* 0x0054FF20 */
extern "C" void ORB_fn_vDiscSetData(char *szName, HIE_tdxHandleToSuperObject hSkin, float xStartAngle)
{
    double xAngle = (double)xStartAngle * (float)(MTH_C_Pi / 180.0f);

    ORB_g_poMenu->m_poDisc->m_szName = szName;
    ORB_g_poMenu->m_poDisc->m_hSkin = hSkin;
    while (xAngle < 0.0f)
        xAngle += 2.0 * MTH_C_Pi;
    while (xAngle >= 2.0 * MTH_C_Pi)
        xAngle -= 2.0 * MTH_C_Pi;
    ORB_g_poMenu->m_poDisc->m_xStartAngle = xAngle;
}

/* 0x0054FFA0 */
extern "C" bool ORB_fn_bDiscSetCenterButtonData(long lId, char *szName, char *szDescription, long lType, long lData, void *hIcon, void *hInactiveIcon, float xIconSize)
{
    if (ORB_g_poMenu->fn_bAddCenterButton(lId))
    {
        ORB_g_poMenu->m_poDisc->m_poCenter->m_szName = szName;
        ORB_g_poMenu->m_poDisc->m_poCenter->m_szDescription = szDescription;
        ORB_g_poMenu->m_poDisc->m_poCenter->m_lType = lType;
        ORB_g_poMenu->m_poDisc->m_poCenter->m_lData = lData;
        ORB_g_poMenu->m_poDisc->m_poCenter->m_hIcon = hIcon;
        ORB_g_poMenu->m_poDisc->m_poCenter->m_hInactiveIcon = hInactiveIcon;
        ORB_g_poMenu->m_poDisc->m_poCenter->m_xIconSize = xIconSize;
        return true;
    }
    return false;
}

/* 0x00550050 */
extern "C" void ORB_fn_vButtonSetData(char *szName, char *szDescription, long lType, float xWeight, long lData)
{
    ORB_g_poMenu->m_poButton->m_szName = szName;
    ORB_g_poMenu->m_poButton->m_szDescription = szDescription;
    ORB_g_poMenu->m_poButton->m_lType = lType;
    ORB_g_poMenu->m_poButton->m_xWeight = xWeight;
    ORB_g_poMenu->m_poButton->m_lData = lData;
}

/* 0x005500A0 */
extern "C" void ORB_fn_vButtonSetIconData(void *hIcon, void *hInactiveIcon, float xIconSize, float xIconPosition)
{
    ORB_g_poMenu->m_poButton->m_hIcon = hIcon;
    ORB_g_poMenu->m_poButton->m_hInactiveIcon = hInactiveIcon;
    ORB_g_poMenu->m_poButton->m_xIconSize = xIconSize;
    ORB_g_poMenu->m_poButton->m_xIconPosition = xIconPosition;
}

/* 0x005500E0 */
extern "C" void ORB_fn_vWindowSetData(char *szName, MTH3D_tdstVector *p_stTopLeft, MTH3D_tdstVector *p_stBottomRight)
{
    ORB_g_poMenu->m_poWindow->m_szName = szName;
    ORB_g_poMenu->m_poWindow->m_stTopLeft.xX = p_stTopLeft->xX;
    ORB_g_poMenu->m_poWindow->m_stTopLeft.xY = p_stTopLeft->xY;
    ORB_g_poMenu->m_poWindow->m_stTopLeft.xZ = p_stTopLeft->xZ;
    ORB_g_poMenu->m_poWindow->m_stBottomRight.xX = p_stBottomRight->xX;
    ORB_g_poMenu->m_poWindow->m_stBottomRight.xY = p_stBottomRight->xY;
    ORB_g_poMenu->m_poWindow->m_stBottomRight.xZ = p_stBottomRight->xZ;
}

/* 0x00550150 */
extern "C" char *ORB_fn_szPageGetName(void)
{
    return ORB_g_poMenu->m_poPage->m_szName;
}

/* 0x00550160 */
extern "C" char *ORB_fn_szWindowGetName(void)
{
    return ORB_g_poMenu->m_poWindow->m_szName;
}

/* 0x00550170 */
extern "C" char *ORB_fn_szDiscGetName(void)
{
    return ORB_g_poMenu->m_poDisc->m_szName;
}

/* 0x00550180 */
extern "C" char *ORB_fn_szButtonGetName(void)
{
    return ORB_g_poMenu->m_poButton->m_szName;
}

/* 0x00550190 */
extern "C" char *ORB_fn_szButtonGetDescription(void)
{
    return ORB_g_poMenu->m_poButton->m_szDescription;
}

/* 0x005501A0 */
extern "C" void *ORB_fn_hPageGetCameraWP(void)
{
    return ORB_g_poMenu->m_poPage->m_hCamera;
}

/* 0x005501B0 */
extern "C" void *ORB_fn_hPageGetTargetWP(void)
{
    return ORB_g_poMenu->m_poPage->m_hTarget;
}

/* 0x005501C0 */
extern "C" void *ORB_fn_hPageGetCenterWP(void)
{
    return ORB_g_poMenu->m_poPage->m_hCenter;
}

/* 0x005501D0 */
extern "C" void *ORB_fn_hPageGetSideWP(void)
{
    return ORB_g_poMenu->m_poPage->m_hSide;
}

/* 0x005501E0 */
extern "C" HIE_tdxHandleToSuperObject ORB_fn_hMenuGetRemovedObject(void)
{
    return ORB_g_poMenu->fn_hGetRemovedObject();
}

/* 0x005501F0 */
extern "C" HIE_tdxHandleToSuperObject ORB_fn_hDiscGetSkin(void)
{
    return ORB_g_poMenu->m_poDisc->m_hSkin;
}

/* 0x00550200 */
extern "C" HIE_tdxHandleToSuperObject ORB_fn_hButtonSetGetSeparator(void)
{
    return ORB_g_poMenu->m_poButtonSet->m_hSeparator;
}

/* 0x00550210 */
extern "C" void ORB_fn_vPageUpdate(void)
{
    ORB_g_poMenu->m_poPage->fn_vUpdate();
}

/* 0x00550220 */
void *ORB_fn_hGetButtonMaterial(CORBButton *po_Button)
{
    void *a4_hMaterial[4];
    long  lNb;

    if (po_Button->m_ucStatus == 0x20 || po_Button->m_ucStatus == 0x21)
        return ORB_g_poMenu->m_hPointed;
    if (po_Button->m_ucStatus == 0x02)
        return ORB_g_poMenu->m_hSelected;
    if (po_Button->m_ucStatus == 0x22)
        return ORB_g_poMenu->m_hSelectedPointed;
    if (po_Button->m_ucStatus == 0x04)
        return ORB_g_poMenu->m_hSelectedPlayer2;
    if (po_Button->m_ucStatus == 0x24)
        return ORB_g_poMenu->m_hSelectedPointedPlayer2;
    if (po_Button->m_ucStatus == 0x08)
        return ORB_g_poMenu->m_hSelectedPlayer3;
    if (po_Button->m_ucStatus == 0x28)
        return ORB_g_poMenu->m_hSelectedPointedPlayer3;
    if (po_Button->m_ucStatus == 0x10)
        return ORB_g_poMenu->m_hSelectedPlayer4;
    if (po_Button->m_ucStatus == 0x30)
        return ORB_g_poMenu->m_hSelectedPointedPlayer4;
    lNb = 0;
    if (po_Button->fn_bGetStatusFlag(0x02))
    {
        if (po_Button->fn_bGetStatusFlag(0x20))
            a4_hMaterial[lNb] = ORB_g_poMenu->m_hSelectedPointed;
        else
            a4_hMaterial[lNb] = ORB_g_poMenu->m_hSelected;
        lNb++;
    }
    if (po_Button->fn_bGetStatusFlag(0x04))
    {
        if (po_Button->fn_bGetStatusFlag(0x20))
            a4_hMaterial[lNb] = ORB_g_poMenu->m_hSelectedPointedPlayer2;
        else
            a4_hMaterial[lNb] = ORB_g_poMenu->m_hSelectedPlayer2;
        lNb++;
    }
    if (po_Button->fn_bGetStatusFlag(0x08))
    {
        if (po_Button->fn_bGetStatusFlag(0x20))
            a4_hMaterial[lNb] = ORB_g_poMenu->m_hSelectedPointedPlayer3;
        else
            a4_hMaterial[lNb] = ORB_g_poMenu->m_hSelectedPlayer3;
        lNb++;
    }
    if (po_Button->fn_bGetStatusFlag(0x10))
    {
        if (po_Button->fn_bGetStatusFlag(0x20))
            a4_hMaterial[lNb] = ORB_g_poMenu->m_hSelectedPointedPlayer4;
        else
            a4_hMaterial[lNb] = ORB_g_poMenu->m_hSelectedPlayer4;
        lNb++;
    }
    if (lNb > 0)
        return a4_hMaterial[(ORB_g_poMenu->m_ulFrame >> 4) % lNb];
    return ORB_g_poMenu->m_hPointed;
}

/* 0x00550400 */
extern "C" void ORB_fn_vDiscDisplay(MTH3D_tdstVector *p_stCenter, MTH3D_tdstVector *p_stY, MTH3D_tdstVector *p_stX, MTH3D_tdstVector *p_stNormal)
{
    CORBDisc                          *po_Disc = ORB_g_poMenu->m_poDisc;
    CUnknownList<CORBButtonSet *>::iterator oSet;
    CUnknownList<CORBButton *>::iterator oIt;
    MTH3D_tdstVector                           a53_stPoint[53];
    MTH3D_tdstVector                           a108_stIcon[108];
    void                                      *p_vMaterial;
    long                                       l;
    long                                       lIcon;

    ORB_g_poMenu->m_ulFrame++;
    for (l = 0; l < 53; l++)
    {
        a53_stPoint[l].xX = p_stCenter->xX + ((double)po_Disc->m_a53_stPoint[l].xX * p_stX->xX) + ((double)po_Disc->m_a53_stPoint[l].xY * p_stY->xX) + ((double)p_stNormal->xX * 0.001f);
        a53_stPoint[l].xY = p_stCenter->xY + ((double)po_Disc->m_a53_stPoint[l].xX * p_stX->xY) + ((double)po_Disc->m_a53_stPoint[l].xY * p_stY->xY) + ((double)p_stNormal->xY * 0.001f);
        a53_stPoint[l].xZ = p_stCenter->xZ + ((double)po_Disc->m_a53_stPoint[l].xX * p_stX->xZ) + ((double)po_Disc->m_a53_stPoint[l].xY * p_stY->xZ) + ((double)p_stNormal->xZ * 0.001f);
    }
    for (lIcon = 0; lIcon < 4; lIcon++)
    {
        a108_stIcon[lIcon].xX = p_stCenter->xX + ((double)po_Disc->m_a108_stIcon[lIcon].xX * p_stX->xX) + ((double)po_Disc->m_a108_stIcon[lIcon].xY * p_stY->xX) + ((double)p_stNormal->xX * 0.05f);
        a108_stIcon[lIcon].xY = p_stCenter->xY + ((double)po_Disc->m_a108_stIcon[lIcon].xX * p_stX->xY) + ((double)po_Disc->m_a108_stIcon[lIcon].xY * p_stY->xY) + ((double)p_stNormal->xY * 0.05f);
        a108_stIcon[lIcon].xZ = p_stCenter->xZ + ((double)po_Disc->m_a108_stIcon[lIcon].xX * p_stX->xZ) + ((double)po_Disc->m_a108_stIcon[lIcon].xY * p_stY->xZ) + ((double)p_stNormal->xZ * 0.05f);
    }
    for (oSet = po_Disc->m_oButtonSets.begin(); oSet != po_Disc->m_oButtonSets.end(); ++oSet)
    {
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            for (l = 0; l < 4; l++)
            {
                a108_stIcon[lIcon].xX = p_stCenter->xX + ((double)po_Disc->m_a108_stIcon[lIcon].xX * p_stX->xX) + ((double)po_Disc->m_a108_stIcon[lIcon].xY * p_stY->xX) + ((double)p_stNormal->xX * 0.05f);
                a108_stIcon[lIcon].xY = p_stCenter->xY + ((double)po_Disc->m_a108_stIcon[lIcon].xX * p_stX->xY) + ((double)po_Disc->m_a108_stIcon[lIcon].xY * p_stY->xY) + ((double)p_stNormal->xY * 0.05f);
                a108_stIcon[lIcon].xZ = p_stCenter->xZ + ((double)po_Disc->m_a108_stIcon[lIcon].xX * p_stX->xZ) + ((double)po_Disc->m_a108_stIcon[lIcon].xY * p_stY->xZ) + ((double)p_stNormal->xZ * 0.05f);
                lIcon++;
            }
        }
    }
    if (po_Disc->m_poCenter->m_ucStatus != 0 && po_Disc->m_poCenter->m_ucStatus != 1)
    {
        p_vMaterial = (void *)ORB_fn_hGetButtonMaterial(po_Disc->m_poCenter);
        po_Disc->m_poCenter->fn_vResetStatusFlag(0x20);
        for (l = 0; l < 25; l++)
            AGO_vCreateTriangle(&a53_stPoint[0].xX, &a53_stPoint[2 * l + 3].xX, &a53_stPoint[2 * l + 1].xX, p_vMaterial,
                                po_Disc->m_a53_stTexture[0].xX, po_Disc->m_a53_stTexture[0].xY, po_Disc->m_a53_stTexture[2 * l + 3].xX, po_Disc->m_a53_stTexture[2 * l + 3].xY, po_Disc->m_a53_stTexture[2 * l + 1].xX, po_Disc->m_a53_stTexture[2 * l + 1].xY, 0.0f, 0);
        AGO_vCreateTriangle(&a53_stPoint[0].xX, &a53_stPoint[1].xX, &a53_stPoint[51].xX, p_vMaterial,
                            po_Disc->m_a53_stTexture[0].xX, po_Disc->m_a53_stTexture[0].xY, po_Disc->m_a53_stTexture[1].xX, po_Disc->m_a53_stTexture[1].xY, po_Disc->m_a53_stTexture[51].xX, po_Disc->m_a53_stTexture[51].xY, 0.0f, 0);
    }
    lIcon = 0;
    for (oSet = po_Disc->m_oButtonSets.begin(); oSet != po_Disc->m_oButtonSets.end(); ++oSet)
    {
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            if ((*oIt)->m_ucStatus != 0 && (*oIt)->m_ucStatus != 1)
            {
                p_vMaterial = (void *)ORB_fn_hGetButtonMaterial(*oIt);
                (*oIt)->fn_vResetStatusFlag(0x20);
                for (l = 0; l < (*oIt)->m_lNbParts; l++)
                {
                    if (lIcon < 25)
                    {
                        AGO_vCreateTriangle(&a53_stPoint[2 * lIcon + 1].xX, &a53_stPoint[2 * lIcon + 3].xX, &a53_stPoint[2 * lIcon + 4].xX, p_vMaterial,
                                            po_Disc->m_a53_stTexture[2 * lIcon + 1].xX, po_Disc->m_a53_stTexture[2 * lIcon + 1].xY, po_Disc->m_a53_stTexture[2 * lIcon + 3].xX, po_Disc->m_a53_stTexture[2 * lIcon + 3].xY, po_Disc->m_a53_stTexture[2 * lIcon + 4].xX, po_Disc->m_a53_stTexture[2 * lIcon + 4].xY, 0.0f, 0);
                        AGO_vCreateTriangle(&a53_stPoint[2 * lIcon + 4].xX, &a53_stPoint[2 * lIcon + 2].xX, &a53_stPoint[2 * lIcon + 1].xX, p_vMaterial,
                                            po_Disc->m_a53_stTexture[2 * lIcon + 4].xX, po_Disc->m_a53_stTexture[2 * lIcon + 4].xY, po_Disc->m_a53_stTexture[2 * lIcon + 2].xX, po_Disc->m_a53_stTexture[2 * lIcon + 2].xY, po_Disc->m_a53_stTexture[2 * lIcon + 1].xX, po_Disc->m_a53_stTexture[2 * lIcon + 1].xY, 0.0f, 0);
                    }
                    else
                    {
                        AGO_vCreateTriangle(&a53_stPoint[51].xX, &a53_stPoint[1].xX, &a53_stPoint[2].xX, p_vMaterial,
                                            po_Disc->m_a53_stTexture[51].xX, po_Disc->m_a53_stTexture[51].xY, po_Disc->m_a53_stTexture[1].xX, po_Disc->m_a53_stTexture[1].xY, po_Disc->m_a53_stTexture[2].xX, po_Disc->m_a53_stTexture[2].xY, 0.0f, 0);
                        AGO_vCreateTriangle(&a53_stPoint[2].xX, &a53_stPoint[52].xX, &a53_stPoint[51].xX, p_vMaterial,
                                            po_Disc->m_a53_stTexture[2].xX, po_Disc->m_a53_stTexture[2].xY, po_Disc->m_a53_stTexture[52].xX, po_Disc->m_a53_stTexture[52].xY, po_Disc->m_a53_stTexture[51].xX, po_Disc->m_a53_stTexture[51].xY, 0.0f, 0);
                    }
                    lIcon++;
                }
            }
            else
                lIcon += (*oIt)->m_lNbParts;
        }
    }
    if (po_Disc->m_poCenter->m_xIconSize > 0.0f)
    {
        p_vMaterial = po_Disc->m_poCenter->fn_bGetStatusFlag(1) ? po_Disc->m_poCenter->m_hInactiveIcon : po_Disc->m_poCenter->m_hIcon;
        AGO_vCreateTriangle(&a108_stIcon[0].xX, &a108_stIcon[2].xX, &a108_stIcon[1].xX, p_vMaterial, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0);
        AGO_vCreateTriangle(&a108_stIcon[0].xX, &a108_stIcon[3].xX, &a108_stIcon[2].xX, p_vMaterial, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0);
    }
    lIcon = 1;
    for (oSet = po_Disc->m_oButtonSets.begin(); oSet != po_Disc->m_oButtonSets.end(); ++oSet)
    {
        for (oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            if ((*oIt)->m_xIconSize > 0.0f)
            {
                p_vMaterial = (*oIt)->fn_bGetStatusFlag(1) ? (*oIt)->m_hInactiveIcon : (*oIt)->m_hIcon;
                AGO_vCreateTriangle(&a108_stIcon[4 * lIcon].xX, &a108_stIcon[4 * lIcon + 2].xX, &a108_stIcon[4 * lIcon + 1].xX, p_vMaterial, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0);
                AGO_vCreateTriangle(&a108_stIcon[4 * lIcon].xX, &a108_stIcon[4 * lIcon + 3].xX, &a108_stIcon[4 * lIcon + 2].xX, p_vMaterial, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0);
                lIcon++;
            }
        }
    }
}

/* 0x00550AB0 */
CORBButton *ORB_fn_poFindButton(long lX, long lY)
{
    CORBDisc *po_Disc = ORB_g_poMenu->m_poDisc;
    double            xAngle;

    if (lX * lX + lY * lY < 1600)
        return po_Disc->m_poCenter;
    if (lY < 0)
    {
        xAngle = atan(-((double)lX / lY));
        if (xAngle < 0.0f)
            xAngle += 2.0 * MTH_C_Pi;
    }
    else if (lY == 0)
    {
        if (lX > 0)
            xAngle = (double)MTH_C_Pi / 2.0f;
        else
            xAngle = (float)(3.0 * MTH_C_Pi / 2.0f);
    }
    else
        xAngle = atan(-((double)lX / lY)) + MTH_C_Pi;
    while (xAngle < po_Disc->m_xStartAngle)
        xAngle += 2.0 * MTH_C_Pi;
    for (CUnknownList<CORBButtonSet *>::iterator oSet = po_Disc->m_oButtonSets.begin(); oSet != po_Disc->m_oButtonSets.end(); ++oSet)
    {
        for (CUnknownList<CORBButton *>::iterator oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            if (xAngle >= (*oIt)->m_xStartAngle && xAngle < (double)(*oIt)->m_xAngle + (*oIt)->m_xStartAngle)
                return *oIt;
        }
    }
    return NULL;
}

/* 0x00550BB0 */
void ORB_fn_vResetOtherButtonsStatusFlag(CORBButton *po_Button, unsigned char ucFlag)
{
    CORBDisc *po_Disc = ORB_g_poMenu->m_poDisc;

    if (po_Disc->m_poCenter != po_Button)
        po_Disc->m_poCenter->fn_vResetStatusFlag(ucFlag);
    for (CUnknownList<CORBButtonSet *>::iterator oSet = po_Disc->m_oButtonSets.begin(); oSet != po_Disc->m_oButtonSets.end(); ++oSet)
    {
        for (CUnknownList<CORBButton *>::iterator oIt = (*oSet)->m_oButtons.begin(); oIt != (*oSet)->m_oButtons.end(); ++oIt)
        {
            if (*oIt != po_Button)
                (*oIt)->fn_vResetStatusFlag(ucFlag);
        }
    }
}

/* 0x00550C10 */
extern "C" void ORB_fn_vDiscChangePointedButtonStatus(long lX, long lY, unsigned char ucFlags)
{
    CORBButton *po_Button = ORB_fn_poFindButton(lX, lY);

    if (po_Button == NULL)
        po_Button = ORB_g_poMenu->m_poDisc->m_poCenter;
    ORB_g_poMenu->m_poButton = po_Button;
    if (ucFlags == 0x20)
    {
        po_Button->fn_vSetStatusFlag(0x20);
        return;
    }
    if (ucFlags & 0x02)
    {
        if (po_Button->fn_bGetStatusFlag(0x02))
            po_Button->fn_vSetStatusFlag(ucFlags);
        else
        {
            po_Button->fn_vSetStatusFlag(ucFlags);
            ORB_fn_vResetOtherButtonsStatusFlag(po_Button, 0x02);
        }
    }
    if (ucFlags & 0x04)
    {
        if (po_Button->fn_bGetStatusFlag(0x04))
            po_Button->fn_vSetStatusFlag(ucFlags);
        else
        {
            po_Button->fn_vSetStatusFlag(ucFlags);
            ORB_fn_vResetOtherButtonsStatusFlag(po_Button, 0x04);
        }
    }
    if (ucFlags & 0x08)
    {
        if (po_Button->fn_bGetStatusFlag(0x08))
            po_Button->fn_vSetStatusFlag(ucFlags);
        else
        {
            po_Button->fn_vSetStatusFlag(ucFlags);
            ORB_fn_vResetOtherButtonsStatusFlag(po_Button, 0x08);
        }
    }
    if (ucFlags & 0x10)
    {
        if (po_Button->fn_bGetStatusFlag(0x10))
            po_Button->fn_vSetStatusFlag(ucFlags);
        else
        {
            po_Button->fn_vSetStatusFlag(ucFlags);
            ORB_fn_vResetOtherButtonsStatusFlag(po_Button, 0x10);
        }
    }
}

/* 0x00550D10 */
extern "C" void ORB_fn_vMenuSetButtonModifiers(void *hPointed, void *hSelected, void *hSelectedPointed, long lModifier4, long lModifier5)
{
    ORB_g_poMenu->m_hPointed = hPointed;
    ORB_g_poMenu->m_hSelected = hSelected;
    ORB_g_poMenu->m_hSelectedPointed = hSelectedPointed;
    ORB_g_poMenu->m_lModifier4 = lModifier4;
    ORB_g_poMenu->m_lModifier5 = lModifier5;
}

/* 0x00550D60 */
extern "C" void ORB_fn_vMenuSetMPButtonModifiers(void *hSelectedPlayer2, void *hSelectedPointedPlayer2, void *hSelectedPlayer3, void *hSelectedPointedPlayer3, void *hSelectedPlayer4, void *hSelectedPointedPlayer4)
{
    ORB_g_poMenu->m_hSelectedPlayer2 = hSelectedPlayer2;
    ORB_g_poMenu->m_hSelectedPointedPlayer2 = hSelectedPointedPlayer2;
    ORB_g_poMenu->m_hSelectedPlayer3 = hSelectedPlayer3;
    ORB_g_poMenu->m_hSelectedPointedPlayer3 = hSelectedPointedPlayer3;
    ORB_g_poMenu->m_hSelectedPlayer4 = hSelectedPlayer4;
    ORB_g_poMenu->m_hSelectedPointedPlayer4 = hSelectedPointedPlayer4;
}

/* 0x00550DC0 */
extern "C" void ORB_fn_vButtonSetSetSeparator(HIE_tdxHandleToSuperObject hSeparator)
{
    (*ORB_g_poMenu->m_poDisc->m_oIt)->m_hSeparator = hSeparator;
}

/* 0x00550DE0 */
extern "C" double ORB_fn_xButtonSetGetStartAngle(void)
{
    return (double)ORB_g_poMenu->m_poButtonSet->m_xStartAngle * 57.29578f;
}

/* 0x00550E00 */
extern "C" long ORB_fn_lButtonGetStatus(void)
{
    return ORB_g_poMenu->m_poButton->m_ucStatus;
}

/* 0x00550E10 */
extern "C" long ORB_fn_lButtonGetType(void)
{
    return ORB_g_poMenu->m_poButton->m_lType;
}

/* 0x00550E20 */
extern "C" long ORB_fn_lButtonGetFather(void)
{
    return ORB_g_poMenu->m_poButton->m_lButtonSet;
}

/* 0x00550E30 */
extern "C" long ORB_fn_lButtonGetData(void)
{
    return ORB_g_poMenu->m_poButton->m_lData;
}

extern "C" void *ORB_fn_hButtonGetIcon(void)
{
    return ORB_g_poMenu->m_poButton->m_hIcon;
}

/* 0x00550E40 */
extern "C" MTH3D_tdstVector *ORB_fn_p_stButtonGetIconBasePoint(void)
{
    return &ORB_g_poMenu->m_poButton->m_stIconBasePoint;
}

/* 0x00550E50 */
extern "C" long ORB_fn_lButtonGetStatusFlag(unsigned char ucFlag)
{
    return (ORB_g_poMenu->m_poButton->m_ucStatus & ucFlag) != 0;
}

/* 0x00550E70 */
extern "C" MTH3D_tdstVector *ORB_fn_p_stWindowGetTopLeftCorner(void)
{
    return &ORB_g_poMenu->m_poWindow->m_stTopLeft;
}

/* 0x00550E80 */
extern "C" MTH3D_tdstVector *ORB_fn_p_stWindowGetBottomRightCorner(void)
{
    return &ORB_g_poMenu->m_poWindow->m_stBottomRight;
}
