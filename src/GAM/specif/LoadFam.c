/* GAM/Specif/LoadFam.c -- families, their states, animations and tables of objects from the image of an area */
#include "cpa_std.h"
#include "GAM/Family.h"
#include "GAM/ObjsTbls.h"
#include "GAM/PlayAnim/PlayEvts.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/Specif/LoadFam.h"
#include "GAM/Specif/LoadGam.h"
#include "MEC/Specif/LoadMec.h"
#include "PO/Specif/LoadPO.h"
#include "SND/Specif/LoadSnd.h"

static MNC_tdfnLoad fn_vLoadFamily;
static MNC_tdfnLoad fn_vLoadState;
static MNC_tdfnLoad fn_vLoadTransition;
static MNC_tdfnLoad fn_vLoadSubAnim;
static MNC_tdfnLoad fn_vLoadAnim3d;
static MNC_tdfnLoad fn_vLoadEvent;
static MNC_tdfnLoad fn_vLoadEventInTable;
static MNC_tdfnLoad fn_vLoadObjectsTable;
static MNC_tdfnLoad fn_vLoadObjectsTableElement;

const MNC_tdstLoader GAM_g_stLoadFamily = { "tdstFamilyList", fn_vLoadFamily, 0x44, sizeof(struct tdstFamilyList_) };
const MNC_tdstLoader GAM_g_stLoadState = { "tdstState", fn_vLoadState, 0x34, sizeof(struct tdstState_) };
static const MNC_tdstLoader gs_stLoadTransition = { "tdstTransition", fn_vLoadTransition, 0x10, sizeof(struct tdstTransition_) };
static const MNC_tdstLoader gs_stLoadSubAnim = { "tdstSubAnim", fn_vLoadSubAnim, 0x8, sizeof(struct tdstSubAnim_) };
static const MNC_tdstLoader gs_stLoadAnim3d = { "tdstAnim3d", fn_vLoadAnim3d, 0x10, sizeof(struct tdstAnim3d_) };
static const MNC_tdstLoader gs_stLoadEvent = { "tdstEvent", fn_vLoadEvent, 0xC, sizeof(struct tdstEvent_) };
static const MNC_tdstLoader gs_stLoadEventInTable = { "tdstEventInTable", fn_vLoadEventInTable, 0xC, sizeof(struct tdstEventInTable_) };
const MNC_tdstLoader GAM_g_stLoadObjectsTable = { "tdstObjectsTablesList", fn_vLoadObjectsTable, 0x10, sizeof(struct tdstObjectsTablesList_) };
static const MNC_tdstLoader gs_stLoadObjectsTableElement = { "tdstObjectsTableElement", fn_vLoadObjectsTableElement, 0x14, sizeof(struct tdstObjectsTableElement_) };

/* tdstFamilyList, 0x44 bytes */
static void fn_vLoadFamily(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstFamilyList_ *p_stFamily = (struct tdstFamilyList_ *)_p_vObject;

    MNC_fn_vLoad(&p_stFamily->hNextBrotherDyn, _xAddress + 0x00, &GAM_g_stLoadFamily, 1);
    MNC_fn_vLoad(&p_stFamily->hPrevBrotherDyn, _xAddress + 0x04, &GAM_g_stLoadFamily, 1);
    /* the fixed area has a list of its own to which only its family leads */
    MNC_fn_vLoad(&p_stFamily->hFatherDyn, _xAddress + 0x08, &GAM_g_stLoadFamilyList, 1);
    p_stFamily->otObjectFamilyType = MNC_fn_lRead(_xAddress + 0x0C);
    MNC_fn_vLoad(&p_stFamily->hForStateArray.hFirstElementSLk, _xAddress + 0x10, &GAM_g_stLoadState, 1);
    MNC_fn_vLoad(&p_stFamily->hForStateArray.hLastElementSLk, _xAddress + 0x14, &GAM_g_stLoadState, 1);
    p_stFamily->hForStateArray.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x18);
    MNC_fn_vLoad(&p_stFamily->hForSubAnimArray.hFirstElementSLk, _xAddress + 0x1C, &gs_stLoadSubAnim, 1);
    MNC_fn_vLoad(&p_stFamily->hForSubAnimArray.hLastElementSLk, _xAddress + 0x20, &gs_stLoadSubAnim, 1);
    p_stFamily->hForSubAnimArray.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x24);
    MNC_fn_vLoad(&p_stFamily->h_DefaultObjectsTable, _xAddress + 0x28, &GAM_g_stLoadObjectsTable, 1);
    MNC_fn_vLoad(&p_stFamily->hForObjectsTablesList.hFirstElementSLk, _xAddress + 0x2C, &GAM_g_stLoadObjectsTable, 1);
    MNC_fn_vLoad(&p_stFamily->hForObjectsTablesList.hLastElementSLk, _xAddress + 0x30, &GAM_g_stLoadObjectsTable, 1);
    p_stFamily->hForObjectsTablesList.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x34);
    MNC_fn_vLoad(&p_stFamily->hBoundingSphere, _xAddress + 0x38, &MNC_g_stLoadFloats, 4);
    p_stFamily->ulNumberOfChannels = MNC_fn_ulRead(_xAddress + 0x3C);
    p_stFamily->ucPriority = MNC_fn_ucRead(_xAddress + 0x40);
    p_stFamily->ucOptimized = MNC_fn_ucRead(_xAddress + 0x41);
    p_stFamily->ucStorageBank = MNC_fn_ucRead(_xAddress + 0x42);
    p_stFamily->ucProperties = MNC_fn_ucRead(_xAddress + 0x43);
}

