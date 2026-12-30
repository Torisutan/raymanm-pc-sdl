#include "COL/COL.h"
#include <string.h>
#include "AI.h"
#include "AI/Specif/PC_Procedur.h"
#include "AI/Action.h"
#include "AI/ProtProc.h"
#include "AI/AI_Struc.h"
#include "AI/DsgMem.h"
#include "GAM.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Actions/StdGame.h"
#include "GLI/Specif/PC_Globals.h"
#include "AI/ProtVar.h"
#include "GAM/GameEng.h"
#include "AI/StrIntel.h"
#include "AI/EnumType.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GAM/Actions/CollSet.h"
#include "ERM/CpaError.h"
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "AI/DataRay2.h"
#include "AI/Procedur.h"
#include "AI/GSParam.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/PlayAnim.h"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ToolCam.h"
#include "AI/CAM_Tool.h"
#include "GAM/TYPECAM.H"
#include "SPO.h"
#include "GAM/Actions/MSMag.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MSPrtSrc.h"
#include "GAM/effect.h"
#include "GAM/Actions/MSSound.h"
#include "SND/sndtype.h"
#include "SND/sndreal.h"
#include "GAM/HitPts.h"
#include "GAM/Caps.h"
#include "GLI/Camera.h"
#include "GLI/light.h"
#include "GAM/Micros.h"
#include "MEC/MECPfm.h"
#include "AI/WPgraphe.h"
#include "GAM/Actions/MSlight.h"
#include "AI/CAM_Tool.h"
#include "GEO/GeoObj.h"
#include "MEC/DNMSurSt.h"
#include "MEC/MECTools.h"
#include "GMT/GmtFunct.h"
#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "MTH/MTH_flt.h"
#include "AI/ActTable.h"
#include "AI/Intell.h"
#include "MEC/MecBase.h"
#include "GAM/Clock.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Def.h"
#include "GAM/STRUCTUR/State.h"
#include "GAM/PlayAnim/Anim.h"
#include "GAM/MainChar.h"
#include "GAM/Family.h"
#include "GAM/Actions/Brain.h"
#include "FIL/Specif/PC_File.h"
#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieDef.h"
#include "GAM/Actions/3dData.h"
#include "AI/AITools.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH2D.h"
#include "GEO.h"
#include "POS.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtSyst.h"
#include "PRT/PointPrt.h"
#include "PRT/SegmtPrt.h"
#include "PRT/SprtPrt.h"
#include "AI/CFast.h"
#include "MGT/MGTProto.h"
#include "AI/AI_Erm.h"
#include "AI/AIMacros.h"
#include "GLI/watrplan.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "MEC.h"
#include "GAM/Objinit.h"
#include "GAM/ia_dnm.h"
#include "GAM/ObjsTbls.h"
#include "GAM/ChanList.h"
#include "GAM/Actions/3dData.h"
#include "AI/ActConst.h"
#include "AI/DsgMem.h"
#include "GLI/Material.h"
#include "AGO/AGO_pub.h"
#include "GAM/Edition.h"
#include "GAM/GamOpt.h"
#include "AI/GSParam.h"
#include "SND/sound3D.h"
#include "GAM/Basic.h"
#include "GAM/Actions/SectInfo.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Element.h"
#include "AI/AI_Struc.h"
#include "AI/List.h"
#include "GAM/PlayAnim.h"
#include "AI/CAM_Base.h"
#include "HIE/HieSpObj.h"
#include "RAY/Specif/PC_Light.h"
#include "SPO/HieExt.h"
#include "GAM/TextFrmt.h"
#include "MOR/MOR.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/InitRast.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/dnmdynam.h"
#include "GAM/Micros.h"
#include "SND/sndldbin.h"
#include "SND/Specif/PC_Sndldbin.h"
#include "MTH/MTH_Real.h"
#include "GAM/Specif/PC_SaveSlot.h"
#include "GLI/Memory.h"
#include "GLI/mater_st.h"
#include "AI/CAM_Shooter.h"
#include "AI/CAM_Proc.h"
#include "AGO/AGO.h"
#include "AI/AICommonTools.h"
#include "AI/CAM_Fnct.h"
#include "COL/IntersEd.h"
#include "GAM/MultiVP.h"

CAM_Shooter_CV stCamShooter_CV;
struct CAM_Shooter_ a_stCamShooter[4];

/* Rayman Arena, set by its command 640 */
static long  gs_lFastCamera = 0;
static float gs_xAlignDelay = 2000.0f;

struct tdstCineinfo_ *hCineInfo;

extern struct GMT_tdstCollideMaterial_ *g_hColMatHit;
extern struct HIE_tdstSuperObject_ *g_hSuperObjectHit;
int lInputAxisX;
int lInputAxisY;

extern void fn_InitCSH_Common(void);
float xMouseSensitivityFactor[4] = { 160000.0f, 90000.0f, 50000.0f, 30000.0f };
extern void CSH_fn_vReadInputs(struct CAM_Shooter_* pcs);
int bMovedCameraX;
int lInputAxisV;
int bMovedCameraY;
int lInputAxisZ;
int bMovedX;
int bMovedY;
extern MTH3D_tdstVector g_stCollideResultPoint;
extern MTH3D_tdstVector vVectorZ;
extern MTH3D_tdstVector g_stCollideResultVector;
extern float xCameraDelayAlign;
void fn_GetTheoreticalPosition_UsingRealPosition(MTH3D_tdstVector* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode);
void fn_GetTheoreticalPosition_UsingRefAxis(MTH3D_tdstVector* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode);
float fn_GetDistanceFromTheta(struct CAM_Shooter_* pcs);
void fn_PutCameraAgainstWall(struct CAM_Shooter_* pcs, MTH3D_tdstVector* p_vOrigin, float xDistanceToTarget);
void fn_CreateRaycastDirection(struct CAM_Shooter_* pcs, MTH3D_tdstVector* vRayCastDirection, MTH3D_tdstVector* vCentralSegment, MTH3D_tdstVector* p_vShift);
void fn_MarioMode_ComputeSpeeds(struct CAM_Shooter_* pcs);
void fn_MarioMode_UpdateTheta(struct CAM_Shooter_* pcs);
static void fn_MarioMode_ShiftTarget(struct CAM_Shooter_* pcs);
void fn_MarioMode_UpdateRefAxis(struct CAM_Shooter_* pcs);
void fn_MarioMode_UpdateAlignment(struct CAM_Shooter_* pcs);
void fn_MarioMode_ComputeCurrentTheta(struct CAM_Shooter_* pcs);
void fn_MarioMode_ApplyParameters(struct CAM_Shooter_* pcs);
void fn_MarioMode_UpdateViewFinder(struct CAM_Shooter_* pcs);
void fn_MarioMode_CheckCollision(struct CAM_Shooter_* pcs);

/* 0x004F9320 */
/* 0x004F9510 */
extern void fn_ChangeCameraVectorParameter(struct tdstCineinfo_* hCineInfo, tdeProcedureId eProcedureId, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stValue);
extern void fn_ChangeCameraRealParameter(struct tdstCineinfo_* hCineInfo, tdeProcedureId eProcedureId, int lTypeOfChange, int lChangingMode, float xValue);
extern unsigned char fn_BackMode(struct CAM_Shooter_ *pcs);
extern unsigned char fn_MarioMode(struct CAM_Shooter_ *pcs);
extern unsigned char fn_StrafeLockMode(struct CAM_Shooter_ *pcs);
extern void fn_ResetBooleans(struct CAM_Shooter_ *pcs);

#define CSH_M_hCineInfo(hPerso)	((hPerso)->hLinkedObject.p_stCharacter->h_Cineinfo)
#define CSH_M_SetFlag(uwFlags, lMode, uwFlag)	CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwFlags, &hCineInfo->hVisibility->uwFlags, &hCineInfo->hWork->uwFlags, 0, lMode, uwFlag)
#define CSH_M_SetFlagOnce(uwFlags, lMode, uwFlag)	CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwFlags, &hCineInfo->hVisibility->uwFlags, &hCineInfo->hWork->uwFlags, 1, lMode, uwFlag)

extern void CAM_fn_vChangeARealParameter(struct tdstCineinfo_* _hCineInfo, float* _p_xInitialValue, float* _p_xCurrentValue, float* _p_xVisibilityValue, float* _p_xWorkValue, int _lTypeOfChange, int _lChangingMode, float _xValue);

/* 0x004F8930 */

/* 0x004F8C90 */

/* 0x004F90E0 */

/* 0x004F8930 */
tdstNodeInterpret* fn_p_BackMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uParam.lValue = (long)fn_BackMode(pcs);
    p_stValue->eType = 6;
    return p_stTree;
}

/* 0x004F8C90 */
tdstNodeInterpret* fn_p_MarioMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uParam.lValue = (long)fn_MarioMode(pcs);
    p_stValue->eType = 6;
    return p_stTree;
}

/* 0x004F90E0 */
tdstNodeInterpret* fn_p_StrafeLockMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stValue->uParam.lValue = (long)fn_StrafeLockMode(pcs);
    p_stValue->eType = 6;
    return p_stTree;
}
static __inline void CSH_vCheckRestart(struct CAM_Shooter_* pcs);
static __inline void CSH_vUpdateMouseAlpha(struct CAM_Shooter_* pcs);
void fn_ForceRefAxis(struct tdstCineinfo_* hCineInfo, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stMin, MTH3D_tdstVector* p_stMax);
void fn_ForcePosition(struct CAM_Shooter_* pcs, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stVector);
int fn_IsInComport(HIE_tdstSuperObject* hPerso, tdstComport* p_stComport);
void fn_ChangeTarget(struct tdstCineinfo_* hCineInfo, HIE_tdstSuperObject* hTarget);
static __inline void fn_InitBackMode(struct CAM_Shooter_* pcs);
void fn_BackMode_UpdateTheta(struct CAM_Shooter_* pcs);
void fn_BackMode_UpdateAlpha(struct CAM_Shooter_* pcs);
void fn_FastAlign(struct CAM_Shooter_* pcs);
void fn_BackMode_CheckCollision(struct CAM_Shooter_* pcs);
void fn_LimitDistanceByTheta(struct CAM_Shooter_* pcs);
void fn_BackMode_UpdateViewFinder(struct CAM_Shooter_* pcs);
void fn_BackMode_UpdateViewFinder_Mouse(struct CAM_Shooter_* pcs);
void fn_BackMode_RaiseShiftPos(struct CAM_Shooter_* pcs);
void fn_GetTheoreticalPosition_UsingTarget(MTH3D_tdstVector* p_vPos, struct CAM_Shooter_* pcs);
static __inline void fn_InitMarioMode(struct CAM_Shooter_* pcs);
static __inline void fn_InitStrafeLockMode(struct CAM_Shooter_* pcs);

/* 0x004F8490 */
tdstNodeInterpret* fn_p_InitCamShooter(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hCamera;
    tdstGetSetParam stValue;
    struct CAM_Shooter_* pcs;
    DNM_tdstDynamics* p_stDynamic;

    eProcedureId = (p_stTree - 1)->uParam.ulValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    pcs->hCineInfo = hCineInfo;
    pcs->pCamera = hCamera;
    pcs->vCameraPosition = (MTH3D_tdstVector*)&pcs->pCamera->hGlobalMatrix->stTransformMatrix.stCol_3;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pTargetActor = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pTargetSkin = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->iViewFinderIconId = stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->bMouseDriven = stValue.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->bAutoAim = stValue.uParam.lValue;
    pcs->pTargetActor_position = (MTH3D_tdstVector*)&pcs->pTargetActor->hGlobalMatrix->stTransformMatrix.stCol_3;
    if (pcs->pTargetActor->hLinkedObject.p_stCharacter->h_Dynam != NULL
        && (p_stDynamic = fn_p_stDynamGetDynamics(pcs->pTargetActor->hLinkedObject.p_stCharacter->h_Dynam)) != NULL)
        pcs->pTargetActor_speed = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stPreviousSpeed;
    else
    {
        pcs->pTargetActor_speed->xX = 0.0f;
        pcs->pTargetActor_speed->xY = 0.0f;
        pcs->pTargetActor_speed->xZ = 0.0f;
    }
    pcs->vStartProjectilePosition.xX = -0.5f;
    pcs->vStartProjectilePosition.xY = 0.0f;
    pcs->vStartProjectilePosition.xZ = 1.4f;
    pcs->iOldInputAxisZ = 0;
    pcs->lInputState = 0;
    pcs->xAlpha_User = 0.0f;
    pcs->iNumberOfMainActors = 0;
    pcs->vCollisionDirectionV.xY = 0.0f;
    pcs->vCollisionDirectionV.xX = 0.0f;
    pcs->vCollisionDirectionH.xZ = 0.0f;
    pcs->p_stViewport = &g_stEngineStructure.a_stViewportAttr[hCineInfo->hCurrent->eTypeOfViewport];
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 1)
    {
        pcs->xViewFinderWidth_2 = 4.0f;
        pcs->xViewFinderHeight_2 = 1.3333334f * pcs->xViewFinderWidth_2;
        pcs->iViewportIndex = 0;
    }
    else
    {
        pcs->xViewFinderWidth_2 = 6.0f;
        pcs->xViewFinderHeight_2 = 1.3333334f * pcs->xViewFinderWidth_2;
        pcs->iViewportIndex = hCineInfo->hCurrent->eTypeOfViewport + 1;
    }
    fn_InitCSH_Common();
    fn_ResetBooleans(pcs);
    return p_stTree;
}

