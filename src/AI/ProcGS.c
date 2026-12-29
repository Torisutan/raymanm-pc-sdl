#include "COL/COL.h"
#include "AI.h"
#include "AI/ProtProc.h"
#include "AI/AI_Struc.h"
#include "AI/StrIntel.h"
#include "AI/GSParam.h"
#include "AI/Operator.h"
#include "AI/ConvProc.h"
#include "AI/Intell.h"
#include "AI/DsgMem.h"
#include "GAM.h"
#include "MEC.h"
#include "GAM/Family.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/STRUCTUR/State.h"
#include "SPO.h"
#include <string.h>
#include <stdlib.h>
#include "FON/fontext.h"
#include "GAM/PlayAnim.h"
#include "ERM/Specif/cpaer.h"
#include "NET/netonline.h"
#include "NET/netsession.h"
#include "NET/netvars.h"


#define M_GS_vGetVariableOwner(hOwner) \
    if (p_stTree->eType == 2) \
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &hOwner); \
    else \
        hOwner = p_SuperObjPerso;

/* 0x004F3C20 */
tdstNodeInterpret *FUN_004F3C20(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    unsigned char ucVarId;
    void *p_vVariable;
    tdstGetSetParam stParam;
    unsigned long ulFlags, ulFlag, ulMode, ulNumber;
    long lTimeOut;
    long lType;

    {
        HIE_tdstSuperObject *hOwner;
        struct AI_tdstMind_ *p_stMind;

        M_GS_vGetVariableOwner(hOwner)
        p_stMind = hOwner->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
        ucVarId = p_stTree->uParam.ucValue;
        p_stTree++;
        lType = M_GetDsgVarType(p_stMind, ucVarId);
        p_vVariable = M_GetDsgVarAddr(p_stMind, ucVarId);
    }
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulFlags = stParam.uParam.ulValue;
    ulNumber = ulFlags >> 3;
    ulMode = (ulFlags ^ 1) & 3;
    ulFlag = (ulFlags >> 2) & 1;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lTimeOut = stParam.uParam.lValue;
    switch (eProcedureId)
    {
    case eProc_RM731:
        FUN_0049B7E0(p_SuperObjPerso, FUN_0049B880(ucVarId, ulFlag, ulNumber, ulMode, 0, lTimeOut, p_vVariable));
        break;
    case eProc_RM736:
        {
            long l1a, l1b, l2a, l2b, l3a, l3b;
            char *szText;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            szText = (char *)stParam.uParam.lValue;
            l1a = atoi(szText);
            szText = strchr(szText, ':');
            l1b = szText != NULL ? atoi(szText + 1) : 0;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            szText = (char *)stParam.uParam.lValue;
            l2a = atoi(szText);
            szText = strchr(szText, ':');
            l2b = szText != NULL ? atoi(szText + 1) : 0;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            szText = (char *)stParam.uParam.lValue;
            l3a = atoi(szText);
            szText = strchr(szText, ':');
            l3b = szText != NULL ? atoi(szText + 1) : 0;
            FUN_0049B7E0(p_SuperObjPerso, FUN_0049BE10(ucVarId, ulFlag, l1a, l1b, l2a, l2b, l3a, l3b, ulMode, 0, lTimeOut, p_vVariable));
            break;
        }
    case eProc_RM732:
        FUN_0049B7E0(p_SuperObjPerso, FUN_0049BF80(ucVarId, ulFlag, ulNumber, ulMode, 0, lTimeOut, p_vVariable));
        break;
    case eProc_RM734:
        {
            long l1;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            l1 = stParam.uParam.lValue;
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
            FUN_0049B7E0(p_SuperObjPerso, FUN_0049C270(ucVarId, ulFlag, l1, stParam.uParam.lValue, ulMode, 0, lTimeOut, p_vVariable));
            break;
        }
    case eProc_RM733:
        {
            long lNbBits;

            switch (lType)
            {
            case 1:
            case 2:
                lNbBits = 8;
                break;
            case 3:
            case 4:
                lNbBits = 16;
                break;
            case 5:
            case 6:
                lNbBits = 32;
                break;
            default:
                lNbBits = 0;
                break;
            }
            FUN_0049B7E0(p_SuperObjPerso, FUN_0049C380(ucVarId, ulFlag, ulMode, 0, lTimeOut, lNbBits, p_vVariable));
            break;
        }
    case eProc_RM735:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        FUN_0049B7E0(p_SuperObjPerso, FUN_0049C670(ucVarId, ulFlag, ulMode, 0, lTimeOut, stParam.uParam.lValue, p_vVariable));
        break;
    case eProc_RA751:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        FUN_0049B7E0(p_SuperObjPerso, NET_fn_p_vNewUnsignedVar(ucVarId, ulFlag, ulMode, 0, lTimeOut, stParam.uParam.lValue, p_vVariable));
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }
    return p_stTree;
}

