/* GLI/Specif/LoadGli.c -- materials, textures, lights and visual sets from the image of an area */
#include "cpa_std.h"
#include "GEO.h"
#include "GEO/GeoObj.h"
#include "GLI/Camera.h"
#include "GLI/light_st.h"
#include "GLI/mater_st.h"
#include "GLI/VisuS_st.h"
#include "GLI/Specif/PC_Material.h"
#include "GLI/Specif/textu_st.h"
#include "GAM/Edition.h"
#include "GEO/Specif/LoadGeo.h"
#include "GLI/Specif/LoadGli.h"
#include "ISI/Specif/LoadISI.h"

static MNC_tdfnLoad fn_vLoadTexture;
static MNC_tdfnLoad fn_vLoadAnimatedTextureNode;
static MNC_tdfnLoad fn_vLoadMaterial;
static MNC_tdfnLoad fn_vLoadLight;
static MNC_tdfnLoad fn_vLoadCamera;
static MNC_tdfnLoad fn_vLoadVisualSet;

const MNC_tdstLoader GLI_g_stLoadTexture = { "GLI_tdstTexture", fn_vLoadTexture, 0xCC, sizeof(struct GLI_tdstTexture_) };
static const MNC_tdstLoader gs_stLoadAnimatedTextureNode = { "GLI_tdstAnimatedTextureNode", fn_vLoadAnimatedTextureNode, 0xC, sizeof(struct GLI_tdstAnimatedTextureNode) };
const MNC_tdstLoader GLI_g_stLoadMaterial = { "GLI_tdstMaterial", fn_vLoadMaterial, 0x188, sizeof(struct GLI_tdstMaterial_) };
const MNC_tdstLoader GLI_g_stLoadLight = { "GLI_tdstLight", fn_vLoadLight, 0x110, sizeof(struct GLI_tdstLight_) };
const MNC_tdstLoader GLI_g_stLoadCamera = { "GLI_tdstCamera", fn_vLoadCamera, 0xDC, sizeof(struct GLI_tdstCamera_) };
const MNC_tdstLoader GLI_g_stLoadVisualSet = { "GEO_tdstVisualSet", fn_vLoadVisualSet, 0x18, sizeof(struct GEO_tdstVisualSet_) };

/* GLI_tdstTexture, 0xCC bytes */
static void fn_vLoadTexture(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GLI_tdstTexture_ *p_stTexture = (struct GLI_tdstTexture_ *)_p_vObject;

    p_stTexture->bIsAvailable = (int)MNC_fn_lRead(_xAddress + 0x00);
    p_stTexture->ucIsLoaded = MNC_fn_ucRead(_xAddress + 0x04);
    p_stTexture->ucUnknown5 = MNC_fn_ucRead(_xAddress + 0x05);
    p_stTexture->ucUnknown6 = MNC_fn_ucRead(_xAddress + 0x06);
    /* 0x08: p_vBitMap, p_vColorTable and p_stSpecParam, set when the texture is read */
    p_stTexture->ulTextureCaps = MNC_fn_ulRead(_xAddress + 0x14);
    p_stTexture->uwHeight = MNC_fn_uwRead(_xAddress + 0x18);
    p_stTexture->uwWidth = MNC_fn_uwRead(_xAddress + 0x1A);
    p_stTexture->uwRealHeight = MNC_fn_uwRead(_xAddress + 0x1C);
    p_stTexture->uwRealWidth = MNC_fn_uwRead(_xAddress + 0x1E);
    p_stTexture->xAddU = MNC_fn_xRead(_xAddress + 0x20);
    p_stTexture->xAddV = MNC_fn_xRead(_xAddress + 0x24);
    p_stTexture->lIncrementIsEnable = (int)MNC_fn_lRead(_xAddress + 0x28);
    p_stTexture->ulChromakeyColorRGBA = MNC_fn_ulRead(_xAddress + 0x2C);
    p_stTexture->ulBlendColorRGBA = MNC_fn_ulRead(_xAddress + 0x30);
    p_stTexture->lNumberOfLod = MNC_fn_lRead(_xAddress + 0x34);
    p_stTexture->ulCompressionCounter = MNC_fn_ulRead(_xAddress + 0x38);
    p_stTexture->ulTypeOfCompression = MNC_fn_ulRead(_xAddress + 0x3C);
    p_stTexture->ulTypeOfMipMapping = MNC_fn_ulRead(_xAddress + 0x40);
    MNC_fn_vLoad(&p_stTexture->p_TextureOfSubstitution, _xAddress + 0x44, &GLI_g_stLoadTexture, 1);
    p_stTexture->ucBilinearMode = MNC_fn_ucRead(_xAddress + 0x48);
    p_stTexture->ucCyclingMode = MNC_fn_ucRead(_xAddress + 0x49);
    MNC_fn_vReadBytes(p_stTexture->szFileName, _xAddress + 0x4A, 128);
}