/* 0x004F8690 */
tdstNodeInterpret* fn_p_InitBackMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitBackMode(pcs);
    pcs->iMode = 1;
    return p_stTree;
}

/* 0x004F8980 */
tdstNodeInterpret* fn_p_InitMarioMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitMarioMode(pcs);
    pcs->iMode = 2;
    return p_stTree;
}

/* 0x004F8CE0 */
tdstNodeInterpret* fn_p_InitStrafeLockMode(HIE_tdstSuperObject* hCamera, tdstNodeInterpret* p_stTree)
{
    struct CAM_Shooter_* pcs;

    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    fn_InitStrafeLockMode(pcs);
    pcs->iMode = 3;
    return p_stTree;
}

/* 0x004F9130 */
tdstNodeInterpret* fn_p_GetMainActorComports(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hCamera;
    tdstGetSetParam stValue;
    struct CAM_Shooter_* pcs;

    eProcedureId = (p_stTree - 1)->uParam.ulValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Wait = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Run = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Hang = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Climb = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Reborn = (struct tdstComport_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pcs->pMAComport_Fall = (struct tdstComport_*)stValue.uParam.ulValue;
    return p_stTree;
}

/* 0x004F9210 */
tdstNodeInterpret* fn_p_GetViewFinderDistance(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hCamera;
    struct CAM_Shooter_* pcs;
    MTH3D_tdstVector vTemp;

    eProcedureId = (p_stTree - 1)->uParam.ulValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    MTH3D_M_vSubVector(&vTemp, &pcs->vViewFinderPosition, pcs->pTargetActor_position);
    p_stValue->uParam.xValue = MTH3D_M_xNormVector(&vTemp);
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

/* 0x004F92E0 */
tdstNodeInterpret* fn_p_GetViewFinderVMT(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    stCamShooter_CV.hVMTViewFinder_white = (struct GLI_tdstMaterial_*)stValue.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    stCamShooter_CV.hVMTViewFinder_red = (struct GLI_tdstMaterial_*)stValue.uParam.ulValue;

    return p_stTree;
}

/* 0x004F9320 */
tdstNodeInterpret* fn_p_RegisterDesignVar(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;
    unsigned char iCSVarId;
    struct CAM_Shooter_* pCamShooter;
    unsigned char ucVarId;
    AI_tdstMind* p_stMind;
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hCamera;
    HIE_tdstSuperObject* p_stResultOwnerPerso;

    eProcedureId = (p_stTree - 1)->uParam.ulValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = CSH_M_hCineInfo(hCamera);
    pCamShooter = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    iCSVarId = stValue.uParam.ucValue;
    if (p_stTree->eType == 2)
    {
        p_stTree++;
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree, &p_stResultOwnerPerso);
    }
    else
        p_stResultOwnerPerso = p_SuperObjPerso;
    p_stMind = p_stResultOwnerPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    ucVarId = p_stTree->uParam.ucValue;
    p_stTree++;

    switch (eProcedureId)
    {
    case eProc_RegisterIntegerVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->aiExternDsgVarInt[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_RegisterVectorVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->avExternDsgVarVector[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_RegisterPersoVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->apExternDsgVarPerso[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_RM621:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->abExternDsgVarBoolean[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    case eProc_RegisterFloatVar:
        if (iCSVarId >= 0 && iCSVarId < 5)
            pCamShooter->axExternDsgVarFloat[iCSVarId] = (long)M_GetDsgVarAddr(p_stMind, ucVarId);
        break;
    }
    return p_stTree;
}

/* 0x004F9510 */
tdstNodeInterpret* fn_p_AddMainActor(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;
    HIE_tdstSuperObject* pMainActor;
    struct CAM_Shooter_* pcs;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pMainActor = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
    hCineInfo = CSH_M_hCineInfo(p_SuperObjPerso);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    if (fn_bIsValidObject(pMainActor) && pcs->iNumberOfMainActors < 4)
    {
        pcs->apMainActors[pcs->iNumberOfMainActors] = pMainActor;
        pcs->apMainActorSkins[pcs->iNumberOfMainActors] = NULL;
        pcs->iNumberOfMainActors++;
    }
    return p_stTree;
}

/* 0x004F9590 */
tdstNodeInterpret* fn_p_RemoveMainActor(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    int bFound = 0;
    int k;
    tdstGetSetParam stValue;
    HIE_tdstSuperObject* pMainActor;
    struct CAM_Shooter_* pcs;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pMainActor = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
    hCineInfo = CSH_M_hCineInfo(p_SuperObjPerso);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    for (k = 0; k < pcs->iNumberOfMainActors; k++)
    {
        if (pcs->apMainActors[k] == pMainActor)
            bFound = 1;
        if (bFound && k < 3)
        {
            pcs->apMainActors[k] = pcs->apMainActors[k + 1];
            pcs->apMainActorSkins[k] = pcs->apMainActorSkins[k + 1];
        }
    }
    if (bFound)
        pcs->iNumberOfMainActors--;
    return p_stTree;
}

/* Rayman Arena, 0x00516DC0 */
tdstNodeInterpret* fn_p_SetFastCamera(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    gs_lFastCamera = stValue.uParam.lValue;
    gs_xAlignDelay = gs_lFastCamera ? 500.0f : 2000.0f;
    return p_stTree;
}

/* Rayman Arena, 0x00516D20 */
tdstNodeInterpret* fn_p_SetMainActorSkin(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue;
    HIE_tdstSuperObject* pSkin;
    struct CAM_Shooter_* pcs;
    long lIndex;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    pSkin = fn_h_StandardGameGetSuperObject(stValue.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lIndex = stValue.uParam.lValue;
    hCineInfo = CSH_M_hCineInfo(p_SuperObjPerso);
    pcs = &a_stCamShooter[hCineInfo->hCurrent->eTypeOfViewport];
    if (fn_bIsValidObject(pSkin) && lIndex >= 0 && lIndex < pcs->iNumberOfMainActors)
        pcs->apMainActorSkins[lIndex] = pSkin;
    return p_stTree;
}

/* 0x004F9640 */
void fn_InitCSH_Common(void)
{
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        stCamShooter_CV.xTheta_Init = 0.4f;
        stCamShooter_CV.xTheta_Init_mario = 0.4f;
        stCamShooter_CV.xTheta_Init_Climb = 0.6f;
        stCamShooter_CV.xDistMax_Init = 6.0f;
        stCamShooter_CV.xDistMax_Init_mario = 7.0f;
        stCamShooter_CV.xDistMax_Init_Climb = 8.0f;
        stCamShooter_CV.xDistMax_Init_Swim = 6.0f;
    }
    else
    {
        stCamShooter_CV.xTheta_Init = 0.2f;
        stCamShooter_CV.xTheta_Init_mario = 0.27f;
        stCamShooter_CV.xTheta_Init_Climb = 0.6f;
        stCamShooter_CV.xDistMax_Init = 8.3f;
        stCamShooter_CV.xDistMax_Init_mario = 9.0f;
        stCamShooter_CV.xDistMax_Init_Climb = 12.0f;
        stCamShooter_CV.xDistMax_Init_Swim = 8.3f;
    }
    stCamShooter_CV.xMouseFactorY = xMouseSensitivityFactor[1];
    stCamShooter_CV.xMouseFactorX = xMouseSensitivityFactor[1];
    stCamShooter_CV.vViewFinderRedIconUV1.xX = 0.627f; stCamShooter_CV.vViewFinderRedIconUV1.xY = 0.0f; stCamShooter_CV.vViewFinderRedIconUV1.xZ = 0.0f;
    stCamShooter_CV.vViewFinderRedIconUV2.xX = 0.75f; stCamShooter_CV.vViewFinderRedIconUV2.xY = 0.125f; stCamShooter_CV.vViewFinderRedIconUV2.xZ = 0.0f;
    stCamShooter_CV.vViewFinderWhiteIconUV1.xX = 0.502f; stCamShooter_CV.vViewFinderWhiteIconUV1.xY = 0.0f; stCamShooter_CV.vViewFinderWhiteIconUV1.xZ = 0.0f;
    stCamShooter_CV.vViewFinderWhiteIconUV2.xX = 0.625f; stCamShooter_CV.vViewFinderWhiteIconUV2.xY = 0.125f; stCamShooter_CV.vViewFinderWhiteIconUV2.xZ = 0.0f;
}

/* 0x004F9770 */
void fn_ChangeCameraVectorParameter(struct tdstCineinfo_* hCineInfo, tdeProcedureId eProcedureId, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stValue)
{
    MTH3D_tdstVector* p_vWorkVectorValue;
    MTH3D_tdstVector* p_vVisibilityVectorValue;
    MTH3D_tdstVector* p_vCurrentVectorValue;
    MTH3D_tdstVector* p_vInitialVectorValue;

    p_vInitialVectorValue = NULL;
    p_vCurrentVectorValue = NULL;
    p_vVisibilityVectorValue = NULL;
    p_vWorkVectorValue = NULL;

    switch (eProcedureId)
    {
    case eProc_Cam_ChangeShiftTarget:
        p_vInitialVectorValue = &hCineInfo->hInit->stShiftTarget;
        p_vCurrentVectorValue = &hCineInfo->hCurrent->stShiftTarget;
        p_vVisibilityVectorValue = &hCineInfo->hVisibility->stShiftTarget;
        p_vWorkVectorValue = &hCineInfo->hWork->stShiftTarget;
        break;
    case eProc_Cam_ChangeShiftPos:
        p_vInitialVectorValue = &hCineInfo->hInit->stShiftPos;
        p_vCurrentVectorValue = &hCineInfo->hCurrent->stShiftPos;
        p_vVisibilityVectorValue = &hCineInfo->hVisibility->stShiftPos;
        p_vWorkVectorValue = &hCineInfo->hWork->stShiftPos;
        break;
    }

    CAM_fn_vChangeAVectorParameter(hCineInfo, p_vInitialVectorValue, p_vCurrentVectorValue, p_vVisibilityVectorValue, p_vWorkVectorValue, lTypeOfChange, lChangingMode, p_stValue);
}

/* 0x004F97E0 */
void fn_ChangeCameraRealParameter(struct tdstCineinfo_* hCineInfo, tdeProcedureId eProcedureId, int lTypeOfChange, int lChangingMode, float xValue)
{
    float* p_xWorkValue;
    float* p_xVisibilityValue;
    float* p_xCurrentValue;
    float* p_xInitialValue;

    p_xInitialValue = NULL;
    p_xCurrentValue = NULL;
    p_xVisibilityValue = NULL;
    p_xWorkValue = NULL;

    switch (eProcedureId)
    {
    case eProc_Cam_ChangeDistMin:
        p_xInitialValue = &hCineInfo->hInit->xDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMin;
        p_xWorkValue = &hCineInfo->hWork->xDistMin;
        break;
    case eProc_Cam_ChangeDistMax:
        p_xInitialValue = &hCineInfo->hInit->xDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMax;
        p_xWorkValue = &hCineInfo->hWork->xDistMax;
        break;
    case eProc_Cam_ChangeBoundDistMin:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMin;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMin;
        break;
    case eProc_Cam_ChangeBoundDistMax:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMax;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMax;
        break;
    case eProc_Cam_ChangeAngleAlpha:
        p_xInitialValue = &hCineInfo->hInit->xAngleAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleAlpha;
        break;
    case eProc_Cam_ChangeAngleShiftAlpha:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftAlpha;
        break;
    case eProc_Cam_ChangeAngleTheta:
        p_xInitialValue = &hCineInfo->hInit->xAngleTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleTheta;
        break;
    case eProc_Cam_ChangeAngleShiftTheta:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftTheta;
        break;
    case eProc_Cam_ChangeLinearSpeed:
        p_xInitialValue = &hCineInfo->hInit->xLinearSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearSpeed;
        break;
    case eProc_Cam_ChangeLinearIncreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xLinearIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearIncreaseSpeed;
        break;
    case eProc_Cam_ChangeLinearDecreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xLinearDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearDecreaseSpeed;
        break;
    case eProc_Cam_ChangeAngularSpeed:
        p_xInitialValue = &hCineInfo->hInit->xAngularSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularSpeed;
        break;
    case eProc_Cam_ChangeAngularIncreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xAngularIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularIncreaseSpeed;
        break;
    case eProc_Cam_ChangeAngularDecreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xAngularDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularDecreaseSpeed;
        break;
    case eProc_Cam_ChangeTargetSpeed:
        p_xInitialValue = &hCineInfo->hInit->xTargetSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetSpeed;
        break;
    case eProc_Cam_ChangeTargetIncreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xTargetIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetIncreaseSpeed;
        break;
    case eProc_Cam_ChangeTargetDecreaseSpeed:
        p_xInitialValue = &hCineInfo->hInit->xTargetDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetDecreaseSpeed;
        break;
    case eProc_Cam_ChangeFocal:
        p_xInitialValue = &hCineInfo->hInit->xFocal;
        p_xCurrentValue = &hCineInfo->hCurrent->xFocal;
        p_xVisibilityValue = &hCineInfo->hVisibility->xFocal;
        p_xWorkValue = &hCineInfo->hWork->xFocal;
        break;
    }

    CAM_fn_vChangeARealParameter(hCineInfo, p_xInitialValue, p_xCurrentValue, p_xVisibilityValue, p_xWorkValue, lTypeOfChange, lChangingMode, xValue);
}

/* 0x004F9760 */
void fn_GetPositionOnViewport(MTH3D_tdstVector* p_st2D, MTH3D_tdstVector* p_st3D, struct GLD_tdstViewportAttributes_* p_stViewport)
{
    fn_vGetViewportCoordinates(p_st2D, p_st3D, p_stViewport);
}

/* 0x004F9A60 */
void fn_ForceRefAxis(struct tdstCineinfo_* hCineInfo, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stMin, MTH3D_tdstVector* p_stMax)
{
    if (lChangingMode == 1)
    {
        MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisY, p_stMin);
        MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisZ, p_stMax);
    }
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, lTypeOfChange, lChangingMode, 0x4000);
}

/* 0x004F9AD0 */
void fn_ResetBooleans(struct CAM_Shooter_* pcs)
{
    pcs->bIsBot = pcs->bRaiseCamera = pcs->bSideCollision = pcs->bStartAlignCamera = pcs->bVerticalCollision = pcs->bWasClimbing = pcs->bFastAlign = pcs->bIsJumpFalling = pcs->bLowCeiling = pcs->bObstacleCollision = pcs->bAlignCamera = pcs->bAutoAlign = pcs->bCollision = pcs->bCollisionAlign = 0;
}

/* 0x004F9B30 */
void fn_ForcePosition(struct CAM_Shooter_* pcs, int lTypeOfChange, int lChangingMode, MTH3D_tdstVector* p_stVector)
{
    if (lChangingMode == 1)
    {
        MTH3D_M_vCopyVector(&pcs->hCineInfo->stForcePosition, p_stVector);
    }
    CAM_fn_vSetResetInternalFlag(pcs->hCineInfo, &pcs->hCineInfo->hCurrent->uwIAFlags, &pcs->hCineInfo->hVisibility->uwIAFlags, &pcs->hCineInfo->hWork->uwIAFlags, lTypeOfChange, lChangingMode, 0x2000);
}

/* 0x004F9BA0 */
int fn_IsInComport(HIE_tdstSuperObject* hPerso, tdstComport* p_stComport)
{
    AI_tdstMind* p_stMind = hPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;

    if (p_stMind->p_stIntelligence)
        return p_stMind->p_stIntelligence->p_stCurrentComport == p_stComport;
    return 0;
}

/* 0x004F9BD0 */
void fn_ChangeTarget(struct tdstCineinfo_* hCineInfo, HIE_tdstSuperObject* hTarget)
{
    hCineInfo->hCurrent->hSuperObjectTargeted = hTarget;
    hCineInfo->hVisibility->hSuperObjectTargeted = hTarget;
    hCineInfo->hWork->hSuperObjectTargeted = hTarget;
    CAM_fn_vUpdateTargetPosition(hCineInfo);
}

static __inline void CSH_vCheckRestart(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDistance;

    if (*(char*)pcs->abExternDsgVarBoolean[3])
    {
        MTH3D_M_vSubVector(&vDistance, pcs->pTargetActor_position, (MTH3D_tdstVector*)pcs->avExternDsgVarVector[1]);
        if (MTH3D_M_xNormVector(&vDistance) < 1.0f)
        {
            CAM_fn_vInitCompleteCineinfo(hCineInfo);
            fn_ChangeTarget(hCineInfo, pcs->pTargetActor);
            switch (pcs->iMode)
            {
            case 3:
                fn_InitStrafeLockMode(pcs);
                break;
            case 2:
                fn_InitMarioMode(pcs);
                break;
            case 1:
                fn_InitBackMode(pcs);
                break;
            }
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
            fn_ForceRefAxis(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);
            pcs->ulAlignDelayTime = 0;
            *(char*)pcs->abExternDsgVarBoolean[3] = 0;
        }
    }
}

void CSH_fn_vReadInputs(struct CAM_Shooter_* pcs)
{
    lInputAxisX = *(int*)pcs->aiExternDsgVarInt[0];
    lInputAxisY = *(int*)pcs->aiExternDsgVarInt[1];
    lInputAxisV = pcs->bIsBot ? 0 : *(int*)pcs->aiExternDsgVarInt[2];
    lInputAxisZ = *(int*)pcs->aiExternDsgVarInt[3];
    bMovedX = lInputAxisX < -25 || lInputAxisX > 25;
    bMovedY = lInputAxisY < -25 || lInputAxisY > 25;
    if (pcs->bMouseDriven)
    {
        bMovedCameraX = lInputAxisV != 0;
        bMovedCameraY = lInputAxisZ != 0;
    }
    else
    {
        bMovedCameraX = lInputAxisV < -25 || lInputAxisV > 25;
        bMovedCameraY = lInputAxisZ < -25 || lInputAxisZ > 25;
    }
}

static __inline void CSH_vUpdateMouseAlpha(struct CAM_Shooter_* pcs)
{
    float xDelta;

    if (bMovedCameraX)
    {
        if (lInputAxisV < 0)
            xDelta = (double)lInputAxisV / stCamShooter_CV.xMouseFactorX * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        else
            xDelta = (double)lInputAxisV / stCamShooter_CV.xMouseFactorX * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        pcs->xAlpha_User -= xDelta;
        if (pcs->xAlpha_User > 1.0f)
            pcs->xAlpha_User = 1.0f;
        else if (pcs->xAlpha_User < -1.0f)
            pcs->xAlpha_User = -1.0f;
    }
}

/* 0x004F9C00 */
unsigned char fn_BackMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vPos;

    CSH_vCheckRestart(pcs);

    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);

    CSH_fn_vReadInputs(pcs);
    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;

    if (fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_Climb;
        if (!pcs->bWasClimbing)
        {
            pcs->bWasClimbing = 1;
            pcs->ulDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
            pcs->bStartAlignCamera = 1;
        }
        else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 1000)
        {
            if (MTH3D_M_xNormVector(pcs->pTargetActor_speed) < 0.1f)
            {
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 8.0f);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 1.0f);
            }
            else
            {
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 16.0f);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 2.0f);
            }
        }
    }
    else if (pcs->bWasClimbing)
    {
        pcs->bWasClimbing = 0;
        pcs->ulDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax_Default = pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
    }
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 1000 && fn_bCollideWithGround(pcs->pTargetSkin))
    {
        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_Climb;
        pcs->xDistMax_Default = pcs->xDistMax = stCamShooter_CV.xDistMax_Init_Climb;
    }
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulDelayTime < 2000
             && fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Wait))
    {
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 16.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 1.0f);
    }

    fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    fn_ForceRefAxis(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);

    fn_CollisionRayCast(pcs->pCamera, pcs->vCameraPosition, &vVectorZ, 0);
    MTH3D_M_vCopyVector(&pcs->vCeilingCollisionPoint, &g_stCollideResultPoint);

    fn_BackMode_UpdateTheta(pcs);

    if (fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Hang) || fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        if (pcs->bMouseDriven)
            CSH_vUpdateMouseAlpha(pcs);
        else
            fn_BackMode_UpdateAlpha(pcs);
    }
    else
        pcs->xAlpha_User = 0.0f;

    if (pcs->bMouseDriven)
        fn_BackMode_UpdateViewFinder_Mouse(pcs);
    else
        fn_BackMode_UpdateViewFinder(pcs);

    pcs->xTheta_Current = pcs->xTheta_User;

    if (!pcs->bMouseDriven)
        fn_FastAlign(pcs);

    fn_BackMode_CheckCollision(pcs);
    fn_LimitDistanceByTheta(pcs);
    fn_BackMode_RaiseShiftPos(pcs);

    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMin, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMax, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, pcs->xAlpha_User);

    if (pcs->bMouseDriven && MTH_M_xAbs((double)lInputAxisV) > 400.0f)
    {
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 290.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 290.0f);
        fn_GetTheoreticalPosition_UsingTarget(&vPos, pcs);
        fn_ForcePosition(pcs, 1, 1, &vPos);
    }

    return 0;
}

