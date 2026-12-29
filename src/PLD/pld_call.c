#include <SDL3/SDL_stdinc.h>
#include "cpa_std.h"
#include <stdio.h>
#include <string.h>
#include "GAM.h"
#include "HMU.h"
#include "GAM/GameEng.h"
#include "GAM/Family.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"
#include "FON/fonfont.h"
#include "GAM/ObjType.h"
#include "GAM/Always.h"
#include "GAM/Initeng.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Specif/PC_Init.h"
#include "GAM/Actions/3dData.h"
#include "SAI/SAI.h"
#include "FIL/Specif/PC_File.h"
#include "GLI/Specif/PC_Globals.h"
#include "GLI/GLI_BigGlobals.h"
#define D_RND_Input_StructureDefine
#include "RND/RND.h"
#include "IPT/IPT_Str.h"
#include "TXT/DisplayText.h"
#include "GAM/PlayAnim/Interpol/a3x_int.h"
#include "GAM/STRUCTUR/Input_s.h"
#include "GLI/Init_Gli.h"
#include "GLI/Material.h"
#include "GLI/Specif/PC_Texture.h"
#include "MNC/load/loadobj.h"
#include "PLD/pld_call.h"
#include "PLD/pld_path.h"
#include "SHW/ShadDraw.h"
#include "SHW/ShwFunct.h"
#include "VIG/Specif/PC_Vignette.h"
#include "ERM/Specif/cpaer.h"
#include "SND/sndunknown00460430.h"
#include "COL/Specif/LoadCol.h"
#include "FON/Specif/LoadFon.h"
#include "GAM/Specif/LoadAnim.h"
#include "GAM/Specif/LoadCine.h"
#include "GAM/Specif/LoadGam.h"
#include "GAM/Specif/LoadObj.h"
#include "GAM/Edition.h"
#include "GEO/Specif/LoadGeo.h"
#include "GLI/Specif/LoadGli.h"
#include "HIE/Specif/LoadHie.h"
#include "IPT/Specif/LoadIPT.h"
#include "ISI/Specif/LoadISI.h"
#include "RND/Specif/LoadRnd.h"
#include "SAI/Specif/LoadSAI.h"
#include "SND/Specif/LoadSnd.h"
#include "VID/VID_Pub.h"
#include "VID/Specif/LoadVid.h"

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
char DAT_006152F8[8] = {0};
char DAT_005AF33C[8] = "I";
char szLastFixLoaded[2 * FIL_PATH_BUFFER_SIZE];
typedef struct PLD_tdstLinksOfSuperObject_
{
    HIE_tdstSuperObject *a6_hLinks[6];
} PLD_tdstLinksOfSuperObject;
PLD_tdstLinksOfSuperObject *g_a_LinksOfSuperObjectInFix;


/* 0x0042A3F0 */
MNC_tdxAddress PLD_fn_xLoadArea(long lType, char *szName)
{
    char *szFile;

    szFile = PLD_szLocationFromAreaId(lType, szName);
    if (lType == 0)
        strcpy(szLastFixLoaded, szFile);
    return MNC_fn_xOpenImage(szFile, lType);
}

/* 0x0042A430 */
char *FUN_0042A430(unsigned char ucId)
{
    sprintf(DAT_006152F8, "%d", ucId);
    return DAT_006152F8;
}

/* 0x0042A460 */
char *FUN_0042A460(unsigned char ucId)
{
    sprintf(&DAT_005AF33C[1], "%d", ucId);
    return DAT_005AF33C;
}

typedef struct FIL_tdstFoundFile_
{
    struct FIL_tdstFoundFile_ *p_stNext;
    long lUnknown4;
    long lUnknown8;
    char *szName;
} FIL_tdstFoundFile;

typedef struct _tdstFixInfo_
{
    unsigned long ulNbObject;
    struct tdstEngineObject_ *a20_stObjects[20];
} _tdstFixInfo;

extern _tdstFixInfo g_stFixInfo;
extern void PLD_fn_vLoadFix(void);
extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];
extern VID_tdstGeneral VID_g_stGeneralVideos;