/* GLI_tdstAnimatedTextureNode, 0xC bytes */
static void fn_vLoadAnimatedTextureNode(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GLI_tdstAnimatedTextureNode *p_stAnimatedTextureNode = (struct GLI_tdstAnimatedTextureNode *)_p_vObject;

    MNC_fn_vLoad(&p_stAnimatedTextureNode->p_stTexture, _xAddress + 0x00, &GLI_g_stLoadTexture, 1);
    p_stAnimatedTextureNode->xDisplayTime = MNC_fn_xRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stAnimatedTextureNode->p_stNextDisplayNode, _xAddress + 0x08, &gs_stLoadAnimatedTextureNode, 1);
}

/* GLI_tdstMaterial, 0x188 bytes */
static void fn_vLoadMaterial(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GLI_tdstMaterial_ *p_stMaterial = (struct GLI_tdstMaterial_ *)_p_vObject;
    long i;

    p_stMaterial->ulMaterialType = MNC_fn_ulRead(_xAddress + 0x00);
    MNC_fn_vReadFloats(&p_stMaterial->stAmbient, _xAddress + 0x04, 4);
    MNC_fn_vReadFloats(&p_stMaterial->stDiffuse, _xAddress + 0x14, 4);
    MNC_fn_vReadFloats(&p_stMaterial->stSpecular, _xAddress + 0x24, 4);
    MNC_fn_vReadFloats(&p_stMaterial->stColor, _xAddress + 0x34, 4);
    p_stMaterial->dwActualRefreshNumber = MNC_fn_ulRead(_xAddress + 0x44);
    MNC_fn_vLoad(&p_stMaterial->p_stFistAnimatedTExtureNode, _xAddress + 0x48, &gs_stLoadAnimatedTextureNode, 1);
    MNC_fn_vLoad(&p_stMaterial->p_stActualAnimatedTExtureNode, _xAddress + 0x4C, &gs_stLoadAnimatedTextureNode, 1);
    p_stMaterial->uwNumberOfDisplayNode = MNC_fn_uwRead(_xAddress + 0x50);
    p_stMaterial->xActualDisplayTimeSinceStartOfLastTexture = MNC_fn_xRead(_xAddress + 0x54);
    p_stMaterial->uwUnknown_58 = MNC_fn_uwRead(_xAddress + 0x58);
    p_stMaterial->uwFlags = MNC_fn_uwRead(_xAddress + 0x5A);
    p_stMaterial->ulCoefChangeCounter = MNC_fn_ulRead(_xAddress + 0x5C);
    p_stMaterial->ulMultiTextureType = MNC_fn_ulRead(_xAddress + 0x60);
    p_stMaterial->ulNbTextureStages = MNC_fn_ulRead(_xAddress + 0x64);
    for (i = 0; i < 4; i++)
    {
        MNC_fn_vLoad(&p_stMaterial->a_stMultiMaterial[i].pst_Texture, _xAddress + i * 0x48 + 0x68, &GLI_g_stLoadTexture, 1);
        p_stMaterial->a_stMultiMaterial[i].c_Operator = MNC_fn_ucRead(_xAddress + i * 0x48 + 0x6C);
        p_stMaterial->a_stMultiMaterial[i].c_ColorOperator = MNC_fn_ucRead(_xAddress + i * 0x48 + 0x6D);
        p_stMaterial->a_stMultiMaterial[i].c_UVSource = MNC_fn_ucRead(_xAddress + i * 0x48 + 0x6E);
        p_stMaterial->a_stMultiMaterial[i].c_Flags = MNC_fn_ucRead(_xAddress + i * 0x48 + 0x6F);
        p_stMaterial->a_stMultiMaterial[i].ulTextureProperties = MNC_fn_ulRead(_xAddress + i * 0x48 + 0x70);
        MNC_fn_vReadFloats(&p_stMaterial->a_stMultiMaterial[i].a2_fStaticTrans, _xAddress + i * 0x48 + 0x74, 2);
        MNC_fn_vReadFloats(&p_stMaterial->a_stMultiMaterial[i].a2_fSpeedTrans, _xAddress + i * 0x48 + 0x7C, 2);
        MNC_fn_vReadFloats(&p_stMaterial->a_stMultiMaterial[i].a2_fSpeedRot, _xAddress + i * 0x48 + 0x84, 2);
        MNC_fn_vReadFloats(&p_stMaterial->a_stMultiMaterial[i].a2_fSpeedRot2, _xAddress + i * 0x48 + 0x8C, 2);
        MNC_fn_vReadFloats(&p_stMaterial->a_stMultiMaterial[i].a2_fDynamicTrans, _xAddress + i * 0x48 + 0x94, 2);
        MNC_fn_vReadFloats(&p_stMaterial->a_stMultiMaterial[i].a2_fDynamicRot, _xAddress + i * 0x48 + 0x9C, 2);
        p_stMaterial->a_stMultiMaterial[i].fScaleU = MNC_fn_xRead(_xAddress + i * 0x48 + 0xA4);
        p_stMaterial->a_stMultiMaterial[i].fScaleV = MNC_fn_xRead(_xAddress + i * 0x48 + 0xA8);
        p_stMaterial->a_stMultiMaterial[i].ulSetMaterialFunction = MNC_fn_ulRead(_xAddress + i * 0x48 + 0xAC);
    }
}

