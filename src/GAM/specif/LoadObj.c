/* GAM/Specif/LoadObj.c -- actors from the image of an area */
#include "cpa_std.h"
#define D_ZdxStuff_StructureDefine
#define D_MSWay_StructureDefine
#define D_MSLight_StructureDefine
#define D_SectInfo_StructureDefine
#define D_MSSound_StructureDefine
#include "AI/WP_Handl.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/Brain.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/MSUnk2C.h"
#include "GMT/GmtProto.h"
#include "AI/Specif/LoadAI.h"
#include "AI/Specif/LoadWP.h"
#include "COL/Specif/LoadCol.h"
#include "GAM/Specif/LoadFam.h"
#include "GAM/Specif/LoadObj.h"
#include "GAM/Edition.h"
#include "GEO/Specif/LoadGeo.h"
#include "GLI/Specif/LoadGli.h"
#include "HIE/Specif/LoadHie.h"
#include "MEC/Specif/LoadMec.h"
#include "SCT/Specif/LoadSct.h"

static MNC_tdfnLoad fn_vLoadEngineObject;
static MNC_tdfnLoad fn_vLoad3dData;
static MNC_tdfnLoad fn_vLoadStandardGame;
static MNC_tdfnLoad fn_vLoadDynam;
static MNC_tdfnLoad fn_vLoadBrain;
static MNC_tdfnLoad fn_vLoadCineinfo;
static MNC_tdfnLoad fn_vLoadCollSet;
static MNC_tdfnLoad fn_vLoadMSWay;
static MNC_tdfnLoad fn_vLoadMSLight;
static MNC_tdfnLoad fn_vLoadSectInfo;
static MNC_tdfnLoad fn_vLoadMicro;
static MNC_tdfnLoad fn_vLoadMSSound;
static MNC_tdfnLoad fn_vLoadMSUnk2C;
static MNC_tdfnLoad fn_vLoadInternalCineinfo;
static MNC_tdfnLoad fn_vLoadZdxList;
static MNC_tdfnLoad fn_vLoadGeometricZdxList;
static MNC_tdfnLoad fn_vLoadCsaList;
static MNC_tdfnLoad fn_vLoadZoneSetEncapsulation;
static MNC_tdfnLoad fn_vLoadZoneSetList;
static MNC_tdfnLoad fn_vLoadZdxIndexList;

const MNC_tdstLoader GAM_g_stLoadEngineObject = { "tdstEngineObject", fn_vLoadEngineObject, 0x30, sizeof(struct tdstEngineObject_) };
static const MNC_tdstLoader gs_a_stLoad3dData[2] =
{
    { "tdst3dData", fn_vLoad3dData, 0x158, sizeof(struct tdst3dData_) },
    { "tdst3dData", fn_vLoad3dData, 0x15C, sizeof(struct tdst3dData_) }
};
static const MNC_tdstLoader gs_stLoadStandardGame = { "tdstStandardGame", fn_vLoadStandardGame, 0x64, sizeof(struct tdstStandardGame_) };
static const MNC_tdstLoader gs_stLoadDynam = { "tdstDynam", fn_vLoadDynam, 0xC, sizeof(struct tdstDynam_) };
static const MNC_tdstLoader gs_stLoadBrain = { "tdstBrain", fn_vLoadBrain, 0xC, sizeof(struct tdstBrain_) };
static const MNC_tdstLoader gs_stLoadCineinfo = { "tdstCineinfo", fn_vLoadCineinfo, 0x258, sizeof(struct tdstCineinfo_) };
static const MNC_tdstLoader gs_stLoadCollSet = { "tdstCollSet", fn_vLoadCollSet, 0x70, sizeof(struct tdstCollSet_) };
static const MNC_tdstLoader gs_stLoadMSWay = { "tdstMSWay", fn_vLoadMSWay, 0xC, sizeof(struct tdstMSWay_) };
static const MNC_tdstLoader gs_stLoadMSLight = { "tdstMSLight", fn_vLoadMSLight, 0x40, sizeof(struct tdstMSLight_) };
static const MNC_tdstLoader gs_stLoadSectInfo = { "tdstSectInfo", fn_vLoadSectInfo, 0x18, sizeof(struct tdstSectInfo_) };
static const MNC_tdstLoader gs_stLoadMicro = { "tdstMicro", fn_vLoadMicro, 0x8, sizeof(struct tdstMicro_) };
static const MNC_tdstLoader gs_stLoadMSSound = { "tdstMSSound", fn_vLoadMSSound, 0xC, sizeof(struct tdstMSSound_) };
static const MNC_tdstLoader gs_stLoadMSUnk2C = { "tdstMSUnk2C", fn_vLoadMSUnk2C, 0xF0, sizeof(struct tdstMSUnk2C_) };
static const MNC_tdstLoader gs_stLoadInternalCineinfo = { "tdstInternalStructurCineinfo", fn_vLoadInternalCineinfo, 0x7C, sizeof(struct tdstInternalStructurCineinfo_) };
static const MNC_tdstLoader gs_stLoadZdxList = { "tdstZdxList", fn_vLoadZdxList, 0x10, sizeof(struct tdstZdxList_) };
static const MNC_tdstLoader gs_stLoadGeometricZdxList = { "tdstGeometricZdxList", fn_vLoadGeometricZdxList, 0x8, sizeof(struct tdstGeometricZdxList_) };
static const MNC_tdstLoader gs_stLoadCsaList = { "tdstCsaList", fn_vLoadCsaList, 0xC, sizeof(struct tdstCsaList_) };
static const MNC_tdstLoader gs_stLoadZoneSetEncapsulation = { "tdstZoneSetEncapsulation", fn_vLoadZoneSetEncapsulation, 0xC, sizeof(struct tdstZoneSetEncapsulation_) };
static const MNC_tdstLoader gs_stLoadZoneSetList = { "tdstZoneSetList", fn_vLoadZoneSetList, 0xC, sizeof(struct tdstZoneSetList_) };
static const MNC_tdstLoader gs_stLoadZdxIndexList = { "tdstZdxIndexList", fn_vLoadZdxIndexList, 0x8, sizeof(struct tdstZdxIndexList_) };