/* 0x004FA260 */
static __inline void fn_InitBackMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vShiftPos;

    fn_ResetBooleans(pcs);
    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CSH_M_SetFlag(uwIAFlags, 1, 0x80);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x4);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 0, 1, 35.7f);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x1);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x10);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x8);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x2);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x20);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x40);
    CSH_M_SetFlag(uwIAFlags, 1, 8);
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 0, 1, &vShiftPos);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, 0.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, 56.0f);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    pcs->xDeltaTheta_User = 0.0f;
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    pcs->hWaterGMT = (struct GMT_tdstGameMaterial_*)stCamShooter_CV.hVMTViewFinder_white;
}

/* 0x004FA4E0 */
void fn_BackMode_UpdateTheta(struct CAM_Shooter_* pcs)
{
    double xDelta, xTheta;
    int bReset;

    bReset = *(char*)pcs->abExternDsgVarBoolean[2];
    if (bMovedCameraY && (lInputAxisZ <= 0 || MTH3D_M_bIsNullVector(&pcs->vCeilingCollisionPoint)) && !bReset)
    {
        if (pcs->bMouseDriven)
            xDelta = -((double)lInputAxisZ / stCamShooter_CV.xMouseFactorY * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime);
        else if (lInputAxisZ < 0)
        {
            xDelta = (double)(lInputAxisZ + 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 11000.0);
            xDelta = -(xDelta * xDelta);
        }
        else
        {
            xDelta = (double)(lInputAxisZ - 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 11000.0);
            xDelta = xDelta * xDelta;
        }
        /* retail: neither sum is rounded before its next use */
        pcs->xDeltaTheta_User = xTheta = pcs->xDeltaTheta_User - xDelta;
        pcs->xTheta_User = xTheta = xTheta + pcs->xTheta_Default;
        if (xTheta > pcs->xTheta_Max)
        {
            pcs->xTheta_User = pcs->xTheta_Max;
            pcs->xDeltaTheta_User = pcs->xTheta_Max - pcs->xTheta_Default;
        }
        else if (pcs->xTheta_User < pcs->xTheta_Min)
        {
            pcs->xTheta_User = pcs->xTheta_Min;
            pcs->xDeltaTheta_User = pcs->xTheta_Min - pcs->xTheta_Default;
        }
    }
    else if (bReset)
    {
        pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
        pcs->xDeltaTheta_User = 0.0f;
    }
    pcs->iOldInputAxisZ = lInputAxisZ;
}