/* GLI_tdstLight, 0x110 bytes */
static void fn_vLoadLight(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GLI_tdstLight_ *p_stLight = (struct GLI_tdstLight_ *)_p_vObject;

    p_stLight->b_lOnOff = (char)MNC_fn_ucRead(_xAddress + 0x00);
    p_stLight->bThisLightIsZBuffered = MNC_fn_lRead(_xAddress + 0x04);
    p_stLight->lTypeOfLight = MNC_fn_uwRead(_xAddress + 0x08);
    p_stLight->xFar = MNC_fn_xRead(_xAddress + 0x0C);
    p_stLight->xNear = MNC_fn_xRead(_xAddress + 0x10);
    p_stLight->xLittleAlpha = MNC_fn_xRead(_xAddress + 0x14);
    p_stLight->xBigAlpha = MNC_fn_xRead(_xAddress + 0x18);
    p_stLight->xLittleTangent = MNC_fn_xRead(_xAddress + 0x1C);
    p_stLight->xBigTangent = MNC_fn_xRead(_xAddress + 0x20);
    MNC_fn_vReadFloats(&p_stLight->a3_xAttenuation, _xAddress + 0x24, 3);
    p_stLight->stMatrix.eType = (enum MAT_tdeTranformationType_)MNC_fn_lRead(_xAddress + 0x30);
    MNC_fn_vReadFloats(&p_stLight->stMatrix.stTransformMatrix, _xAddress + 0x34, 16);
    MNC_fn_vReadFloats(&p_stLight->stMatrix.stScaleVector, _xAddress + 0x74, 4);
    p_stLight->stZBuffer.lSizeX = MNC_fn_lRead(_xAddress + 0x84);
    p_stLight->stZBuffer.lSizeY = MNC_fn_lRead(_xAddress + 0x88);
    p_stLight->stZBuffer.xCoefX = MNC_fn_xRead(_xAddress + 0x8C);
    p_stLight->stZBuffer.xCoefY = MNC_fn_xRead(_xAddress + 0x90);
    /* 0x94: the light's own depth buffers are never in the files */
    MNC_fn_vReadFloats(&p_stLight->stColor, _xAddress + 0x9C, 4);
    p_stLight->lUnknown_AC = MNC_fn_lRead(_xAddress + 0xAC);
    p_stLight->bValid = MNC_fn_ucRead(_xAddress + 0xB0);
    p_stLight->ucObjectLighted = MNC_fn_ucRead(_xAddress + 0xB1);
    p_stLight->bIsPainting = MNC_fn_ucRead(_xAddress + 0xB2);
    p_stLight->ucIsAlpha = MNC_fn_ucRead(_xAddress + 0xB3);
    MNC_fn_vReadFloats(&p_stLight->xInter_Min_Pos, _xAddress + 0xB4, 3);
    MNC_fn_vReadFloats(&p_stLight->xExter_Min_Pos, _xAddress + 0xC0, 3);
    MNC_fn_vReadFloats(&p_stLight->xInter_Max_Pos, _xAddress + 0xCC, 3);
    MNC_fn_vReadFloats(&p_stLight->xExter_Max_Pos, _xAddress + 0xD8, 3);
    MNC_fn_vReadFloats(&p_stLight->xCenterBox, _xAddress + 0xE4, 3);
    p_stLight->xRadius = MNC_fn_xRead(_xAddress + 0xF0);
    p_stLight->xIntensity_Min = MNC_fn_xRead(_xAddress + 0xF4);
    p_stLight->xIntensity_Max = MNC_fn_xRead(_xAddress + 0xF8);
    MNC_fn_vReadFloats(&p_stLight->stBackgroundColor, _xAddress + 0xFC, 4);
    p_stLight->bCreatesShadows = MNC_fn_lRead(_xAddress + 0x10C);
    /* the list of the saved values leads to these */
    MNC_fn_vLoadPlace(&p_stLight->xFar, _xAddress + 0x0C);
    MNC_fn_vLoadPlace(&p_stLight->xNear, _xAddress + 0x10);
    MNC_fn_vLoadPlace(&p_stLight->xLittleAlpha, _xAddress + 0x14);
    MNC_fn_vLoadPlace(&p_stLight->xBigAlpha, _xAddress + 0x18);
    MNC_fn_vLoadPlace(&p_stLight->stColor, _xAddress + 0x9C);
    MNC_fn_vLoadPlace(&p_stLight->stColor.xG, _xAddress + 0xA0);
    MNC_fn_vLoadPlace(&p_stLight->stColor.xB, _xAddress + 0xA4);
    MNC_fn_vLoadPlace(&p_stLight->stColor.xA, _xAddress + 0xA8);
    MNC_fn_vLoadPlace(&p_stLight->ucObjectLighted, _xAddress + 0xB1);
    MNC_fn_vLoadPlace(&p_stLight->xInter_Min_Pos, _xAddress + 0xB4);
    MNC_fn_vLoadPlace(&p_stLight->xExter_Min_Pos, _xAddress + 0xC0);
    MNC_fn_vLoadPlace(&p_stLight->xInter_Max_Pos, _xAddress + 0xCC);
    MNC_fn_vLoadPlace(&p_stLight->xExter_Max_Pos, _xAddress + 0xD8);
    MNC_fn_vLoadPlace(&p_stLight->xIntensity_Min, _xAddress + 0xF4);
    MNC_fn_vLoadPlace(&p_stLight->xIntensity_Max, _xAddress + 0xF8);
}

