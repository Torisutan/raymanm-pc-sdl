#include "GAM.h"
#include "GLI/Material.h"
#include "GAM/ErrGame.h"
#include "GAM/ToolCam.h"
#include "GAM/Family.h"
#include "FIL/Specif/PC_File.h"
#include "AGO/AGO_pub.h"
#include "AI/AI_Proto.h"
#include "FON/FonPub.h"
#include "GAM/Chat.h"
#include "GAM/CineDef.h"
#include "GAM/GamOpt.h"
#include "GAM/GamSave2.h"
#include "GAM/GameITF.h"
#include "GAM/Micros.h"
#include "GAM/MultiVP.h"
#include "GAM/ObjType.h"
#include "GAM/PlayAnim.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/TextFrmt.h"
#include "GAM/ZdxStuff.h"
#include "GAM/ZeMem.h"
#include "GAM/Specif/PC/Demos.h"
#include "GAM/Specif/PC/Initeng.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "GEO/Culling.h"
#include "GEO/GeoMem.h"
#include "GLI/Init_Gli.h"
#include "GLI/Specif/PC_DevVpt.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Texture.h"
#include "GLI/watrplan.h"
#include "INT/Inters.h"
#include "IPT/IPT_Main.h"
#include "MOR/u_morph.h"
#include "Mat/matspscl.h"
#include "PLD/pld_call.h"
#include "RND/RND_Main.h"
#include "SAI/Sai_main.h"
#include "SCT/SectList.h"
#include "SCT/Sectdraw.h"
#include "TXT/DisplayText.h"
#include "VID/VID_Pub.h"
#include "VIG/Specif/PC_Vignette.h"
#include "GAM/AlwAct.h"
#include "GAM/Edition.h"
#include "SND/snd3d.h"
#include "SND/sndactor.h"
#include "SND/sndunknown00460430.h"
#include "SND/sndunknown004621d0.h"
#include "SND/sndstdio.h"
#include <stdio.h>
#include <string.h>

extern void FUN_0056FD50(void *);
long GAM_g_lNbLoadedLevels;
extern char g_szTrueExePath[];
extern char VIG_g_szBankOfLanguage[];
extern struct GLI_tdstMaterial_ *g_hMaterialForText;
extern long g_AlphabetCharacterPointer;
extern unsigned char GLI_g_bSaveFog;
extern unsigned char g_bInGameMenu;
extern HIE_tdxHandleToSuperObject g_hLoadedSuperObjectRoot;
long DAT_005AF790 = 1;
extern long AGO_g_iIndexOfClippedSprite;
extern char GLI_cGlobalFogIsOn;
extern float *GLI_g_d_xNoise;
extern struct GLI_tdstMaterial_ *GLI_g_hQuadMaterial;

/* 0x0042BFD0 */
void fn_vInitSoundDirectories(void)
{
    char szSound[2 * FIL_PATH_BUFFER_SIZE];
    char szPath[3 * FIL_PATH_BUFFER_SIZE];

    if (GAM_g_eEdition == GAM_eRaymanArena)
    {
        sprintf(szSound, "%sBIN\\Sound.cnt", FIL_PATH_BUFFER(0));
        SND_fn_vOpenConcatFile(szSound);
    }
    sprintf(szSound, "%s%s\\World\\Sound", FIL_PATH_BUFFER(0), "BIN");
    SND_fn_bAddDataDirectory(g_szTrueExePath);
    strcat(szSound, "\\");
    SND_fn_bAddDataDirectory(szSound);
    sprintf(szPath, "%s%s\\", szSound, "ambiances");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "ambiance");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "bruitages");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "bruitage");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "musiques");
    SND_fn_bAddDataDirectory(szPath);
    sprintf(szPath, "%s%s\\", szSound, "musique");
    SND_fn_bAddDataDirectory(szPath);
    if (strcmp(VIG_g_szBankOfLanguage, ""))
    {
        sprintf(szPath, "%s%s\\", szSound, VIG_g_szBankOfLanguage);
        SND_fn_bAddDataDirectory(szPath);
    }
}