/* Rayman Arena, 0x00511BE0: four numbers for the session, without one they are only read */
tdstNodeInterpret *fn_p_stNetFourNumbers(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    long i;

    for (i = 0; i < 4; i++)
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    return p_stTree;
}

/* 0x004F3FB0 */
tdstNodeInterpret *FUN_004F3FB0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *hOwner;
    unsigned char ucVarId;
    void *p_vVariable;
    tdstGetSetParam stParam;
    struct AI_tdstMind_ *p_stMind;

    M_GS_vGetVariableOwner(hOwner)
    p_stMind = hOwner->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    ucVarId = p_stTree->uParam.ucValue;
    p_stTree++;
    p_vVariable = M_GetDsgVarAddr(p_stMind, ucVarId);
    switch (eProcedureId)
    {
    case eProc_RM741:
        FUN_0049B7E0(p_SuperObjPerso, FUN_0049C770(ucVarId, 1, p_vVariable));
        break;
    case eProc_RM742:
        FUN_0049B7E0(p_SuperObjPerso, FUN_0049C7B0(ucVarId, 1, p_vVariable));
        break;
    case eProc_RM737:
    case eProc_RM738:
    case eProc_RM739:
    case eProc_RM740:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        FUN_0049B7A0(p_SuperObjPerso, ucVarId, stParam.uParam.ucValue);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        break;
    }
    return p_stTree;
}

/* 0x004F40D0 */
tdstNodeInterpret *FUN_004F40D0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    void *p_vVariable1, *p_vVariable2, *p_vVariable3;
    unsigned char ucVarId1;
    struct AI_tdstMind_ *p_stMind;
    unsigned char ucVarId;

    if (M_eProcedureIdInterpret(p_stTree - 1) != eProc_RM753)
    {
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    }
    else
    {
        {
            HIE_tdstSuperObject *hOwner;

            if (p_stTree->eType == 2)
                p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &hOwner);
            else
                hOwner = p_SuperObjPerso;
            p_stMind = hOwner->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
            ucVarId1 = p_stTree->uParam.ucValue;
            p_stTree++;
            p_vVariable1 = M_GetDsgVarAddr(p_stMind, ucVarId1);
        }
        {
            HIE_tdstSuperObject *hOwner;

            if (p_stTree->eType == 2)
                p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &hOwner);
            else
                hOwner = p_SuperObjPerso;
            p_stMind = hOwner->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
            ucVarId = p_stTree->uParam.ucValue;
            p_stTree++;
            p_vVariable2 = M_GetDsgVarAddr(p_stMind, ucVarId);
        }
        {
            HIE_tdstSuperObject *hOwner;

            if (p_stTree->eType == 2)
                p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &hOwner);
            else
                hOwner = p_SuperObjPerso;
            p_stMind = hOwner->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
            ucVarId = p_stTree->uParam.ucValue;
            p_stTree++;
            p_vVariable3 = M_GetDsgVarAddr(p_stMind, ucVarId);
        }
        FUN_0049B7E0(p_SuperObjPerso, FUN_0049B810(ucVarId1, p_vVariable1, p_vVariable2, p_vVariable3));
    }
    return p_stTree;
}

/* 0x004F4220 */
tdstNodeInterpret *FUN_004F4220(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM743)
    {
        FUN_0049B780(p_SuperObjPerso);
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}

/* 0x004F4250 */
tdstNodeInterpret *FUN_004F4250(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM744)
    {
        FUN_0049C8A0(p_SuperObjPerso);
    }
    else if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM745)
    {
        FUN_0049C8C0(p_SuperObjPerso);
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}