/* tdstEngineObject, 0x30 bytes */
static void fn_vLoadEngineObject(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstEngineObject_ *p_stEngineObject = (struct tdstEngineObject_ *)_p_vObject;

    MNC_fn_vLoad(&p_stEngineObject->h_3dData, _xAddress + 0x00, &gs_a_stLoad3dData[GAM_g_eEdition], 1);
    MNC_fn_vLoad(&p_stEngineObject->h_StandardGame, _xAddress + 0x04, &gs_stLoadStandardGame, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_Dynam, _xAddress + 0x08, &gs_stLoadDynam, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_Brain, _xAddress + 0x0C, &gs_stLoadBrain, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_Cineinfo, _xAddress + 0x10, &gs_stLoadCineinfo, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_CollSet, _xAddress + 0x14, &gs_stLoadCollSet, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_MSWay, _xAddress + 0x18, &gs_stLoadMSWay, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_MSLight, _xAddress + 0x1C, &gs_stLoadMSLight, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_SectInfo, _xAddress + 0x20, &gs_stLoadSectInfo, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_Micro, _xAddress + 0x24, &gs_stLoadMicro, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_MSSound, _xAddress + 0x28, &gs_stLoadMSSound, 1);
    MNC_fn_vLoad(&p_stEngineObject->h_Unknown_2C, _xAddress + 0x2C, &gs_stLoadMSUnk2C, 1);
}