/* 0x0042C180 */
void fn_vInitSound(void)
{
    SND_tdstInitStruct stSndInit;

    FUN_0056FD50(fn_szGetEngineDLLPath());
    fn_vInitSoundStruct(&stSndInit);
    SND_fn_iInitSound(&stSndInit);
    SND_fn_bInitDataLoadSnd("RaymanM");
}

/* 0x0042C1C0 */
void fn_vInitDataPaths(void)
{
    char szPath[2 * FIL_PATH_BUFFER_SIZE];

    fn_vSetEngineDLLPath("DLL");
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World");
    fn_vSetWorldDataPath(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\World\\Levels");
    fn_vSetLevelsDataPath(szPath);
    fn_vInitSoundDirectories();
    VIG_fn_vCloseBigFileVignette();
    sprintf(szPath, "%sBIN\\%s", FIL_PATH_BUFFER(0), GAM_fn_szGetVignettesFileName());
    VIG_fn_vOpenBigFileVignette(szPath);
    GLI_fn_vCloseBigFileTextures();
    sprintf(szPath, "%sBIN\\%s", FIL_PATH_BUFFER(0), GAM_fn_szGetTexturesFileName());
    GLI_fn_vOpenBigFileTextures(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\Vignette");
    fn_vSetVignettesDataPath(szPath);
    strcpy(szPath, "Videos");
    fn_vSetVideosDataPath(szPath);
    strcpy(szPath, fn_szGetGameDataPath());
    strcat(szPath, "\\Options");
    fn_vSetOptionsDataPath(szPath);
}

/* 0x0042C3D0 */
void fn_vInitEngineStructure(void)
{
    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    g_stEngineStructure.eInputMode = IM_Normal;
    g_stEngineStructure.eDisplayFixMode = DFM_DisplayAll;
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hMainCharacterList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hAlwaysActiveCharactersList);
    g_stEngineStructure.ucPreviousLevel = 0;
    g_stEngineStructure.ucExitIdToQuitPrevLevel = 0;
    g_stEngineStructure.ucLevelGlobalCounter = 0;
    g_stEngineStructure.ucNumberOfPlayersInMultiMode = 1;
    g_stEngineStructure.ucNumberOfColumnsInMultiMode = 1;
    g_stEngineStructure.ucMiniScreenRatioInMultiMode = 0;
    memset(g_stEngineStructure.a_hSO_CurrentMainPlayers, 0, sizeof(g_stEngineStructure.a_hSO_CurrentMainPlayers));
}

/* 0x0042C470 */
void fn_vPlayIntroVideos(void)
{
    char szLanguage[256] = "English";

    GAM_fn_vReadStringInUbiIniFile("RaymanM", "Language", 255, szLanguage);
    if (GAM_fn_lReadIntInUbiIniFile("YamakasiVideo", 1) && !SDL_strcasecmp(szLanguage, "French"))
    {
        VID_fn_vPlayVideoFile("Videos\\Yamakasi.bik", 0, 0, 0, 0x4000);
        GAM_fn_vWriteStringInUbiIniFile("RaymanM", "YamakasiVideo", "0");
    }
    VID_fn_vPlayVideoFile("Videos\\Ubi.bik", 0, 0, 0, 0x4000);
    VID_fn_vPlayVideoFile("Videos\\Intro.bik", 1, 0, 0, 0x4000);
}

/* 0x0042C580 */
void fn_vInitStorageBankOfFix(void)
{
    fn_vSetMaxOfStorageBank(0, 0, 1500);
    fn_vSetMaxOfStorageBank(0, 1, 65534);
    fn_vSetMaxOfStorageBank(0, 2, 60000);
    fn_vSetMaxOfStorageBank(0, 3, 5000);
    fn_vSetMaxOfStorageBank(0, 4, 40000);
    fn_vSetMaxOfStorageBank(0, 5, 30000);
    fn_vSetMaxOfStorageBank(0, 6, 30000);
    fn_vSetMaxOfStorageBank(0, 7, 52000);
    fn_vSetMaxOfStorageBank(0, 8, 230000);
    fn_vSetMaxOfStorageBank(0, 9, 70000);
    fn_vSetMaxOfStorageBank(0, 10, 10000);
    fn_vSetMaxOfStorageBank(0, 11, 30000);
    fn_vSetMaxOfStorageBank(0, 12, 3000);
}

/* 0x0042C640 */
void fn_vFirstInitEngine(void)
{
    GAM_g_lNbLoadedLevels = 0;
    fn_vInitDefaultValuesForSoundVolumes();
    GLI_fn_vCreateFadeMaterial();
    CHAT_fn_vInit();
    fn_vInitEngineStructure();
    MTH_fn_vInit();
    g_ucIsEdInGhostMode = 0;
    fn_vFirstInitEngineClock();
    fn_vVerifySomeProgramVariables();
    fn_vInitFrameLenght();
    GAM_fn_vCreateGameDeviceAndViewPorts();
    GLI_PC_fn_vSetOverlayDevice(g_stEngineStructure.hGLDDevice, (GLD_tdhViewport)(g_stEngineStructure.a_hGLDFixViewport[0] - 1));
    VIG_fn_vInitVignette();
    FON_fn_vInitFonts();
    DEMO_fn_vAllocateMemory();
    fn_vPlayIntroVideos();
    fn_vInitStorageBanks();
    fn_vInitDataPaths();
    VIG_fn_vFreeVignette();
    VIG_fn_vLoadVignetteInStructure("UbiSoft.bmp");
    VIG_fn_vDisplayVignette(1);
    fn_vInitStorageBankOfFix();
    GAM_fn_vGiveMouseToGame();
    GAM_fn_vCaptureMouse();
    fn_v_InitInterpol();
    fn_vInitSound();
    GAM_fn_bInitSoundTypes();
    fn_vInitMicrosFunction();
    GAM_fn_vCreateListOfLevel();
    fn_vFirstInitObjectTypeStructure();
    PLD_fn_vLoadFix();
    IPT_fn_vInitDevices(GAM_fn_p_stGetWindow(), 0);
    PLA_fn_vCreateAndInitHeaps();
    fn_vFirstTimeInitCollisionGeometricObject();
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCharacterPosition);
    MAT_fn_vSetIdentity(&g_stEngineStructure.stMainCameraPosition);
    g_stEngineStructure.bResurection = 0;
    HIE_fn_vCreateMatrixStack();
    GEO_fn_vInitBoundingVolumeMaterial();
    TFMT_vSetDefaultValuesCharacter(1.0f, 2.0f, 0.0f);
    GLI_xCreateMaterial(&g_hMaterialForText);
    GLI_xSetMaterialType(g_hMaterialForText, 0x4DDC47F6);
    GLI_fn_vDoCompleteFadeOut(4);
    g_stEngineStructure.stCineManager = 0;
}