/* 0x004FA6A0 */
void fn_BackMode_UpdateAlpha(struct CAM_Shooter_* pcs)
{
    double xDelta;

    if (!bMovedCameraX)
        pcs->xAlpha_User = 0.0f;
    else
    {
        if (lInputAxisV < 0)
        {
            xDelta = (double)(lInputAxisV + 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 13000.0);
            xDelta = -(xDelta * xDelta);
        }
        else
        {
            xDelta = (double)(lInputAxisV - 12) * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 13000.0);
            xDelta = xDelta * xDelta;
        }
        pcs->xAlpha_User -= xDelta;
        if (pcs->xAlpha_User > 1.0f)
            pcs->xAlpha_User = 1.0f;
        else if (pcs->xAlpha_User < -1.0f)
            pcs->xAlpha_User = -1.0f;
    }
}

/* 0x004FA760 */
void fn_FastAlign(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vSighting;
    double xAngle;
    double xDist;

    fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
    pcs->xTargetAngle = fn_xAngleVectorXOY(&pcs->vCameraSighting, &vSighting);
    xAngle = MTH_M_xAbs(pcs->xTargetAngle);
    if (xAngle > 0.2
        && !fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Hang)
        && !fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->bFastAlign = 1;
        pcs->xFastAlign_StartDistance = pcs->xDistMax;
    }
    if (pcs->bFastAlign)
    {
        if (GAM_g_eEdition == GAM_eRaymanArena) /* 0x005180F3 */
        {
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 180.0f);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 180.0f);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 1, 1, 180.0f);
            CSH_M_SetFlagOnce(uwIAFlags, 1, C_IAFlags_NoDynSpeed);
        }
        else
        {
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 180.0f);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 80.0f);
            CSH_M_SetFlag(uwDNMFlags, 0, 4);
        }
        CSH_M_SetFlag(uwDNMFlags, 1, 8);
        if (xAngle > 1.5707964f)
        {
            xDist = (xAngle - 1.5707964f) * 0.63661975f;
            xDist = 6.0f + xDist * ((double)pcs->xFastAlign_StartDistance - 6.0f);
            if (xDist < pcs->xDistMax)
                pcs->xDistMax = xDist;
        }
        else if (xAngle > 0.2)
        {
            xDist = (xAngle - 1.5707964f) * 0.63661975f;
            xDist = 6.0f + xDist * ((double)pcs->xDistMax_Default - 6.0f);
            if (xDist < pcs->xDistMax)
                pcs->xDistMax = xDist;
        }
        else
            pcs->bFastAlign = 0;
    }
}

/* 0x004FA950 */
void fn_BackMode_CheckCollision(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector vCameraDistance;
    MTH3D_tdstVector vOrigin;
    MTH3D_tdstVector vHorizon;
    MTH3D_tdstVector vCollidePoint;
    MTH3D_tdstVector vTemp;
    float xNorm;
    double xDist;

    xNorm = pcs->xDistMax;
    MTH3D_M_vMulScalarVector(&vCameraDistance, xNorm, &pcs->vCameraSighting);
    vOrigin.xX = pcs->pTargetActor_position->xX;
    vOrigin.xY = pcs->pTargetActor_position->xY;
    vOrigin.xZ = pcs->pTargetActor_position->xZ + 1.5;
    vCollidePoint.xX = 0.0f;
    vCollidePoint.xY = 0.0f;
    vCollidePoint.xZ = 0.0f;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vHorizon, 0.7f, &vHorizon);
    MTH3D_M_vSubVector(&vDir, &vHorizon, &vCameraDistance);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 0);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (pcs->hWaterGMT)
        {
            if (g_hColMatHit != pcs->hWaterGMT->hCollideMaterial)
            {
                MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &vHorizon);
                MTH3D_M_vSubVector(&vTemp, &vTemp, &vOrigin);
                xDist = MTH3D_M_xNormVector(&vTemp);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
                }
            }
        }
        else
        {
            MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &vHorizon);
            MTH3D_M_vSubVector(&vTemp, &vTemp, &vOrigin);
            xDist = MTH3D_M_xNormVector(&vTemp);
            if (xDist < xNorm)
            {
                xNorm = xDist;
                MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
            }
        }
    }
    MTH3D_M_vNegVector(&vHorizon, &vHorizon);
    MTH3D_M_vSubVector(&vDir, &vHorizon, &vCameraDistance);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 0);
    if (!MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
    {
        if (pcs->hWaterGMT)
        {
            if (g_hColMatHit != pcs->hWaterGMT->hCollideMaterial)
            {
                MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &vHorizon);
                MTH3D_M_vSubVector(&vTemp, &vTemp, &vOrigin);
                xDist = MTH3D_M_xNormVector(&vTemp);
                if (xDist < xNorm)
                {
                    xNorm = xDist;
                    MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
                }
            }
        }
        else
        {
            MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &vHorizon);
            MTH3D_M_vSubVector(&vTemp, &vTemp, &vOrigin);
            xDist = MTH3D_M_xNormVector(&vTemp);
            if (xDist < xNorm)
            {
                xNorm = xDist;
                MTH3D_M_vCopyVector(&vCollidePoint, &g_stCollideResultPoint);
            }
        }
    }
    if (!MTH3D_M_bIsNullVector(&vCollidePoint))
    {
        xNorm -= 0.6f;
        if (xNorm < 1.3f)
            xNorm = 1.3f;
        MTH3D_M_vSubVector(&vCollidePoint, &vCollidePoint, &vHorizon);
        pcs->xDistMax = xNorm;
        if (xNorm < 2.0f)
        {
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 4);
            CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, 1, 1, 0x20);
        }
    }
}

/* 0x004FB010 */
void fn_LimitDistanceByTheta(struct CAM_Shooter_* pcs)
{
    double xDist;

    if (!fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Climb)
        && !fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Hang)
        && pcs->xTheta_Current < pcs->xTheta_Default)
    {
        xDist = ((double)pcs->xTheta_Current - pcs->xTheta_Min) / ((double)pcs->xTheta_Default - pcs->xTheta_Min) * ((double)pcs->xDistMax_Default - 3.0f) + 3.0f;
        if (xDist < pcs->xDistMax)
            pcs->xDistMax = xDist;
    }
}

/* the actor aimed at: in Rayman Arena (0x005173B0) the main actor with the skin that is hit, or none */
static HIE_tdstSuperObject* fn_pGetAimedActor(struct CAM_Shooter_* pcs, HIE_tdstSuperObject* pHit)
{
    int i;

    if (GAM_g_eEdition == GAM_eRaymanM)
        return pHit;
    for (i = 0; i < pcs->iNumberOfMainActors; i++)
    {
        if (pcs->apMainActorSkins[i] == pHit)
            return pcs->apMainActors[i];
    }
    return NULL;
}

/* 0x004FB0A0 */
void fn_BackMode_UpdateViewFinder(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector v2D;
    MTH3D_tdstVector vOrigin;
    MTH3D_tdstVector vIcon;
    int bLocked;

    bLocked = 0;
    fn_GetPersoSighting(&vDir, pcs->pTargetActor);
    vDir.xZ = pcs->xTheta_Default - pcs->xTheta_User;
    MTH3D_M_vAddVector(&vOrigin, pcs->pTargetActor_position, &vVectorZ);
    MTH3D_M_vMulScalarVector(&vDir, 200.0f / MTH3D_M_xNormVector(&vDir), &vDir);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, 2);
    if (g_hSuperObjectHit)
    {
        if (g_hSuperObjectHit->ulTypeOfLinkedObject == 2 && g_hSuperObjectHit != pcs->pTargetSkin)
        {
            bLocked = 1;
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
            pcs->vViewFinderPosition.xZ += 1.0f;
            *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = fn_pGetAimedActor(pcs, g_hSuperObjectHit);
        }
        else
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
        }
    }
    else
    {
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }

    if (!bLocked && GAM_g_eEdition == GAM_eRaymanArena)
        *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = NULL;
    fn_GetPositionOnViewport(&v2D, &pcs->vViewFinderPosition, pcs->p_stViewport);
    MTH3D_M_vCopyVector(&vIcon, &v2D);
    v2D.xX -= pcs->xViewFinderWidth_2;
    v2D.xY -= pcs->xViewFinderHeight_2;
    vIcon.xX += pcs->xViewFinderWidth_2;
    vIcon.xY += pcs->xViewFinderHeight_2;
    MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vOrigin);
    MTH3D_M_vMulScalarVector((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], MTH3D_M_xInvNormVector(&vDir), &vDir);
    if (bLocked)
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
    }
    else
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_white);
    }
}

/* 0x004FB390 */
void fn_BackMode_UpdateViewFinder_Mouse(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vTemp;
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector v2D;
    MTH3D_tdstVector vIcon;
    MTH3D_tdstVector vOrigin;
    MTH3D_tdstVector vHit;
    MTH3D_tdstVector vCenter;
    MTH3D_tdstVector vNormal;
    unsigned char bBack;
    float xT;
    float xMinDist;
    double xDist;
    int bLocked;
    int i;

    bLocked = 0;
    vDir.xX = pcs->vCameraSighting.xX;
    vDir.xY = pcs->vCameraSighting.xY;
    vDir.xZ = 0.0f;
    vDir.xZ = fn_xAngleVectorVertical(&pcs->vCameraSighting, &vDir) + pcs->xTheta_Default;
    MTH3D_M_vAddVector(&vOrigin, pcs->pTargetActor_position, &vVectorZ);
    MTH3D_M_vMulScalarVector(&vDir, 200.0f / MTH3D_M_xNormVector(&vDir), &vDir);
    if (GAM_g_eEdition == GAM_eRaymanArena)
        *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = NULL;
    fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, pcs->bAutoAim ? 2 : 0);
    if (g_hSuperObjectHit)
    {
        if (g_hSuperObjectHit->ulTypeOfLinkedObject == 2 && g_hSuperObjectHit != pcs->pTargetSkin)
        {
            bLocked = 1;
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
            pcs->vViewFinderPosition.xZ += 1.0f;
            *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = fn_pGetAimedActor(pcs, g_hSuperObjectHit);
        }
        else
        {
            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
            if (!pcs->bAutoAim)
            {
                MTH3D_M_vSubVector(&vTemp, &vOrigin, &g_stCollideResultPoint);
                xMinDist = MTH3D_M_xNormVector(&vTemp);
                for (i = 0; i < pcs->iNumberOfMainActors; i++)
                {
                    MTH3D_M_vAddVector(&vCenter, (MTH3D_tdstVector*)&pcs->apMainActors[i]->hGlobalMatrix->stTransformMatrix.stCol_3, &vVectorZ);
                    if (INT_fn_bIntersectSemiAxeWithSphere(&vOrigin, &vDir, &vCenter, 2.0f, &bBack, &xT, &vHit, &vNormal))
                    {
                        MTH3D_M_vSubVector(&vTemp, &vOrigin, &vHit);
                        xDist = MTH3D_M_xNormVector(&vTemp);
                        if (xDist < xMinDist)
                        {
                            xMinDist = xDist;
                            bLocked = 1;
                            MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &vHit);
                            *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = pcs->apMainActors[i];
                        }
                    }
                }
            }
        }
    }
    else
    {
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }

    fn_GetPositionOnViewport(&v2D, &pcs->vViewFinderPosition, pcs->p_stViewport);
    MTH3D_M_vSubVector(&vTemp, &v2D, &pcs->v2DViewFinderPosition);
    if (MTH3D_M_xNormVector(&vTemp) > 3.0f)
    {
        MTH3D_M_vCopyVector(&pcs->v2DViewFinderPosition, &v2D);
    }
    else
    {
        MTH3D_M_vMulScalarVector(&vTemp, 0.5f, &vTemp);
        if (MTH3D_M_xNormVector(&vTemp) < 0.5)
        {
            MTH3D_M_vCopyVector(&pcs->v2DViewFinderPosition, &v2D);
        }
        else
        {
            MTH3D_M_vAddVector(&pcs->v2DViewFinderPosition, &pcs->v2DViewFinderPosition, &vTemp);
        }
    }

    MTH3D_M_vCopyVector(&vIcon, &pcs->v2DViewFinderPosition);
    v2D.xX -= pcs->xViewFinderWidth_2;
    v2D.xY -= pcs->xViewFinderHeight_2;
    vIcon.xX += pcs->xViewFinderWidth_2;
    vIcon.xY += pcs->xViewFinderHeight_2;
    MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vOrigin);
    MTH3D_M_vMulScalarVector((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], MTH3D_M_xInvNormVector(&vDir), &vDir);
    if (bLocked)
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
    }
    else
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_white);
    }
}

