#include "cpa_std.h"
#define D_AlwAct_StructureDefine
#include "GAM.h"
#include "SPO.h"
#include "GAM/AlwAct.h"

/* 0x0043F270 */
ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterList(HIE_tdxHandleToSuperObject hCharacter)
{
    return (fn_bStandardGameIsAlwaysActive(M_GetMSHandle(hCharacter,StandardGame)));
}

/* 0x0043F290 */
ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(HIE_tdxHandleToSuperObject hCharacter)
{
    tdstAlwaysActiveCharacter *hCharNode;
    ACP_tdxBool bReturn;

    bReturn = FALSE;
    if (fn_bStandardGameIsAlwaysActive(M_GetMSHandle(hCharacter,StandardGame)))
    {
        for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        {
            if (hCharNode->hAlwActSuperObject == hCharacter && hCharNode->bDynamicAlwaysActive == 1)
                bReturn = TRUE;
        }
    }
    return bReturn;
}

/* 0x0043F2D0 */
tdxHandleToAlwaysActiveCharacterNode fn_hGetFirstAlwaysActiveCharNode(void)
{
    return g_stEngineStructure.hAlwaysActiveCharactersList.hFirstElementDyn;
}

/* 0x0043F2E0 */
tdxHandleToAlwaysActiveCharacterNode fn_hGetNextAlwaysActiveCharNode(tdxHandleToAlwaysActiveCharacterNode hCharNode, unsigned char bTestDynamicAlwaysActive)
{
    tdstAlwaysActiveCharacter* hNextCharNode;

    hNextCharNode = hCharNode->hNextBrotherDyn;
    if (bTestDynamicAlwaysActive)
        while (hNextCharNode && !hNextCharNode->bDynamicAlwaysActive)
            hNextCharNode = hNextCharNode->hNextBrotherDyn;
    return hNextCharNode;
}

/* 0x0043F300 */
#include "GAM/Macros.h"
#include "GAM/ErrGame.h"
#include "ERM/CpaError.h"
void fn_vChangeDynamicAlwaysActiveState(HIE_tdxHandleToSuperObject hCharacter, unsigned char bNewState)
{
    tdstAlwaysActiveCharacter *hCharNode;
    unsigned char bFound;

    bFound = 0;
    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
    {
        if (hCharNode->hAlwActSuperObject == hCharacter)
        {
            bFound = 1;
            hCharNode->bDynamicAlwaysActive = bNewState;
        }
    }
    if (!bFound)
        M_GameInformationError(E_uwGameScriptCallBackDescriptionUnknownAction);
}

/* 0x0043F360 */
void fn_vReInitAllDynamicAlwaysActiveState(void)
{
    tdstAlwaysActiveCharacter* hCharNode;

    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        hCharNode->bDynamicAlwaysActive = 1;
}

/* Rayman Arena 0x00441F00: marks the characters of the list. Rayman M tests the mark and never sets it. */
void FUN_00441F00(void)
{
    tdstAlwaysActiveCharacter* hCharNode;

    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        fn_vStandardGameSetAlwaysActive(M_GetMSHandle(hCharNode->hAlwActSuperObject,StandardGame), TRUE);
}

HIE_tdxHandleToSuperObject fn_hGetCharacterInAlwaysActiveCharacterNode(tdxHandleToAlwaysActiveCharacterNode hCharNode)
{
    tdstAlwaysActiveCharacter *p_stCharNode;

    p_stCharNode = (tdstAlwaysActiveCharacter *)hCharNode;
    return p_stCharNode->hAlwActSuperObject;
}
