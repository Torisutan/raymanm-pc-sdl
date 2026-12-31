#include "GAM/PlayAnim/Interpol/a3x_mem.h"

#include "GAM/PlayAnim/a3x_intn.h"
#include "GAM/PlayAnim/Interpol/a3x_int.h"

unsigned int ulFreePlaceInMergeStack = 0;               /* a bit for every place in use */
tdstA3dGENERAL_ForTransitions a32_stA3dGENERALTransitionArray[32];
tdstStackInfos g_tdstStackInfos[100][13];
void *g_ax_pA3dGENERAL[100];
void *g_ax_pVectors[100];
void *g_ax_pQuaternions[100];
void *g_ax_pHierarchies[100];
void *g_ax_pNTTO[100];
void *g_ax_pOnlyFrames[100];
void *g_ax_pChannels[100];
void *g_ax_pFramesNumOfNTTO[100];
void *g_ax_pFramesKFIndex[100];
void *g_ax_pKeyFrames[100];
void *g_ax_pEvents[100];
void *g_ax_pMorphData[100];
void *g_ax_pDeformations[100];
int g_i_CurrentStorageBank = 0;
tdstA3dGENERAL *gp_stA3dGENERAL;
MTH3D_tdstVector *gp_a3_xVectors;
tdxSShortQuater4 *gp_a4_xQuaternions;
tdstCouple *gp_stHierarchies;
tdstNTTO *gp_stNTTO;
tdstOnlyFrame *gp_stOnlyFrames;
tdstChannel *gp_stChannels;
unsigned short *gp_FramesNumOfNTTO;
int *gp_FramesKFIndex;
tdstKeyFrame *gp_stKeyFrames;
tdstEvent *gp_stEvents;
tdstMorphData *gp_stMorphData;
tdstPLA_DeformationLink *gp_stDeformations;

/* 0x00437E60 */
void fn_vInitStorageBanks(void)
{
    int i, j;

    for (i = 0; i < 100; i++)
    {
        for (j = 0; j < 13; j++)
        {
            g_tdstStackInfos[i][j].ulPosAlloc = 0;
            g_tdstStackInfos[i][j].ulStackPos = 0;
            g_tdstStackInfos[i][j].ulMaxPos = 0;
            g_tdstStackInfos[i][j].ulResetPos = 0;
            g_tdstStackInfos[i][j].ulFamilyPos = 0;
        }
    }
}

/* 0x00437E90 */
void fn_vChangeStorageBank(unsigned char ucBank)
{
    g_i_CurrentStorageBank = ucBank;
    gp_stA3dGENERAL = (tdstA3dGENERAL *)g_ax_pA3dGENERAL[g_i_CurrentStorageBank];
    gp_a3_xVectors = (MTH3D_tdstVector *)g_ax_pVectors[g_i_CurrentStorageBank];
    gp_a4_xQuaternions = (tdxSShortQuater4 *)g_ax_pQuaternions[g_i_CurrentStorageBank];
    gp_stHierarchies = (tdstCouple *)g_ax_pHierarchies[g_i_CurrentStorageBank];
    gp_stNTTO = (tdstNTTO *)g_ax_pNTTO[g_i_CurrentStorageBank];
    gp_stOnlyFrames = (tdstOnlyFrame *)g_ax_pOnlyFrames[g_i_CurrentStorageBank];
    gp_stChannels = (tdstChannel *)g_ax_pChannels[g_i_CurrentStorageBank];
    gp_FramesNumOfNTTO = (unsigned short *)g_ax_pFramesNumOfNTTO[g_i_CurrentStorageBank];
    gp_FramesKFIndex = (int *)g_ax_pFramesKFIndex[g_i_CurrentStorageBank];
    gp_stKeyFrames = (tdstKeyFrame *)g_ax_pKeyFrames[g_i_CurrentStorageBank];
    gp_stEvents = (tdstEvent *)g_ax_pEvents[g_i_CurrentStorageBank];
    gp_stMorphData = (tdstMorphData *)g_ax_pMorphData[g_i_CurrentStorageBank];
    gp_stDeformations = (tdstPLA_DeformationLink *)g_ax_pDeformations[g_i_CurrentStorageBank];
}

/* 0x00437F50 */
void fn_v_InitInterpol(void)
{
    fn_v_InitSinTab();
}

/* 0x00437F60 */
void fn_vSetMaxOfStorageBank(int lBank, unsigned short uwType, unsigned int ulNumber)
{
    if (g_tdstStackInfos[lBank][uwType].ulMaxPos == 0)
        g_tdstStackInfos[lBank][uwType].ulMaxPos = ulNumber;
}

/* 0x00437F90 */
void fn_vLockStorageBanks(void)
{
    unsigned int i;
    unsigned short j;

    for (i = 1; i < 100; i++)
        for (j = 0; j < 13; j++)
            fn_vSetMaxOfStorageBank(i, j, 0);
    fn_vChangeStorageBank(0);
    ulFreePlaceInMergeStack = 0;    /* the level ends, its animations go with its memory */
}

/* 0x00437FC0 */
tdstA3dGENERAL_ForTransitions *fn_p_stFindFreeMergeA3dGeneral(unsigned short *p_uwIndex)
{
    unsigned int ulTest;
    int i;

    /* the original of Rayman M looks at the first place only */
    ulTest = 1;
    i = 0;
    while ((ulTest & ulFreePlaceInMergeStack) && (i < 32))
    {
        i++;
        ulTest <<= 1;
    }
    if (i < 32)
    {
        ulFreePlaceInMergeStack |= ulTest;
        *p_uwIndex = (unsigned short)i;
        return &a32_stA3dGENERALTransitionArray[i];
    }
    return NULL;
}

/* 0x00438000 */
void fn_vReleaseMergeA3dGeneral(unsigned short _uwIndex)
{
    ulFreePlaceInMergeStack &= ~(1u << _uwIndex);   /* the original frees all places */
}

/* 0x00438010 */
tdstA3dGENERAL_ForTransitions *fn_p_GetA3dGENERALForTransitions(unsigned short uwIndex)
{
    return &a32_stA3dGENERALTransitionArray[uwIndex];
}