/* tdst3dData, 0x158 bytes, in Rayman Arena 0x15C */
static void fn_vLoad3dData(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdst3dData_ *p_st3dData = (struct tdst3dData_ *)_p_vObject;

    /* never in the files: d_ucEventActivation, p_stCurrentHieCouples, h_StateInLastFrame, hArrayOfChannels, hFirstActiveChannel,
       stFrame3d.p_stArrayOfElts3d, stFrame3d.p_stAngularSpeedMatrix, stFrame3d.p_stLinearSpeedVector,
       stFrame3d.stHierarchy.d_stCouples, stFrame3d.stDeformation.d_stDeformationLinks, stFrame3d.p_stAnim, hMorphChannelList,
       p_stShadowTexture, hLipsTable, hForSubAnimInUseArray.hFirstElementDyn, hForSubAnimInUseArray.hLastElementDyn,
       h_CurrentCineActor, hSkinMaterial */
    MNC_fn_vLoad(&p_st3dData->h_InitialState, _xAddress + 0x00, &GAM_g_stLoadState, 1);
    MNC_fn_vLoad(&p_st3dData->h_CurrentState, _xAddress + 0x04, &GAM_g_stLoadState, 1);
    MNC_fn_vLoad(&p_st3dData->h_FirstStateOfAction, _xAddress + 0x08, &GAM_g_stLoadState, 1);
    MNC_fn_vLoad(&p_st3dData->h_InitialObjectsTable, _xAddress + 0x0C, &GAM_g_stLoadObjectsTable, 1);
    MNC_fn_vLoad(&p_st3dData->h_CurrentObjectsTable, _xAddress + 0x10, &GAM_g_stLoadObjectsTable, 1);
    MNC_fn_vLoad(&p_st3dData->h_Family, _xAddress + 0x14, &GAM_g_stLoadFamily, 1);
    MNC_fn_vLoadInside(&p_st3dData->stGLIObjectMatrix, _xAddress + 0x18, &MNC_g_stLoadFloats, 21);
    MNC_fn_vLoad(&p_st3dData->p_stGLIObjectAbsoluteMatrix, _xAddress + 0x6C, &MNC_g_stLoadFloats, 21);
    p_st3dData->xCurrentFrame = MNC_fn_xRead(_xAddress + 0x70);
    p_st3dData->ucRepeatAnimation = MNC_fn_ucRead(_xAddress + 0x74);
    p_st3dData->ucNextEvent = MNC_fn_ucRead(_xAddress + 0x75);
    p_st3dData->wCurrentHieNbCouples = MNC_fn_uwRead(_xAddress + 0x80);
    p_st3dData->wSizeOfArrayOfElts3d = MNC_fn_uwRead(_xAddress + 0x82);
    MNC_fn_vLoad(&p_st3dData->h_WantedState, _xAddress + 0x88, &GAM_g_stLoadState, 1);
    if (GAM_g_eEdition == GAM_eRaymanArena)
    {
        /* the forced frame is a float there */
        p_st3dData->uwForcedFrame = (unsigned short)MNC_fn_xRead(_xAddress + 0x8C);
        p_st3dData->ucFlagEndState = MNC_fn_ucRead(_xAddress + 0x90);
        p_st3dData->ucFlagEndOfAnim = MNC_fn_ucRead(_xAddress + 0x91);
        _xAddress += 4;
    }
    else
    {
        p_st3dData->uwForcedFrame = MNC_fn_uwRead(_xAddress + 0x8C);
        p_st3dData->ucFlagEndState = MNC_fn_ucRead(_xAddress + 0x8E);
        p_st3dData->ucFlagEndOfAnim = MNC_fn_ucRead(_xAddress + 0x8F);
    }
    p_st3dData->ulNumberOfChannels = MNC_fn_ulRead(_xAddress + 0x94);
    p_st3dData->stFrame3d.stHierarchy.ulNbOfCouples = MNC_fn_ulRead(_xAddress + 0xA8);
    p_st3dData->stFrame3d.stDeformation.ulNbOfDeformationLinks = MNC_fn_ulRead(_xAddress + 0xB0);
    p_st3dData->stFrame3d.uwFrameNumber = MNC_fn_uwRead(_xAddress + 0xBC);
    p_st3dData->stFrame3d.ucMatrixUpdated = MNC_fn_ucRead(_xAddress + 0xBE);
    p_st3dData->stFrame3d.ucCacheEntry = MNC_fn_ucRead(_xAddress + 0xBF);
    p_st3dData->ulStartTime = MNC_fn_ulRead(_xAddress + 0xC4);
    p_st3dData->ulTimeDelay = MNC_fn_ulRead(_xAddress + 0xC8);
    p_st3dData->ulTimePreviousFrame = MNC_fn_ulRead(_xAddress + 0xCC);
    p_st3dData->sLastFrame = (short)MNC_fn_uwRead(_xAddress + 0xD0);
    p_st3dData->bStateJustModified = MNC_fn_ucRead(_xAddress + 0xD2);
    p_st3dData->bSkipCurrentFrame = MNC_fn_ucRead(_xAddress + 0xD3);
    MNC_fn_vLoad(&p_st3dData->p_stShadowMaterial, _xAddress + 0xD4, &GLI_g_stLoadMaterial, 1);
    p_st3dData->xShadowScaleX = MNC_fn_xRead(_xAddress + 0xDC);
    p_st3dData->xShadowScaleY = MNC_fn_xRead(_xAddress + 0xE0);
    p_st3dData->xShadowQuality = (short)MNC_fn_uwRead(_xAddress + 0xE4);
    p_st3dData->uwNbEngineFrameSinceLastMechEvent = MNC_fn_uwRead(_xAddress + 0xE6);
    p_st3dData->ucFrameRate = MNC_fn_ucRead(_xAddress + 0xE8);
    p_st3dData->ucFlagModifState = MNC_fn_ucRead(_xAddress + 0xE9);
    p_st3dData->lDrawMaskInit = MNC_fn_lRead(_xAddress + 0xEC);
    p_st3dData->lDrawMask = MNC_fn_lRead(_xAddress + 0xF0);
    p_st3dData->uwStartSynchroFrame = MNC_fn_uwRead(_xAddress + 0xF8);
    p_st3dData->uwCurrentSynchroFrame = MNC_fn_uwRead(_xAddress + 0xFA);
    p_st3dData->lLastComputeFrame = MNC_fn_lRead(_xAddress + 0xFC);
    MNC_fn_vReadFloats(&p_st3dData->stLastEventGlobalPosition, _xAddress + 0x100, 3);
    p_st3dData->bAnimMatrixChanged = MNC_fn_ucRead(_xAddress + 0x10C);
    p_st3dData->ucUserEventFlags = MNC_fn_ucRead(_xAddress + 0x10D);
    p_st3dData->ucBrainComputationFrequency = MNC_fn_ucRead(_xAddress + 0x10E);
    p_st3dData->cBrainCounter = (char)MNC_fn_ucRead(_xAddress + 0x10F);
    p_st3dData->uwBrainMainCounter = MNC_fn_uwRead(_xAddress + 0x110);
    p_st3dData->ucTransparency = MNC_fn_ucRead(_xAddress + 0x112);
    p_st3dData->bDiscreetSpeed = MNC_fn_ucRead(_xAddress + 0x113);
    MNC_fn_vReadFloats(&p_st3dData->stLightDirForDynamicShadow, _xAddress + 0x114, 3);
    p_st3dData->ucIsShadowClosed = MNC_fn_ucRead(_xAddress + 0x120);
    p_st3dData->ucShadowRecLevel = MNC_fn_ucRead(_xAddress + 0x121);
    p_st3dData->ucLightComputationFrequency = MNC_fn_ucRead(_xAddress + 0x122);
    p_st3dData->cLightCounter = (char)MNC_fn_ucRead(_xAddress + 0x123);
    MNC_fn_vReadFloats(&p_st3dData->stSHWDeformationVector, _xAddress + 0x124, 3);
    p_st3dData->xSHWHeight = MNC_fn_xRead(_xAddress + 0x130);
    p_st3dData->xDistNoInterpol = MNC_fn_xRead(_xAddress + 0x134);
    p_st3dData->xDistNoMorphing = MNC_fn_xRead(_xAddress + 0x138);
    p_st3dData->xDistNoDEnv = MNC_fn_xRead(_xAddress + 0x13C);
    p_st3dData->hForSubAnimInUseArray.lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x148);
    p_st3dData->xSkinIndex = (short)MNC_fn_uwRead(_xAddress + 0x154);
}