extern long DAT_00879BE0;
extern unsigned char g_bFrozenWhenStart;
extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS;
extern HIE_tdstSuperObject *gp_stActualWorld;
extern HIE_tdstSuperObject *gp_stInactiveDynamicWorld;
extern HIE_tdstSuperObject *SECT_hFatherSector;
extern HIE_tdstSuperObject *g_hCharacterLauchingSoundEvents;
extern unsigned char IPO_g_ucNumberOfRLITables;
extern long COL_g_lMaxNumberOfTaggedFaces;
extern unsigned long GLI_g_ulNbUnknown6152A0;
extern void **GLI_g_d_vUnknown61529C;
extern void **GLI_g_d_vUnknown6152A4;
extern struct GLI_tdstMaterial_ **GLI_g_pArrayOfVisualMaterial;
extern unsigned long GLI_g_ulNumberOfVisualMaterials;
extern void *g_hDemoSOList;
extern unsigned char g_bBeginMapSoundEventFlag;
extern void FUN_0042ACF0(char *, unsigned char);
extern char *FUN_0042A460(unsigned char);

/* the head of an area, one element after the other */
#define PLD_M_ulRead(_ulDest) \
    _ulDest = MNC_fn_ulRead(xAddress); \
    xAddress += 4
#define PLD_M_vReadText(_szDest, _lSize) \
    MNC_fn_vReadBytes(_szDest, xAddress, _lSize); \
    xAddress += _lSize
#define PLD_M_vLoad(_hDest, _p_stLoader, _lNumber) \
    MNC_fn_vLoad(&_hDest, xAddress, _p_stLoader, _lNumber); \
    xAddress += 4
#define PLD_M_vLoadInside(_stDest, _stLoader) \
    MNC_fn_vLoadInside(&_stDest, xAddress, &_stLoader, 1); \
    xAddress += _stLoader.ulSizeInFile

/* the last key has the number 0xFFFF */
static long PLD_fn_lNumberOfKeys(MNC_tdxAddress xKey)
{
    long lNumber = 0;

    while (xKey != 0 && MNC_fn_uwRead(xKey + IPT_g_stLoadKeyAndPadDefine.ulSizeInFile * lNumber++) != 0xFFFF)
        ;
    return lNumber;
}

static void PLD_fn_vLoadPointers(void *p_vList, MNC_tdxAddress xAddress, const MNC_tdstLoader *p_stLoader, unsigned long ulNumber)
{
    MNC_tdxAddress xList = MNC_fn_xLoadPointers(p_vList, xAddress, ulNumber);
    char **p_p_cList;
    unsigned long i;

    memcpy(&p_p_cList, p_vList, sizeof(p_p_cList));
    for (i = 0; xList != 0 && i < ulNumber; i++)
        MNC_fn_vLoad(&p_p_cList[i], xList + 4 * i, p_stLoader, 1);
}

/* fonts are words, but for the last two bytes of a character */
static void PLD_fn_vReadFont(_tdstFont *p_stFont, MNC_tdxAddress xAddress)
{
    _tdstDefCharacter *p_stCharacter;
    tdstKerningPair *p_stPair;

    for (p_stCharacter = p_stFont->TabOfCharacter; p_stCharacter < p_stFont->TabOfCharacter + 256; p_stCharacter++)
    {
        p_stCharacter->uwX = MNC_fn_uwRead(xAddress + 0x00);
        p_stCharacter->uwY = MNC_fn_uwRead(xAddress + 0x02);
        p_stCharacter->uwH = MNC_fn_uwRead(xAddress + 0x04);
        p_stCharacter->uwW = MNC_fn_uwRead(xAddress + 0x06);
        p_stCharacter->uwXBlackBox = MNC_fn_uwRead(xAddress + 0x08);
        p_stCharacter->wYBaseLine = (short)MNC_fn_uwRead(xAddress + 0x0A);
        p_stCharacter->ucRefToFontBitmap = MNC_fn_ucRead(xAddress + 0x0C);
        p_stCharacter->ucDef = MNC_fn_ucRead(xAddress + 0x0D);
        xAddress += 0x0E;
    }
    for (p_stPair = p_stFont->TabOfKerningPairsNotNull; p_stPair < p_stFont->TabOfKerningPairsNotNull + 200; p_stPair++)
    {
        p_stPair->wFirst = (short)MNC_fn_uwRead(xAddress + 0x00);
        p_stPair->wSecond = (short)MNC_fn_uwRead(xAddress + 0x02);
        p_stPair->wKernAmount = (short)MNC_fn_uwRead(xAddress + 0x04);
        xAddress += 0x06;
    }
    p_stFont->uwNbKerning = MNC_fn_uwRead(xAddress);
}

