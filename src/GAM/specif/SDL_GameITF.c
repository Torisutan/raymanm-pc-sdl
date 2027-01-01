#include <SDL3/SDL.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h>
#endif
#include "app/regress.h"
#include "GAM.h"
#include "GAM/Edition.h"
#include "GAM/GameITF.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "FIL/Specif/PC_Path.h"
#include "INO/INO.h"
#include "INO/Specif/PC_INO.h"
#include "IPT/IPT_Main.h"
#include "MMG/ErrMmg.h"
#include "GLI/Init_Gli.h"
#include "GLI/Tex.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Texture.h"
#include "SHW/ShadDraw.h"
#include "SHW/ShwFunct.h"
#include "SND/SND.h"
#include "TMR/Specif/SDL_Timer.h"
#include "VID/Specif/VID_Specif.h"
#include "VIG/Specif/PC_Vignette.h"
#include "r2common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GAM_C_ulNoPause     2000        /* ms after the focus came back in which its loss does not pause */
#define GAM_C_lTitleBar     40          /* and the edges of a window, more than any desktop needs */
#define GAM_C_szGameDir     "--game-dir="
#define GAM_C_iNoGameFiles  10          /* exit code, explained in recomplauncher.json */

GLI_tdstSpecificAttributesFor3D g_Attributes3D;
GLD_tdhViewport                 g_hViewport;
GLD_tdhDevice                   g_hDeviceHandle;

static SDL_Window   *gs_p_stWindow = NULL;
static char          gs_szCmdLine[256];
static int           gs_bExit = 0;              /* the window was closed */
static int           gs_bPaused = 0;            /* the window has lost the focus */
static unsigned int  gs_ulTimeOfReturn = 0;     /* when it got the focus back */
static unsigned char gs_bMouseBelongsToGame = 0;          /* 0x005C0044: the mouse belongs to the game (name not known) */

/* 0x00401000 */
static void GAM_PC_fn_vInitModulesWhenInitApplication(void)
{
    if (g_ucErmModuleId == C_ucModuleNotInitialized)
        g_ucErmModuleId = Erm_fn_ucInitErrMsg();
    if (g_ucMmgModuleId == C_ucModuleNotInitialized)
        g_ucMmgModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_vFirstInitMmgModule(10);
    GMT_fn_vInitFor3DOS();
    fn_vInitEngineWhenInitApplication();
}

/* 0x00401160 */
int GAM_PC_fn_bExitEventOrEndOfGame(void)
{
    return gs_bExit || fn_bEndOfGame();
}

/* 0x00401190 */
static int GAM_PC_fn_bExitEventOrEndOfOneStep(void)
{
    if (gs_bExit)
    {
        fn_vChangeEngineMode(EM_ModeStoppingProgram);
        return 1;
    }
    return fn_bEndOfOneStep();
}

/* 0x004011F0. A fatal error: the program ends. */
void GLI_FatalExitOrSleep(void)
{
    if (GLI_xIsGliInit() != 0)
        GLI_vCloseGli();
    SND_fn_iDesInitSound();
    exit(-2);
}

/* a file of the game is missing: retail asked for the CD here */
void fn_vFileNotFound(char *_szFileName)
{
    char szText[512];

    sprintf(szText, "File not found: %s", _szFileName);
    Erm_fn_iMessageBox(szText, GAM_fn_szGetTitle(), ERM_C_uiWarning);
    GLI_FatalExitOrSleep();
}

/* 0x00401240 */
void fn_uiEngineMainLoop(void)
{
    while (GAM_PC_fn_bExitEventOrEndOfGame() == 0)
    {
        TMR_fn_ulGetTicks();    /* retail notes the time here and never uses it; a test run counts the reads of the clock */
        fn_vChooseTheGoodInit();
        while (GAM_PC_fn_bExitEventOrEndOfOneStep() == 0)
        {
            g_stEngineStructure.hGLDDevice = fn_hGetGLDDevice(0);
            fn_vOneTrame();
        }
        fn_vChooseTheGoodDesInit();
    }
}

/* 0x00401370 */
GLD_tdhDevice fn_hGetGLDDevice(unsigned int _ulValue)
{
    return g_hDeviceHandle;
}

/* 0x00401380 */
char *GAM_PC_fn_szGetCmdLine(void)
{
    return gs_szCmdLine;
}

void *GAM_fn_p_vGetWindow(void)
{
    return gs_p_stWindow;
}