/* 0x004FB9B0 */
void fn_BackMode_RaiseShiftPos(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vShift;

    if (pcs->xDistMax < 4.0f && (GAM_g_eEdition == GAM_eRaymanM || pcs->vNormalCollision.xZ > 0.0f)) /* 0x0051931A */
    {
        vShift.xX = hCineInfo->hCurrent->stShiftPos.xX;
        vShift.xY = hCineInfo->hCurrent->stShiftPos.xY;
        vShift.xZ = hCineInfo->hCurrent->stShiftPos.xZ + (4.0 - pcs->xDistMax) * (float)(1.0f / 3.0f);
        fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 1, 1, &vShift);
    }
}

/* 0x004FBA20 */
void fn_GetTheoreticalPosition_UsingTarget(MTH3D_tdstVector* p_vPos, struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector vHorizon;

    MTH3D_M_vAddVector(p_vPos, pcs->pTargetActor_position, &hCineInfo->hWork->stShiftPos);
    fn_GetPersoNegativeSighting(&vDir, pcs->pTargetActor);
    fn_GetPersoHorizon(&vHorizon, pcs->pTargetActor);
    MTH3D_M_vMulScalarVector(&vDir, pcs->xDistMax, &vDir);
    fn_RotateVectorByAngle(&vDir, pcs->xTheta_Current, &vHorizon);
    fn_RotateVectorByAngle(&vDir, pcs->xAlpha_User, &vVectorZ);
    MTH3D_M_vAddVector(p_vPos, p_vPos, &vDir);
}

/* 0x004FBB10 */
static __inline void fn_InitMarioMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vShiftPos;

    fn_ResetBooleans(pcs);
    CSH_M_SetFlag(uwIAFlags, 0, 0x80);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x4);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x1);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x10);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x8);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x2);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x20);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularIncreaseSpeed, 0, 1, 0.5f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularDecreaseSpeed, 0, 1, 0.5f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearIncreaseSpeed, 0, 1, 5.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearDecreaseSpeed, 0, 1, 0.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, 24.0f);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 0, 1, 24.0f);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x40);
    CSH_M_SetFlag(uwIAFlags, 1, 8);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, 0.0f);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 4.5f;
    }
    else
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 3.0f;
    }
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 0, 1, &vShiftPos);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_mario;
    pcs->xTheta_Min = -0.6f;
    pcs->xTheta_Max = 1.3f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_mario;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    pcs->bIsBot = *(char*)pcs->abExternDsgVarBoolean[4];
}

/* 0x004FBE00 */
void fn_GetTheoreticalPosition_UsingRealPosition(MTH3D_tdstVector* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode)
{
    double xNorm;
    MTH3D_tdstVector* p_vShift;
    MTH3D_tdstVector vCenter;
    MTH3D_tdstVector vDiff;
    MTH3D_tdstVector vHorizon;

    if (iMode == 0)
        p_vShift = &hCineInfo->hCurrent->stShiftPos;
    else
        p_vShift = &hCineInfo->hWork->stShiftPos;
    MTH3D_M_vAddVector(&vCenter, pcs->pTargetActor_position, p_vShift);
    MTH3D_M_vSubVector(&vDiff, pcs->vCameraPosition, &vCenter);
    vDiff.xZ = 0.0f;
    xNorm = MTH3D_M_xNormVector(&vDiff);
    if (xNorm == 0.0f)
    {
        MTH3D_M_vCopyVector(vTPosition, pcs->vCameraPosition);
        return;
    }
    MTH3D_M_vMulScalarVector(&vDiff, pcs->xDistMax / xNorm, &vDiff);
    fn_GetPersoNegativeSighting(&vHorizon, pcs->pCamera);
    vHorizon.xZ = 0.0f;
    fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
    MTH3D_M_vMulScalarVector(&vHorizon, MTH3D_M_xQuickInvNormVector(&vHorizon), &vHorizon);
    fn_RotateVectorByAngle(&vDiff, pcs->bObstacleCollision ? pcs->xTheta_Imposed : pcs->xTheta_User, &vHorizon);
    MTH3D_M_vAddVector(vTPosition, &vCenter, &vDiff);
}

/* 0x004FC040 */
void fn_GetTheoreticalPosition_UsingRefAxis(MTH3D_tdstVector* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode)
{
    MTH3D_tdstVector* p_vShift;
    MTH3D_tdstVector vCenter;
    MTH3D_tdstVector vDiff;
    MTH3D_tdstVector vHorizon;

    if (iMode == 0)
        p_vShift = &hCineInfo->hCurrent->stShiftPos;
    else
        p_vShift = &hCineInfo->hWork->stShiftPos;
    MTH3D_M_vAddVector(&vCenter, pcs->pTargetActor_position, p_vShift);
    MTH3D_M_vMulScalarVector(&vDiff, pcs->xDistMax, &pcs->vRefAxis);
    MTH3D_M_vCopyVector(&vHorizon, &pcs->vRefAxis);
    fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
    fn_RotateVectorByAngle(&vDiff, pcs->xTheta_User, &vHorizon);
    MTH3D_M_vAddVector(vTPosition, &vCenter, &vDiff);
}

/* 0x004FC160 */
float fn_GetDistanceFromTheta(struct CAM_Shooter_* pcs)
{
    double xDist;

    if (pcs->xTheta_User < pcs->xTheta_Default)
        xDist = ((double)pcs->xTheta_User - pcs->xTheta_Min) * (pcs->xDistMax_Default - 4.5) / ((double)pcs->xTheta_Default - pcs->xTheta_Min) + 4.5;
    else
        xDist = ((double)pcs->xTheta_User - pcs->xTheta_Max) * ((double)pcs->xDistMax_Default - 2.0f) / ((double)pcs->xTheta_Default - pcs->xTheta_Max) + 2.0f;
    if (xDist > pcs->xDistMax_Default)
        xDist = pcs->xDistMax_Default;
    return xDist;
}

/* 0x004FC1F0 */
void fn_PutCameraAgainstWall(struct CAM_Shooter_* pcs, MTH3D_tdstVector* p_vOrigin, float xDistanceToTarget)
{
    MTH3D_tdstVector vRayCast;
    MTH3D_tdstVector vTemp;
    MTH3D_tdstVector vHorizon;
    double xFactor;
    double xAngle;
    double xTheoreticalDistance;
    float xNewTheta;
    static float xMultiplier = 1.0f;

    xAngle = MTH_M_xAbs(fn_xAngleVectorVertical(&pcs->vNormalCollision, &vVectorZ));
    if (xAngle < 0.7853982f || xAngle > 2.3561945f)
    {
        pcs->xDistMax = xDistanceToTarget;
        pcs->xTheta_Imposed = pcs->xTheta_User;
    }
    else
    {
        xTheoreticalDistance = (double)pcs->xDistMax_Default + 0.6f;
        xFactor = (xTheoreticalDistance - xDistanceToTarget) / (float)xTheoreticalDistance;
        if (xFactor < 0.0f)
            xFactor = 0.0f;
        else
            xFactor *= xMultiplier;
        xNewTheta = (1.0 - pcs->xTheta_Default) * xFactor + pcs->xTheta_Default;
        if (xNewTheta > 1.0f)
            xNewTheta = 1.0f;
        pcs->xTheta_Imposed = xNewTheta;
        MTH3D_M_vCopyVector(&vRayCast, &pcs->vRayCastDirection);
        vRayCast.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&vRayCast))
            fn_GetPersoNegativeSighting(&vRayCast, pcs->pTargetActor);
        MTH3D_M_vMulScalarVector(&vRayCast, (float)xTheoreticalDistance / MTH3D_M_xNormVector(&vRayCast), &vRayCast);
        MTH3D_M_vCopyVector(&vHorizon, &pcs->vRefAxis);
        fn_RotateVectorByAngle(&vHorizon, -1.5707964f, &vVectorZ);
        fn_RotateVectorByAngle(&vRayCast, xNewTheta, &vHorizon);
        fn_CollisionRayCast(pcs->pCamera, &pcs->vRayCastOrigin, &vRayCast, 0);
        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
            pcs->xDistMax = pcs->xDistMax_Default;
        else
        {
            MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, &pcs->vRayCastOrigin);
            pcs->xDistMax = xAngle = MTH3D_M_xNormVector(&vTemp) - 0.6f;
            if (xAngle < pcs->xDistMax_Default)
            {
                pcs->bObstacleCollision = 1;
                if (pcs->xDistMax < 1.0f)
                    pcs->xDistMax = 1.0f;
            }
            else
                pcs->xDistMax = pcs->xDistMax_Default;
        }
    }
}

/* 0x004FC510 */
void fn_CreateRaycastDirection(struct CAM_Shooter_* pcs, MTH3D_tdstVector* vRayCastDirection, MTH3D_tdstVector* vCentralSegment, MTH3D_tdstVector* p_vShift)
{
    MTH3D_tdstVector vTemp;
    double xNorm;

    MTH3D_M_vCopyVector(vRayCastDirection, vCentralSegment);
    if ((xNorm = MTH3D_M_xNormVector(vRayCastDirection)) != 0.0f)
    {
        MTH3D_M_vMulScalarVector(vRayCastDirection, pcs->xDistMax_Default / xNorm + 0.6f, vRayCastDirection);
    }
    else
    {
        fn_GetPersoNegativeSighting(&vTemp, pcs->pCamera);
        MTH3D_M_vMulScalarVector(vRayCastDirection, (double)pcs->xDistMax_Default + 0.6f, &vTemp);
    }
}

static __inline void CSH_vCheckClimb(struct CAM_Shooter_* pcs)
{
    float xSpeed;

    if (fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
    {
        pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_Climb;
        if (!pcs->bWasClimbing)
        {
            pcs->bWasClimbing = 1;
            pcs->bStartAlignCamera = 1;
        }
    }
    else
    {
        pcs->bWasClimbing = 0;
        if (pcs->bLowCeiling)
        {
            CSH_M_SetFlagOnce(uwIAFlags, 1, C_IAFlags_NoDynSpeed);
            pcs->xTheta_Default = 0.1f;
            bMovedCameraY = 0;
        }
        else if (!fn_bCollideWithGround(pcs->pTargetSkin) && pcs->pTargetActor_speed->xZ < -0.2 && !fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
        {
            CSH_M_SetFlagOnce(uwIAFlags, 1, C_IAFlags_NoDynSpeed);
            CSH_M_SetFlagOnce(uwDNMFlags, 1, 0x20);
            CSH_M_SetFlagOnce(uwDNMFlags, 1, 2);
            xSpeed = MTH3D_M_xNormVector(pcs->pTargetActor_speed) * 1.1;
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, xSpeed);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 1, 1, xSpeed);
        }
        else
            pcs->bRaiseCamera = 0;
    }
}

static __inline void CSH_vComputeTargetAngle(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vSighting;

    fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
    pcs->xTargetAngle = fn_xAngleVectorXOY(&pcs->vCameraSighting, &vSighting);
}

static __inline void CSH_vLimitDistance(struct CAM_Shooter_* pcs)
{
    float xDist;

    xDist = fn_GetDistanceFromTheta(pcs);
    if (xDist < pcs->xDistMax)
        pcs->xDistMax = xDist;
}