/* 0x0042A4B0 */
void PLD_fn_vLoadFix(void)
{
    MNC_tdxAddress xAddress;
    unsigned char ucLength;
    unsigned long i;
    unsigned long ulNbTextures;
    unsigned long ulClass;
    unsigned long ulRandomIndex;
    FIL_tdstFoundFile *p_stFile;
    HIE_tdstSuperObject *hSuperObject;
    char *p_cName;

    xAddress = PLD_fn_xLoadArea(0, NULL);
    HMU_fn_vSetMemoriesInFixMode();
    xAddress += 12;
    PLD_M_ulRead(ulClass);
    if (ulClass == 0)
        Erm_fn_iMessageBox("Error : data are debug but engine is release !", "Error", 0);
    /* the last of these was read, but never used */
    xAddress += 12;
    PLD_M_vLoadInside(FON_g_stGeneral, FON_g_stLoadGeneral);
    g_stEngineStructure.ucNumberOfLevels = MNC_fn_ucRead(xAddress);
    xAddress += 4;
    g_stEngineStructure.ucNumberOfDemos = MNC_fn_ucRead(xAddress);
    xAddress += 4;
    for (i = 0; i < g_stEngineStructure.ucNumberOfDemos; i++)
    {
        PLD_M_vReadText(g_stEngineStructure.a_szDemoName[i], 12);
    }
    for (i = 0; i < g_stEngineStructure.ucNumberOfDemos; i++)
    {
        PLD_M_vReadText(g_stEngineStructure.a_szDemoLevelName[i], 12);
    }
    p_stFile = (FIL_tdstFoundFile *)FIL_fn_hSearchFile("Demos/*/*.sav", 0);
    g_stEngineStructure.ucNumberOfDemos = 0;
    for (p_stFile = p_stFile->p_stNext; p_stFile; p_stFile = p_stFile->p_stNext)
    {
        ucLength = (unsigned char)strlen(p_stFile->szName);
        if (SDL_strcasecmp(&p_stFile->szName[ucLength - 4], ".sav") == 0)
        {
            p_cName = strrchr(p_stFile->szName, '/');
            *p_cName = 0;
            p_cName++;
            strcpy(g_stEngineStructure.a_szDemoName[g_stEngineStructure.ucNumberOfDemos], p_cName);
            strcpy(g_stEngineStructure.a_szDemoLevelName[g_stEngineStructure.ucNumberOfDemos], p_stFile->szName);
            g_stEngineStructure.ucNumberOfDemos++;
        }
    }
    for (i = 0; i < g_stEngineStructure.ucNumberOfLevels; i++)
    {
        PLD_M_vReadText(g_stEngineStructure.a_szLevelName[i], 30);
    }
    xAddress += 30;
    PLD_M_vReadText(g_stEngineStructure.szNextLevelName, 30);
    PLD_M_vReadText(g_stEngineStructure.szFirstLevelName, 30);
    FUN_00402EA0();
    xAddress += 4 - (xAddress & 3);
    g_stEngineStructure.ucNbLanguages = MNC_fn_ucRead(xAddress);
    xAddress += 4;
    PLD_M_vLoad(g_stEngineStructure.p_stLanguageTable, &MNC_g_stLoadBytes, g_stEngineStructure.ucNbLanguages * (long)sizeof(tdstLanguageStructure));
    PLD_M_ulRead(ulNbTextures);
    for (i = 0; i < ulNbTextures; i++)
    {
        PLD_M_vLoad(GLI_gs_aDEFTableOfTextureAlreadyRead[i], &GLI_g_stLoadTexture, 1);
    }
    for (i = 0; i < ulNbTextures; i++)
    {
        PLD_M_ulRead(GLI_gs_aDEFTableOfTextureMemoryChannels[i]);
    }
    PLD_M_vLoadInside(IPT_g_hInputStructure, IPT_g_stLoadInput);
    PLD_M_vLoad(IPT_gd_hKeyAndPadDefine, &IPT_g_stLoadKeyAndPadDefine, PLD_fn_lNumberOfKeys(MNC_fn_xReadPointer(xAddress)));
    PLD_M_vLoadInside(g_st_3DOS_EntryActions, GAM_g_stLoadEntryActions);
    PLD_M_ulRead(g_stFixInfo.ulNbObject);
    if (g_stFixInfo.ulNbObject)
    {
        g_a_LinksOfSuperObjectInFix = (PLD_tdstLinksOfSuperObject *)HMU_fn_p_vMalloc(g_stFixInfo.ulNbObject * sizeof(PLD_tdstLinksOfSuperObject), 1);
        memset(g_a_LinksOfSuperObjectInFix, 0, g_stFixInfo.ulNbObject * sizeof(PLD_tdstLinksOfSuperObject));
    }
    else
        g_a_LinksOfSuperObjectInFix = NULL;
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        PLD_M_vLoad(g_stFixInfo.a20_stObjects[i], &GAM_g_stLoadEngineObject, 1);
    }
    ulRandomIndex = RND_g_stRandomStructure.a_ulIndex[0];
    PLD_M_vLoadInside(RND_g_stRandomStructure, RND_g_stLoadRandom);
    /* the table of the sound events: their loader knows them */
    xAddress += 8;
    g_ucNbFontBitmap = MNC_fn_ucRead(xAddress);
    g_NbFont = MNC_fn_ucRead(xAddress + 1);
    xAddress += 2;
    for (i = 0; i < g_NbFont; i++)
    {
        PLD_fn_vReadFont(&g_ListOfFonts[i], xAddress);
        xAddress += 0x12B2;
    }
    xAddress = (xAddress + 3) & ~3UL;
    for (i = 0; i < g_ucNbFontBitmap; i++)
    {
        PLD_M_vLoad(g_TabBitmapFont[i].p_TextureData, &GLI_g_stLoadTexture, 1);
    }
    PLD_M_vLoadInside(VID_g_stGeneralVideos, VID_g_stLoadGeneral);
    GAM_fn_vLoadAnimationsBanks(MNC_fn_xReadPointer(xAddress), 0, 1);
    MNC_fn_vFinishLoad();
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        hSuperObject = g_stFixInfo.a20_stObjects[i]->h_StandardGame->h_SuperObject;
        if (hSuperObject)
            memcpy(&g_a_LinksOfSuperObjectInFix[i], &hSuperObject->hFirstElementDyn, sizeof(PLD_tdstLinksOfSuperObject));
    }
    RND_g_stRandomStructure.a_ulIndex[0] = ulRandomIndex;
    SND_fn_bLoadBank("fixe");
    SND_fn_vFinishLoad("fixe");
    SND_fn_vFindBlockEvents(0);
    SHW_fn_vInitShadow(g_stEngineStructure.hGLDDevice, 1);
}

