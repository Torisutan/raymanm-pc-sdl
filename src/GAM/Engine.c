#include <SDL3/SDL_stdinc.h>
#include "GAM/GamOpt.h"
#include "GAM.h"
#include "GAM/ErrGame.h"
#include "GAM/GameITF.h"
#include "IPT/IPT_Main.h"
#include "GAM/Input.h"
#include "GAM/ToolCam.h"
#include "FIL/Specif/PC_File.h"
#include "GAM/DspFix.h"
#include "GLI/Texture.h"
#include "AI/Procedur.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/Specif/PC/Demos.h"
#include "GAM/Specif/PC/Initeng.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "PLD/pld_call.h"
#include "SHW/ShwFunct.h"
#include "VIG/Specif/PC_Vignette.h"
#include "NET/netsession.h"
#include "SND/snddirectory.h"
#include "GAM/FourPlayers.h"
#include "GAM/MenuHidden.h"
#include "GAM/MenuLan.h"
#include <stdio.h>

int g_bMinimalLoading = 0;

/* 0x0042CCC0 */
unsigned char fn_bEndOfGame(void)
{
    unsigned char ucReturn;
    ucReturn = 0;
    if (g_stEngineStructure.eEngineMode == 2)
        ucReturn = 1;
    return ucReturn;
}

/* 0x0042CCD0 */
unsigned char fn_bEndOfOneStep(void)
{
    unsigned char ucReturn;
    ucReturn = 0;
    if ((g_stEngineStructure.eEngineMode == 2) ||
        (g_stEngineStructure.eEngineMode == 6) ||
        (g_stEngineStructure.eEngineMode == 8))
    {
        ucReturn = 1;
    }
    return ucReturn;
}

extern unsigned char g_bFrozenWhenStart;
int bChangedGamedataDirectory = 0;
extern char szLastFixLoaded[2 * FIL_PATH_BUFFER_SIZE];
unsigned char g_bSectorDisplayPriorityFixed = 0;
unsigned char g_a4_ucSectorDisplayPriority[4];
unsigned char g_ucCurrentViewport = 0;

static unsigned char gs_bFirstFrame;        /* the picture of the loading is still to be faded out */

/* 0x0042CCF0 */
void fn_vChooseTheGoodInit(void)
{
    char szFixName[2 * FIL_PATH_BUFFER_SIZE];
    char szPath[2 * FIL_PATH_BUFFER_SIZE];

    g_stEngineStructure.ucCurrentImportance = 10;
    gs_bFirstFrame = 1;
    switch (g_stEngineStructure.eEngineMode)
    {
    case 1:
        fn_vFirstInitEngine();
        fn_vFreeNextLevelName();
        fn_vChangeEngineMode(3);
    case 3:
        GAM_fn_vActualizeAllGameViewportSize();
        fn_vInitGameLoop();
        fn_vChangeEngineMode(9);
        fn_vValidateAllOption();
        fn_vFreeNextLevelName();
        fn_vStartEngineClock();
        if (g_bFrozenWhenStart)
        {
            fn_vSaveEngineClock();
            g_stEngineStructure.bEngineFrozen = 1;
        }
        GLI_fn_vInitInstantFadeIn(4);
        break;
    case 5:
        if (bChangedGamedataDirectory)
        {
            bChangedGamedataDirectory = 0;
            sprintf(szPath, "%sBIN/fix.lvl", FIL_PATH_BUFFER(0));
            if (SDL_strcasecmp(szLastFixLoaded, szPath))
            {
                SND_fn_vPurgeDataDirectory();
                fn_vInitSoundDirectories();
                IPT_fn_vDesinitInput();
                PLD_fn_vUnLoadFix();
                PLD_fn_vLoadFix();
                IPT_fn_vInitDevices(GAM_fn_p_vGetWindow(), 0);
                GLI_fn_vCloseBigFileTextures();
                VIG_fn_vCloseBigFileVignette();
                sprintf(szFixName, "%sBIN\\%s", FIL_PATH_BUFFER(0), GAM_fn_szGetTexturesFileName());
                GLI_fn_vOpenBigFileTextures(szFixName);
                sprintf(szFixName, "%sBIN\\%s", FIL_PATH_BUFFER(0), GAM_fn_szGetVignettesFileName());
                VIG_fn_vOpenBigFileVignette(szFixName);
                VIG_fn_vFreeVignette();
                VIG_fn_vLoadVignetteInStructure("UbiSoft.bmp");
                VIG_fn_vDisplayVignette(1);
            }
        }
        fn_vInitLevelLoop();
        GAM_fn_vOpenPausePages();
        fn_vChangeEngineMode(9);
        fn_vValidateAllOption();
        GLI_fn_vInitInstantFadeIn(4);
        break;
    case 7:
        fn_vInitDeadLoop();
        GAM_fn_vOpenPausePages();
        fn_vValidateAllOption();
        fn_vChangeEngineMode(9);
        GLI_fn_vInitInstantFadeIn(4);
        break;
    default:
        M_GameFatalError(E_uwGameChooseTheGoodInitInvalidMode);
        break;
    }
}

