/* GAM/Specif/LoadGam.c -- cameras, main characters, always objects and types from the image of an area */
#include "cpa_std.h"
#define D_AlwAct_StructureDefine
#define D_MainChar_StructureDefine
#include "GAM.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "GAM/STRUCTUR/Input_s.h"
#include "GAM/Always.h"
#include "GAM/AlwAct.h"
#include "GAM/Family.h"
#include "GAM/MainChar.h"
#include "GAM/ObjType.h"
#include "GAM/ToolCam.h"
#include "GAM/Specif/PC/Demos.h"
#include "GAM/Specif/LoadFam.h"
#include "GAM/Specif/LoadGam.h"
#include "GAM/Specif/LoadObj.h"
#include "GLI/Specif/LoadGli.h"
#include "HIE/Specif/LoadHie.h"
#include "IPT/Specif/LoadIPT.h"

static MNC_tdfnLoad fn_vLoadCameraList;
static MNC_tdfnLoad fn_vLoadFamilyList;
static MNC_tdfnLoad fn_vLoadAlwaysActiveList;
static MNC_tdfnLoad fn_vLoadMainCharacterList;
static MNC_tdfnLoad fn_vLoadDemoList;
static MNC_tdfnLoad fn_vLoadDemoSO;
static MNC_tdfnLoad fn_vLoadEntryActions;
static MNC_tdfnLoad fn_vLoadNodeCamera;
static MNC_tdfnLoad fn_vLoadAlwaysActiveCharacter;
static MNC_tdfnLoad fn_vLoadNodeMainCharacter;
static MNC_tdfnLoad fn_vLoadViewport;
static MNC_tdfnLoad fn_vLoadObjectType;
static MNC_tdfnLoad fn_vLoadObjectTypeList;
static MNC_tdfnLoad fn_vLoadObjectTypeElement;
static MNC_tdfnLoad fn_vLoadAlways;
static MNC_tdfnLoad fn_vLoadAlwaysModelList;
static MNC_tdfnLoad fn_vLoadAlwaysModel;

const MNC_tdstLoader GAM_g_stLoadCameraList = { "LST2_tdstAnchorTotdxHandleToNodeCameraDyn", fn_vLoadCameraList, 0xC, sizeof(struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn) };
const MNC_tdstLoader GAM_g_stLoadFamilyList = { "LST2_tdstAnchorTotdxHandleToFamilyListDyn", fn_vLoadFamilyList, 0xC, sizeof(struct LST2_tdstAnchorTotdxHandleToFamilyListDyn) };
const MNC_tdstLoader GAM_g_stLoadAlwaysActiveList = { "LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn", fn_vLoadAlwaysActiveList, 0xC, sizeof(struct LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn) };
const MNC_tdstLoader GAM_g_stLoadMainCharacterList = { "LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn", fn_vLoadMainCharacterList, 0xC, sizeof(struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn) };
const MNC_tdstLoader GAM_g_stLoadDemoList = { "LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementSLk", fn_vLoadDemoList, 0xC, sizeof(struct LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementSLk) };
static const MNC_tdstLoader gs_stLoadDemoSO = { "tdstDemoSOList", fn_vLoadDemoSO, 0x48, sizeof(struct tdstDemoSOList_) };
const MNC_tdstLoader GAM_g_stLoadEntryActions = { "tdst_EntryActions", fn_vLoadEntryActions, 0xDC, sizeof(struct tdst_EntryActions_) };
static const MNC_tdstLoader gs_stLoadNodeCamera = { "tdstNodeCamera", fn_vLoadNodeCamera, 0x10, sizeof(struct tdstNodeCamera_) };
static const MNC_tdstLoader gs_stLoadAlwaysActiveCharacter = { "tdstAlwaysActiveCharacter", fn_vLoadAlwaysActiveCharacter, 0x14, sizeof(struct tdstAlwaysActiveCharacter_) };
static const MNC_tdstLoader gs_stLoadNodeMainCharacter = { "tdstNodeMainCharacter", fn_vLoadNodeMainCharacter, 0x14, sizeof(struct tdstNodeMainCharacter_) };
const MNC_tdstLoader GAM_g_stLoadViewport = { "tdstViewportManagement", fn_vLoadViewport, 0x10, sizeof(struct tdstViewportManagement_) };
const MNC_tdstLoader GAM_g_stLoadObjectType = { "tdstObjectType", fn_vLoadObjectType, 0x24, sizeof(struct tdstObjectType_) };
static const MNC_tdstLoader gs_stLoadObjectTypeList = { "LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn", fn_vLoadObjectTypeList, 0xC, sizeof(struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn) };
static const MNC_tdstLoader gs_stLoadObjectTypeElement = { "tdstObjectTypeElement", fn_vLoadObjectTypeElement, 0x14, sizeof(struct tdstObjectTypeElement_) };
const MNC_tdstLoader GAM_g_stLoadAlways = { "tdstAlways", fn_vLoadAlways, 0x1C, sizeof(struct tdstAlways_) };
static const MNC_tdstLoader gs_stLoadAlwaysModelList = { "LST2_tdstAnchorToALW_tdxHandleToModelListDyn", fn_vLoadAlwaysModelList, 0xC, sizeof(struct LST2_tdstAnchorToALW_tdxHandleToModelListDyn) };
static const MNC_tdstLoader gs_stLoadAlwaysModel = { "tdstAlwaysModelList", fn_vLoadAlwaysModel, 0x14, sizeof(struct tdstAlwaysModelList_) };