/* tdstState, 0x34 bytes */
static void fn_vLoadState(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstState_ *p_stState = (struct tdstState_ *)_p_vObject;

    /* never in the files: hForProhibitArray.hFirstElementSLk, hForProhibitArray.hLastElementSLk, szLevelList,
       szAnimationSectionName */
    MNC_fn_vLoad(&p_stState->hNextBrotherSLk, _xAddress + 0x00, &GAM_g_stLoadState, 1);
    MNC_fn_vLoad(&p_stState->p_stAnim, _xAddress + 0x04, &gs_stLoadAnim3d, 1);
    MNC_fn_vLoad(&p_stState->hForTransitionArray.hFirstElementSLk, _xAddress + 0x08, &gs_stLoadTransition, 1);
    MNC_fn_vLoad(&p_stState->hForTransitionArray.hLastElementSLk, _xAddress + 0x0C, &gs_stLoadTransition, 1);
    p_stState->hForTransitionArray.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x10);
    p_stState->hForProhibitArray.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x1C);
    MNC_fn_vLoad(&p_stState->h_NextState, _xAddress + 0x20, &GAM_g_stLoadState, 1);
    DNM_fn_vLoadIdentityCard(&p_stState->h_LinkedMechanicsIdCard, _xAddress + 0x24);
    p_stState->ucRepeatAnimation = MNC_fn_ucRead(_xAddress + 0x30);
    p_stState->scSpeedAnim = (signed char)MNC_fn_ucRead(_xAddress + 0x31);
    p_stState->ucTransitionStatusFlag = MNC_fn_ucRead(_xAddress + 0x32);
    p_stState->ucCustomBits = MNC_fn_ucRead(_xAddress + 0x33);
}

/* tdstTransition, 0x10 bytes */
static void fn_vLoadTransition(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstTransition_ *p_stTransition = (struct tdstTransition_ *)_p_vObject;

    MNC_fn_vLoad(&p_stTransition->hNextBrotherSLk, _xAddress + 0x00, &gs_stLoadTransition, 1);
    MNC_fn_vLoad(&p_stTransition->h_TargetState, _xAddress + 0x04, &GAM_g_stLoadState, 1);
    MNC_fn_vLoad(&p_stTransition->h_StateToGo, _xAddress + 0x08, &GAM_g_stLoadState, 1);
    p_stTransition->ucLinkingType = MNC_fn_ucRead(_xAddress + 0x0C);
}

/* tdstSubAnim, 0x8 bytes */
static void fn_vLoadSubAnim(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstSubAnim_ *p_stSubAnim = (struct tdstSubAnim_ *)_p_vObject;

    MNC_fn_vLoad(&p_stSubAnim->hNextBrotherSLk, _xAddress + 0x00, &gs_stLoadSubAnim, 1);
    MNC_fn_vLoad(&p_stSubAnim->p_stSubAnim, _xAddress + 0x04, &gs_stLoadAnim3d, 1);
}

/* tdstAnim3d, 0x10 bytes */
static void fn_vLoadAnim3d(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstAnim3d_ *p_stAnim3d = (struct tdstAnim3d_ *)_p_vObject;

    /* never in the files: d_stMorphDataArray */
    p_stAnim3d->uwNumberOfFrames = MNC_fn_uwRead(_xAddress + 0x00);
    p_stAnim3d->ucFrameRate = MNC_fn_ucRead(_xAddress + 0x02);
    p_stAnim3d->ucMaxNumberOfElements = MNC_fn_ucRead(_xAddress + 0x03);
    p_stAnim3d->ucNumberOfEvents = MNC_fn_ucRead(_xAddress + 0x0E);
    MNC_fn_vLoad(&p_stAnim3d->d_stAnimEvent, _xAddress + 0x04, &gs_stLoadEvent, p_stAnim3d->ucNumberOfEvents);
    p_stAnim3d->uwNumOfA3dGENERAL = MNC_fn_uwRead(_xAddress + 0x0C);
    p_stAnim3d->ucFlagMergeAnim = MNC_fn_ucRead(_xAddress + 0x0F);
}

