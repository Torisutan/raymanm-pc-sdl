/* MEC/Specif/LoadMec.c -- dynamics and identity cards from the image of an area */
#include "cpa_std.h"
#include "HIE/HieSpObj.h"
#include "MTH/MTH3D.h"
#include "MEC/dnmdynam.h"
#include "MEC/ParsData.h"
#include "MEC/mbase.h"
#include "MEC/dnmcame.h"
#include "MEC/Specif/LoadMec.h"

static MNC_tdfnLoad fn_vLoadReport;
static MNC_tdfnLoad fn_vLoadBaseDynamics;
static MNC_tdfnLoad fn_vLoadAdvancedDynamics;
static MNC_tdfnLoad fn_vLoadComplexDynamics;
static MNC_tdfnLoad fn_vLoadParsingDatas;
static MNC_tdfnLoad fn_vLoadBaseIdCard;
static MNC_tdfnLoad fn_vLoadCameraIdCard;

static const MNC_tdstLoader gs_stLoadReport = { "DNM_stReport", fn_vLoadReport, 0x16C, sizeof(struct DNM_stReport) };
static const MNC_tdstLoader gs_stLoadBaseDynamics = { "DNM_stDynamicsBaseBlock", fn_vLoadBaseDynamics, 0x14C, sizeof(struct DNM_stDynamicsBaseBlock) };
static const MNC_tdstLoader gs_stLoadAdvancedDynamics = { "DNM_stAdvancedDynamics", fn_vLoadAdvancedDynamics, 0x1D4, sizeof(struct DNM_stAdvancedDynamics) };
static const MNC_tdstLoader gs_stLoadComplexDynamics = { "DNM_stComplexDynamics", fn_vLoadComplexDynamics, 0x328, sizeof(struct DNM_stComplexDynamics) };
const MNC_tdstLoader DNM_g_stLoadParsingDatas = { "DNM_stParsingDatas", fn_vLoadParsingDatas, 0x1C, sizeof(struct DNM_stParsingDatas) };
static const MNC_tdstLoader gs_stLoadBaseIdCard = { "DNM_stMecBaseIdCard", fn_vLoadBaseIdCard, 0x3C, sizeof(struct DNM_stMecBaseIdCard) };
static const MNC_tdstLoader gs_stLoadCameraIdCard = { "DNM_stMecCameraIdCard", fn_vLoadCameraIdCard, 0x10, sizeof(struct DNM_stMecCameraIdCard) };

/* DNM_stReport, 0x16C bytes */
static void fn_vLoadReport(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct DNM_stReport *p_stReport = (struct DNM_stReport *)_p_vObject;

    /* never in the files: m_stObstacle.hMyMaterial, m_stObstacle.hCollidedMaterial, m_stObstacle.mp_stSupObj,
       m_stGround.hMyMaterial, m_stGround.hCollidedMaterial, m_stGround.mp_stSupObj, m_stWall.hMyMaterial,
       m_stWall.hCollidedMaterial, m_stWall.mp_stSupObj, m_stCharacter.hMyMaterial, m_stCharacter.hCollidedMaterial,
       m_stCharacter.mp_stSupObj, m_stWater.hMyMaterial, m_stWater.hCollidedMaterial, m_stWater.mp_stSupObj, m_stCeil.hMyMaterial,
       m_stCeil.hCollidedMaterial, m_stCeil.mp_stSupObj */
    p_stReport->m_ulPrevSurfaceState = MNC_fn_ulRead(_xAddress + 0x00);
    p_stReport->m_ulCurrSurfaceState = MNC_fn_ulRead(_xAddress + 0x04);
    p_stReport->m_stObstacle.m_xRate = MNC_fn_xRead(_xAddress + 0x08);
    MNC_fn_vReadFloats(&p_stReport->m_stObstacle.m_stNorm, _xAddress + 0x0C, 3);
    MNC_fn_vReadFloats(&p_stReport->m_stObstacle.m_stContact, _xAddress + 0x18, 3);
    p_stReport->m_stGround.m_xRate = MNC_fn_xRead(_xAddress + 0x30);
    MNC_fn_vReadFloats(&p_stReport->m_stGround.m_stNorm, _xAddress + 0x34, 3);
    MNC_fn_vReadFloats(&p_stReport->m_stGround.m_stContact, _xAddress + 0x40, 3);
    p_stReport->m_stWall.m_xRate = MNC_fn_xRead(_xAddress + 0x58);
    MNC_fn_vReadFloats(&p_stReport->m_stWall.m_stNorm, _xAddress + 0x5C, 3);
    MNC_fn_vReadFloats(&p_stReport->m_stWall.m_stContact, _xAddress + 0x68, 3);
    p_stReport->m_stCharacter.m_xRate = MNC_fn_xRead(_xAddress + 0x80);
    MNC_fn_vReadFloats(&p_stReport->m_stCharacter.m_stNorm, _xAddress + 0x84, 3);
    MNC_fn_vReadFloats(&p_stReport->m_stCharacter.m_stContact, _xAddress + 0x90, 3);
    p_stReport->m_stWater.m_xRate = MNC_fn_xRead(_xAddress + 0xA8);
    MNC_fn_vReadFloats(&p_stReport->m_stWater.m_stNorm, _xAddress + 0xAC, 3);
    MNC_fn_vReadFloats(&p_stReport->m_stWater.m_stContact, _xAddress + 0xB8, 3);
    p_stReport->m_stCeil.m_xRate = MNC_fn_xRead(_xAddress + 0xD0);
    MNC_fn_vReadFloats(&p_stReport->m_stCeil.m_stNorm, _xAddress + 0xD4, 3);
    MNC_fn_vReadFloats(&p_stReport->m_stCeil.m_stContact, _xAddress + 0xE0, 3);
    MNC_fn_vReadFloats(&p_stReport->m_stAbsolutePrevSpeed, _xAddress + 0xF8, 7);
    MNC_fn_vReadFloats(&p_stReport->m_stAbsoluteCurrSpeed, _xAddress + 0x114, 7);
    MNC_fn_vReadFloats(&p_stReport->m_stAbsolutePrevPosition, _xAddress + 0x130, 7);
    MNC_fn_vReadFloats(&p_stReport->m_stAbsoluteCurrPosition, _xAddress + 0x14C, 7);
    p_stReport->m_cBitField = (char)MNC_fn_ucRead(_xAddress + 0x168);
}