/* 0x0042C7A0 */
void fn_vInitEngineWhenInitApplication(void)
{
    HMU_fn_vFirstInit();
    if (g_ucGameModuleId == 0xFF)
        g_ucGameModuleId = Erm_fn_ucInitErrMsg();
    GAM_fn_vReadUbiIniFileForGame();
    GAM_fn_vInitLoadingLevelProperties();
    GAM_fn_vTreatExeParameters();
    g_stEngineStructure.eEngineMode = 1;
    GEO_xInitGEOError();
    IPT_fn_vFirstInitInput();
    RND_fn_vFirstInitRandom();
    INT_fn_vFirstInit();
    SAI_fn_vFirstInit();
    FIL_fn_vFirstInit();
    FON_fn_vFirstInit();
    AI_fn_vFirstInit();
    MAT_fn_vFirstInit();
    SCT_fn_vFirstInit();
    VID_fn_vFirstInit();
    VIG_fn_vFirstInit();
    SAV2_fn_vFirstInit();
    fn_vInitFontOfGame();
    HMU_fn_vInitNormalFixMemory(600000);
    HMU_fn_vSetMemoriesInFixMode();
    GLI_vSignalCurrentMemoryChannel(HMU_fn_ucGetFixNormalMemoryBlock());
    HMU_fn_vInitTempFixMemory(15000000);
    /* 30000000 in the original: the areas are there twice, as in the file and as loaded */
    HMU_fn_vInitBinaryMemory(60000000);
    GAM_fn_vSetEngineInFixMode();
}