/* GLI_tdstCamera, 0xDC bytes */
static void fn_vLoadCamera(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GLI_tdstCamera_ *p_stCamera = (struct GLI_tdstCamera_ *)_p_vObject;

    p_stCamera->lCameraMode = MNC_fn_lRead(_xAddress + 0x00);
    p_stCamera->stMatrix.eType = (enum MAT_tdeTranformationType_)MNC_fn_lRead(_xAddress + 0x04);
    MNC_fn_vReadFloats(&p_stCamera->stMatrix.stTransformMatrix, _xAddress + 0x08, 16);
    MNC_fn_vReadFloats(&p_stCamera->stMatrix.stScaleVector, _xAddress + 0x48, 4);
    p_stCamera->xAlphaX = MNC_fn_xRead(_xAddress + 0x58);
    p_stCamera->xAlphaY = MNC_fn_xRead(_xAddress + 0x5C);
    p_stCamera->xNear = MNC_fn_xRead(_xAddress + 0x60);
    p_stCamera->xFar = MNC_fn_xRead(_xAddress + 0x64);
    p_stCamera->xScreen = MNC_fn_xRead(_xAddress + 0x68);
    MNC_fn_vReadFloats(&p_stCamera->stScale, _xAddress + 0x6C, 3);
    MNC_fn_vReadFloats(&p_stCamera->stTrans, _xAddress + 0x78, 3);
    p_stCamera->xXProjectionRatio = MNC_fn_xRead(_xAddress + 0x84);
    p_stCamera->xYProjectionRatio = MNC_fn_xRead(_xAddress + 0x88);
    MNC_fn_vReadFloats(&p_stCamera->stNormPlaneLeft, _xAddress + 0x8C, 3);
    p_stCamera->xDistPlaneLeft = MNC_fn_xRead(_xAddress + 0x98);
    MNC_fn_vReadFloats(&p_stCamera->stNormPlaneRight, _xAddress + 0x9C, 3);
    p_stCamera->xDistPlaneRight = MNC_fn_xRead(_xAddress + 0xA8);
    MNC_fn_vReadFloats(&p_stCamera->stNormPlaneUp, _xAddress + 0xAC, 3);
    p_stCamera->xDistPlaneUp = MNC_fn_xRead(_xAddress + 0xB8);
    MNC_fn_vReadFloats(&p_stCamera->stNormPlaneDown, _xAddress + 0xBC, 3);
    p_stCamera->xDistPlaneDown = MNC_fn_xRead(_xAddress + 0xC8);
    p_stCamera->xRatio = MNC_fn_xRead(_xAddress + 0xCC);
    p_stCamera->ucCameraTransparency = MNC_fn_ucRead(_xAddress + 0xD0);
    p_stCamera->xTranspDist = MNC_fn_xRead(_xAddress + 0xD4);
    p_stCamera->bCameraIsMirrored = MNC_fn_ucRead(_xAddress + 0xD8);
}