/* tdstStandardGame, 0x64 bytes */
static void fn_vLoadStandardGame(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstStandardGame_ *p_stStandardGame = (struct tdstStandardGame_ *)_p_vObject;
    long i;

    p_stStandardGame->otObjectFamilyType = MNC_fn_lRead(_xAddress + 0x00);
    p_stStandardGame->otObjectModelType = MNC_fn_lRead(_xAddress + 0x04);
    p_stStandardGame->otObjectPersonalType = MNC_fn_lRead(_xAddress + 0x08);
    MNC_fn_vLoad(&p_stStandardGame->h_SuperObject, _xAddress + 0x0C, &HIE_g_stLoadSuperObject, 1);
    p_stStandardGame->eInitFlagWhenOutOfZone = MNC_fn_ucRead(_xAddress + 0x10);
    p_stStandardGame->eInitFlagWhenDeadOrTaken = MNC_fn_ucRead(_xAddress + 0x11);
    p_stStandardGame->ulLastTrame = MNC_fn_ulRead(_xAddress + 0x14);
    p_stStandardGame->ubf32Capabilities = MNC_fn_ulRead(_xAddress + 0x18);
    p_stStandardGame->ucTractionFactor = MNC_fn_ucRead(_xAddress + 0x1C);
    p_stStandardGame->ucHitPoints = MNC_fn_ucRead(_xAddress + 0x1D);
    p_stStandardGame->ucHitPointsMax = MNC_fn_ucRead(_xAddress + 0x1E);
    p_stStandardGame->ucHitPointsMaxMax = MNC_fn_ucRead(_xAddress + 0x1F);
    p_stStandardGame->ulCustomBits = MNC_fn_ulRead(_xAddress + 0x20);
    p_stStandardGame->ulAICustomBits = (unsigned int)MNC_fn_lRead(_xAddress + 0x24);
    p_stStandardGame->ucPlatFormType = MNC_fn_ucRead(_xAddress + 0x28);
    p_stStandardGame->ucMiscFlags = MNC_fn_ucRead(_xAddress + 0x29);
    p_stStandardGame->ucTransparencyZoneMin = MNC_fn_ucRead(_xAddress + 0x2A);
    p_stStandardGame->ucTransparencyZoneMax = MNC_fn_ucRead(_xAddress + 0x2B);
    p_stStandardGame->ulSaveCustomBits = MNC_fn_ulRead(_xAddress + 0x2C);
    p_stStandardGame->ulSaveAICustomBits = (unsigned int)MNC_fn_lRead(_xAddress + 0x30);
    p_stStandardGame->ucSaveHitPoints = MNC_fn_ucRead(_xAddress + 0x34);
    p_stStandardGame->ucSaveHitPointsMax = MNC_fn_ucRead(_xAddress + 0x35);
    p_stStandardGame->ucSaveMiscFlags = MNC_fn_ucRead(_xAddress + 0x36);
    p_stStandardGame->ucTooFarLimit = MNC_fn_ucRead(_xAddress + 0x37);
    p_stStandardGame->ucImportance = MNC_fn_ucRead(_xAddress + 0x38);
    p_stStandardGame->ucOptional = MNC_fn_ucRead(_xAddress + 0x39);
    MNC_fn_vReadFloats(&p_stStandardGame->a_xCustomFloats, _xAddress + 0x3C, 2);
    for (i = 0; i < 2; i++)
        p_stStandardGame->a_lCustomLongs[i] = MNC_fn_lRead(_xAddress + i * 0x04 + 0x44);
    MNC_fn_vReadFloats(&p_stStandardGame->a_stCustomVectors, _xAddress + 0x4C, 6);
    /* the list of the saved values leads to these */
    MNC_fn_vLoadPlace(&p_stStandardGame->ucMiscFlags, _xAddress + 0x29);
}

/* tdstDynam, 0xC bytes */
static void fn_vLoadDynam(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstDynam_ *p_stDynam = (struct tdstDynam_ *)_p_vObject;

    DNM_fn_vLoadDynamics(&p_stDynam->p_stDynamics, _xAddress + 0x00);
    MNC_fn_vLoad(&p_stDynam->p_stParsingDatas, _xAddress + 0x04, &DNM_g_stLoadParsingDatas, 1);
    p_stDynam->eUsedMechanics = MNC_fn_lRead(_xAddress + 0x08);
}

/* tdstBrain, 0xC bytes */
static void fn_vLoadBrain(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstBrain_ *p_stBrain = (struct tdstBrain_ *)_p_vObject;

    MNC_fn_vLoad(&p_stBrain->p_stMind, _xAddress + 0x00, &AI_g_stLoadMind, 1);
    /* the files hold the value for none */
    p_stBrain->hLastCollidedGoThroughMaterial = GMT_C_ulInvalidHandle;
    p_stBrain->bWarnMechanicsFlag = MNC_fn_ucRead(_xAddress + 0x08);
    p_stBrain->bActiveDuringTransition = MNC_fn_ucRead(_xAddress + 0x09);
}