/* 0x004FC5D0 */
unsigned char fn_MarioMode(struct CAM_Shooter_* pcs)
{
    float xAngularSpeed;

    CSH_vCheckRestart(pcs);
    if (*(char*)pcs->abExternDsgVarBoolean[0] && !pcs->bIsBot)
        return 3;

    CSH_fn_vReadInputs(pcs);
    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init_mario;
    pcs->xTheta_Min = -0.6f;
    pcs->xTheta_Max = 1.3f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init_mario;
    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    fn_MarioMode_ComputeSpeeds(pcs);
    CSH_vCheckClimb(pcs);
    CSH_vComputeTargetAngle(pcs);
    if (GAM_g_eEdition == GAM_eRaymanArena)
        fn_MarioMode_ShiftTarget(pcs);
    if (!gs_lFastCamera)
        fn_MarioMode_UpdateTheta(pcs);
    if (!pcs->bAlignCamera)
        fn_MarioMode_UpdateRefAxis(pcs);
    if (fn_bCollideWithGround(pcs->pTargetSkin) && MTH_M_xAbs(pcs->xTargetAngle) > (GAM_g_eEdition == GAM_eRaymanArena ? 1.9634954f : 1.5707964f))
        CSH_M_SetFlagOnce(uwIAFlags, 1, C_IAFlags_NoDynSpeed);
    fn_GetTheoreticalPosition_UsingRefAxis(&pcs->vTheoreticalPosition, pcs, 0);
    fn_MarioMode_CheckCollision(pcs);
    fn_MarioMode_UpdateAlignment(pcs);
    fn_MarioMode_ComputeCurrentTheta(pcs);
    CSH_vLimitDistance(pcs);
    fn_MarioMode_ApplyParameters(pcs);
    if (GAM_g_eEdition == GAM_eRaymanM || !pcs->bFastAlign) /* 0x0051A324 */
    {
        xAngularSpeed = MTH_M_xSqrt((double)pcs->xDistMax * 0.1f) * 3.5;
        if (xAngularSpeed > 3.5 || bMovedCameraX || bMovedCameraY)
            xAngularSpeed = 3.5f;
        else if (xAngularSpeed < 1.0f)
            xAngularSpeed = 1.0f;
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 0, 1, xAngularSpeed);
    }
    fn_MarioMode_UpdateViewFinder(pcs);
    MTH3D_M_vCopyVector(&pcs->vOldPosition, pcs->vCameraPosition);
    MTH3D_M_vCopyVector(&pcs->vOldCameraSighting, &pcs->vCameraSighting);
    return 0;
}

/* 0x004FCB50 */
void fn_MarioMode_ComputeSpeeds(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vHorizon;
    MTH3D_tdstVector vVertical;
    float xSpeedX;
    float xSpeedY;

    if (bMovedCameraX)
    {
        if (lInputAxisV < 0)
            xSpeedX = (double)(lInputAxisV + 25);
        else
            xSpeedX = (double)(lInputAxisV - 25);
    }
    else
        xSpeedX = 0.0f;
    if (bMovedCameraY)
    {
        if (lInputAxisZ < 0)
            xSpeedY = (double)(25 - lInputAxisZ);
        else
            xSpeedY = (double)(-25 - lInputAxisZ);
    }
    else
        xSpeedY = 0.0f;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vHorizon, xSpeedX, &vHorizon);
    fn_GetPersoBanking(&vVertical, pcs->pCamera);
    MTH3D_M_vMulScalarVector(&vVertical, xSpeedY, &vVertical);
    MTH3D_M_vAddVector(&pcs->vProposedSpeed, &vHorizon, &vVertical);
    if (!MTH3D_M_bIsNullVector(&pcs->vProposedSpeed))
    {
        MTH3D_M_vMulScalarVector(&pcs->vProposedSpeed, MTH3D_M_xInvNormVector(&pcs->vProposedSpeed), &pcs->vProposedSpeed);
    }

    if (pcs->bAlignCamera)
    {
        fn_GetPersoHorizon(&pcs->vActualSpeed, pcs->pCamera);
        if (pcs->xTargetAngle > 0.0f)
        {
            MTH3D_M_vNegVector(&pcs->vActualSpeed, &pcs->vActualSpeed);
        }
    }
    else
    {
        if (GAM_g_eEdition == GAM_eRaymanArena) /* 0x0051A640: the turn of the view, not the way of the camera */
        {
            MTH3D_M_vSubVector(&pcs->vActualSpeed, &pcs->vOldCameraSighting, &pcs->vCameraSighting);
        }
        else
        {
            MTH3D_M_vSubVector(&pcs->vActualSpeed, pcs->vCameraPosition, &pcs->vOldPosition);
        }
        if (MTH3D_M_xNormVector(&pcs->vActualSpeed) > (GAM_g_eEdition == GAM_eRaymanArena ? 0.01 : 0.05))
        {
            MTH3D_M_vMulScalarVector(&pcs->vActualSpeed, MTH3D_M_xInvNormVector(&pcs->vActualSpeed), &pcs->vActualSpeed);
        }
        else
        {
            MTH3D_M_vNullVector(&pcs->vActualSpeed);
        }
    }
}

/* Rayman Arena, 0x0051AA50: shifts the target to the side the more the actor turns away from the view */
static void fn_MarioMode_ShiftTarget(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vShift;
    MTH3D_tdstVector vSighting;
    MTH3D_tdstVector vTemp;
    float xAngle;

    xAngle = MTH_M_xAbs(pcs->xTargetAngle);
    vShift.xX = 0.0f;
    if (gs_lFastCamera)
    {
        MTH3D_M_vSubVector(&vTemp, pcs->vCameraPosition, pcs->pTargetActor_position);
        fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
        xAngle = fn_xAngleVectorXOY(&vSighting, &vTemp);
        xAngle = MTH_M_xAbs(xAngle);
        if (xAngle >= 0.17453292f && xAngle <= 2.9670596f)
        {
            vShift.xY = (xAngle < 1.5707964f ? (double)xAngle - 0.7853982f : 2.6179938f - (double)xAngle) * MTH3D_M_xNormVector(pcs->pTargetActor_speed) * -0.63661975f;
            vShift.xZ = -0.5f;
        }
        else if (xAngle < 0.7853982f)
        {
            vShift.xY = 0.0f;
            vShift.xZ = -2.0f;
        }
        else
            return;
    }
    else if (xAngle > 0.7853982f && xAngle < 2.3561945f)
    {
        xAngle -= 1.5707964f;
        xAngle = MTH_M_xAbs(xAngle);
        vShift.xY = -((0.7853982f - (double)xAngle) * MTH3D_M_xNormVector(pcs->pTargetActor_speed)) * 0.5882352941176471;
        vShift.xZ = 0.0f;
    }
    else
        return;
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftTarget, 1, 1, &vShift);
}

/* 0x004FCE70 */
void fn_MarioMode_UpdateTheta(struct CAM_Shooter_* pcs)
{
    double xDelta;
    double xDefault;

    if (!pcs->bIsDigitalInput)
    {
        xDefault = pcs->xTheta_Default;
        if (!bMovedCameraY)
        {
            pcs->xDeltaTheta_User *= 0.5f;
            xDelta = pcs->xDeltaTheta_User;
            if (MTH_M_xAbs(xDelta) < 0.05)
            {
                pcs->xDeltaTheta_User = 0.0f;
                pcs->xTheta_User = xDefault;
            }
            else
                pcs->xTheta_User = xDelta + xDefault;
        }
        else
        {
            xDelta = (double)lInputAxisZ;
            if (xDelta < 0.0f)
                xDelta += 12.0f;
            else
                xDelta -= 12.0f;
            xDelta = xDelta * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime * (1.0 / 13000.0);
            pcs->xDeltaTheta_User = xDelta = pcs->xDeltaTheta_User - xDelta * MTH_M_xAbs(xDelta);
            pcs->xTheta_User = xDelta + xDefault;
        }
    }
    if (pcs->xTheta_User > pcs->xTheta_Max)
    {
        pcs->xTheta_User = pcs->xTheta_Max;
        pcs->xDeltaTheta_User = pcs->xTheta_Max - pcs->xTheta_Default;
    }
    else if (pcs->xTheta_User < pcs->xTheta_Min)
    {
        pcs->xTheta_User = pcs->xTheta_Min;
        pcs->xDeltaTheta_User = pcs->xTheta_Min - pcs->xTheta_Default;
    }
}

/* 0x004FCFB0 */
void fn_MarioMode_UpdateRefAxis(struct CAM_Shooter_* pcs)
{
    int lAxis;

    if (bMovedCameraX)
    {
        CSH_M_SetFlagOnce(uwIAFlags, 1, C_IAFlags_NoDynSpeed);
        CSH_M_SetFlagOnce(uwDNMFlags, 0, 4);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 1, 1, 6.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 67.0f);
        pcs->ulAlignDelayTime = 0;
        lAxis = (lInputAxisV > 0 ? lInputAxisV - 12 : lInputAxisV + 12);
        fn_RotateVectorByAngle(&pcs->vRefAxis, (double)lAxis * -0.000025 * g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime, &vVectorZ);
    }
    else if (!pcs->bSideCollision)
    {
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pCamera);
        pcs->vRefAxis.xZ = 0.0f;
        if (!MTH3D_M_bIsNullVector(&pcs->vRefAxis))
        {
            MTH3D_M_vMulScalarVector(&pcs->vRefAxis, MTH3D_M_xInvNormVector(&pcs->vRefAxis), &pcs->vRefAxis);
        }
        else
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    }
}