/* DNM_stDynamicsBaseBlock, 0x14C bytes */
static void fn_vLoadBaseDynamics(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct DNM_stDynamicsBaseBlock *p_stBaseDynamics = (struct DNM_stDynamicsBaseBlock *)_p_vObject;

    /* never in the files: m_pCurrentIdCard */
    p_stBaseDynamics->m_lObjectType = MNC_fn_lRead(_xAddress + 0x00);
    p_stBaseDynamics->ulFlags = MNC_fn_ulRead(_xAddress + 0x08);
    p_stBaseDynamics->ulEndFlags = MNC_fn_ulRead(_xAddress + 0x0C);
    p_stBaseDynamics->m_xGravity = MNC_fn_xRead(_xAddress + 0x10);
    p_stBaseDynamics->m_xSlopeLimit = MNC_fn_xRead(_xAddress + 0x14);
    p_stBaseDynamics->m_xCosSlope = MNC_fn_xRead(_xAddress + 0x18);
    p_stBaseDynamics->m_xSlide = MNC_fn_xRead(_xAddress + 0x1C);
    p_stBaseDynamics->m_xRebound = MNC_fn_xRead(_xAddress + 0x20);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stImposeSpeed, _xAddress + 0x24, 3);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stProposeSpeed, _xAddress + 0x30, 3);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stPreviousSpeed, _xAddress + 0x3C, 3);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stScale, _xAddress + 0x48, 3);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stSpeedAnim, _xAddress + 0x54, 3);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stSafeTranslation, _xAddress + 0x60, 3);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stAddTranslation, _xAddress + 0x6C, 3);
    p_stBaseDynamics->m_stPreviousMatrix.eType = (enum MAT_tdeTranformationType_)MNC_fn_lRead(_xAddress + 0x78);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stPreviousMatrix.stTransformMatrix, _xAddress + 0x7C, 16);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stPreviousMatrix.stScaleVector, _xAddress + 0xBC, 4);
    p_stBaseDynamics->m_stCurrentMatrix.eType = (enum MAT_tdeTranformationType_)MNC_fn_lRead(_xAddress + 0xCC);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stCurrentMatrix.stTransformMatrix, _xAddress + 0xD0, 16);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stCurrentMatrix.stScaleVector, _xAddress + 0x110, 4);
    MNC_fn_vReadFloats(&p_stBaseDynamics->m_stImposeRotationMatrix, _xAddress + 0x120, 9);
    p_stBaseDynamics->m_ucNbFrame = MNC_fn_ucRead(_xAddress + 0x144);
    MNC_fn_vLoad(&p_stBaseDynamics->m_pstReport, _xAddress + 0x148, &gs_stLoadReport, 1);
}