/* LST2_tdstAnchorTotdxHandleToNodeCameraDyn, 0xC bytes */
static void fn_vLoadCameraList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn *p_stCameraList = (struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn *)_p_vObject;

    MNC_fn_vLoad(&p_stCameraList->hFirstElementDyn, _xAddress + 0x00, &gs_stLoadNodeCamera, 1);
    MNC_fn_vLoad(&p_stCameraList->hLastElementDyn, _xAddress + 0x04, &gs_stLoadNodeCamera, 1);
    p_stCameraList->lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x08);
}

/* LST2_tdstAnchorTotdxHandleToFamilyListDyn, 0xC bytes */
static void fn_vLoadFamilyList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct LST2_tdstAnchorTotdxHandleToFamilyListDyn *p_stFamilyList = (struct LST2_tdstAnchorTotdxHandleToFamilyListDyn *)_p_vObject;

    MNC_fn_vLoad(&p_stFamilyList->hFirstElementDyn, _xAddress + 0x00, &GAM_g_stLoadFamily, 1);
    MNC_fn_vLoad(&p_stFamilyList->hLastElementDyn, _xAddress + 0x04, &GAM_g_stLoadFamily, 1);
    p_stFamilyList->lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x08);
}

/* LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn, 0xC bytes */
static void fn_vLoadAlwaysActiveList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn *p_stAlwaysActiveList = (struct LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn *)_p_vObject;

    MNC_fn_vLoad(&p_stAlwaysActiveList->hFirstElementDyn, _xAddress + 0x00, &gs_stLoadAlwaysActiveCharacter, 1);
    MNC_fn_vLoad(&p_stAlwaysActiveList->hLastElementDyn, _xAddress + 0x04, &gs_stLoadAlwaysActiveCharacter, 1);
    p_stAlwaysActiveList->lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x08);
}

/* LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn, 0xC bytes */
static void fn_vLoadMainCharacterList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn *p_stMainCharacterList = (struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn *)_p_vObject;

    MNC_fn_vLoad(&p_stMainCharacterList->hFirstElementDyn, _xAddress + 0x00, &gs_stLoadNodeMainCharacter, 1);
    MNC_fn_vLoad(&p_stMainCharacterList->hLastElementDyn, _xAddress + 0x04, &gs_stLoadNodeMainCharacter, 1);
    p_stMainCharacterList->lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x08);
}

/* LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementSLk, 0xC bytes */
static void fn_vLoadDemoList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementSLk *p_stDemoList = (struct LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementSLk *)_p_vObject;

    MNC_fn_vLoad(&p_stDemoList->hFirstElementSLk, _xAddress + 0x00, &gs_stLoadDemoSO, 1);
    MNC_fn_vLoad(&p_stDemoList->hLastElementSLk, _xAddress + 0x04, &gs_stLoadDemoSO, 1);
    p_stDemoList->lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x08);
}

