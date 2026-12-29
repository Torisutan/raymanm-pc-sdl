/* GAM/Specif/LoadAnim.c -- storage banks of the animations from the image of an area */
#include "cpa_std.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/Edition.h"
#include "GAM/Specif/LoadAnim.h"

extern tdstStackInfos g_tdstStackInfos[100][13];
extern void *g_ax_pA3dGENERAL[100];
extern void *g_ax_pVectors[100];
extern void *g_ax_pQuaternions[100];
extern void *g_ax_pHierarchies[100];
extern void *g_ax_pNTTO[100];
extern void *g_ax_pOnlyFrames[100];
extern void *g_ax_pChannels[100];
extern void *g_ax_pFramesNumOfNTTO[100];
extern void *g_ax_pFramesKFIndex[100];
extern void *g_ax_pKeyFrames[100];
extern void *g_ax_pEvents[100];
extern void *g_ax_pMorphData[100];
extern void *g_ax_pDeformations[100];

static MNC_tdfnLoad fn_vLoadA3dGENERAL;
static MNC_tdfnLoad fn_vLoadNTTO;
static MNC_tdfnLoad fn_vLoadOnlyFrame;
static MNC_tdfnLoad fn_vLoadChannel;
static MNC_tdfnLoad fn_vLoadKeyFrame;
static MNC_tdfnLoad fn_vLoadFileKeyFrame;
static MNC_tdfnLoad fn_vLoadMorphData;
static MNC_tdfnLoad fn_vLoadDeformationLink;
static MNC_tdfnLoad fn_vLoadStackInfos;

static const MNC_tdstLoader gs_stLoadA3dGENERAL = { "tdstA3dGENERAL", fn_vLoadA3dGENERAL, 0x3C, sizeof(struct tdstA3dGENERAL_) };
static const MNC_tdstLoader gs_stLoadNTTO = { "tdstNTTO", fn_vLoadNTTO, 0x6, sizeof(struct tdstNTTO_) };
static const MNC_tdstLoader gs_stLoadOnlyFrame = { "tdstOnlyFrame", fn_vLoadOnlyFrame, 0xE, sizeof(struct tdstOnlyFrame_) };
static const MNC_tdstLoader gs_stLoadChannel = { "tdstChannel", fn_vLoadChannel, 0x10, sizeof(struct tdstChannel_) };
static const MNC_tdstLoader gs_stLoadKeyFrame = { "tdstKeyFrame", fn_vLoadKeyFrame, 0x24, sizeof(struct tdstKeyFrame_) };
static const MNC_tdstLoader gs_stLoadFileKeyFrame = { "tdstFileKeyFrame", fn_vLoadFileKeyFrame, 0xE, sizeof(struct tdstKeyFrame_) };
static const MNC_tdstLoader gs_stLoadMorphData = { "stMorphData", fn_vLoadMorphData, 0x26, sizeof(struct stMorphData) };
static const MNC_tdstLoader gs_stLoadDeformationLink = { "tdstPLA_DeformationLink", fn_vLoadDeformationLink, 0x8, sizeof(struct tdstPLA_DeformationLink_) };
static const MNC_tdstLoader gs_stLoadStackInfos = { "tdstStackInfos", fn_vLoadStackInfos, 0x14, sizeof(struct tdstStackInfos_) };