/* 0x0042AB60 */
void PLD_fn_vClearAnimationsBanks(int iStartBank, int iNumberOfBanks)
{
    int iEndBank;
    int i;

    iEndBank = iStartBank + iNumberOfBanks;
    for (i = iStartBank; i < iEndBank; i++)
    {
        g_tdstStackInfos[i][0].ulMaxPos = 0;
        g_ax_pA3dGENERAL[i] = NULL;
        g_tdstStackInfos[i][1].ulMaxPos = 0;
        g_ax_pVectors[i] = NULL;
        g_tdstStackInfos[i][2].ulMaxPos = 0;
        g_ax_pQuaternions[i] = NULL;
        g_tdstStackInfos[i][3].ulMaxPos = 0;
        g_ax_pHierarchies[i] = NULL;
        g_tdstStackInfos[i][4].ulMaxPos = 0;
        g_ax_pNTTO[i] = NULL;
        g_tdstStackInfos[i][5].ulMaxPos = 0;
        g_ax_pOnlyFrames[i] = NULL;
        g_tdstStackInfos[i][6].ulMaxPos = 0;
        g_ax_pChannels[i] = NULL;
        g_tdstStackInfos[i][7].ulMaxPos = 0;
        g_ax_pFramesNumOfNTTO[i] = NULL;
        g_tdstStackInfos[i][8].ulMaxPos = 0;
        g_ax_pFramesKFIndex[i] = NULL;
        g_tdstStackInfos[i][9].ulMaxPos = 0;
        g_ax_pKeyFrames[i] = NULL;
        g_tdstStackInfos[i][10].ulMaxPos = 0;
        g_ax_pEvents[i] = NULL;
        g_tdstStackInfos[i][11].ulMaxPos = 0;
        g_ax_pMorphData[i] = NULL;
        g_tdstStackInfos[i][12].ulMaxPos = 0;
        g_ax_pDeformations[i] = NULL;
    }
}

