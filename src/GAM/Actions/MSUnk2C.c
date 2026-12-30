#include "cpa_std.h"
#include "GAM.h"
#include "HMU.h"
#include "SAI/SAI_Enum.h"
#include "SAI/SAI_Pub.h"
#include "GAM/InitEnum.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/Actions/MSUnk2C.h"
#include "ERM/Specif/cpaer.h"
#include "NET/netsession.h"


#define C_MSUnk2C_SAIInitFlags ((unsigned short)0x0032)



#define C_MSUnk2C_SAIInitFlags ((unsigned short)0x0032)


/* 0x00443990 */

/* 0x004439E0 */

/* 0x004439A0 */
MS_tdxHandleToMSUnk2C FUN_004439e0(void);

/* 0x004439F0 */

/* 0x00443B00 */

/* 0x00443B30 */

/* 0x00443B70 */

/* 0x00443BD0 */

/* 0x00443C30 */

/* 0x00443990 */
unsigned long FUN_00443990(void)
{
    return sizeof(tdstMSUnk2C);
}

/* 0x004439E0 */
MS_tdxHandleToMSUnk2C FUN_004439e0(void)
{
    return (MS_tdxHandleToMSUnk2C)HMU_fn_p_vMalloc(sizeof(tdstMSUnk2C), 0);
}

/* 0x004439A0 */
MS_tdxHandleToMSUnk2C FUN_004439e0(void);
void FUN_004439a0(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        FUN_00402EA0(2);
    if (p_stObject->h_Unknown_2C != NULL)
        FUN_00402EA0(4);
    p_stObject->h_Unknown_2C = FUN_004439e0();
    FUN_00443b70(p_stObject->h_Unknown_2C);
}

/* 0x004439F0 */
void FUN_004439f0(struct tdstEngineObject_ *p_stObject)
{
    if (p_stObject == NULL)
        FUN_00402EA0(2);
    if (p_stObject->h_Unknown_2C == NULL)
        FUN_00402EA0(3);
    FUN_00443bd0(p_stObject->h_Unknown_2C);
    HMU_fn_vFree((void **)&p_stObject->h_Unknown_2C, 0);
}

/* 0x00443A30 */
void FUN_00443a30(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject == NULL)
        FUN_00402EA0(2);
    if (p_stObject->h_Unknown_2C == NULL)
        FUN_00402EA0(3);
    switch ((long)eObjectInit)
    {
    case 1:
        FUN_00443b70(p_stObject->h_Unknown_2C);
        FUN_00402EA0((long)p_stObject->h_Unknown_2C);
        if (p_stObject->h_StandardGame != NULL && p_stObject->h_StandardGame->h_SuperObject != NULL)
            NET_fn_vInitPerso(p_stObject->h_StandardGame->h_SuperObject, 0);
        break;
    case 2:
        if (p_stObject->h_Unknown_2C->hUnknown14 != NULL)
            FUN_00402EA0(6);
        break;
    case 5:
        NET_fn_vInitPerso(p_stObject->h_StandardGame->h_SuperObject, 1);
        break;
    }
    FUN_00443c30(p_stObject->h_Unknown_2C);
}

/* 0x00443B00 */
void FUN_00443b00(struct tdstEngineObject_ *p_stObjectDest, struct tdstEngineObject_ *p_stObjectSrc)
{
    *p_stObjectDest->h_Unknown_2C = *p_stObjectSrc->h_Unknown_2C;
    p_stObjectDest->h_Unknown_2C->hUnknown14 = NULL;
}

/* 0x00443B30 */
long FUN_00443b30(struct tdstEngineObject_ *p_stObject, unsigned long ulRank)
{
    if (p_stObject->h_Unknown_2C->hUnknown14 != NULL)
    {
        NET_fn_vDeleteAlways(p_stObject->h_Unknown_2C->hUnknown14, ulRank);
        p_stObject->h_Unknown_2C->hUnknown14 = NULL;
        return 1;
    }
    return 0;
}

/* 0x00443B70 */
void FUN_00443b70(MS_tdxHandleToMSUnk2C hMSUnk2C)
{
    SAI_fn_bInsertLongInTable(&hMSUnk2C->lUnknown00, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertLongInTable(&hMSUnk2C->cUnknown04, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSUnk2C->cUnknown05, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSUnk2C->cUnknown06, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSUnk2C->cUnknown07, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertCharInTable(&hMSUnk2C->cUnknown08, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertFloatInTable(&hMSUnk2C->xUnknown0C, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bInsertFloatInTable(&hMSUnk2C->xUnknown10, C_MSUnk2C_SAIInitFlags);
}

/* 0x00443BD0 */
void FUN_00443bd0(MS_tdxHandleToMSUnk2C hMSUnk2C)
{
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->lUnknown00, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown04, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown05, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown06, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown07, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->cUnknown08, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->xUnknown0C, C_MSUnk2C_SAIInitFlags);
    SAI_fn_bRemoveValueFromTable(&hMSUnk2C->xUnknown10, C_MSUnk2C_SAIInitFlags);
}

/* 0x00443C30 */
void FUN_00443c30(MS_tdxHandleToMSUnk2C hMSUnk2C)
{
    int i;

    hMSUnk2C->lUnknown1C = 0;
    for (i = 0; i < 3; i++)
    {
        hMSUnk2C->a_stUnknown20[i].lUnknown00 = -1;
        hMSUnk2C->a_stUnknown20[i].lUnknown04 = -1;
    }
    hMSUnk2C->lUnknownD4 = 0;
}

/* 0x00443AD0 */
void FUN_00443ad0(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit)
{
    if (p_stObject == NULL)
        FUN_00402EA0(2);
    if (p_stObject->h_Unknown_2C == NULL)
        FUN_00402EA0(3);
}