/* tdstA3dGENERAL, 0x3C bytes */
static void fn_vLoadA3dGENERAL(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstA3dGENERAL_ *p_stA3dGENERAL = (struct tdstA3dGENERAL_ *)_p_vObject;

    p_stA3dGENERAL->uwAnimationSpeed = MNC_fn_uwRead(_xAddress + 0x00);
    p_stA3dGENERAL->uwNumberOfVectors = MNC_fn_uwRead(_xAddress + 0x02);
    p_stA3dGENERAL->uwNumberOfQuaternions = MNC_fn_uwRead(_xAddress + 0x04);
    p_stA3dGENERAL->uwNumberOfHierarchies = MNC_fn_uwRead(_xAddress + 0x06);
    p_stA3dGENERAL->uwNumberOfNTTO = MNC_fn_uwRead(_xAddress + 0x08);
    p_stA3dGENERAL->uwNumberOfSavedFrames = MNC_fn_uwRead(_xAddress + 0x0A);
    p_stA3dGENERAL->uwNumberOfDeformations = MNC_fn_uwRead(_xAddress + 0x0C);
    p_stA3dGENERAL->uwNumberOfChannels = MNC_fn_uwRead(_xAddress + 0x0E);
    p_stA3dGENERAL->uwNumberOfFrames = MNC_fn_uwRead(_xAddress + 0x10);
    p_stA3dGENERAL->ulNumberOfKeyFrames = MNC_fn_ulRead(_xAddress + 0x14);
    p_stA3dGENERAL->uwNumberOfEvents = MNC_fn_uwRead(_xAddress + 0x18);
    p_stA3dGENERAL->uwNumOfFirstPosition = MNC_fn_uwRead(_xAddress + 0x1A);
    p_stA3dGENERAL->uwStartFrame = MNC_fn_uwRead(_xAddress + 0x1C);
    p_stA3dGENERAL->uwEndFrame = MNC_fn_uwRead(_xAddress + 0x1E);
    p_stA3dGENERAL->uwFakeAnimSpeed = MNC_fn_uwRead(_xAddress + 0x20);
    p_stA3dGENERAL->uwFlags = MNC_fn_uwRead(_xAddress + 0x22);
    p_stA3dGENERAL->uwNumOfAnimationTranslationOffset = MNC_fn_uwRead(_xAddress + 0x24);
    p_stA3dGENERAL->uwNumOfAnimationRotationOffset = MNC_fn_uwRead(_xAddress + 0x26);
    p_stA3dGENERAL->uwNumberOfMorphData = MNC_fn_uwRead(_xAddress + 0x28);
    p_stA3dGENERAL->uwNumOfFirstVector = MNC_fn_uwRead(_xAddress + 0x2A);
    p_stA3dGENERAL->uwNumOfFirstQuaternion = MNC_fn_uwRead(_xAddress + 0x2C);
    p_stA3dGENERAL->uwNumOfFirstHierarchy = MNC_fn_uwRead(_xAddress + 0x2E);
    p_stA3dGENERAL->uwNumOfFirstNTTO = MNC_fn_uwRead(_xAddress + 0x30);
    p_stA3dGENERAL->uwNumOfFirstDeformation = MNC_fn_uwRead(_xAddress + 0x32);
    p_stA3dGENERAL->uwNumOfFirstOnlyFrame = MNC_fn_uwRead(_xAddress + 0x34);
    p_stA3dGENERAL->uwNumOfFirstChannel = MNC_fn_uwRead(_xAddress + 0x36);
    p_stA3dGENERAL->uwNumOfFirstEvent = MNC_fn_uwRead(_xAddress + 0x38);
    p_stA3dGENERAL->uwNumOfFirstMorphData = MNC_fn_uwRead(_xAddress + 0x3A);
}

/* tdstNTTO, 0x6 bytes */
static void fn_vLoadNTTO(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstNTTO_ *p_stNTTO = (struct tdstNTTO_ *)_p_vObject;

    p_stNTTO->uwTypeOfObject = MNC_fn_uwRead(_xAddress + 0x00);
    p_stNTTO->ucNumberInTable = MNC_fn_uwRead(_xAddress + 0x02);
    p_stNTTO->ucTransparency = MNC_fn_ucRead(_xAddress + 0x04);
}

/* tdstOnlyFrame, 0xE bytes */
static void fn_vLoadOnlyFrame(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstOnlyFrame_ *p_stOnlyFrame = (struct tdstOnlyFrame_ *)_p_vObject;

    p_stOnlyFrame->uwNumOfAngularSpeedQuat = MNC_fn_uwRead(_xAddress + 0x00);
    p_stOnlyFrame->uwNumOfSpeedVector = MNC_fn_uwRead(_xAddress + 0x02);
    p_stOnlyFrame->uwHierarchyNbCouples = MNC_fn_uwRead(_xAddress + 0x04);
    p_stOnlyFrame->uwNumOfFirstHierarchyCouple = MNC_fn_uwRead(_xAddress + 0x06);
    p_stOnlyFrame->uwDeformationNb = MNC_fn_uwRead(_xAddress + 0x08);
    p_stOnlyFrame->uwNumOfFirstDeformation = MNC_fn_uwRead(_xAddress + 0x0A);
    p_stOnlyFrame->uwNumOfSavedFrame = MNC_fn_uwRead(_xAddress + 0x0C);
}