/* 0x0042C860 */
void fn_vReloadLevel(void)
{
    float a_xNear[C_ucMaxNbViewports];
    tdstEngineTimerStructure stEngineTimer;
    char szFirstLevelName[260];
    char szNextLevelName[260];
    FIL_tdxHandleToFileNameList hLevelNameList;
    tdeEngineMode eEngineMode;
    unsigned char ucPreviousLevel, ucExitIdToQuitPrevLevel;
    unsigned char ucIndex;

    hLevelNameList = g_stEngineStructure.hLevelNameList;
    eEngineMode = g_stEngineStructure.eEngineMode;
    strcpy(szFirstLevelName, g_stEngineStructure.szFirstLevelName);
    strcpy(szNextLevelName, g_stEngineStructure.szNextLevelName);
    ucPreviousLevel = g_stEngineStructure.ucPreviousLevel;
    ucExitIdToQuitPrevLevel = g_stEngineStructure.ucExitIdToQuitPrevLevel;
    for (ucIndex = 0; ucIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; ucIndex++)
        a_xNear[ucIndex] = ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->xNear;
    stEngineTimer = g_stEngineStructure.stEngineTimer;
    PLD_fn_vLoadLevel(g_stEngineStructure.szLevelName);
    for (ucIndex = 0; ucIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; ucIndex++)
    {
        ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->p_stCam = g_stEngineStructure.a_p_stFixCamera[ucIndex];
        ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[ucIndex].p_vSpecificToXD)->xNear = a_xNear[ucIndex];
    }
    ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[4].p_vSpecificToXD)->p_stCam = g_stEngineStructure.a_p_stFixCamera[4];
    ((GLI_tdstSpecificAttributesFor3D *)g_stEngineStructure.a_stFixViewportAttr[4].p_vSpecificToXD)->xNear = a_xNear[4];
    strcpy(g_stEngineStructure.szFirstLevelName, szFirstLevelName);
    strcpy(g_stEngineStructure.szNextLevelName, szNextLevelName);
    g_stEngineStructure.ucExitIdToQuitPrevLevel = ucExitIdToQuitPrevLevel;
    g_stEngineStructure.ucPreviousLevel = ucPreviousLevel;
    g_stEngineStructure.stEngineTimer = stEngineTimer;
    g_stEngineStructure.hLevelNameList = hLevelNameList;
    g_stEngineStructure.eEngineMode = eEngineMode;
}

