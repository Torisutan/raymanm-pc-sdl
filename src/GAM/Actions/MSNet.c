#include "SAI/SAI_Enum.h"
#include "SAI/SAI_Pub.h"
#include "GAM/Actions/MSNet.h"
#include "NET/netsession.h"

#define C_MSNet_SAIInitFlags ((unsigned short)0x0032)

#define C_MSNet_SAIInitFlags ((unsigned short)0x0032)

/* 0x00443990 */
unsigned long fn_ulNetSizeOf(void)
{
    return sizeof(tdstMSNet);
}

/* 0x004439E0 */
MS_tdxHandleToMSNet fn_h_NetRealAlloc(void)
{
    return (MS_tdxHandleToMSNet)HMU_fn_p_vMalloc(sizeof(tdstMSNet), 0);
}

/* 0x004439A0 */
void fn_vNetAlloc(struct tdstEngineObject_ *p_stObject)
{
    p_stObject->h_Net = fn_h_NetRealAlloc();
    fn_vNetInitValueSAI(p_stObject->h_Net);
}

/* 0x004439F0 */
void fn_vNetFree(struct tdstEngineObject_ *p_stObject)
{
    fn_vNetFreeInitValueSAI(p_stObject->h_Net);
    HMU_fn_vFree((void **)&p_stObject->h_Net, 0);
}

/* 0x00443A30 */
void fn_vNetInit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    switch ((long)eObjectInit)
    {
    case 1:
        fn_vNetInitValueSAI(p_stObject->h_Net);
        if (p_stObject->h_StandardGame != NULL && p_stObject->h_StandardGame->h_SuperObject != NULL)
            NET_fn_vInitPerso(p_stObject->h_StandardGame->h_SuperObject, 0);
        break;
    case 5:
        NET_fn_vInitPerso(p_stObject->h_StandardGame->h_SuperObject, 1);
        break;
    }
    fn_vNetReset(p_stObject->h_Net);
}

/* 0x00443B00 */
void fn_vNetCopyClone(struct tdstEngineObject_ *p_stObjectDest, struct tdstEngineObject_ *p_stObjectSrc)
{
    *p_stObjectDest->h_Net = *p_stObjectSrc->h_Net;
    p_stObjectDest->h_Net->p_vSharedSlot = NULL;
}

/* 0x00443B30 */
long fn_lNetDeleteSlot(struct tdstEngineObject_ *p_stObject, unsigned long ulRank)
{
    if (p_stObject->h_Net->p_vSharedSlot != NULL)
    {
        NET_fn_vDeleteAlways(p_stObject->h_Net->p_vSharedSlot, ulRank);
        p_stObject->h_Net->p_vSharedSlot = NULL;
        return 1;
    }
    return 0;
}

/* 0x00443B70 */
void fn_vNetInitValueSAI(MS_tdxHandleToMSNet hMSNet)
{
    SAI_fn_bInsertLongInTable(&hMSNet->lFlags, C_MSNet_SAIInitFlags);
    SAI_fn_bInsertLongInTable(&hMSNet->cOwner, C_MSNet_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSNet->cSharePosition, C_MSNet_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSNet->cNotUsed06, C_MSNet_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSNet->cShareRotation, C_MSNet_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSNet->cNotUsed08, C_MSNet_SAIInitFlags);
    SAI_fn_bInsertFloatInTable(&hMSNet->xNotUsed0C, C_MSNet_SAIInitFlags);
    SAI_fn_bInsertFloatInTable(&hMSNet->xNotUsed10, C_MSNet_SAIInitFlags);
}

/* 0x00443BD0 */
void fn_vNetFreeInitValueSAI(MS_tdxHandleToMSNet hMSNet)
{
    SAI_fn_bRemoveValueFromTable(&hMSNet->lFlags, C_MSNet_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSNet->cOwner, C_MSNet_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSNet->cSharePosition, C_MSNet_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSNet->cNotUsed06, C_MSNet_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSNet->cShareRotation, C_MSNet_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSNet->cNotUsed08, C_MSNet_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSNet->xNotUsed0C, C_MSNet_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSNet->xNotUsed10, C_MSNet_SAIInitFlags);
}

/* 0x00443C30 */
void fn_vNetReset(MS_tdxHandleToMSNet hMSNet)
{
    int i;

    hMSNet->lNotUsed1C = 0;
    for (i = 0; i < 3; i++)
    {
        hMSNet->a3_stNotUsed20[i].lNotUsed00 = -1;
        hMSNet->a3_stNotUsed20[i].lNotUsed04 = -1;
    }
    hMSNet->lNotUsedD4 = 0;
}

/* 0x00443AD0 */
void fn_vNetDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
}