/* tdstChannel, 0x10 bytes */
static void fn_vLoadChannel(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstChannel_ *p_stChannel = (struct tdstChannel_ *)_p_vObject;

    p_stChannel->uwNumberOfKeys = MNC_fn_uwRead(_xAddress + 0x00);
    p_stChannel->uwChannelNumber = MNC_fn_uwRead(_xAddress + 0x02);
    p_stChannel->uwNumOfLocalPivotPos = MNC_fn_uwRead(_xAddress + 0x04);
    p_stChannel->uwNumOfFirstFrame = MNC_fn_uwRead(_xAddress + 0x06);
    p_stChannel->ulNumOfFirstFrameKF = MNC_fn_ulRead(_xAddress + 0x08);
    p_stChannel->uwNumOfFirstKeyFrame = MNC_fn_uwRead(_xAddress + 0x0C);
    p_stChannel->uwAlign = MNC_fn_uwRead(_xAddress + 0x0E);
}

/* tdstKeyFrame, 0x24 bytes */
static void fn_vLoadKeyFrame(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstKeyFrame_ *p_stKeyFrame = (struct tdstKeyFrame_ *)_p_vObject;

    MNC_fn_vReadFloats(&p_stKeyFrame->a3_xWorldPivotPosition, _xAddress + 0x00, 3);
    p_stKeyFrame->xDistMaster = MNC_fn_xRead(_xAddress + 0x0C);
    p_stKeyFrame->uwFrameNumber = MNC_fn_uwRead(_xAddress + 0x10);
    p_stKeyFrame->uwMask = MNC_fn_uwRead(_xAddress + 0x12);
    p_stKeyFrame->uwNumOfQuatOri = MNC_fn_uwRead(_xAddress + 0x14);
    p_stKeyFrame->uwNumOfQuatSca = MNC_fn_uwRead(_xAddress + 0x16);
    p_stKeyFrame->uwNumOfScaleValues = MNC_fn_uwRead(_xAddress + 0x18);
    p_stKeyFrame->uwNumOfPosition = MNC_fn_uwRead(_xAddress + 0x1A);
    p_stKeyFrame->uwAngQuatOri = MNC_fn_uwRead(_xAddress + 0x1C);
    p_stKeyFrame->uwAngQuatSca = MNC_fn_uwRead(_xAddress + 0x1E);
    p_stKeyFrame->uwAngObjCentre = MNC_fn_uwRead(_xAddress + 0x20);
    p_stKeyFrame->swInterpolationParameter = (short)MNC_fn_uwRead(_xAddress + 0x22);
}

/* tdstFileKeyFrame, 0xE bytes: the key frame of Rayman Arena, without what can be calculated from it. Its position is the vector itself, in
   Rayman M a direction of length 1 and xDistMaster */
static void fn_vLoadFileKeyFrame(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstKeyFrame_ *p_stKeyFrame = (struct tdstKeyFrame_ *)_p_vObject;

    p_stKeyFrame->uwFrameNumber = MNC_fn_uwRead(_xAddress + 0x00);
    p_stKeyFrame->uwMask = MNC_fn_uwRead(_xAddress + 0x02);
    p_stKeyFrame->uwNumOfQuatOri = MNC_fn_uwRead(_xAddress + 0x04);
    p_stKeyFrame->uwNumOfQuatSca = MNC_fn_uwRead(_xAddress + 0x06);
    p_stKeyFrame->uwNumOfScaleValues = MNC_fn_uwRead(_xAddress + 0x08);
    p_stKeyFrame->uwNumOfPosition = MNC_fn_uwRead(_xAddress + 0x0A);
    p_stKeyFrame->swInterpolationParameter = (short)MNC_fn_uwRead(_xAddress + 0x0C);
}

/* stMorphData, 0x26 bytes */
static void fn_vLoadMorphData(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct stMorphData *p_stMorphData = (struct stMorphData *)_p_vObject;
    long i;

    p_stMorphData->uwChannelNumber = MNC_fn_uwRead(_xAddress + 0x00);
    p_stMorphData->uwFrameNumber = MNC_fn_uwRead(_xAddress + 0x02);
    p_stMorphData->ucNbTarget = MNC_fn_ucRead(_xAddress + 0x04);
    MNC_fn_vReadBytes(p_stMorphData->ucAlign, _xAddress + 0x05, 3);
    for (i = 0; i < 10; i++)
        p_stMorphData->a_xIndexTargetMT[i] = (short)MNC_fn_uwRead(_xAddress + i * 0x02 + 0x08);
    MNC_fn_vReadBytes(p_stMorphData->a_ucMorphingAmountMT, _xAddress + 0x1C, 10);
}