/* tdstCineinfo, 0x258 bytes */
static void fn_vLoadCineinfo(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstCineinfo_ *p_stCineinfo = (struct tdstCineinfo_ *)_p_vObject;
    long i;

    /* never in the files: a10_stTransparentSuperObjectForCamera[i].hSuperObject */
    MNC_fn_vLoad(&p_stCineinfo->hInit, _xAddress + 0x00, &gs_stLoadInternalCineinfo, 1);
    MNC_fn_vLoad(&p_stCineinfo->hCurrent, _xAddress + 0x04, &gs_stLoadInternalCineinfo, 1);
    MNC_fn_vLoad(&p_stCineinfo->hVisibility, _xAddress + 0x08, &gs_stLoadInternalCineinfo, 1);
    MNC_fn_vLoad(&p_stCineinfo->hWork, _xAddress + 0x0C, &gs_stLoadInternalCineinfo, 1);
    MNC_fn_vReadFloats(&p_stCineinfo->stLastFailedOrigin, _xAddress + 0x10, 3);
    MNC_fn_vReadFloats(&p_stCineinfo->stLastFailedWanted, _xAddress + 0x1C, 3);
    MNC_fn_vReadFloats(&p_stCineinfo->stForceTarget, _xAddress + 0x28, 3);
    MNC_fn_vReadFloats(&p_stCineinfo->stForcePosition, _xAddress + 0x34, 3);
    MNC_fn_vReadFloats(&p_stCineinfo->stForceRefAxisY, _xAddress + 0x40, 3);
    MNC_fn_vReadFloats(&p_stCineinfo->stForceRefAxisZ, _xAddress + 0x4C, 3);
    p_stCineinfo->xApexRatio = MNC_fn_xRead(_xAddress + 0x58);
    p_stCineinfo->xLastDeltaCut = MNC_fn_xRead(_xAddress + 0x5C);
    p_stCineinfo->eState = (enum e_ucCameraStates_)MNC_fn_lRead(_xAddress + 0x60);
    p_stCineinfo->xCounter1 = MNC_fn_xRead(_xAddress + 0x64);
    p_stCineinfo->xCounter2 = MNC_fn_xRead(_xAddress + 0x68);
    p_stCineinfo->xCounter3 = MNC_fn_xRead(_xAddress + 0x6C);
    p_stCineinfo->xCounter4 = MNC_fn_xRead(_xAddress + 0x70);
    p_stCineinfo->ucVolIAFlags = MNC_fn_ucRead(_xAddress + 0x74);
    p_stCineinfo->ucPerIAFlags = MNC_fn_ucRead(_xAddress + 0x75);
    p_stCineinfo->cLastCutAngleSens = (char)MNC_fn_ucRead(_xAddress + 0x76);
    MNC_fn_vReadFloats(&p_stCineinfo->AveragePosition, _xAddress + 0x78, 56);
    MNC_fn_vReadFloats(&p_stCineinfo->stSightAxisSystem, _xAddress + 0x158, 9);
    p_stCineinfo->bCanDoBestPos = MNC_fn_ucRead(_xAddress + 0x17C);
    for (i = 0; i < 10; i++)
    {
        p_stCineinfo->a10_stTransparentSuperObjectForCamera[i].lInitialDrawMask = MNC_fn_lRead(_xAddress + i * 0x14 + 0x184);
        p_stCineinfo->a10_stTransparentSuperObjectForCamera[i].fInitialTransparenceLevel = MNC_fn_xRead(_xAddress + i * 0x14 + 0x188);
        p_stCineinfo->a10_stTransparentSuperObjectForCamera[i].fCurrentTransparencyLevel = MNC_fn_xRead(_xAddress + i * 0x14 + 0x18C);
        p_stCineinfo->a10_stTransparentSuperObjectForCamera[i].bIncrease = MNC_fn_ucRead(_xAddress + i * 0x14 + 0x190);
    }
    p_stCineinfo->xNumberOfTransparentSuperObjectForCamera = (short)MNC_fn_uwRead(_xAddress + 0x248);
    p_stCineinfo->fTransparency = MNC_fn_xRead(_xAddress + 0x24C);
    p_stCineinfo->fTransparencySpeed = MNC_fn_xRead(_xAddress + 0x250);
    p_stCineinfo->ucTransparencyFlag = MNC_fn_ucRead(_xAddress + 0x254);
    p_stCineinfo->bCameraIsMirrored = MNC_fn_ucRead(_xAddress + 0x255);
    p_stCineinfo->bLightComputation = MNC_fn_ucRead(_xAddress + 0x256);
}

/* tdstCollSet, 0x70 bytes */
static void fn_vLoadCollSet(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstCollSet_ *p_stCollSet = (struct tdstCollSet_ *)_p_vObject;
    long i;

    MNC_fn_vLoad(&p_stCollSet->hZddList, _xAddress + 0x00, &gs_stLoadZdxList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZdeList, _xAddress + 0x04, &gs_stLoadZdxList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZdmList, _xAddress + 0x08, &gs_stLoadZdxList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZdrList, _xAddress + 0x0C, &gs_stLoadZdxList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZddActivationList, _xAddress + 0x10, &gs_stLoadCsaList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZdeActivationList, _xAddress + 0x14, &gs_stLoadCsaList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZdmActivationList, _xAddress + 0x18, &gs_stLoadCsaList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZdrActivationList, _xAddress + 0x1C, &gs_stLoadCsaList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZddCurrentActivation, _xAddress + 0x20, &gs_stLoadZoneSetList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZdeCurrentActivation, _xAddress + 0x24, &gs_stLoadZoneSetList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZdrCurrentActivation, _xAddress + 0x28, &gs_stLoadZoneSetList, 1);
    MNC_fn_vLoad(&p_stCollSet->hZdmCurrentActivation, _xAddress + 0x2C, &gs_stLoadZoneSetList, 1);
    p_stCollSet->ulFBZddPriviligedZones = MNC_fn_ulRead(_xAddress + 0x30);
    p_stCollSet->ulFBZdePriviligedZones = MNC_fn_ulRead(_xAddress + 0x34);
    p_stCollSet->ulFBZdmPriviligedZones = MNC_fn_ulRead(_xAddress + 0x38);
    p_stCollSet->ulFBZdrPriviligedZones = MNC_fn_ulRead(_xAddress + 0x3C);
    p_stCollSet->ucCollComputeFrequency = MNC_fn_ucRead(_xAddress + 0x40);
    p_stCollSet->ucCharacterPriority = MNC_fn_ucRead(_xAddress + 0x41);
    p_stCollSet->ucCollisionFlag = MNC_fn_ucRead(_xAddress + 0x42);
    for (i = 0; i < 2; i++)
        p_stCollSet->stColliderInfo.a_stColliderActors[i] = (int)MNC_fn_lRead(_xAddress + i * 0x04 + 0x44);
    MNC_fn_vReadFloats(&p_stCollSet->stColliderInfo.a_stColliderVectors, _xAddress + 0x4C, 6);
    MNC_fn_vReadFloats(&p_stCollSet->stColliderInfo.a_xColliderReals, _xAddress + 0x64, 2);
    p_stCollSet->stColliderInfo.ucColliderType = MNC_fn_ucRead(_xAddress + 0x6C);
    p_stCollSet->stColliderInfo.ucColliderPriority = MNC_fn_ucRead(_xAddress + 0x6D);
    MNC_fn_vReadBytes(p_stCollSet->stColliderInfo.a2_ucUnused, _xAddress + 0x6E, 2);
    /* the list of the saved values leads to these */
    MNC_fn_vLoadPlace(&p_stCollSet->ucCollComputeFrequency, _xAddress + 0x40);
    MNC_fn_vLoadPlace(&p_stCollSet->ucCollisionFlag, _xAddress + 0x42);
}