/* 0x004F42A0 */
tdstNodeInterpret *FUN_004F42A0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *h_UltraAbleObject;
    tdxHandleToState hState;
    unsigned long i;
    struct DNM_stDynamics *p_stDynamics;
    void *hIdCard;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    if (eProcedureId == eProc_RM746)
    {
        hState = LST2_M_StaticGetFirstElement(&h_UltraAbleObject->hLinkedObject.p_stCharacter->h_3dData->h_Family->hForStateArray);
        for (i = stParam.uParam.ulValue; i > 0; i--)
            hState = LST2_M_StaticGetNextElement(hState);
        if (PLA_fn_bSetNewState(h_UltraAbleObject, hState, 0, 0, 0, 0, 0))
        {
            if (h_UltraAbleObject->hLinkedObject.p_stCharacter->h_Dynam != NULL)
            {
                p_stDynamics = fn_p_stDynamGetDynamics(h_UltraAbleObject->hLinkedObject.p_stCharacter->h_Dynam);
                if (p_stDynamics != NULL)
                {
                    hIdCard = fn_hGetStateMechanicsIdCard(hState);
                    if (DNM_M_pDynamicsGetCurrentIdCard(p_stDynamics) != hIdCard)
                        DNM_fn_vChangeIdCard(p_stDynamics, hIdCard);
                }
            }
        }
        else
            fn_vSetProcedureActionReturn(2);
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);

    return p_stTree;
}

/* 0x004F4380 */
tdstNodeInterpret *FUN_004F4380(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    long l1, l2, l3, l4;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    l1 = stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    l2 = stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    l3 = stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    l4 = stParam.uParam.lValue;
    if (eProcedureId == eProc_RM747)
    {
        FUN_0049EE80((char *)l1, l2, (char *)l3, (char *)l4);
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}

/* 0x004F4420 */
tdstNodeInterpret *FUN_004F4420(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM748)
    {
        FUN_0049B700();
        FUN_0049EEC0();
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}

/* 0x004F4450 */
tdstNodeInterpret *FUN_004F4450(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *hOwner;
    unsigned char ucVarId;
    void *p_vVariable;
    long l1, lText;
    struct AI_tdstMind_ *p_stMind;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    l1 = stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lText = stParam.uParam.lValue;
    M_GS_vGetVariableOwner(hOwner)
    p_stMind = hOwner->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    ucVarId = p_stTree->uParam.ucValue;
    p_stTree++;
    p_vVariable = M_GetDsgVarAddr(p_stMind, ucVarId);
    if (eProcedureId == eProc_RM749)
    {
        FUN_0049EFB0(l1, FON_fn_szGetTextPointerForHandle(lText), p_vVariable);
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}

/* 0x004F4520 */
tdstNodeInterpret *FUN_004F4520(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    if (eProcedureId == eProc_RM752)
    {
        *FON_fn_szGetTextPointerForHandle(stParam.uParam.lValue) = 0;
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}

/* 0x004F4580 */
tdstNodeInterpret *FUN_004F4580(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    if (eProcedureId == eProc_RM750)
    {
        FUN_00402EA0(stParam.uParam.lValue);
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}

/* 0x004F45E0 */
tdstNodeInterpret *FUN_004F45E0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM751)
    {
        FUN_00402EA0();
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}

/* 0x004F4610 */
tdstNodeInterpret *FUN_004F4610(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    unsigned char ucVarId;
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *h_UltraAbleObject;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &h_UltraAbleObject);
    if (eProcedureId == eProc_RM754)
    {
    }
    else if (eProcedureId == eProc_RM755)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    }
    else if (eProcedureId == eProc_RM756)
    {

        {
            HIE_tdstSuperObject *hOwner;
            M_GS_vGetVariableOwner(hOwner)
        }
        ucVarId = p_stTree->uParam.ucValue;
        p_stTree++;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        FUN_0049B840(p_SuperObjPerso, ucVarId, stParam.uParam.lValue);
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}

/* 0x004F46E0 */
tdstNodeInterpret *FUN_004F46E0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    tdstGetSetParam stParam;
    long lText;

    if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM757)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        FUN_0049B380(stParam.uParam.lValue);
    }
    else if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM758)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lText = stParam.uParam.lValue;
        if (FUN_0049B660() == 3)
            FUN_0049B3A0(FON_fn_szGetTextPointerForHandle(lText));
    }
    else if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM759)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        FUN_0049B450(FON_fn_szGetTextPointerForHandle(stParam.uParam.lValue));
    }
    else if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM760)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lText = stParam.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        FUN_0049B5B0(FON_fn_szGetTextPointerForHandle(lText), FON_fn_szGetTextPointerForHandle(stParam.uParam.lValue));
    }
    else if (M_eProcedureIdInterpret(p_stTree - 1) == eProc_RM761)
    {
        FUN_0049B700();
    }
    else
        fn_vOnAIErm_M_UpdateLastError(40, 0);
    return p_stTree;
}