/* tdstDemoSOList, 0x48 bytes */
static void fn_vLoadDemoSO(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstDemoSOList_ *p_stDemoSO = (struct tdstDemoSOList_ *)_p_vObject;
    long i;

    MNC_fn_vLoad(&p_stDemoSO->hNextBrotherSLk, _xAddress + 0x00, &gs_stLoadDemoSO, 1);
    MNC_fn_vLoad(&p_stDemoSO->hCharacterSupObject, _xAddress + 0x04, &HIE_g_stLoadSuperObject, 1);
    p_stDemoSO->ucReInit = MNC_fn_ucRead(_xAddress + 0x08);
    p_stDemoSO->ucDeltaCounter = MNC_fn_ucRead(_xAddress + 0x09);
    MNC_fn_vReadFloats(&p_stDemoSO->_stTrs, _xAddress + 0x0C, 3);
    p_stDemoSO->stCompressedTransform.uwType = MNC_fn_uwRead(_xAddress + 0x18);
    for (i = 0; i < 20; i++)
        p_stDemoSO->stCompressedTransform.a_sCoef[i] = (short)MNC_fn_uwRead(_xAddress + i * 0x02 + 0x1A);
    p_stDemoSO->wStateNumber = (short)MNC_fn_uwRead(_xAddress + 0x42);
    p_stDemoSO->uwCurrentFrame = MNC_fn_uwRead(_xAddress + 0x44);
    p_stDemoSO->ucActivate = MNC_fn_ucRead(_xAddress + 0x46);
    p_stDemoSO->ucTransparence = MNC_fn_ucRead(_xAddress + 0x47);
}

/* tdst_EntryActions, 0xDC bytes */
static void fn_vLoadEntryActions(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdst_EntryActions_ *p_stEntryActions = (struct tdst_EntryActions_ *)_p_vObject;

    MNC_fn_vLoadReference(&p_stEntryActions->hScreenSnapShot, _xAddress + 0x00, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayModeToggle, _xAddress + 0x04, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayRaster, _xAddress + 0x08, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayRasterMode, _xAddress + 0x0C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayRasterPCU64, _xAddress + 0x10, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hReinitTheMap, _xAddress + 0x14, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayOnlyStatic, _xAddress + 0x18, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayLight, _xAddress + 0x1C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayZDC, _xAddress + 0x20, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplaySectorInfos, _xAddress + 0x24, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayWaypoints, _xAddress + 0x28, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayBoundingVolumes, _xAddress + 0x2C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayRayTraceSegments, _xAddress + 0x30, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayActivatedGendoors, _xAddress + 0x34, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hClearOptionsDisplayed, _xAddress + 0x38, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hChooseLevel, _xAddress + 0x3C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hChooseLevelUp, _xAddress + 0x40, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hChooseLevelDown, _xAddress + 0x44, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hChooseLevelValidate, _xAddress + 0x48, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hChooseLevelInvalidate, _xAddress + 0x4C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingMode, _xAddress + 0x50, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeForward, _xAddress + 0x54, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeBackward, _xAddress + 0x58, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeUp, _xAddress + 0x5C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeDown, _xAddress + 0x60, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeLeft, _xAddress + 0x64, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeRight, _xAddress + 0x68, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeLookUp, _xAddress + 0x6C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeLookDown, _xAddress + 0x70, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeStrafeLeft, _xAddress + 0x74, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeStrafeRight, _xAddress + 0x78, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeDoubleSpeed, _xAddress + 0x7C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hFlyingModeHalfSpeed, _xAddress + 0x80, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hMemoryStackLog, _xAddress + 0x84, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDisplayTextOverScanLimit, _xAddress + 0x88, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hAltDisplayTextOverScanLimit, _xAddress + 0x8C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Display, _xAddress + 0x90, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Enter, _xAddress + 0x94, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Up, _xAddress + 0x98, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Down, _xAddress + 0x9C, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Left, _xAddress + 0xA0, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Right, _xAddress + 0xA4, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_NextPage, _xAddress + 0xA8, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_PrevPage, _xAddress + 0xAC, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Shortcut1, _xAddress + 0xB0, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Shortcut2, _xAddress + 0xB4, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_CloseSubMenu, _xAddress + 0xB8, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Plus, _xAddress + 0xBC, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Less, _xAddress + 0xC0, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hEngineMenu_Help, _xAddress + 0xC4, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hStartStopStep, _xAddress + 0xC8, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hPulseStep, _xAddress + 0xCC, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hUnknownD0, _xAddress + 0xD0, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hDebugCamera, _xAddress + 0xD4, &IPT_g_stLoadEntryElement);
    MNC_fn_vLoadReference(&p_stEntryActions->hUnknownD8, _xAddress + 0xD8, &IPT_g_stLoadEntryElement);
}