/* DNM_stAdvancedDynamics, 0x1D4 bytes */
static void fn_vLoadAdvancedDynamics(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct DNM_stAdvancedDynamics *p_stAdvancedDynamics = (struct DNM_stAdvancedDynamics *)_p_vObject;

    fn_vLoadBaseDynamics(&p_stAdvancedDynamics->m_tdstDynamicsBaseBlock, _xAddress);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_xInertiaX = MNC_fn_xRead(_xAddress + 0x14C);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_xInertiaY = MNC_fn_xRead(_xAddress + 0x150);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_xInertiaZ = MNC_fn_xRead(_xAddress + 0x154);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_xStreamPrority = MNC_fn_xRead(_xAddress + 0x158);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_xStreamFactor = MNC_fn_xRead(_xAddress + 0x15C);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_xSlideFactorX = MNC_fn_xRead(_xAddress + 0x160);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_xSlideFactorY = MNC_fn_xRead(_xAddress + 0x164);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_xSlideFactorZ = MNC_fn_xRead(_xAddress + 0x168);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_xPreviousSlide = MNC_fn_xRead(_xAddress + 0x16C);
    MNC_fn_vReadFloats(&p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_stMaxSpeed, _xAddress + 0x170, 3);
    MNC_fn_vReadFloats(&p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_stStreamSpeed, _xAddress + 0x17C, 3);
    MNC_fn_vReadFloats(&p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_stAddSpeed, _xAddress + 0x188, 3);
    MNC_fn_vReadFloats(&p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_stLimit, _xAddress + 0x194, 3);
    MNC_fn_vReadFloats(&p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_stCollisionTranslation, _xAddress + 0x1A0, 3);
    MNC_fn_vReadFloats(&p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_stInertiaTranslation, _xAddress + 0x1AC, 3);
    MNC_fn_vReadFloats(&p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_stGroundNormal, _xAddress + 0x1B8, 3);
    MNC_fn_vReadFloats(&p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_stWallNormal, _xAddress + 0x1C4, 3);
    p_stAdvancedDynamics->m_tdstDynamicsAdvancedBlock.m_cCollideCounter = (char)MNC_fn_ucRead(_xAddress + 0x1D0);
}

/* DNM_stComplexDynamics, 0x328 bytes */
static void fn_vLoadComplexDynamics(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct DNM_stComplexDynamics *p_stComplexDynamics = (struct DNM_stComplexDynamics *)_p_vObject;

    /* never in the files: m_tdstDynamicsComplexBlock.m_hPlatform */
    fn_vLoadAdvancedDynamics(_p_vObject, _xAddress);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_xTiltIntensity = MNC_fn_xRead(_xAddress + 0x1D4);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_xTiltInertia = MNC_fn_xRead(_xAddress + 0x1D8);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_xTiltOrigin = MNC_fn_xRead(_xAddress + 0x1DC);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_xTiltAngle = MNC_fn_xRead(_xAddress + 0x1E0);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_xHangingLimit = MNC_fn_xRead(_xAddress + 0x1E4);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stContact, _xAddress + 0x1E8, 3);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stFallTranslation, _xAddress + 0x1F4, 3);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_xData0 = MNC_fn_xRead(_xAddress + 0x200);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_stData1, _xAddress + 0x204, 3);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_stData2, _xAddress + 0x210, 3);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_stData3, _xAddress + 0x21C, 3);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_xData3 = MNC_fn_xRead(_xAddress + 0x228);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_xData4 = MNC_fn_xRead(_xAddress + 0x22C);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_xData5 = MNC_fn_xRead(_xAddress + 0x230);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_stData6, _xAddress + 0x234, 4);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_stData7, _xAddress + 0x244, 4);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_cData8 = (char)MNC_fn_ucRead(_xAddress + 0x254);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_uwData9 = MNC_fn_uwRead(_xAddress + 0x256);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_stData10, _xAddress + 0x258, 3);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_xData11 = MNC_fn_xRead(_xAddress + 0x264);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_stData12, _xAddress + 0x268, 3);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_xData13 = MNC_fn_xRead(_xAddress + 0x274);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stExternalDatas.m_bData14 = MNC_fn_ucRead(_xAddress + 0x278);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix.eType = (enum MAT_tdeTranformationType_)MNC_fn_lRead(_xAddress + 0x280);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix.stTransformMatrix, _xAddress + 0x284, 16);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stAbsolutePreviousMatrix.stScaleVector, _xAddress + 0x2C4, 4);
    p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix.eType = (enum MAT_tdeTranformationType_)MNC_fn_lRead(_xAddress + 0x2D4);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix.stTransformMatrix, _xAddress + 0x2D8, 16);
    MNC_fn_vReadFloats(&p_stComplexDynamics->m_tdstDynamicsComplexBlock.m_stPrevPreviousMatrix.stScaleVector, _xAddress + 0x318, 4);
}