/* 0x0042CF70 */
void fn_vChooseTheGoodDesInit(void)
{
    switch (g_stEngineStructure.eEngineMode)
    {
    case 2:
        fn_vDesInitLevelLoop();
        PLD_fn_vUnLoadFix();
        fn_vLastDesinitEngine();
        break;

    case 6:
        
        GAM_fn_vEndLanRace();
        fn_vDesInitLevelLoop();
        fn_vSetLevelName(fn_p_szGetNextLevelName());
        fn_vChangeEngineMode(5);
        break;

    case 8:
        fn_vDesInitDeadLoop();
        fn_vChangeEngineMode(7);
        break;

    default:
        M_GameFatalError(E_uwGameChooseTheGoodDesinitInvalidMode);
        break;
    }
}

static void fn_vShowFrame(void)
{
    if (g_stEngineStructure.eEngineMode != 8)
    {
        GLI_fn_vDoInstantFadeIn();
        if (!GLD_bFlipDeviceWithSynchro(g_stEngineStructure.hGLDDevice, 254))
            M_GameFatalError(E_uwGameCantFlipDevice);
    }
}

/* 0x0042CFF0. The original shows each picture after the next frame has been computed, and reads the input before it waits
   for the screen: what a key does is seen two frames later than here. */
void fn_vOneTrame(void)
{
    int i;
    unsigned char uc_ViewPortIndex;
    unsigned char bFirstFrame;

    g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
    NET_fn_vUpdate();
    GAM_fn_vUpdateLanMenu();
    GAM_fn_vUpdateHiddenPages();
    GAM_fn_vUpdateFourPlayers();
    if (!fn_bEndOfGame())
    {
        fn_vEngine();
        AI_vBatchProccessOrder();
        GAM_fn_vPlaceTextsOfFourPlayers();
        if (g_stEngineStructure.eEngineMode != 2)
        {
            bFirstFrame = gs_bFirstFrame;
            gs_bFirstFrame = 0;
            if (bFirstFrame)        /* its wait belongs to the time before the first frame */
                fn_vShowFrame();
            fn_vActualizeEngineClock();
            SHW_fn_vInitShadowCounter();
            GLD_bClearViewportWithChoice(g_stEngineStructure.hGLDDevice, 0, 3);
            if (g_bSectorDisplayPriorityFixed)
            {
                for (i = 0; i < 4; i++)
                {
                    uc_ViewPortIndex = g_a4_ucSectorDisplayPriority[i];
                    if (uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode)
                    {
                        g_ucCurrentViewport = uc_ViewPortIndex;
                        fn_vDisplayAll(uc_ViewPortIndex);
                    }
                }
            }
            else
            {
                for (uc_ViewPortIndex = 0; uc_ViewPortIndex < g_stEngineStructure.ucNumberOfPlayersInMultiMode; uc_ViewPortIndex++)
                {
                    g_ucCurrentViewport = uc_ViewPortIndex;
                    fn_vDisplayAll(uc_ViewPortIndex);
                }
            }
            g_ucCurrentViewport = 255;
            CAM_fn_vActualizeAViewport(4);
            HIE_fn_vInitMatrixStack();
            HIE_fn_bInitCameraMatrixStack(&g_stEngineStructure.a_stViewportAttr[4]);
            fn_vDisplayFix(4);
            fn_vClearPlayanimTempGeometricObjects();
            if (!bFirstFrame)
                fn_vShowFrame();
            fn_vPumpWindowEvents();
            fn_vEngineReadInput();
        }
    }
}