/* 0x0042ACF0 */
void FUN_0042ACF0(char *szName, unsigned char ucId)
{
    MNC_tdxAddress xAddress;

    xAddress = PLD_fn_xLoadArea(ucId, szName);
    if (xAddress != 0)
    {
        GAM_fn_vLoadAnimationsBanks(xAddress + 4, ucId, 1);
        MNC_fn_vFinishLoad();
    }
}

/* 0x0042AD30 */
void FUN_0042AD30(unsigned char ucId)
{
    PLD_fn_vClearAnimationsBanks(ucId, 1);
    MNC_fn_vCloseImage(ucId);
}

/* 0x0042AD50 */
void PLD_fn_vLoadLevel(char *_szLevelName)
{
    MNC_tdxAddress xAddress;
    MNC_tdxAddress xAlways;
    char szAnimName[32];
    char szBankName[1024];
    unsigned long i;
    unsigned long ulClass;
    unsigned long ulTempMemSize;
    unsigned long ulNbTextures;
    unsigned long ulMapSoundEventId;
    unsigned char ucId;
    struct tdstFamilyList_ *hFamily;
    HIE_tdstSuperObject *hSuperObject;

    DAT_00879BE0++;
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        hSuperObject = g_stFixInfo.a20_stObjects[i]->h_StandardGame->h_SuperObject;
        if (hSuperObject)
            memcpy(&hSuperObject->hFirstElementDyn, &g_a_LinksOfSuperObjectInFix[i], sizeof(PLD_tdstLinksOfSuperObject));
    }
    xAddress = PLD_fn_xLoadArea(1, _szLevelName);
    xAddress += 12;
    PLD_M_ulRead(ulClass);
    if (ulClass == 0)
        Erm_fn_iMessageBox("Error : data are debug but engine is release !", "Error", 0);
    xAddress += 4;
    HMU_fn_vInitNormalLevelMemory(0x19000);
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
    PLD_M_ulRead(ulTempMemSize);
    HMU_fn_vInitTempLevelMemory(ulTempMemSize);
    PLD_M_vReadText(&VIG_g_stActualVignette.szName[0x104], 0x104);
    VIG_fn_vLoadVignetteInStructure(&VIG_g_stActualVignette.szName[0x104]);
    VIG_fn_vDisplayVignette(1);
    VIG_g_stActualVignette.a_xBorderBlend[0] = 0.0f;
    VIG_g_stActualVignette.a_xBorderBlend[1] = 0.0f;
    VIG_g_stActualVignette.a_xBorderBlend[2] = 0.0f;
    VIG_g_stActualVignette.a_xBorderBlend[3] = 150.0f / 255.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[0] = 20.0f / 255.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[1] = 96.0f / 255.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[2] = 106.0f / 255.0f;
    VIG_g_stActualVignette.a_xBackgroundBlend[3] = 1.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][0] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][1] = 24.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][2] = 64.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[0][3] = 10.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][0] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][1] = 55.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][2] = 1.0f;
    VIG_g_stActualVignette.a_xCornerBlend[1][3] = 10.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][0] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][1] = 24.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][2] = 64.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[2][3] = 10.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][0] = 0.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][1] = 12.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][2] = 32.0f / 255.0f;
    VIG_g_stActualVignette.a_xCornerBlend[3][3] = 10.0f / 255.0f;
    VIG_g_stActualVignette.ulBarXStart = 20 * (unsigned long)VIG_g_stActualVignette.lBufferDimC / 640;
    VIG_g_stActualVignette.ulBarYStart = 20 * (unsigned long)VIG_g_stActualVignette.lBufferDim8 / 480;
    VIG_g_stActualVignette.ulBarXEnd = 620 * (unsigned long)VIG_g_stActualVignette.lBufferDimC / 640;
    VIG_g_stActualVignette.ulProgressBarLastPos = 0;
    VIG_g_stActualVignette.ulProgressBarCurPos = 0;
    VIG_g_stActualVignette.ulBarYEnd = 27 * (unsigned long)VIG_g_stActualVignette.lBufferDim8 / 480;
    VIG_g_stActualVignette.ulProgressBarDivisor = 3;
    VIG_g_stActualVignette.ulProgressBarAccum = 0;
    VIG_fn_vAddBarToVignette();
    VIG_g_stActualVignette.ucProgressBarEnabled = 1;
    VIG_fn_vAddToProgressBar(1);
    VIG_fn_vRefreshActualVignette();
    PLD_M_ulRead(ulClass);
    g_bFrozenWhenStart = (unsigned char)ulClass;
    PLD_M_ulRead(ulNbTextures);
    for (i = ulNbTextures; i < 1024; i++)
        GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
    for (i = ulNbTextures; i < 1024; i++)
    {
        PLD_M_vLoad(GLI_gs_aDEFTableOfTextureAlreadyRead[i], &GLI_g_stLoadTexture, 1);
    }
    for (i = ulNbTextures; i < 1024; i++)
    {
        PLD_M_ulRead(GLI_gs_aDEFTableOfTextureMemoryChannels[i]);
    }
    PLD_M_vLoad(GLI_BIG_GLOBALS->pvUnknown_5A58C, &GLI_g_stLoadTexture, 1);
    PLD_M_vLoad(gp_stActualWorld, &HIE_g_stLoadSuperObject, 1);
    PLD_M_vLoad(gp_stDynamicWorld, &HIE_g_stLoadSuperObject, 1);
    PLD_M_vLoad(gp_stInactiveDynamicWorld, &HIE_g_stLoadSuperObject, 1);
    PLD_M_vLoad(SECT_hFatherSector, &HIE_g_stLoadSuperObject, 1);
    /* never in the files */
    gs_hFirstSubMapPosition = NULL;
    xAddress += 4;
    xAlways = xAddress;
    xAddress += GAM_g_stLoadAlways.ulSizeInFile;
    PLD_M_vLoadInside(g_stObjectTypes, GAM_g_stLoadObjectType);
    PLD_M_vLoad(gp_stLight, &GLI_g_stLoadLight, 1);
    PLD_M_vLoad(g_hCharacterLauchingSoundEvents, &HIE_g_stLoadSuperObject, 1);
    PLD_M_vLoad(g_hCollisionGeoObj, &COL_g_stLoadCollideObject, 1);
    PLD_M_vLoad(g_hStaticCollisionGeoObj, &COL_g_stLoadCollideObject, 1);
    PLD_M_vLoad(g_stEngineStructure.a_hViewportArray, &GAM_g_stLoadViewport, C_ucMaxNbViewports);
    PLD_M_vLoadInside(g_stEngineStructure.hCameraList, GAM_g_stLoadCameraList);
    PLD_M_vLoadInside(g_stEngineStructure.hFamilyList, GAM_g_stLoadFamilyList);
    PLD_M_vLoadInside(g_stEngineStructure.hAlwaysActiveCharactersList, GAM_g_stLoadAlwaysActiveList);
    PLD_M_vLoadInside(g_stEngineStructure.hMainCharacterList, GAM_g_stLoadMainCharacterList);
    PLD_M_vLoad(g_stEngineStructure.h_StdCamCaracter, &HIE_g_stLoadSuperObject, 1);
    PLD_M_ulRead(g_stEngineStructure.ulNumberOfSOLAllocated);
    PLD_M_ulRead(g_stEngineStructure.ulNumberOfSOLLoaded);
    /* never in the files */
    g_stEngineStructure.p_hSOL = NULL;
    xAddress += 4;
    PLD_M_vLoad(g_stEngineStructure.stCineManager, &GAM_g_stLoadCineManager, 1);
    g_stEngineStructure.ucCurrentLevel = MNC_fn_ucRead(xAddress);
    IPO_g_ucNumberOfRLITables = MNC_fn_ucRead(xAddress + 1);
    xAddress += 4;
    PLD_M_vLoad(COL_g_d_lTaggedFacesTable, &MNC_g_stLoadFloats, MNC_fn_lRead(xAddress + 4));
    COL_g_lMaxNumberOfTaggedFaces = MNC_fn_lRead(xAddress);
    xAddress += 4;
    PLD_M_vLoad(g_hCollisionGeoObj, &COL_g_stLoadCollideObject, 1);
    PLD_M_vLoad(g_hStaticCollisionGeoObj, &COL_g_stLoadCollideObject, 1);
    PLD_M_ulRead(ulMapSoundEventId);
    /* the table of the sound events: their loader knows them */
    xAddress += 8;
    PLD_M_vLoadInside(SAI_g_stInternalStructure, SAI_g_stLoadInternalStructure);
    PLD_M_ulRead(GLI_g_ulNbUnknown6152A0);
    PLD_fn_vLoadPointers(&GLI_g_d_vUnknown61529C, xAddress, &GEO_g_a_stLoadGeometricObject[GAM_g_eEdition], GLI_g_ulNbUnknown6152A0);
    PLD_fn_vLoadPointers(&GLI_g_d_vUnknown6152A4, xAddress + 4, &ISI_g_stLoadISI, GLI_g_ulNbUnknown6152A0);
    xAddress += 8;
    PLD_M_ulRead(GLI_g_ulNumberOfVisualMaterials);
    PLD_fn_vLoadPointers(&GLI_g_pArrayOfVisualMaterial, xAddress, &GLI_g_stLoadMaterial, GLI_g_ulNumberOfVisualMaterials);
    xAddress += 4;
    PLD_M_vLoad(g_hDemoSOList, &GAM_g_stLoadDemoList, 1);
    for (i = 0; i < g_stFixInfo.ulNbObject; i++)
    {
        MNC_fn_vReadFloats(&g_stFixInfo.a20_stObjects[i]->h_3dData->stGLIObjectMatrix, xAddress, 0x54 / 4);
        xAddress += 0x54;
    }
    GAM_fn_vLoadAnimationsBanks(MNC_fn_xReadPointer(xAddress), 1, 4);
    /* the last is filled first: the always objects are lists, and others point to single ones of them */
    MNC_fn_vLoadInside(&g_stAlways, xAlways, &GAM_g_stLoadAlways, 1);
    MNC_fn_vFinishLoad();
    fn_vAllocMindForAlways();
    FUN_0040DB90(GLI_BIG_GLOBALS->pvUnknown_5A58C);
    for (i = 0; i < GLI_g_ulNumberOfVisualMaterials; i++)
        FUN_00415570(GLI_g_pArrayOfVisualMaterial[i]);
    if (SDL_strcasecmp(FIL_g_aaszPathRegistry[0], "tribe") == 0 || SDL_strcasecmp(FIL_g_aaszPathRegistry[0], "gametrib") == 0)
        SND_fn_bInitDataLoadSnd("Tribe");
    else if (SDL_strcasecmp(FIL_g_aaszPathRegistry[0], "menu") == 0 || SDL_strcasecmp(FIL_g_aaszPathRegistry[0], "gamemenu") == 0)
        SND_fn_bInitDataLoadSnd("MenuBank");
    else if (SDL_strcasecmp(FIL_g_aaszPathRegistry[0], "fish") == 0 || SDL_strcasecmp(FIL_g_aaszPathRegistry[0], "gamefish") == 0)
        SND_fn_bInitDataLoadSnd("RaymanSF");
    strcpy(szBankName, fn_p_szGetLevelName());
    strrchr(szBankName, 0);
    SND_fn_bLoadBank(szBankName);
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, 1))
        {
            ucId = fn_ucFindFamilyIdOfFamilyType(hFamily->otObjectFamilyType);
            if (!g_ax_pA3dGENERAL[hFamily->ucStorageBank])
                GAM_fn_bIsFamilyToLoad(ucId);
        }
    }
    GAM_fn_vInitFamiliesToLoad();
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, 1))
            GAM_fn_vSetFamilyToLoad(hFamily);
    }
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, 1))
        {
            ucId = fn_ucFindFamilyIdOfFamilyType(hFamily->otObjectFamilyType);
            if (!g_ax_pA3dGENERAL[hFamily->ucStorageBank] && GAM_fn_bIsFamilyToLoad(ucId))
            {
                sprintf(szAnimName, "Anim\\ani%d", ucId);
                FUN_0042ACF0(szAnimName, hFamily->ucStorageBank);
                SND_fn_bLoadBank(FUN_0042A430(ucId));
            }
        }
    }
    for (hSuperObject = gp_stDynamicWorld->hFirstElementDyn; hSuperObject; hSuperObject = hSuperObject->hNextBrotherDyn)
    {
        if (hSuperObject->ulTypeOfLinkedObject == 2 && (hSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->ucOptional & 1))
        {
            ucId = fn_ucFindPersonalIdOfPersonalType(hSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType);
            printf("dyn. inst. %s (%3d) \n", fn_szFindPersonalTypeNameOfPersonalType(hSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType), ucId);
            if (GAM_fn_bIsActorToLoad(ucId))
            {
                printf("loading !\n");
                SND_fn_bLoadBank(FUN_0042A460(ucId));
            }
        }
    }
    SND_fn_vFinishLoad("GAME");
    g_stBeginMapSoundEvent.Id = (unsigned long)SND_fn_pstGetBlockEventFromId(ulMapSoundEventId);
    g_bBeginMapSoundEventFlag = g_stBeginMapSoundEvent.Id != 0;
    SND_fn_vFindBlockEvents(1);
    VIG_fn_vAddToProgressBar(1);
    HMU_fn_vSetMemoriesInLevelMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetLevelNormalMemoryBlock());
}