/* tdstMSWay, 0xC bytes */
static void fn_vLoadMSWay(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstMSWay_ *p_stMSWay = (struct tdstMSWay_ *)_p_vObject;

    /* never in the files: m_hPath */
    p_stMSWay->m_lIndex = MNC_fn_lRead(_xAddress + 0x04);
    p_stMSWay->m_bIsCircular = (char)MNC_fn_ucRead(_xAddress + 0x08);
}

/* tdstMSLight, 0x40 bytes */
static void fn_vLoadMSLight(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstMSLight_ *p_stMSLight = (struct tdstMSLight_ *)_p_vObject;

    p_stMSLight->bLocalLight = MNC_fn_ucRead(_xAddress + 0x00);
    p_stMSLight->bOnlyLocalLight = MNC_fn_ucRead(_xAddress + 0x01);
    p_stMSLight->bGiroPhare = MNC_fn_ucRead(_xAddress + 0x02);
    p_stMSLight->bPulsing = MNC_fn_ucRead(_xAddress + 0x03);
    MNC_fn_vReadFloats(&p_stMSLight->stOffsetVect, _xAddress + 0x04, 3);
    MNC_fn_vReadFloats(&p_stMSLight->stAngle, _xAddress + 0x10, 3);
    p_stMSLight->xStepGiro = MNC_fn_xRead(_xAddress + 0x1C);
    p_stMSLight->xStepPulse = MNC_fn_xRead(_xAddress + 0x20);
    p_stMSLight->xMaxRangePulse = MNC_fn_xRead(_xAddress + 0x24);
    p_stMSLight->xGiroAngle = MNC_fn_xRead(_xAddress + 0x28);
    MNC_fn_vLoad(&p_stMSLight->p_stLight, _xAddress + 0x2C, &GLI_g_stLoadLight, 1);
    MNC_fn_vLoad(&p_stMSLight->p_stVisuLight, _xAddress + 0x30, &GEO_g_a_stLoadGeometricObject[GAM_g_eEdition], 1);
    MNC_fn_vLoad(&p_stMSLight->hLightInSector, _xAddress + 0x34, &SECT_g_stLoadDNMLightInList, 1);
    p_stMSLight->ucNbRLIUse = MNC_fn_ucRead(_xAddress + 0x38);
    p_stMSLight->ucFirstRLI = MNC_fn_ucRead(_xAddress + 0x39);
    p_stMSLight->ucSecondRLI = MNC_fn_ucRead(_xAddress + 0x3A);
    p_stMSLight->ucBlendPercent = MNC_fn_xRead(_xAddress + 0x3C);
    /* the list of the saved values leads to these */
    MNC_fn_vLoadPlace(&p_stMSLight->bOnlyLocalLight, _xAddress + 0x01);
    MNC_fn_vLoadPlace(&p_stMSLight->bGiroPhare, _xAddress + 0x02);
    MNC_fn_vLoadPlace(&p_stMSLight->bPulsing, _xAddress + 0x03);
    MNC_fn_vLoadPlace(&p_stMSLight->stOffsetVect, _xAddress + 0x04);
    MNC_fn_vLoadPlace(&p_stMSLight->stAngle, _xAddress + 0x10);
    MNC_fn_vLoadPlace(&p_stMSLight->xStepGiro, _xAddress + 0x1C);
    MNC_fn_vLoadPlace(&p_stMSLight->xStepPulse, _xAddress + 0x20);
    MNC_fn_vLoadPlace(&p_stMSLight->xMaxRangePulse, _xAddress + 0x24);
    MNC_fn_vLoadPlace(&p_stMSLight->xGiroAngle, _xAddress + 0x28);
}

/* tdstSectInfo, 0x18 bytes */
static void fn_vLoadSectInfo(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstSectInfo_ *p_stSectInfo = (struct tdstSectInfo_ *)_p_vObject;

    /* never in the files: hCurrentSector, hSectorSynchroCharacter */
    MNC_fn_vLoad(&p_stSectInfo->hNodeInSector, _xAddress + 0x04, &SECT_g_stLoadCharacterInList, 1);
    MNC_fn_vReadFloats(&p_stSectInfo->stPreviousPosition, _xAddress + 0x08, 3);
}

/* tdstMicro, 0x8 bytes */
static void fn_vLoadMicro(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstMicro_ *p_stMicro = (struct tdstMicro_ *)_p_vObject;

    MNC_fn_vLoad(&p_stMicro->hMicroMatrix, _xAddress + 0x00, &MNC_g_stLoadFloats, 21);
    p_stMicro->bIsActive = MNC_fn_ucRead(_xAddress + 0x04);
}

