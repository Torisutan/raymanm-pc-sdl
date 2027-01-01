#include "AI.h"
#include "GAM.h"
#include "AI/AITools.h"
#include "GAM/MenuHidden.h"
#include "GAM/MenuLan.h"
#include "ORB/ORBApi.h"

HIE_tdxHandleToSuperObject fn_hORBAllocateAlways(HIE_tdxHandleToSuperObject hPerso, struct tdstEngineObject_ *p_stModel);
void fn_vORBKillRemovedObjects(void);

/* 0x004F21E0 */
tdstNodeInterpret *fn_p_stORBMenuInitProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_Init)
    {
        ORB_fn_vMenuInit();
    }
    return p_stTree;
}

/* 0x004F2200 */
tdstNodeInterpret *fn_p_stORBMenuDestroyProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_Destroy)
    {
        ORB_fn_vMenuDestroy();
    }
    return p_stTree;
}

/* 0x004F2350 */
tdstNodeInterpret *fn_p_stORBMenuAddPageProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    int lPage;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_AddPage)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        lPage = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vMenuAddPage(lPage, M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F23E0 */
tdstNodeInterpret *fn_p_stORBMenuRemovePageProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_RemovePage)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vMenuRemovePage(M_ORB_lNumber(stValue));
        fn_vORBKillRemovedObjects();
    }
    return p_stTree;
}

/* 0x004F2440 */
tdstNodeInterpret *fn_p_stORBMenuAddWindowProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_AddWindow)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vMenuAddWindow(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F24A0 */
tdstNodeInterpret *fn_p_stORBMenuRemoveWindowProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_RemoveWindow)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vMenuRemoveWindow(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F2500 */
tdstNodeInterpret *fn_p_stORBPageAddOrbitProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Page_AddOrbit)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vPageAddOrbit(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F2560 */
tdstNodeInterpret *fn_p_stORBMenuRemoveOrbitProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_RemoveOrbit)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vMenuRemoveOrbit(M_ORB_lNumber(stValue));
        fn_vORBKillRemovedObjects();
    }
    return p_stTree;
}

/* 0x004F25C0 */
tdstNodeInterpret *fn_p_stORBOrbitAddDiscProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Orbit_AddDisc)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vOrbitAddDisc(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F2620 */
tdstNodeInterpret *fn_p_stORBMenuRemoveDiscProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_RemoveDisc)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vMenuRemoveDisc(M_ORB_lNumber(stValue));
        fn_vORBKillRemovedObjects();
    }
    return p_stTree;
}

/* 0x004F2680 */
tdstNodeInterpret *fn_p_stORBDiscAddButtonSetProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Disc_AddButtonSet)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vDiscAddButtonSet(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F26E0 */
tdstNodeInterpret *fn_p_stORBMenuRemoveButtonSetProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_RemoveButtonSet)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vMenuRemoveButtonSet(M_ORB_lNumber(stValue));
        fn_vORBKillRemovedObjects();
    }
    return p_stTree;
}

/* 0x004F2740 */
tdstNodeInterpret *fn_p_stORBButtonSetAddButtonProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_ButtonSet_AddButton)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_bButtonSetAddButton(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F27A0 */
tdstNodeInterpret *fn_p_stORBMenuRemoveButtonProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_RemoveButton)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vMenuRemoveButton(M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F2800 */
tdstNodeInterpret *fn_p_stORBMenuSetCurrentProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    int lIndex;

    p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
    lIndex = M_ORB_lNumber(stValue);
    if (eProcedureId == eProc_ORB_Menu_SetCurrentPage)
        ORB_fn_vMenuSetCurrentPage(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentWindow)
        ORB_fn_vMenuSetCurrentWindow(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentOrbit)
        ORB_fn_vMenuSetCurrentOrbit(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentDisc)
        ORB_fn_vMenuSetCurrentDisc(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentButtonSet)
        ORB_fn_vMenuSetCurrentButtonSet(lIndex);
    else if (eProcedureId == eProc_ORB_Menu_SetCurrentButton)
        ORB_fn_vMenuSetCurrentButton(lIndex);
    return p_stTree;
}

/* 0x004F28D0 */
tdstNodeInterpret *fn_p_stORBPageSetDataProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    char *szText;
    struct WP_tdstWayPoint_ *hCameraWP, *hTargetWP, *hCenterWP, *hSideWP;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Page_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hCameraWP = stValue.uParam.m_hWayPoint;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hTargetWP = stValue.uParam.m_hWayPoint;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hCenterWP = stValue.uParam.m_hWayPoint;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hSideWP = stValue.uParam.m_hWayPoint;
        ORB_fn_vPageSetData(szText, hCameraWP, hTargetWP, hCenterWP, hSideWP);
    }
    return p_stTree;
}