/* 0x004FD1A0 */
void fn_MarioMode_CheckCollision(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vSegment;
    MTH3D_tdstVector vRayCastDirection1;
    MTH3D_tdstVector vRayCastDirection2;
    MTH3D_tdstVector vOrigin;
    MTH3D_tdstVector vTemp;
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector vHorizon;
    MTH3D_tdstVector vOrigin1;
    MTH3D_tdstVector vOrigin2;
    float xAngle;
    double xAngleXOY;
    float xDist1;
    float xDist2;
    float xDistance;
    int bOk;
    unsigned char bOtherWall;
    int bWall;
    int bHit1;
    int bHit2;
    float xShift = GAM_g_eEdition == GAM_eRaymanArena ? 0.64350098f : 0.7853982f;

    MTH3D_M_vCopyVector(&vOrigin, pcs->pTargetActor_position);
    if (GAM_g_eEdition == GAM_eRaymanArena) /* 0x0051ACD7: from the shifted target */
    {
        MTH3D_M_vMulScalarVector(&vTemp, -hCineInfo->hWork->stShiftTarget.xY, &pcs->vCameraSighting);
        MTH3D_M_vAddVector(&vOrigin, &vOrigin, &vTemp);
    }
    vOrigin.xZ += (fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Hang) || fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Climb)) ? 3.5 : 1.5;
    if (pcs->bAlignCamera && !pcs->bObstacleCollision)
    {
        fn_GetTheoreticalPosition_UsingRealPosition(&vTemp, pcs, 0);
        MTH3D_M_vSubVector(&vSegment, &vTemp, &vOrigin);
    }
    else
    {
        MTH3D_M_vSubVector(&vSegment, &pcs->vTheoreticalPosition, &vOrigin);
    }

    if (!MTH3D_M_bIsNullVector(&pcs->vProposedSpeed))
    {
        MTH3D_M_vMulScalarVector(&vDir, MTH3D_M_xInvNormVector(&pcs->vProposedSpeed), &pcs->vProposedSpeed);
        bOk = 1;
    }
    else if (!MTH3D_M_bIsNullVector(&pcs->vActualSpeed))
    {
        MTH3D_M_vMulScalarVector(&vDir, MTH3D_M_xInvNormVector(&pcs->vActualSpeed), &pcs->vActualSpeed);
        bOk = 1;
    }
    else
    {
        MTH3D_M_vNullVector(&vDir);
        bOk = 0;
    }
    if (bOk)
        bOk = MTH_M_xAbs(MTH3D_M_xDotProductVector(&pcs->vCameraSighting, &vDir)) < 0.95;
    fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
    if (!pcs->bObstacleCollision && bOk)
    {
        pcs->iIndexSector = (long)((double)fn_xAngleVectorVertical(&vDir, &vHorizon) * 0.63661975f);
        xAngle = (double)pcs->iIndexSector * 1.5707964f;
        MTH3D_M_vCopyVector(&pcs->vCheckCollisionShift, &vHorizon);
        MTH3D_M_vCopyVector(&pcs->vCheckCollisionShift1, &vHorizon);
        if (xAngle >= 0.0f)
        {
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift, xAngle + xShift, &pcs->vCameraSighting);
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift1, xAngle - xShift, &pcs->vCameraSighting);
        }
        else
        {
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift, xAngle - xShift, &pcs->vCameraSighting);
            fn_RotateVectorByAngle(&pcs->vCheckCollisionShift1, xAngle + xShift, &pcs->vCameraSighting);
        }
    }
    if (GAM_g_eEdition == GAM_eRaymanArena && GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2) /* 0x0051B111 */
    {
        pcs->vCheckCollisionShift1.xZ *= 2.0f;
        pcs->vCheckCollisionShift.xZ *= 2.0f;
    }
    fn_CreateRaycastDirection(pcs, &vRayCastDirection1, &vSegment, &pcs->vCheckCollisionShift);
    fn_CreateRaycastDirection(pcs, &vRayCastDirection2, &vSegment, &pcs->vCheckCollisionShift1);

    MTH3D_M_vAddVector(&vOrigin1, &vOrigin, &pcs->vCheckCollisionShift);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin1, &vRayCastDirection1, 0);
    bHit1 = !MTH3D_M_bIsNullVector(&g_stCollideResultPoint);
    MTH3D_M_vSubVector(&vTemp, &vOrigin1, &g_stCollideResultPoint);
    xDist1 = MTH3D_M_xNormVector(&vTemp);
    MTH3D_M_vCopyVector(&pcs->vNormalCollision, &g_stCollideResultVector);
    MTH3D_M_vCopyVector(&pcs->vCollisionPoint, &g_stCollideResultPoint);

    MTH3D_M_vAddVector(&vOrigin2, &vOrigin, &pcs->vCheckCollisionShift1);
    fn_CollisionRayCast(pcs->pCamera, &vOrigin2, &vRayCastDirection2, 0);
    MTH3D_M_vSubVector(&vTemp, &vOrigin2, &g_stCollideResultPoint);
    xDist2 = MTH3D_M_xNormVector(&vTemp);
    bHit2 = !MTH3D_M_bIsNullVector(&g_stCollideResultPoint);
    pcs->bCollision = bHit1 || bHit2;
    if ((xDist1 > xDist2 || !bHit1) && bHit2)
    {
        MTH3D_M_vCopyVector(&pcs->vNormalCollision, &g_stCollideResultVector);
        MTH3D_M_vCopyVector(&pcs->vCollisionPoint, &g_stCollideResultPoint);
        MTH3D_M_vCopyVector(&pcs->vRayCastDirection, &vRayCastDirection2);
        MTH3D_M_vCopyVector(&pcs->vRayCastOrigin, &vOrigin2);
    }
    else
    {
        MTH3D_M_vCopyVector(&pcs->vRayCastOrigin, &vOrigin1);
        MTH3D_M_vCopyVector(&pcs->vRayCastDirection, &vRayCastDirection1);
    }

    if (pcs->bCollision)
    {
        MTH3D_M_vSubVector(&vTemp, &vOrigin, &pcs->vCollisionPoint);
        if (GAM_g_eEdition == GAM_eRaymanArena) /* 0x0051B4D8: measured along the view */
        {
            xAngle = 3.1415927f - (double)fn_xAngleVectorVertical(&pcs->vRayCastDirection, &pcs->vCameraSighting);
            xAngle = MTH_M_xAbs(xAngle);
            xDistance = MTH3D_M_xNormVector(&vTemp) * MTH_M_xCos(xAngle);
        }
        else
            xDistance = MTH3D_M_xNormVector(&vTemp);
        MTH3D_M_vAddVector(&vTemp, &pcs->vRayCastOrigin, &pcs->vRayCastDirection);
        MTH3D_M_vNegVector(&vRayCastDirection1, &pcs->vRayCastDirection);
        fn_CollisionRayCast(pcs->pCamera, &vTemp, &vRayCastDirection1, 0);
        bOtherWall = !MTH3D_M_bIsNullVector(&g_stCollideResultVector) && !MTH3D_M_bEqualVector(&pcs->vNormalCollision, &g_stCollideResultVector);
        if (bOtherWall)
        {
            if (!bMovedCameraX)
            {
                xAngle = MTH_M_xAbs(fn_xAngleVectorVertical(&pcs->vNormalCollision, &g_stCollideResultVector));
                xAngleXOY = MTH_M_xAbs(fn_xAngleVectorXOY(&pcs->vNormalCollision, &g_stCollideResultVector));
                bWall = (xAngle < 0.7853982f || xAngle > 2.3561945f) && xAngleXOY < 2.3561945f;
                if (bWall)
                {
                    if (MTH3D_M_xNormVector(pcs->pTargetActor_speed) > 0.1)
                    {
                        if (!pcs->bAlignCamera)
                            pcs->bStartAlignCamera = 1;
                        pcs->bObstacleCollision = 0;
                    }
                    else
                        fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                }
                else
                {
                    fn_xAngleVectorVertical(&g_stCollideResultVector, &vVectorZ);
                    MTH3D_M_vSubVector(&vTemp, &g_stCollideResultPoint, pcs->vCameraPosition);
                    if (lInputAxisZ > 25 || pcs->bObstacleCollision)
                        fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                    else
                    {
                        fn_GetPersoNegativeSighting(&vRayCastDirection1, pcs->pTargetActor);
                        MTH3D_M_vMulScalarVector(&vRayCastDirection1, pcs->xDistMax_Default, &vRayCastDirection1);
                        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vRayCastDirection1, 0);
                        if (MTH3D_M_bIsNullVector(&g_stCollideResultPoint))
                        {
                            if (!pcs->bAlignCamera)
                                pcs->bStartAlignCamera = 1;
                            pcs->bObstacleCollision = 0;
                        }
                        else
                            fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
                    }
                }
            }
            else
                fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
        }
        else
            fn_PutCameraAgainstWall(pcs, &vOrigin, xDistance);
    }
    else
        pcs->bObstacleCollision = 0;
}

/* 0x004FDD10 */
void fn_MarioMode_UpdateAlignment(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vSighting;

    if (bMovedX || bMovedY || bMovedCameraX || bMovedCameraY)
        pcs->ulAlignDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    else if (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - pcs->ulAlignDelayTime > gs_xAlignDelay || *(char*)pcs->abExternDsgVarBoolean[2])
    {
        pcs->ulAlignDelayTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
        pcs->bAutoAlign = 1;
        pcs->bStartAlignCamera = 1;
    }
    else if (fn_IsInComport(pcs->pTargetActor, pcs->pMAComport_Climb))
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);

    if (pcs->bStartAlignCamera)
    {
        if (!pcs->bAlignCamera)
        {
            pcs->bAlignCamera = 1;
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
        }
        fn_GetPersoNegativeSighting(&vSighting, pcs->pCamera);
        if (MTH_M_xAbs(fn_xAngleVectorXOY(&vSighting, &pcs->vRefAxis)) > 0.1 && !pcs->bSideCollision)
        {
            CSH_M_SetFlagOnce(uwIAFlags, 1, C_IAFlags_NoDynSpeed);
            CSH_M_SetFlagOnce(uwDNMFlags, 1, 8);
        }
        else
        {
            pcs->bAutoAlign = 0;
            pcs->bAlignCamera = 0;
            pcs->bStartAlignCamera = 0;
        }
    }
    else if (!bMovedCameraX && !pcs->bAlignCamera && (GAM_g_eEdition == GAM_eRaymanM || !pcs->bFastAlign))
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleShiftAlpha, 1, 1, 3.2f);
}

/* 0x004FDEF0 */
void fn_MarioMode_ComputeCurrentTheta(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDiff;
    MTH3D_tdstVector vFlat;

    if (!pcs->bVerticalCollision && !pcs->bObstacleCollision)
        pcs->xTheta_Current = pcs->xTheta_User;
    else
    {
        if (pcs->xTheta_User < pcs->xTheta_Default)
        {
            MTH3D_M_vAddVector(&vDiff, pcs->pTargetActor_position, &hCineInfo->hCurrent->stShiftPos);
            MTH3D_M_vSubVector(&vDiff, &pcs->vTheoreticalPosition, &vDiff);
            if (MTH3D_M_xNormVector(&vDiff) < 0.5)
            {
                MTH3D_M_vCopyVector(&vFlat, &vDiff);
                vFlat.xZ = 0.0f;
                pcs->xTheta_Current = fn_xAngleVectorVertical(&vDiff, &vFlat);
            }
            else
                pcs->xTheta_Current = (double)pcs->xTheta_Imposed + pcs->xTheta_User - pcs->xTheta_Default;
            if (pcs->xTheta_Current < 0.2f)
                pcs->xTheta_Current = 0.2f;
        }
        else if (pcs->xTheta_User > pcs->xTheta_Imposed)
            pcs->xTheta_Current = pcs->xTheta_User;
        else
            pcs->xTheta_Current = pcs->xTheta_Imposed;
        pcs->xTheta_Imposed = pcs->xTheta_Current;
    }
}

/* 0x004FE0B0 */
void fn_MarioMode_ApplyParameters(struct CAM_Shooter_* pcs)
{
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, pcs->xTheta_Current);
    fn_ForceRefAxis(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMin, 0, 1, pcs->xDistMax);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMax, 0, 1, pcs->xDistMax);
    if (MTH_M_xAbs(pcs->xDistMax - pcs->xOldDistMax) > 0.2 || pcs->bObstacleCollision)
    {
        CSH_M_SetFlagOnce(uwIAFlags, 1, C_IAFlags_NoDynSpeed);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 1, 1, 180.0f);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeTargetSpeed, 1, 1, 180.0f);
    }
    pcs->xOldDistMax = pcs->xDistMax;
}

/* 0x004FE1E0 */
void fn_MarioMode_UpdateViewFinder(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector v2D;
    MTH3D_tdstVector vIcon;
    MTH3D_tdstVector vOrigin;
    int bLocked;

    bLocked = 0;
    if (pcs->xTargetAngle < -1.5707964f || pcs->xTargetAngle > 1.5707964f)
    {
        AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vVectorZ.xX, &vVectorZ.xX, 0.0f, stCamShooter_CV.hVMTViewFinder_red);
        fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }
    else
    {
        fn_GetPersoSighting(&vDir, pcs->pTargetActor);
        vDir.xZ = pcs->xTheta_Default - pcs->xTheta_User;
        MTH3D_M_vCopyVector(&vOrigin, pcs->pTargetActor_position);
        vOrigin.xZ += 1.0f;
        MTH3D_M_vMulScalarVector(&vDir, 200.0f, &vDir);
        fn_CollisionRayCast(pcs->pCamera, &vOrigin, &vDir, gs_lFastCamera ? 1 : 2);
        if (g_hSuperObjectHit)
        {
            if (g_hSuperObjectHit->ulTypeOfLinkedObject == 2 && g_hSuperObjectHit != pcs->pTargetSkin)
            {
                bLocked = 1;
                MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_hSuperObjectHit->hGlobalMatrix->stTransformMatrix.stCol_3);
                pcs->vViewFinderPosition.xZ += 1.0f;
                *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = fn_pGetAimedActor(pcs, g_hSuperObjectHit);
            }
            else
            {
                MTH3D_M_vCopyVector(&pcs->vViewFinderPosition, &g_stCollideResultPoint);
            }
        }
        else
        {
            MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vOrigin, &vDir);
        }

        if (!bLocked && GAM_g_eEdition == GAM_eRaymanArena)
            *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[1] = NULL;
        fn_GetPositionOnViewport(&v2D, &pcs->vViewFinderPosition, pcs->p_stViewport);
        if (v2D.xX < -5.0f || v2D.xX > 105.0f || v2D.xY < 0.0f)
        {
            v2D.xX = -300.0f;
            v2D.xY = -300.0f;
            v2D.xZ = 0.0f;
            fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
        }
        else
        {
            MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vOrigin);
            MTH3D_M_vMulScalarVector((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], MTH3D_M_xInvNormVector(&vDir), &vDir);
        }
        MTH3D_M_vCopyVector(&vIcon, &v2D);
        v2D.xX -= pcs->xViewFinderWidth_2;
        v2D.xY -= pcs->xViewFinderHeight_2;
        vIcon.xX += pcs->xViewFinderWidth_2;
        vIcon.xY += pcs->xViewFinderHeight_2;
        if (bLocked)
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
        }
        else
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &v2D.xX, &vIcon.xX, 140.0f, stCamShooter_CV.hVMTViewFinder_white);
        }
    }
}