/* tdstMSSound, 0xC bytes */
static void fn_vLoadMSSound(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstMSSound_ *p_stMSSound = (struct tdstMSSound_ *)_p_vObject;

    /* never in the files: hMechaCharacter */
    p_stMSSound->stRollOff.rDistSatur = MNC_fn_lRead(_xAddress + 0x00);
    p_stMSSound->stRollOff.rDistBackGround = MNC_fn_lRead(_xAddress + 0x04);
    /* the list of the saved values leads to these */
    MNC_fn_vLoadPlace(&p_stMSSound->stRollOff.rDistBackGround, _xAddress + 0x04);
}

/* tdstMSUnk2C, 0xF0 bytes */
static void fn_vLoadMSUnk2C(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstMSUnk2C_ *p_stMSUnk2C = (struct tdstMSUnk2C_ *)_p_vObject;
    long i, j;

    /* never in the files: hUnknown14 */
    p_stMSUnk2C->lUnknown00 = MNC_fn_lRead(_xAddress + 0x00);
    p_stMSUnk2C->cUnknown04 = (char)MNC_fn_ucRead(_xAddress + 0x04);
    p_stMSUnk2C->cUnknown05 = (char)MNC_fn_ucRead(_xAddress + 0x05);
    p_stMSUnk2C->cUnknown06 = (char)MNC_fn_ucRead(_xAddress + 0x06);
    p_stMSUnk2C->cUnknown07 = (char)MNC_fn_ucRead(_xAddress + 0x07);
    p_stMSUnk2C->cUnknown08 = (char)MNC_fn_ucRead(_xAddress + 0x08);
    p_stMSUnk2C->xUnknown0C = MNC_fn_xRead(_xAddress + 0x0C);
    p_stMSUnk2C->xUnknown10 = MNC_fn_xRead(_xAddress + 0x10);
    p_stMSUnk2C->lUnknown18 = MNC_fn_lRead(_xAddress + 0x18);
    p_stMSUnk2C->lUnknown1C = MNC_fn_lRead(_xAddress + 0x1C);
    for (i = 0; i < 3; i++)
    {
        p_stMSUnk2C->a_stUnknown20[i].lUnknown00 = MNC_fn_lRead(_xAddress + i * 0x3C + 0x20);
        p_stMSUnk2C->a_stUnknown20[i].lUnknown04 = MNC_fn_lRead(_xAddress + i * 0x3C + 0x24);
        for (j = 0; j < 13; j++)
            p_stMSUnk2C->a_stUnknown20[i].a_lUnknown08[j] = MNC_fn_lRead(_xAddress + i * 0x3C + j * 0x04 + 0x28);
    }
    p_stMSUnk2C->lUnknownD4 = MNC_fn_lRead(_xAddress + 0xD4);
    for (i = 0; i < 6; i++)
        p_stMSUnk2C->a_lUnknownD8[i] = MNC_fn_lRead(_xAddress + i * 0x04 + 0xD8);
    /* the list of the saved values leads to these */
    MNC_fn_vLoadPlace(&p_stMSUnk2C->cUnknown04, _xAddress + 0x04);
    MNC_fn_vLoadPlace(&p_stMSUnk2C->cUnknown05, _xAddress + 0x05);
    MNC_fn_vLoadPlace(&p_stMSUnk2C->cUnknown06, _xAddress + 0x06);
    MNC_fn_vLoadPlace(&p_stMSUnk2C->cUnknown07, _xAddress + 0x07);
    MNC_fn_vLoadPlace(&p_stMSUnk2C->cUnknown08, _xAddress + 0x08);
    MNC_fn_vLoadPlace(&p_stMSUnk2C->xUnknown0C, _xAddress + 0x0C);
    MNC_fn_vLoadPlace(&p_stMSUnk2C->xUnknown10, _xAddress + 0x10);
}

/* tdstInternalStructurCineinfo, 0x7C bytes */
static void fn_vLoadInternalCineinfo(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstInternalStructurCineinfo_ *p_stInternalCineinfo = (struct tdstInternalStructurCineinfo_ *)_p_vObject;

    /* never in the files: hSecondSuperObjectTargeted */
    MNC_fn_vReadFloats(&p_stInternalCineinfo->stShiftTarget, _xAddress + 0x00, 3);
    MNC_fn_vReadFloats(&p_stInternalCineinfo->stShiftPos, _xAddress + 0x0C, 3);
    p_stInternalCineinfo->xDistMin = MNC_fn_xRead(_xAddress + 0x18);
    p_stInternalCineinfo->xDistMax = MNC_fn_xRead(_xAddress + 0x1C);
    p_stInternalCineinfo->xBoundDistMin = MNC_fn_xRead(_xAddress + 0x20);
    p_stInternalCineinfo->xBoundDistMax = MNC_fn_xRead(_xAddress + 0x24);
    p_stInternalCineinfo->xAngleAlpha = MNC_fn_xRead(_xAddress + 0x28);
    p_stInternalCineinfo->xAngleShiftAlpha = MNC_fn_xRead(_xAddress + 0x2C);
    p_stInternalCineinfo->xAngleTheta = MNC_fn_xRead(_xAddress + 0x30);
    p_stInternalCineinfo->xAngleShiftTheta = MNC_fn_xRead(_xAddress + 0x34);
    p_stInternalCineinfo->xLinearSpeed = MNC_fn_xRead(_xAddress + 0x38);
    p_stInternalCineinfo->xLinearIncreaseSpeed = MNC_fn_xRead(_xAddress + 0x3C);
    p_stInternalCineinfo->xLinearDecreaseSpeed = MNC_fn_xRead(_xAddress + 0x40);
    p_stInternalCineinfo->xAngularSpeed = MNC_fn_xRead(_xAddress + 0x44);
    p_stInternalCineinfo->xAngularIncreaseSpeed = MNC_fn_xRead(_xAddress + 0x48);
    p_stInternalCineinfo->xAngularDecreaseSpeed = MNC_fn_xRead(_xAddress + 0x4C);
    p_stInternalCineinfo->xTargetSpeed = MNC_fn_xRead(_xAddress + 0x50);
    p_stInternalCineinfo->xTargetIncreaseSpeed = MNC_fn_xRead(_xAddress + 0x54);
    p_stInternalCineinfo->xTargetDecreaseSpeed = MNC_fn_xRead(_xAddress + 0x58);
    p_stInternalCineinfo->xFocal = MNC_fn_xRead(_xAddress + 0x5C);
    p_stInternalCineinfo->xZMin = MNC_fn_xRead(_xAddress + 0x60);
    p_stInternalCineinfo->xZMax = MNC_fn_xRead(_xAddress + 0x64);
    MNC_fn_vLoad(&p_stInternalCineinfo->hSuperObjectTargeted, _xAddress + 0x68, &HIE_g_stLoadSuperObject, 1);
    p_stInternalCineinfo->uwDNMFlags = MNC_fn_uwRead(_xAddress + 0x70);
    p_stInternalCineinfo->uwIAFlags = MNC_fn_uwRead(_xAddress + 0x72);
    p_stInternalCineinfo->eTypeOfViewport = (enum e_ucListViewport_)MNC_fn_lRead(_xAddress + 0x74);
    p_stInternalCineinfo->cChannel = (char)MNC_fn_ucRead(_xAddress + 0x78);
    p_stInternalCineinfo->bIsActive = MNC_fn_ucRead(_xAddress + 0x79);
    p_stInternalCineinfo->bDebugCamera = MNC_fn_ucRead(_xAddress + 0x7A);
}