/* tdstNodeCamera, 0x10 bytes */
static void fn_vLoadNodeCamera(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstNodeCamera_ *p_stNodeCamera = (struct tdstNodeCamera_ *)_p_vObject;

    MNC_fn_vLoad(&p_stNodeCamera->p_stSuperObjectCamera, _xAddress + 0x00, &HIE_g_stLoadSuperObject, 1);
    MNC_fn_vLoad(&p_stNodeCamera->hNextBrotherDyn, _xAddress + 0x04, &gs_stLoadNodeCamera, 1);
    MNC_fn_vLoad(&p_stNodeCamera->hPrevBrotherDyn, _xAddress + 0x08, &gs_stLoadNodeCamera, 1);
    MNC_fn_vLoadReference(&p_stNodeCamera->hFatherDyn, _xAddress + 0x0C, &GAM_g_stLoadCameraList);
}

/* tdstAlwaysActiveCharacter, 0x14 bytes */
static void fn_vLoadAlwaysActiveCharacter(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstAlwaysActiveCharacter_ *p_stAlwaysActiveCharacter = (struct tdstAlwaysActiveCharacter_ *)_p_vObject;

    MNC_fn_vLoad(&p_stAlwaysActiveCharacter->hNextBrotherDyn, _xAddress + 0x00, &gs_stLoadAlwaysActiveCharacter, 1);
    MNC_fn_vLoad(&p_stAlwaysActiveCharacter->hPrevBrotherDyn, _xAddress + 0x04, &gs_stLoadAlwaysActiveCharacter, 1);
    /* besides the list of the engine there is one to which only its elements lead */
    MNC_fn_vLoad(&p_stAlwaysActiveCharacter->hFatherDyn, _xAddress + 0x08, &GAM_g_stLoadAlwaysActiveList, 1);
    MNC_fn_vLoad(&p_stAlwaysActiveCharacter->hAlwActSuperObject, _xAddress + 0x0C, &HIE_g_stLoadSuperObject, 1);
    p_stAlwaysActiveCharacter->bDynamicAlwaysActive = MNC_fn_ucRead(_xAddress + 0x10);
}

/* tdstNodeMainCharacter, 0x14 bytes */
static void fn_vLoadNodeMainCharacter(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstNodeMainCharacter_ *p_stNodeMainCharacter = (struct tdstNodeMainCharacter_ *)_p_vObject;

    /* never in the files: hNewCharacterForTheNextFrame */
    MNC_fn_vLoad(&p_stNodeMainCharacter->hCharacter, _xAddress + 0x04, &HIE_g_stLoadSuperObject, 1);
    MNC_fn_vLoad(&p_stNodeMainCharacter->hNextBrotherDyn, _xAddress + 0x08, &gs_stLoadNodeMainCharacter, 1);
    MNC_fn_vLoad(&p_stNodeMainCharacter->hPrevBrotherDyn, _xAddress + 0x0C, &gs_stLoadNodeMainCharacter, 1);
    MNC_fn_vLoadReference(&p_stNodeMainCharacter->hFatherDyn, _xAddress + 0x10, &GAM_g_stLoadMainCharacterList);
    /* the list of the saved values leads to these */
    MNC_fn_vLoadPlace(&p_stNodeMainCharacter->hCharacter, _xAddress + 0x04);
}

/* tdstViewportManagement, 0x10 bytes */
static void fn_vLoadViewport(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstViewportManagement_ *p_stViewport = (struct tdstViewportManagement_ *)_p_vObject;

    /* never in the files: hTempCamera */
    MNC_fn_vLoad(&p_stViewport->hCamera, _xAddress + 0x00, &HIE_g_stLoadSuperObject, 1);
    MNC_fn_vLoad(&p_stViewport->p_stCamera, _xAddress + 0x08, &GLI_g_stLoadCamera, 1);
    p_stViewport->bValid = MNC_fn_ucRead(_xAddress + 0x0C);
}

/* tdstObjectType, 0x24 bytes */
static void fn_vLoadObjectType(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstObjectType_ *p_stObjectType = (struct tdstObjectType_ *)_p_vObject;

    MNC_fn_vLoadInside(&p_stObjectType->hFamilyType, _xAddress + 0x00, &gs_stLoadObjectTypeList, 1);
    MNC_fn_vLoadInside(&p_stObjectType->hModelType, _xAddress + 0x0C, &gs_stLoadObjectTypeList, 1);
    MNC_fn_vLoadInside(&p_stObjectType->hPersonalType, _xAddress + 0x18, &gs_stLoadObjectTypeList, 1);
}

/* LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn, 0xC bytes */
static void fn_vLoadObjectTypeList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn *p_stObjectTypeList = (struct LST2_tdstAnchorTotdhHandleToObjectTypeElementDyn *)_p_vObject;

    MNC_fn_vLoad(&p_stObjectTypeList->hFirstElementDyn, _xAddress + 0x00, &gs_stLoadObjectTypeElement, 1);
    MNC_fn_vLoad(&p_stObjectTypeList->hLastElementDyn, _xAddress + 0x04, &gs_stLoadObjectTypeElement, 1);
    p_stObjectTypeList->lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x08);
}

/* tdstObjectTypeElement, 0x14 bytes */
static void fn_vLoadObjectTypeElement(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstObjectTypeElement_ *p_stObjectTypeElement = (struct tdstObjectTypeElement_ *)_p_vObject;

    MNC_fn_vLoad(&p_stObjectTypeElement->hNextBrotherDyn, _xAddress + 0x00, &gs_stLoadObjectTypeElement, 1);
    MNC_fn_vLoad(&p_stObjectTypeElement->hPrevBrotherDyn, _xAddress + 0x04, &gs_stLoadObjectTypeElement, 1);
    MNC_fn_vLoadReference(&p_stObjectTypeElement->hFatherDyn, _xAddress + 0x08, &gs_stLoadObjectTypeList);
    MNC_fn_vLoadString(&p_stObjectTypeElement->szName, _xAddress + 0x0C);
    p_stObjectTypeElement->ucElementPriority = MNC_fn_ucRead(_xAddress + 0x10);
    p_stObjectTypeElement->ucPermanentId = MNC_fn_ucRead(_xAddress + 0x11);
}

/* tdstAlways, 0x1C bytes */
static void fn_vLoadAlways(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstAlways_ *p_stAlways = (struct tdstAlways_ *)_p_vObject;

    p_stAlways->ulMaxNumberOfAlways = MNC_fn_ulRead(_xAddress + 0x00);
    MNC_fn_vLoadInside(&p_stAlways->ALW_h_LstAlwaysModel, _xAddress + 0x04, &gs_stLoadAlwaysModelList, 1);
    MNC_fn_vLoad(&p_stAlways->d_stAlwaysSuperObject, _xAddress + 0x10, &HIE_g_stLoadSuperObject, p_stAlways->ulMaxNumberOfAlways);
    MNC_fn_vLoad(&p_stAlways->d_stAlwaysEngineObjectInit, _xAddress + 0x14, &GAM_g_stLoadEngineObject, p_stAlways->ulMaxNumberOfAlways);
    /* only their place, the game fills it */
    MNC_fn_xLoadPointers(&p_stAlways->d_hAlwaysGenerator, _xAddress + 0x18, p_stAlways->ulMaxNumberOfAlways);
}

/* LST2_tdstAnchorToALW_tdxHandleToModelListDyn, 0xC bytes */
static void fn_vLoadAlwaysModelList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct LST2_tdstAnchorToALW_tdxHandleToModelListDyn *p_stAlwaysModelList = (struct LST2_tdstAnchorToALW_tdxHandleToModelListDyn *)_p_vObject;

    MNC_fn_vLoad(&p_stAlwaysModelList->hFirstElementDyn, _xAddress + 0x00, &gs_stLoadAlwaysModel, 1);
    MNC_fn_vLoad(&p_stAlwaysModelList->hLastElementDyn, _xAddress + 0x04, &gs_stLoadAlwaysModel, 1);
    p_stAlwaysModelList->lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x08);
}

/* tdstAlwaysModelList, 0x14 bytes */
static void fn_vLoadAlwaysModel(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstAlwaysModelList_ *p_stAlwaysModel = (struct tdstAlwaysModelList_ *)_p_vObject;

    MNC_fn_vLoad(&p_stAlwaysModel->hNextBrotherDyn, _xAddress + 0x00, &gs_stLoadAlwaysModel, 1);
    MNC_fn_vLoad(&p_stAlwaysModel->hPrevBrotherDyn, _xAddress + 0x04, &gs_stLoadAlwaysModel, 1);
    MNC_fn_vLoadReference(&p_stAlwaysModel->hFatherDyn, _xAddress + 0x08, &gs_stLoadAlwaysModelList);
    p_stAlwaysModel->otObjectModelType = MNC_fn_lRead(_xAddress + 0x0C);
    MNC_fn_vLoad(&p_stAlwaysModel->p_stAlwaysObject, _xAddress + 0x10, &GAM_g_stLoadEngineObject, 1);
}