/* 0x004013E0. The window for Direct3D. */
void *GAM_fn_p_vGetWindowHandle(void)
{
    return SDL_GetPointerProperty(SDL_GetWindowProperties(gs_p_stWindow), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
}

/* 0x004013F0 */
void GAM_fn_vGiveMouseToGame(void)
{
    gs_bMouseBelongsToGame = 1;
}

/* 0x00401400 */
void GAM_fn_vCaptureMouse(void)
{
    if (gs_bMouseBelongsToGame)
    {
        SDL_SetWindowMouseGrab(gs_p_stWindow, true);
        SDL_HideCursor();
    }
}

/* 0x00401480 */
static void fn_vReleaseMouse(void)
{
    SDL_SetWindowMouseGrab(gs_p_stWindow, false);
    SDL_ShowCursor();
}

/* 0x004014E0 */
void fn_vInitSoundStruct(SND_tdstInitStruct *p_stInit)
{
    p_stInit->hProcessInstance = NULL;
    p_stInit->hMainWindow = GAM_fn_p_vGetWindowHandle();
    p_stInit->hMutexDX = NULL;
}

static void GAM_PC_fn_vSetWindowTitle(const char *szState)
{
    char szTitle[64];

    SDL_snprintf(szTitle, sizeof(szTitle), "%s%s", GAM_fn_szGetTitle(), szState);
    SDL_SetWindowTitle(gs_p_stWindow, szTitle);
}

/* 0x004017F0 */
static void GAM_PC_fn_vEnterPauseOnDeactivate(void)
{
    if (gs_bPaused || TMR_fn_ulGetTicks() - gs_ulTimeOfReturn < GAM_C_ulNoPause)
        return;
    gs_bPaused = 1;
    g_stEngineStructure.eInputMode = 1;
    GAM_PC_fn_vSetWindowTitle(" - pause");
    VIDSPE_fn_vPause(TRUE);
    if (GLI_fn_lIsFullScreenMode())
        VIDSPE_fn_vLoseTexture();
    fn_vReleaseMouse();
}

/* 0x00401860. In full screen Direct3D has lost what was in the memory of the display. */
static void GAM_PC_fn_vRestoreEngineOnActivate(void)
{
    if (!gs_bPaused)
        return;
    if (GLI_fn_lIsFullScreenMode())
    {
        GAM_PC_fn_vSetWindowTitle(" - restoring data... please wait");
        GLI_fn_vFreeBuffersOfGeometricObjects();
        SHW_fn_vFreeShadowBuffers(g_stEngineStructure.hGLDDevice);
        VIG_fn_vFreeVignette();
        GLI_DRV_vUnLoadTextures();
        GLI_vCloseGli();
        GLI_xInitGli();
        SHW_fn_vInitShadow(g_stEngineStructure.hGLDDevice, 0);
        VIDSPE_fn_vRestoreTexture();
        GLI_fn_vCreateBuffersOfFamilies();
        GLI_fn_vCreateBuffersOfSectors();
        GLI_fn_vCreateBuffersOfGeometricObjects();
        GLI_vReloadTextures();
        switch (fn_eGetEngineMode())
        {
        case 1:
        case 3:
        case 5:
            VIG_fn_vRefreshActualVignette();
            break;
        }
    }
    g_stEngineStructure.eInputMode = 0;
    GAM_PC_fn_vSetWindowTitle("");
    GAM_fn_vCaptureMouse();
    gs_bPaused = 0;
    VIDSPE_fn_vPause(FALSE);
    gs_ulTimeOfReturn = TMR_fn_ulGetTicks();
}

/* the size of a window: the picture's, or what the desktop has room for, in the shape of the picture */
static void fn_vGetWindowSize(SDL_DisplayID _ulDisplay, int *_p_lWidth, int *_p_lHeight)
{
    SDL_Rect stDesktop;
    float    xScale = 1.0f;

    *_p_lWidth = GLI_fn_lDisplayModeWidth();
    *_p_lHeight = GLI_fn_lDisplayModeHeight();
    if (SDL_GetDisplayUsableBounds(_ulDisplay, &stDesktop))
        xScale = SDL_min((float)stDesktop.w / *_p_lWidth, (float)(stDesktop.h - GAM_C_lTitleBar) / *_p_lHeight);
    if (xScale > 0.0f && xScale < 1.0f)
    {
        *_p_lWidth = (int)(*_p_lWidth * xScale);
        *_p_lHeight = (int)(*_p_lHeight * xScale);
    }
}

/* F11: from the window to the full screen and back; the next start finds it so */
static void fn_vSwitchFullScreen(void)
{
    int lWidth, lHeight;

    if (gs_bPaused || !SDL_SetWindowFullscreen(gs_p_stWindow, !GLI_fn_lIsFullScreenMode()))
        return;
    GLI_g_stDisplayMode.bFullScreen = GLI_g_stRequestedDisplayMode.bFullScreen = !GLI_fn_lIsFullScreenMode();
    if (!GLI_fn_lIsFullScreenMode())        /* some window managers leave it as large as the screen */
    {
        SDL_SyncWindow(gs_p_stWindow);
        fn_vGetWindowSize(SDL_GetDisplayForWindow(gs_p_stWindow), &lWidth, &lHeight);
        SDL_SetWindowSize(gs_p_stWindow, lWidth, lHeight);
        SDL_SetWindowPosition(gs_p_stWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
    GAM_fn_vWriteDisplayMode();
}

/* one event, as 0x004026E0 (GAM_fn_WndProc) treated it */
static void fn_vWindowEvent(const SDL_Event *_p_stEvent)
{
    switch (_p_stEvent->type)
    {
    case SDL_EVENT_QUIT:
        gs_bExit = 1;
        break;
    case SDL_EVENT_WINDOW_FOCUS_LOST:
    case SDL_EVENT_WINDOW_MINIMIZED:
        GAM_PC_fn_vEnterPauseOnDeactivate();
        break;
    case SDL_EVENT_WINDOW_RESTORED:
    case SDL_EVENT_WINDOW_FOCUS_GAINED:
        GAM_PC_fn_vRestoreEngineOnActivate();
        break;
    case SDL_EVENT_JOYSTICK_ADDED:
    case SDL_EVENT_JOYSTICK_REMOVED:
        IPT_fn_vUpdatePads();
        break;
    case SDL_EVENT_KEY_DOWN:
        if (_p_stEvent->key.scancode == SDL_SCANCODE_F11 && !_p_stEvent->key.repeat)
            fn_vSwitchFullScreen();
        break;
    case SDL_EVENT_MOUSE_WHEEL:
        INO_fn_vAddWheel(_p_stEvent->wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -_p_stEvent->wheel.y : _p_stEvent->wheel.y);
        break;
    }
}

/* 0x004014A0. The window's events; without the focus the engine waits here (name not known). */
void fn_vPumpWindowEvents(void)
{
    SDL_Event stEvent;

    while (SDL_PollEvent(&stEvent))
        fn_vWindowEvent(&stEvent);
    if (gs_bPaused && !gs_bExit)
    {
        fn_vSetEngineInPaused();
        while (gs_bPaused && !gs_bExit)
            if (SDL_WaitEvent(&stEvent))
                fn_vWindowEvent(&stEvent);
        fn_vResetEngineFromPaused();
    }
}

/* 0x00402570 */
int fn_bCreateMainDisplayScreen(void)
{
    GLD_tdstDeviceAttributes stDevAttrib;
    GLD_tdstViewportAttributes stVpAttrib;   /* only the listed fields are set, as in retail */

    stDevAttrib.bFullScreen         = TRUE;
    stDevAttrib.dwFullScreenModeX   = GLI_fn_lDisplayModeWidth();
    stDevAttrib.dwFullScreenModeY   = GLI_fn_lDisplayModeHeight();
    stDevAttrib.dwFullScreenModeBpp = C_dwScreenDepth;
    stDevAttrib.uiTypeDriver        = 10;
    if (GLD_bCreateDevice(&stDevAttrib, &g_hDeviceHandle) == 0)
        return FALSE;

    stVpAttrib.dwClipRightInPerMille  = 1000;
    stVpAttrib.dwClipBottomInPerMille = 1000;
    stVpAttrib.dwClipLeftInPerMille   = 0;
    stVpAttrib.dwClipTopInPerMille    = 0;
    stVpAttrib.dwWidthInPercent       = 100;
    stVpAttrib.dwHeightInPercent      = 100;
    stVpAttrib.iOffsetPosX            = 0;
    stVpAttrib.iOffsetPosY            = 0;
    stVpAttrib.bInterface             = 0;
    stVpAttrib.iInterfacePosX         = 0;
    stVpAttrib.iInterfacePosY         = 0;
    if (GLD_bCreateViewport(g_hDeviceHandle, &stVpAttrib, &g_hViewport) == 0
        || GLD_bGiveSpecificAttributesToViewport(g_hDeviceHandle, g_hViewport, (void *)&g_Attributes3D) == 0)
        return FALSE;

    if (g_Attributes3D.p_stCam != NULL)
        GLI_xAdjustCameraToViewport(g_hDeviceHandle, g_hViewport, g_Attributes3D.p_stCam);
    return TRUE;
}

/* 0x004023F0 */
static int GAM_fn_bCreateMainWindow(void)
{
    SDL_WindowFlags ulFlags = 0;
    int lWidth, lHeight;

    if (GLI_fn_lIsFullScreenMode())
        ulFlags |= SDL_WINDOW_FULLSCREEN;      /* the desktop keeps its size, the picture is scaled */
    if (REGRESS_fn_bActive())   /* behind the other windows, never with the focus: tools/ref/hook.c */
        ulFlags |= SDL_WINDOW_NOT_FOCUSABLE | SDL_WINDOW_UTILITY;
#ifndef _WIN32
    if (REGRESS_fn_bActive())
        ulFlags |= SDL_WINDOW_HIDDEN;
#endif
    fn_vGetWindowSize(SDL_GetPrimaryDisplay(), &lWidth, &lHeight);
    gs_p_stWindow = SDL_CreateWindow(GAM_fn_szGetTitle(), lWidth, lHeight, ulFlags);
    if (gs_p_stWindow == NULL)
    {
        Erm_fn_iMessageBox((char *)SDL_GetError(), GAM_fn_szGetTitle(), ERM_C_uiWarning);
        return 0;
    }
    return fn_bCreateMainDisplayScreen();
}

/* the game's files are next to the program or in the folder given by --game-dir. Gives whether they are there */
static int fn_bGoToGameDirectory(const char *szFolder)
{
    extern char g_szTrueExePath[];      /* without a separator at the end */
    size_t ulLength;

    ulLength = SDL_strlcpy(g_szTrueExePath, szFolder, 260);
    if (ulLength >= 260 || chdir(g_szTrueExePath) != 0)
        return 0;
    if (ulLength && strchr("/\\", g_szTrueExePath[ulLength - 1]))
        g_szTrueExePath[ulLength - 1] = 0;
    return FIL_fn_bIsPathExist("MenuBin/fix.lvl");
}

/* 0x00401E90 (WinMain) */
int GAM_fn_iMain(int argc, char **argv)
{
    const char *szFolder = SDL_GetBasePath();
    int i;

    for (i = 1; i < argc; i++)
    {
        if (!strncmp(argv[i], GAM_C_szGameDir, strlen(GAM_C_szGameDir)))
        {
            szFolder = argv[i] + strlen(GAM_C_szGameDir);
            continue;
        }
        SDL_strlcat(gs_szCmdLine, argv[i], sizeof(gs_szCmdLine));
        SDL_strlcat(gs_szCmdLine, " ", sizeof(gs_szCmdLine));
    }
    if (!fn_bGoToGameDirectory(szFolder))
    {
        Erm_fn_iMessageBox("The files of the game are not here. Put this program into the folder in which Rayman M or Rayman Arena is installed, "
            "the one with the folder \"MenuBin\", or name that folder with --game-dir=FOLDER.", GAM_fn_szGetTitle(), ERM_C_uiWarning);
        return GAM_C_iNoGameFiles;
    }
    GAM_fn_vInitEdition();
    FIL_fn_vInitUserFolder(GAM_fn_szGetGameName());
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        Erm_fn_iMessageBox((char *)SDL_GetError(), GAM_fn_szGetTitle(), ERM_C_uiWarning);
        return -1;
    }
    GAM_PC_fn_vInitModulesWhenInitApplication();
    if (!GAM_fn_bCreateMainWindow())
        return -1;
    GLI_xInitGli();
    GLD_bClearDevice(g_hDeviceHandle);
    GLD_bFlipDeviceWithSynchro(g_hDeviceHandle, C_NoSynchro);
    SDL_HideCursor();
    fn_uiEngineMainLoop();
    fn_vReleaseMouse();
    GLI_vCloseGli();
    fn_vChangeEngineMode(EM_ModeStoppingProgram);
    GLD_bReleaseViewportAndDevice(g_hDeviceHandle, g_hViewport);
    fn_vDesinitEngineWhenLeaveApplication();
    SDL_DestroyWindow(gs_p_stWindow);
    SDL_Quit();
    return 0;
}

/* a page of the web, in the browser */
void GAM_fn_vOpenURL(const char *_szAddress)
{
    SDL_OpenURL(_szAddress);
}