/* 0x0042C9E0 */
void fn_vInitLevelLoop(void)
{
    unsigned long i;
    char szLanguage[260];
    char *sz;
    int j;

    SECT_fnvInitGlobalsForActivity();
    fn_vReloadLevel();
    if (GAM_g_eEdition == GAM_eRaymanArena)
        fn_vSetAllAlwaysActiveCharacters();
    GAM_fn_vInitFamiliesToLoad();
    GAM_fn_vInitActorsToLoad();
    GLI_g_bSaveFog = 0;
    GLD_bSetBackgroundColorForDevice(fn_hGetGLDDevice(0), 0);
    g_AlphabetCharacterPointer = 0;
    g_bInGameMenu = 0;
    fn_vSetDisplayFlag(0, 1);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    GLI_vEndofGeometricLoad();
    fn_vInitAllObjectsWhenMapJustLoaded();
    CAM_fn_vInitCameras();
    g_hLoadedSuperObjectRoot = SECT_hFatherSector;
    SAI_fn_bInitAllWhen(2);
    fn_vInitDeadLoop();
    GAM_fn_vActualizeAllGameViewportSize();
    TXT_vInit();
    if (g_stEngineStructure.eEngineMode == 5 || g_stEngineStructure.eEngineMode == 3)
    {
        if (g_bBeginMapSoundEventFlag)
        {
            GAM_fn_vSaveBlockEventSlotMemory(g_stBeginMapSoundEvent.pstPtr, 0);
            SND_fn_s32SendRequestSound(-1, -1, g_lSoundObjectTypeMusic, g_stBeginMapSoundEvent, 0, NULL);
        }
    }
    InitArrayOfDynamicFunction(g_a_pfnDynamicFunction);
    IPT_fn_vResetInputEntry();
    PLA_fn_vInitHeaps();
    DAT_005AF790 = 0;
    GLI_cGlobalFogIsOn = 0;
    GLI_vInitWaterplaneModule();
    IPT_fn_vActivateAllEntryElements();
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
    memset(g_a_hSOCurrentMainSector, 0, sizeof(g_a_hSOCurrentMainSector));
    AGO_vInit();
    szLanguage[0] = 0;
    GAM_fn_vReadStringInUbiIniFile("RaymanM", "Language", 260, szLanguage);
    j = 0;
    g_stEngineStructure.ucCurrentLanguage = (unsigned char)j;
    for (; j < g_stEngineStructure.ucNbLanguages; j++)
    {
        if (!SDL_strcasecmp(szLanguage, g_stEngineStructure.p_stLanguageTable[j].szLanguageCode))
        {
            g_stEngineStructure.ucCurrentLanguage = j;
            break;
        }
    }
    GAM_MultiVP_fn_vInitMultiPlayerMode();
    GLD_PC_fn_vRestartFrameTimer();
    AGO_g_iIndexOfClippedSprite = -1;
    GLI_fn_vCreateBuffersOfFamilies();
    GLI_fn_vCreateBuffersOfSectors();
    GLI_fn_vCreateBuffersOfGeometricObjects();
    GLI_fn_vDoCompleteFadeOut(4);
}

/* 0x0042CBF0 */
void fn_vDesInitLevelLoop(void)
{
    SAV2_fn_vCloseSearchOfSaves();
    GLI_fn_vFreeBuffersOfGeometricObjects();
    GLI_g_d_xNoise = NULL;
    GLI_g_hQuadMaterial = NULL;
    SND_fn_vKillAllObjectSound();
    fn_vDesInitDeadLoop();
    fn_vStopEngineClock();
    SPO_ReinitSuperimposedArray();
    fn_vKillAllAlwaysModel();
    fn_vLastDesinitAlwaysStructure();
    CINE_fn_pResetCineList();
    PLD_fn_vUnLoadLevelFamilies();
    fn_vDesinitFamilyStructureForPriority(HMU_fn_ucGetLevelNormalMemoryBlock());
    fn_vDestroyAllHierarchy(gp_stActualWorld);
    fn_vLastDeinitMorphTaskList();
    fn_vLockStorageBanks();
    g_hLoadedSuperObjectRoot = 0;
    fn_vRemoveAllMicros();
    fn_vReputGameViewportCamera();
    GLI_fn_vReleaseRenderingTexture();
    fn_vFreeLevelAllowedMemory();
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hCameraList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hMainCharacterList);
    LST2_M_DynamicInitAnchor(&g_stEngineStructure.hAlwaysActiveCharactersList);
    if (g_stEngineStructure.eEngineMode == 6)
        VID_fn_vPlayVideoIfAskedAfterLevel();
}

void FUN_0056FD50(void *p_vUnknown)
{
}