/* tdstPLA_DeformationLink, 0x8 bytes */
static void fn_vLoadDeformationLink(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstPLA_DeformationLink_ *p_stDeformationLink = (struct tdstPLA_DeformationLink_ *)_p_vObject;

    p_stDeformationLink->wChannel1 = MNC_fn_uwRead(_xAddress + 0x00);
    p_stDeformationLink->wBorder1 = MNC_fn_uwRead(_xAddress + 0x02);
    p_stDeformationLink->wChannel2 = MNC_fn_uwRead(_xAddress + 0x04);
    p_stDeformationLink->wBorder2 = MNC_fn_uwRead(_xAddress + 0x06);
}

/* tdstStackInfos, 0x14 bytes */
static void fn_vLoadStackInfos(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstStackInfos_ *p_stStackInfos = (struct tdstStackInfos_ *)_p_vObject;

    p_stStackInfos->ulPosAlloc = MNC_fn_ulRead(_xAddress + 0x00);
    p_stStackInfos->ulStackPos = MNC_fn_ulRead(_xAddress + 0x04);
    p_stStackInfos->ulMaxPos = MNC_fn_ulRead(_xAddress + 0x08);
    p_stStackInfos->ulResetPos = MNC_fn_ulRead(_xAddress + 0x0C);
    p_stStackInfos->ulFamilyPos = MNC_fn_ulRead(_xAddress + 0x10);
}

/* the lists of a bank, in the order of g_tdstStackInfos */
static const struct
{
    const MNC_tdstLoader *p_stLoader;
    long lNumber;
    void **p_p_vBank;
} gs_a_stBank[13] =
{
    { &gs_stLoadA3dGENERAL, 1, g_ax_pA3dGENERAL },
    { &MNC_g_stLoadFloats, 3, g_ax_pVectors },
    { &MNC_g_stLoadWords, 4, g_ax_pQuaternions },
    { &MNC_g_stLoadWords, 2, g_ax_pHierarchies },
    { &gs_stLoadNTTO, 1, g_ax_pNTTO },
    { &gs_stLoadOnlyFrame, 1, g_ax_pOnlyFrames },
    { &gs_stLoadChannel, 1, g_ax_pChannels },
    { &MNC_g_stLoadWords, 1, g_ax_pFramesNumOfNTTO },
    { &MNC_g_stLoadFloats, 1, g_ax_pFramesKFIndex },
    { &gs_stLoadKeyFrame, 1, g_ax_pKeyFrames },
    { &MNC_g_stLoadBytes, 0, g_ax_pEvents },    /* nothing reads these */
    { &gs_stLoadMorphData, 1, g_ax_pMorphData },
    { &gs_stLoadDeformationLink, 1, g_ax_pDeformations },
};

void GAM_fn_vLoadAnimationsBanks(MNC_tdxAddress _xAddress, int _iStartBank, int _iNumberOfBanks)
{
    MNC_tdxAddress xBank = _xAddress + _iNumberOfBanks * 13 * 0x14;
    MNC_tdxAddress xInfos;
    const MNC_tdstLoader *p_stLoader;
    int i, j;

    for (i = 0; i < _iNumberOfBanks; i++)
    {
        for (j = 0; j < 13; j++)
        {
            xInfos = _xAddress + (i * 13 + j) * 0x14;
            MNC_fn_vLoadInside(&g_tdstStackInfos[_iStartBank + i][j], xInfos, &gs_stLoadStackInfos, 1);
            /* ulMaxPos: the bank has this list; ulStackPos: the elements it holds */
            if (MNC_fn_ulRead(xInfos + 0x08) > 0)
            {
                p_stLoader = gs_a_stBank[j].p_stLoader;
                if (p_stLoader == &gs_stLoadKeyFrame && GAM_g_eEdition == GAM_eRaymanArena)
                    p_stLoader = &gs_stLoadFileKeyFrame;
                MNC_fn_vLoad(&gs_a_stBank[j].p_p_vBank[_iStartBank + i], xBank, p_stLoader, MNC_fn_ulRead(xInfos + 0x04) * gs_a_stBank[j].lNumber);
                xBank += 4;
            }
        }
    }
}