/* GEO_tdstVisualSet, 0x18 bytes */
static void fn_vLoadVisualSet(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstVisualSet_ *p_stVisualSet = (struct GEO_tdstVisualSet_ *)_p_vObject;
    MNC_tdxAddress xList;
    long i;

    p_stVisualSet->xLastDistance = MNC_fn_xRead(_xAddress + 0x00);
    p_stVisualSet->xNbLodDefinitions = (short)MNC_fn_uwRead(_xAddress + 0x04);
    p_stVisualSet->xType = (short)MNC_fn_uwRead(_xAddress + 0x06);
    MNC_fn_vLoad(&p_stVisualSet->d_xThresholdsTable, _xAddress + 0x08, &MNC_g_stLoadFloats, p_stVisualSet->xNbLodDefinitions);
    xList = MNC_fn_xLoadPointers(&p_stVisualSet->d_p_stLodDefinitions, _xAddress + 0x0C, p_stVisualSet->xNbLodDefinitions);
    for (i = 0; xList != 0 && i < p_stVisualSet->xNbLodDefinitions; i++)
        MNC_fn_vLoad(&p_stVisualSet->d_p_stLodDefinitions[i], xList + 4 * i, &GEO_g_a_stLoadGeometricObject[GAM_g_eEdition], 1);
    p_stVisualSet->lNumberOfRLI = MNC_fn_lRead(_xAddress + 0x14);
    xList = MNC_fn_xLoadPointers(&p_stVisualSet->d_hRLI, _xAddress + 0x10, p_stVisualSet->lNumberOfRLI);
    for (i = 0; xList != 0 && i < p_stVisualSet->lNumberOfRLI; i++)
        MNC_fn_vLoad(&p_stVisualSet->d_hRLI[i], xList + 4 * i, &ISI_g_stLoadISI, 1);
}