/* tdstEvent, 0xC bytes */
static void fn_vLoadEvent(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstEvent_ *p_stEvent = (struct tdstEvent_ *)_p_vObject;

    MNC_fn_vLoad(&p_stEvent->p_stfEventInTBL, _xAddress + 0x00, &gs_stLoadEventInTable, 1);
    p_stEvent->usEventNumberInTBL = MNC_fn_uwRead(_xAddress + 0x04);
    p_stEvent->uwFrameNumber = MNC_fn_uwRead(_xAddress + 0x06);
    p_stEvent->uwChannelNumber = MNC_fn_uwRead(_xAddress + 0x08);
    p_stEvent->uwIsLocalized = MNC_fn_uwRead(_xAddress + 0x0A);
}

/* tdstEventInTable, 0xC bytes */
static void fn_vLoadEventInTable(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstEventInTable_ *p_stEventInTable = (struct tdstEventInTable_ *)_p_vObject;

    p_stEventInTable->ucTypeOfEvent = MNC_fn_ucRead(_xAddress + 0x04);
    if (p_stEventInTable->ucTypeOfEvent == C_ucSOUND_EVENT)
        MNC_fn_vLoadInside(&p_stEventInTable->p_xEvent, _xAddress + 0x00, &SND_g_stLoadBlockEvent, 1);
    else
        p_stEventInTable->p_xEvent = (void *)MNC_fn_ulRead(_xAddress + 0x00);
    p_stEventInTable->ucPriority = MNC_fn_ucRead(_xAddress + 0x05);
    p_stEventInTable->ucFirstCall = MNC_fn_ucRead(_xAddress + 0x06);
    p_stEventInTable->ucPeriod = MNC_fn_ucRead(_xAddress + 0x07);
    p_stEventInTable->ulBinaryEventId = MNC_fn_ulRead(_xAddress + 0x08);
}

/* tdstObjectsTablesList, 0x10 bytes */
static void fn_vLoadObjectsTable(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstObjectsTablesList_ *p_stObjectsTable = (struct tdstObjectsTablesList_ *)_p_vObject;

    /* never in the files: hNextBrotherSLk, d_stInitObjectsTable */
    p_stObjectsTable->wNumberOfElement = MNC_fn_uwRead(_xAddress + 0x0C);
    MNC_fn_vLoad(&p_stObjectsTable->d_stObjectsTable, _xAddress + 0x04, &gs_stLoadObjectsTableElement, p_stObjectsTable->wNumberOfElement);
    p_stObjectsTable->wZDxUsed = MNC_fn_uwRead(_xAddress + 0x0E);
}

/* tdstObjectsTableElement, 0x14 bytes */
static void fn_vLoadObjectsTableElement(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstObjectsTableElement_ *p_stObjectsTableElement = (struct tdstObjectsTableElement_ *)_p_vObject;

    /* never in the files: p_stCustomZoom */
    p_stObjectsTableElement->wTypeOfTarget = MNC_fn_uwRead(_xAddress + 0x0C);
    switch (p_stObjectsTableElement->wTypeOfTarget)
    {
    case C_wTdO_PhysicalObject:
    case C_wTdO_Mirror:
        MNC_fn_vLoad(&p_stObjectsTableElement->h_Target, _xAddress + 0x04, &PO_g_stLoadPhysicalObject, 1);
        break;
    case C_wTdO_Event:
        MNC_fn_vLoad(&p_stObjectsTableElement->h_Target, _xAddress + 0x04, &gs_stLoadEventInTable, 1);
        break;
    }
    p_stObjectsTableElement->uwChannelNumber = MNC_fn_ulRead(_xAddress + 0x08);
    p_stObjectsTableElement->ucPhoneme = MNC_fn_ucRead(_xAddress + 0x0E);
    p_stObjectsTableElement->ucIntensity = MNC_fn_ucRead(_xAddress + 0x0F);
    p_stObjectsTableElement->ucExpression = MNC_fn_ucRead(_xAddress + 0x10);
    MNC_fn_vReadBytes(p_stObjectsTableElement->_pad11, _xAddress + 0x11, 3);
}