/* the block they end with is told by the flags */
void DNM_fn_vLoadDynamics(DNM_tdstDynamics **_pp_stDynamics, MNC_tdxAddress _xAddress)
{
    MNC_tdxAddress xDynamics = MNC_fn_xReadPointer(_xAddress);
    unsigned long ulEndFlags = xDynamics != 0 ? MNC_fn_ulRead(xDynamics + 0x0C) : 0;

    if (ulEndFlags & DNM_C_ComplexSize)
        MNC_fn_vLoad(_pp_stDynamics, _xAddress, &gs_stLoadComplexDynamics, 1);
    else if (ulEndFlags & DNM_C_AdvancedSize)
        MNC_fn_vLoad(_pp_stDynamics, _xAddress, &gs_stLoadAdvancedDynamics, 1);
    else
        MNC_fn_vLoad(_pp_stDynamics, _xAddress, &gs_stLoadBaseDynamics, 1);
}


/* DNM_stParsingDatas, 0x1C bytes */
static void fn_vLoadParsingDatas(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct DNM_stParsingDatas *p_stParsingDatas = (struct DNM_stParsingDatas *)_p_vObject;

    MNC_fn_vReadFloats(&p_stParsingDatas->stPosition, _xAddress + 0x00, 3);
    p_stParsingDatas->xOutAlpha = MNC_fn_xRead(_xAddress + 0x0C);
    MNC_fn_vReadFloats(&p_stParsingDatas->stVector, _xAddress + 0x10, 3);
}

/* DNM_stMecBaseIdCard, 0x3C bytes */
static void fn_vLoadBaseIdCard(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct DNM_stMecBaseIdCard *p_stBaseIdCard = (struct DNM_stMecBaseIdCard *)_p_vObject;

    p_stBaseIdCard->m_eIdentity = MNC_fn_lRead(_xAddress + 0x00);
    p_stBaseIdCard->ulFlags = MNC_fn_ulRead(_xAddress + 0x04);
    p_stBaseIdCard->m_xGravity = MNC_fn_xRead(_xAddress + 0x08);
    p_stBaseIdCard->m_xSlide = MNC_fn_xRead(_xAddress + 0x0C);
    p_stBaseIdCard->m_xRebound = MNC_fn_xRead(_xAddress + 0x10);
    p_stBaseIdCard->m_xSlopeLimit = MNC_fn_xRead(_xAddress + 0x14);
    p_stBaseIdCard->m_xInertiaX = MNC_fn_xRead(_xAddress + 0x18);
    p_stBaseIdCard->m_xInertiaY = MNC_fn_xRead(_xAddress + 0x1C);
    p_stBaseIdCard->m_xInertiaZ = MNC_fn_xRead(_xAddress + 0x20);
    p_stBaseIdCard->m_xTiltIntensity = MNC_fn_xRead(_xAddress + 0x24);
    p_stBaseIdCard->m_xTiltInertia = MNC_fn_xRead(_xAddress + 0x28);
    p_stBaseIdCard->m_xTiltOrigin = MNC_fn_xRead(_xAddress + 0x2C);
    MNC_fn_vReadFloats(&p_stBaseIdCard->m_stMaxSpeed, _xAddress + 0x30, 3);
}

/* DNM_stMecCameraIdCard, 0x10 bytes */
static void fn_vLoadCameraIdCard(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct DNM_stMecCameraIdCard *p_stCameraIdCard = (struct DNM_stMecCameraIdCard *)_p_vObject;

    p_stCameraIdCard->m_eIdentity = MNC_fn_lRead(_xAddress + 0x00);
    p_stCameraIdCard->m_xLinearSpeed = MNC_fn_xRead(_xAddress + 0x04);
    p_stCameraIdCard->m_xAngularSpeed = MNC_fn_xRead(_xAddress + 0x08);
    p_stCameraIdCard->m_xSpeedingUp = MNC_fn_xRead(_xAddress + 0x0C);
}

void DNM_fn_vLoadIdentityCard(void **_pp_vIdentityCard, MNC_tdxAddress _xAddress)
{
    MNC_tdxAddress xCard = MNC_fn_xReadPointer(_xAddress);

    if (xCard != 0 && MNC_fn_lRead(xCard) == DNM_eCamera)
        MNC_fn_vLoad(_pp_vIdentityCard, _xAddress, &gs_stLoadCameraIdCard, 1);
    else
        MNC_fn_vLoad(_pp_vIdentityCard, _xAddress, &gs_stLoadBaseIdCard, 1);
}