/* 0x0042B580 */
void FUN_0042B580(void)
{
    HIE_tdstSuperObject *hSprObj;
    unsigned char ucId;

    for (hSprObj = gp_stDynamicWorld->hFirstElementDyn; hSprObj; hSprObj = hSprObj->hNextBrotherDyn)
    {
        if (hSprObj->ulTypeOfLinkedObject == 2 && (hSprObj->hLinkedObject.p_stCharacter->h_StandardGame->ucOptional & 2))
        {
            ucId = fn_ucFindPersonalIdOfPersonalType(hSprObj->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType);
            if (GAM_fn_bIsActorToLoad(ucId))
                SND_fn_bUnloadBank(FUN_0042A460(ucId));
        }
    }
}

/* 0x0042B5E0 */
void PLD_fn_vUnLoadLevelFamilies(void)
{
    struct tdstFamilyList_ *hFamily;

    FUN_0042B580();
    for (hFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; hFamily; hFamily = hFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(hFamily, 1) && g_ax_pA3dGENERAL[hFamily->ucStorageBank])
        {
            FUN_0042AD30(hFamily->ucStorageBank);
            SND_fn_bUnloadBank(FUN_0042A430(fn_ucFindFamilyIdOfFamilyType(hFamily->otObjectFamilyType)));
        }
    }
}

/* 0x0042B640 */
void PLD_fn_vUnLoadLevel(void)
{
    VIG_fn_vFreeVignette();
    SND_fn_bUnloadBank("GAME");
    HMU_fn_vDeleteLevelMemories();
    MNC_fn_vCloseImage(1);
}

/* 0x0042B660 */
void PLD_fn_vUnLoadFix(void)
{
    MNC_fn_vCloseImage(0);
    FUN_004083F0(g_stEngineStructure.hGLDDevice);
    SND_fn_bUnloadBank("fixe");
    strcpy(g_stEngineStructure.szLevelName, g_stEngineStructure.szNextLevelName);
    if (g_a_LinksOfSuperObjectInFix)
        HMU_fn_vFree(&g_a_LinksOfSuperObjectInFix, 1);
}