/* 0x004F2970 */
tdstNodeInterpret *fn_p_stORBWindowSetDataProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    char *szText;
    MTH3D_tdstVector stA, stB;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Window_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stA = stValue.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stB = stValue.uParam.stVectorValue;
        ORB_fn_vWindowSetData(szText, &stA, &stB);
    }
    return p_stTree;
}

/* 0x004F2F60 */
tdstNodeInterpret *fn_p_stORBDiscDisplayProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    MTH3D_tdstVector stA, stB, stC, stD;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Disc_Display)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stA = stValue.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stB = stValue.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stC = stValue.uParam.stVectorValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        stD = stValue.uParam.stVectorValue;
        ORB_fn_vDiscDisplay(&stA, &stB, &stC, &stD);
    }
    return p_stTree;
}

/* 0x004F2F40 */
tdstNodeInterpret *fn_p_stORBPageUpdateProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Page_Update)
    {
        ORB_fn_vPageUpdate();
    }
    return p_stTree;
}

/* 0x004F3030 */
tdstNodeInterpret *fn_p_stORBDiscChangePointedButtonStatusProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    int l1, l2;
    unsigned char uc3;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Disc_ChangePointedButtonStatus)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l1 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l2 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        uc3 = (unsigned char)M_ORB_lNumber(stValue);
        ORB_fn_vDiscChangePointedButtonStatus(l1, l2, uc3);
    }
    return p_stTree;
}

/* 0x004F3100 */
tdstNodeInterpret *fn_p_stORBStatusFlagProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    unsigned char ucFlag;

    p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
    ucFlag = (unsigned char)M_ORB_lNumber(stValue);
    if (eProcedureId == eProc_ORB_Button_SetStatusFlag)
        ORB_fn_vButtonSetStatusFlag(ucFlag);
    else if (eProcedureId == eProc_ORB_Button_ResetStatusFlag)
        ORB_fn_vButtonResetStatusFlag(ucFlag);
    else if (eProcedureId == eProc_ORB_Window_SetStatusFlag)
        ORB_fn_vWindowSetStatusFlag(ucFlag);
    else if (eProcedureId == eProc_ORB_Window_ResetStatusFlag)
        ORB_fn_vWindowResetStatusFlag(ucFlag);
    return p_stTree;
}

/* 0x004F2220 */
tdstNodeInterpret *fn_p_stORBMenuButtonModifiersProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_SetButtonModifiers)
    {
        struct GLI_tdstMaterial_ *hPointed, *hSelected, *hSelectedPointed;
        int l4, l5;

        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hPointed = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hSelected = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hSelectedPointed = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = stValue.uParam.lValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l5 = stValue.uParam.lValue;
        ORB_fn_vMenuSetButtonModifiers(hPointed, hSelected, hSelectedPointed, l4, l5);
    }
    else if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Menu_SetMPButtonModifiers)
    {
        struct GLI_tdstMaterial_ *hSelected2, *hSelectedPointed2, *hSelected3, *hSelectedPointed3, *hSelected4, *hSelectedPointed4;

        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hSelected2 = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hSelectedPointed2 = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hSelected3 = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hSelectedPointed3 = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hSelected4 = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hSelectedPointed4 = stValue.uParam.hVisualMaterial;
        ORB_fn_vMenuSetMPButtonModifiers(hSelected2, hSelectedPointed2, hSelected3, hSelectedPointed3, hSelected4, hSelectedPointed4);
    }
    return p_stTree;
}

/* 0x004F2A10 */
tdstNodeInterpret *fn_p_stORBOrbitSetDataProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    int l1;
    double x2;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Orbit_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l1 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        x2 = stValue.uParam.xValue;
        ORB_fn_vOrbitSetData(l1, x2);
    }
    return p_stTree;
}

/* 0x004F2AE0 */
tdstNodeInterpret *fn_p_stORBDiscSetDataProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    char *szText;
    struct tdstEngineObject_ *p_stModel;
    double x3;
    HIE_tdxHandleToSuperObject hSuperObject;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Disc_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        p_stModel = stValue.uParam.p_stEngObjValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        x3 = stValue.uParam.xValue;
        hSuperObject = fn_hORBAllocateAlways(hPerso, p_stModel);
        ORB_fn_vDiscSetData(szText, hSuperObject, x3);
    }
    return p_stTree;
}