/* tdstZdxList, 0x10 bytes */
static void fn_vLoadZdxList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstZdxList_ *p_stZdxList = (struct tdstZdxList_ *)_p_vObject;

    MNC_fn_vLoad(&p_stZdxList->hGeoZdxList.hFirstElementSLk, _xAddress + 0x00, &gs_stLoadGeometricZdxList, 1);
    MNC_fn_vLoad(&p_stZdxList->hGeoZdxList.hLastElementSLk, _xAddress + 0x04, &gs_stLoadGeometricZdxList, 1);
    p_stZdxList->hGeoZdxList.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x08);
    p_stZdxList->uwNumberOfZdx = MNC_fn_uwRead(_xAddress + 0x0C);
}

/* tdstGeometricZdxList, 0x8 bytes */
static void fn_vLoadGeometricZdxList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstGeometricZdxList_ *p_stGeometricZdxList = (struct tdstGeometricZdxList_ *)_p_vObject;

    MNC_fn_vLoad(&p_stGeometricZdxList->hNextBrotherSLk, _xAddress + 0x00, &gs_stLoadGeometricZdxList, 1);
    MNC_fn_vLoad(&p_stGeometricZdxList->hGeoObj, _xAddress + 0x04, &COL_g_stLoadCollideObject, 1);
}

/* tdstCsaList, 0xC bytes */
static void fn_vLoadCsaList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstCsaList_ *p_stCsaList = (struct tdstCsaList_ *)_p_vObject;

    MNC_fn_vLoad(&p_stCsaList->hZoneSetEncapsulationList.hFirstElementSLk, _xAddress + 0x00, &gs_stLoadZoneSetEncapsulation, 1);
    MNC_fn_vLoad(&p_stCsaList->hZoneSetEncapsulationList.hLastElementSLk, _xAddress + 0x04, &gs_stLoadZoneSetEncapsulation, 1);
    p_stCsaList->hZoneSetEncapsulationList.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x08);
}

/* tdstZoneSetEncapsulation, 0xC bytes */
static void fn_vLoadZoneSetEncapsulation(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstZoneSetEncapsulation_ *p_stZoneSetEncapsulation = (struct tdstZoneSetEncapsulation_ *)_p_vObject;

    MNC_fn_vLoad(&p_stZoneSetEncapsulation->hNextBrotherSLk, _xAddress + 0x00, &gs_stLoadZoneSetEncapsulation, 1);
    MNC_fn_vLoad(&p_stZoneSetEncapsulation->p_stZoneSetList, _xAddress + 0x04, &gs_stLoadZoneSetList, 1);
    p_stZoneSetEncapsulation->uwIndex = MNC_fn_uwRead(_xAddress + 0x08);
}

/* tdstZoneSetList, 0xC bytes */
static void fn_vLoadZoneSetList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstZoneSetList_ *p_stZoneSetList = (struct tdstZoneSetList_ *)_p_vObject;

    MNC_fn_vLoad(&p_stZoneSetList->hZdxIndexList.hFirstElementSLk, _xAddress + 0x00, &gs_stLoadZdxIndexList, 1);
    MNC_fn_vLoad(&p_stZoneSetList->hZdxIndexList.hLastElementSLk, _xAddress + 0x04, &gs_stLoadZdxIndexList, 1);
    p_stZoneSetList->hZdxIndexList.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x08);
}

/* tdstZdxIndexList, 0x8 bytes */
static void fn_vLoadZdxIndexList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstZdxIndexList_ *p_stZdxIndexList = (struct tdstZdxIndexList_ *)_p_vObject;

    MNC_fn_vLoad(&p_stZdxIndexList->hNextBrotherSLk, _xAddress + 0x00, &gs_stLoadZdxIndexList, 1);
    p_stZdxIndexList->uwZdxIndex = MNC_fn_uwRead(_xAddress + 0x04);
}