/* 0x004FE580 */
static __inline void fn_InitStrafeLockMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vShiftPos;
    MTH3D_tdstVector vTemp1;

    vShiftPos.xX = 0.0f;
    vShiftPos.xY = 0.0f;
    vShiftPos.xZ = 2.5f;
    CSH_M_SetFlag(uwIAFlags, 1, 0x80);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x4);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngularSpeed, 0, 1, gs_lFastCamera ? 60.0f : 5.7f);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x1);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x10);
    CSH_M_SetFlag(uwDNMFlags, 0, 0x8);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x2);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x20);
    CSH_M_SetFlag(uwDNMFlags, 1, 0x40);
    CSH_M_SetFlag(uwIAFlags, 1, 8);
    fn_ChangeCameraVectorParameter(hCineInfo, eProc_Cam_ChangeShiftPos, 0, 1, &vShiftPos);
    fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleAlpha, 0, 1, 0.0f);
    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() == 2)
    {
        vShiftPos.xX = 0.0f;
        vShiftPos.xY = 0.0f;
        vShiftPos.xZ = 2.5f;
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, gs_lFastCamera ? 60.0f : 26.0f);
    }
    else
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeLinearSpeed, 0, 1, gs_lFastCamera ? 60.0f : 36.0f);

    pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
    pcs->xTheta_Min = -0.8f;
    pcs->xTheta_Max = 1.2f;
    pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;
    pcs->xTheta_User = pcs->xTheta_Current = pcs->xTheta_Default;

    if (*(char*)pcs->abExternDsgVarBoolean[1])
    {
        pcs->pLockedActor = *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[0];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            MTH3D_M_vSubVector(&vTemp1, pcs->pTargetActor_position, (MTH3D_tdstVector*)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vTemp1.xZ = 0.0f;
            if (!MTH3D_M_bIsNullVector(&vTemp1))
            {
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp1);
            }
            else
                fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
        }
        else
            fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);
    }
    else
        fn_GetPersoNegativeSighting(&pcs->vRefAxis, pcs->pTargetActor);

    pcs->xFastAlign_StartDistance = pcs->xDistMax;
    pcs->bFastAlign = 1;
}

static __inline void CSH_vUpdateViewFinder(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vDir;
    MTH3D_tdstVector vPos;
    MTH3D_tdstVector vLocked;
    MTH3D_tdstVector vIcon2;
    MTH3D_tdstVector vIcon1;
    MTH3D_tdstVector vSighting;
    MTH3D_tdstVector vHorizon;
    MTH3D_tdstVector vTemp;
    float xNorm;

    MTH3D_M_vCopyVector(&vPos, pcs->pTargetActor_position);
    vPos.xZ += 1.0f;
    if (*(char*)pcs->abExternDsgVarBoolean[1])
    {
        pcs->pLockedActor = *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[0];
        if (fn_bIsValidObject(pcs->pLockedActor))
        {
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderRedIconUV1, &stCamShooter_CV.vViewFinderRedIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
            MTH3D_M_vCopyVector(&vLocked, (MTH3D_tdstVector*)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
            vLocked.xZ += 1.0f;
            MTH3D_M_vSubVector(&vDir, &vLocked, &vPos);
            vTemp.xX = vDir.xX;
            vTemp.xY = vDir.xY;
            fn_GetPersoSighting(&vSighting, pcs->pTargetActor);
            xNorm = MTH2D_M_xNormVector(&vTemp);
            MTH3D_M_vMulScalarVector(&vDir, xNorm, &vSighting);
            vDir.xZ = vLocked.xZ - vPos.xZ;
            if (pcs->xAlphaLock != 0.0f)
                fn_RotateVectorByAngle(&vDir, pcs->xAlphaLock, &vVectorZ);
            if (pcs->xThetaLock != 0.0f)
            {
                fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
                fn_RotateVectorByAngle(&vDir, pcs->xThetaLock, &vHorizon);
            }
            MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vPos, &vDir);
        }
        else
            AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
    }
    else
    {
        AGO_vAddParticle(50, &stCamShooter_CV.vViewFinderWhiteIconUV1, &stCamShooter_CV.vViewFinderWhiteIconUV2, stCamShooter_CV.hVMTViewFinder_white, 0.0f);
        fn_GetPersoSighting(&vDir, pcs->pTargetActor);
        if (pcs->xAlphaLock != 0.0f)
            fn_RotateVectorByAngle(&vDir, pcs->xAlphaLock, &vVectorZ);
        if (pcs->xThetaLock != 0.0f)
        {
            fn_GetPersoHorizon(&vHorizon, pcs->pCamera);
            fn_RotateVectorByAngle(&vDir, pcs->xThetaLock, &vHorizon);
        }
        MTH3D_M_vMulScalarVector(&vDir, 5.0f, &vDir);
        MTH3D_M_vAddVector(&pcs->vViewFinderPosition, &vPos, &vDir);
    }

    fn_GetPositionOnViewport(&pcs->v2DViewFinderPosition, &pcs->vViewFinderPosition, pcs->p_stViewport);
    if (pcs->v2DViewFinderPosition.xX < -5.0f || pcs->v2DViewFinderPosition.xX > 105.0f || pcs->v2DViewFinderPosition.xY < 0.0f)
    {
        pcs->v2DViewFinderPosition.xY = pcs->v2DViewFinderPosition.xX = -300.0f;
        pcs->v2DViewFinderPosition.xZ = 0.0f;
        fn_GetPersoSighting((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], pcs->pTargetActor);
    }
    else
    {
        MTH3D_M_vSubVector(&vDir, &pcs->vViewFinderPosition, &vPos);
        MTH3D_M_vNormalizeVector((MTH3D_tdstVector*)pcs->avExternDsgVarVector[0], &vDir);
    }

    MTH3D_M_vCopyVector(&vIcon1, &pcs->v2DViewFinderPosition);
    vIcon2.xX = pcs->v2DViewFinderPosition.xX - pcs->xViewFinderWidth_2;
    vIcon2.xY = pcs->v2DViewFinderPosition.xY - pcs->xViewFinderHeight_2;
    vIcon1.xX += pcs->xViewFinderWidth_2;
    vIcon1.xY += pcs->xViewFinderHeight_2;
    AGO_vSetIcon(pcs->iViewportIndex, pcs->iViewFinderIconId, &vIcon2.xX, &vIcon1.xX, 255.0f, stCamShooter_CV.hVMTViewFinder_red);
}

static __inline void CSH_vUpdateLockAngles(struct CAM_Shooter_* pcs)
{
    float xSpeed;
    float xTheta;
    float xAlpha;
    float xDeltaTime;
    float xSmooth;
    float xAxis;

    if (pcs->axExternDsgVarFloat[0])
    {
        xDeltaTime = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        xSpeed = *(float*)pcs->axExternDsgVarFloat[0] * xDeltaTime;
        if (xSpeed == 0.0f)
            xSpeed = xDeltaTime * 0.001;
    }
    else
    {
        xDeltaTime = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        xSpeed = xDeltaTime * 0.001;
    }

    if (lInputAxisZ < -25)
    {
        xAxis = (double)(lInputAxisZ + 25) * (float)(1.0f / 75.0f);
        xTheta = (double)xAxis * xAxis * 0.45;
    }
    else if (lInputAxisZ > 25)
    {
        xAxis = (double)(lInputAxisZ - 25) * (float)(1.0f / 75.0f);
        xTheta = -((double)xAxis * xAxis) * 0.45;
    }
    else
        xTheta = 0.0f;
    if (lInputAxisV < -25)
    {
        xAxis = (double)(lInputAxisV + 25) * (float)(1.0f / 75.0f);
        xAlpha = (double)xAxis * xAxis * 0.45;
    }
    else if (lInputAxisV > 25)
    {
        xAxis = (double)(lInputAxisV - 25) * (float)(1.0f / 75.0f);
        xAlpha = -((double)xAxis * xAxis) * 0.45;
    }
    else
        xAlpha = 0.0f;

    xSmooth = xDeltaTime * 0.125f;
    if (MTH_M_bEqualZero(xSmooth))
        xSmooth = 0.125f;

    if (MTH_M_xAbs(pcs->xAlphaLock - xAlpha) >= xSpeed)
        pcs->xAlphaLock += pcs->xAlphaLock < xAlpha ? xSpeed : -xSpeed;
    else
        pcs->xAlphaLock = xAlpha;
    if (MTH_M_xAbs(pcs->xThetaLock - xTheta) >= xSpeed)
        pcs->xThetaLock += pcs->xThetaLock < xTheta ? xSpeed : -xSpeed;
    else
        pcs->xThetaLock = xTheta;
}

/* 0x004FE950 */
unsigned char fn_StrafeLockMode(struct CAM_Shooter_* pcs)
{
    MTH3D_tdstVector vTemp1;
    MTH3D_tdstVector vTemp2;
    double xAngle;

    fn_GetPersoSighting(&pcs->vCameraSighting, pcs->pCamera);
    if (*(char*)pcs->abExternDsgVarBoolean[0])
    {
        CSH_vCheckRestart(pcs);

        pcs->xTheta_Default = stCamShooter_CV.xTheta_Init;
        pcs->xTheta_Min = -0.8f;
        pcs->xTheta_Max = 1.2f;
        pcs->xDistMax = pcs->xDistMax_Default = stCamShooter_CV.xDistMax_Init;

        CSH_fn_vReadInputs(pcs);

        if (*(char*)pcs->abExternDsgVarBoolean[1])
        {
            pcs->pLockedActor = *(HIE_tdstSuperObject**)pcs->apExternDsgVarPerso[0];
            if (fn_bIsValidObject(pcs->pLockedActor))
            {
                MTH3D_M_vSubVector(&vTemp1, pcs->pTargetActor_position, (MTH3D_tdstVector*)&pcs->pLockedActor->hGlobalMatrix->stTransformMatrix.stCol_3);
                vTemp2.xX = vTemp1.xX;
                vTemp2.xY = vTemp1.xY;
                vTemp2.xZ = 0.0f;
                xAngle = fn_xAngleVectorVertical(&vTemp1, &vTemp2);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, (double)MTH_M_xSign(vTemp1.xZ) * MTH_M_xAbs(xAngle) + 0.15f);
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
                vTemp2.xZ = 0.0f;
                if (!MTH3D_M_bIsNullVector(&vTemp2))
                {
                    MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
                }
                else
                    fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            }
            else
            {
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
                vTemp2.xZ = 0.0f;
                if (!MTH3D_M_bIsNullVector(&vTemp2))
                {
                    MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
                }
                else
                    fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
                fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, 0.15f);
            }
        }
        else
        {
            pcs->pLockedActor = 0;
            fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            vTemp2.xZ = 0.0f;
            if (!MTH3D_M_bIsNullVector(&vTemp2))
            {
                MTH3D_M_vNormalizeVector(&pcs->vRefAxis, &vTemp2);
            }
            else
                fn_GetPersoNegativeSighting(&vTemp2, pcs->pTargetActor);
            fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeAngleTheta, 0, 1, 0.15f);
        }

        fn_ForceRefAxis(hCineInfo, 0, 1, &pcs->vRefAxis, &vVectorZ);

        if (!gs_lFastCamera)
            CSH_vUpdateLockAngles(pcs);
        CSH_vUpdateViewFinder(pcs);

        xAngle = hCineInfo->hCurrent->xAngleTheta;
        pcs->xTheta_Current = xAngle;
        fn_LimitDistanceByTheta(pcs);
        CSH_vComputeTargetAngle(pcs);
        fn_BackMode_CheckCollision(pcs);
        fn_FastAlign(pcs);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMin, 0, 1, pcs->xDistMax);
        fn_ChangeCameraRealParameter(hCineInfo, eProc_Cam_ChangeDistMax, 0, 1, pcs->xDistMax);
        return 0;
    }
    return 2;
}