/* 0x004F2A80 */
HIE_tdxHandleToSuperObject fn_hORBAllocateAlways(HIE_tdxHandleToSuperObject hPerso, struct tdstEngineObject_ *p_stModel)
{
    MAT_tdstTransformation stTransform;
    int lModelType;

    if (p_stModel != NULL && fn_ucIsAnAlwaysModel(p_stModel))
    {
        lModelType = p_stModel->h_StandardGame->otObjectModelType;
        MAT_fn_vSetIdentity(&stTransform);
        return fn_p_stAllocateAlways(lModelType, gp_stDynamicWorld, hPerso, 0, &stTransform);
    }
    return NULL;
}

/* 0x004F2CC0 */
tdstNodeInterpret *fn_p_stORBButtonSetDataProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    double l4;
    char *szText1;
    char *szText2;
    int l3;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Button_SetData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText1 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText2 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = stValue.uParam.xValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vButtonSetData(szText1, szText2, l3, l4, M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F2B60 */
tdstNodeInterpret *fn_p_stORBDiscSetCenterButtonDataProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    double l8;
    int l1, l4, l5;
    struct GLI_tdstMaterial_ *hIcon, *hInactiveIcon;
    char *szText1;
    char *szText2;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Disc_SetCenterButtonData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l1 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText1 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText2 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l5 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hIcon = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hInactiveIcon = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l8 = stValue.uParam.xValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_bDiscSetCenterButtonData(l1, szText1, szText2, l4, l5, hIcon, hInactiveIcon, l8);
    }
    return p_stTree;
}

/* 0x004F2EC0 */
tdstNodeInterpret *fn_p_stORBButtonSetIconDataProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    double l3, x4;
    struct GLI_tdstMaterial_ *hIcon, *hInactiveIcon;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Button_SetIconData)
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hIcon = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        hInactiveIcon = stValue.uParam.hVisualMaterial;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = stValue.uParam.xValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        x4 = stValue.uParam.xValue;
        ORB_fn_vButtonSetIconData(hIcon, hInactiveIcon, l3, x4);
    }
    return p_stTree;
}

/* 0x004F2DA0 */
tdstNodeInterpret *fn_p_stORBButtonSetAddButtonSetDataProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    double l4;
    char *szText1;
    char *szText2;
    int l3;

    if (M_eProcedureIdInterpret(p_stTree - 1) != eProc_ORB_ButtonSet_AddButton_SetData)
        return p_stTree;
    p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
    if (ORB_fn_bButtonSetAddButton(M_ORB_lNumber(stValue)))
    {
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText1 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        szText2 = fn_szGetStringFromTextOrStringParam(&stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l3 = M_ORB_lNumber(stValue);
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        l4 = stValue.uParam.xValue;
        p_stTree = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        ORB_fn_vButtonSetData(szText1, szText2, l3, l4, M_ORB_lNumber(stValue));
    }
    return p_stTree;
}

/* 0x004F21B0 */
void fn_vORBKillRemovedObjects(void)
{
    HIE_tdxHandleToSuperObject hSuperObject;

    while ((hSuperObject = ORB_fn_hMenuGetRemovedObject()) != NULL)
        fn_vKillEngineObjectOrAlwaysByPointer(hSuperObject->ulTypeOfLinkedObject != 2 ? NULL : hSuperObject->hLinkedObject.p_stCharacter);
}

/* 0x004F31C0 */
tdstNodeInterpret *fn_p_stORBDiscGenerateSeparatorsProcedure(HIE_tdxHandleToSuperObject hPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stValue;
    struct tdstEngineObject_ *p_stModel;
    int i;
    tdstNodeInterpret *p_stNext;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_ORB_Disc_GenerateSeparators)
    {
        p_stNext = fn_p_stEvalTree(hPerso, p_stTree, &stValue);
        p_stModel = stValue.uParam.p_stEngObjValue;
        GAM_fn_vAddLanButton();
        GAM_fn_vAddHiddenButtons();
        i = ORB_fn_lDiscGetNumberOfButtonSets();
        if (i >= 2)
        {
            ORB_fn_lDiscGetFirstButtonSet();
            for (; i > 0; i--)
            {
                ORB_fn_vButtonSetSetSeparator(fn_hORBAllocateAlways(hPerso, p_stModel));
                ORB_fn_lDiscGetNextButtonSet();
            }
        }
        p_stTree = p_stNext;
    }
    return p_stTree;
}

