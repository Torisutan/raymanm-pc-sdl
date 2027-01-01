#include "GAM.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_Path.h"
#include "GAM/Edition.h"
#include "GAM/GameITF.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_Texture.h"
#include "GLI/Specif/Render.h"
#include <SDL3/SDL_video.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define C_lTitleBar 40      /* and the edges of a window, more than any desktop needs */

extern int g_iSoundOnHD;
extern int g_iComplete;

/* 0x0042D270 */
void fn_vSetGameDataPathToMenu(void)
{
    char szDirectory[5];

    szDirectory[0] = 'M';
    szDirectory[1] = 'e';
    szDirectory[2] = 'n';
    szDirectory[3] = 'u';
    szDirectory[4] = 0;
    fn_vSetGameDataPath(szDirectory);
}

/* 0x0042D960 */
void GAM_fn_vTreatExeParameters(void)
{
    g_cIsLevelOk = 0;
    if (strstr(GAM_PC_fn_szGetCmdLine(), "-level:"))
    {
        char szLevelName[40] = " ";

        sscanf(strstr(GAM_PC_fn_szGetCmdLine(), "-level:") + strlen("-level:"), "%s", szLevelName);
        fn_vSetFirstLevelName(szLevelName);
        g_cIsLevelOk = 1;
    }
    fn_vSetGameDataPathToMenu();
}

/* 0x0042DA30. szValue holds the default */
void GAM_fn_vReadStringInUbiIniFile(char *szKey, int lSize, char *szValue)
{
    char szIniFile[260];

    sprintf(szIniFile, "%sUbi.ini", FIL_fn_szGetUserFolder());
    FIL_fn_vReadIniString(szIniFile, GAM_fn_szGetGameName(), szKey, szValue, lSize);
}

int GAM_fn_lReadIntInUbiIniFile(char *szKey, int lDefault)
{
    char szValue[32];

    sprintf(szValue, "%d", lDefault);
    GAM_fn_vReadStringInUbiIniFile(szKey, sizeof(szValue), szValue);
    return atol(szValue);
}

/* 0x0042DAC0 */
void GAM_fn_vWriteStringInUbiIniFile(char *szKey, char *szValue)
{
    char szIniFile[260];

    sprintf(szIniFile, "%sUbi.ini", FIL_fn_szGetUserFolder());
    FIL_fn_vWriteIniString(szIniFile, GAM_fn_szGetGameName(), szKey, szValue);
}

/* the defaults stand for what the setup program of the game wrote */

char g_szTexturesFileName[256];

/* 0x0042DB40 */
char *GAM_fn_szGetTexturesFileName(void)
{
    strcpy(g_szTexturesFileName, "tex32.cnt");
    GAM_fn_vReadStringInUbiIniFile("TexturesFile", 255, g_szTexturesFileName);
    return g_szTexturesFileName;
}

char g_szVignettesFileName[256];

/* 0x0042DBE0 */
char *GAM_fn_szGetVignettesFileName(void)
{
    strcpy(g_szVignettesFileName, "vignette.cnt");
    GAM_fn_vReadStringInUbiIniFile("VignettesFile", 255, g_szVignettesFileName);
    return g_szVignettesFileName;
}

void GAM_fn_vWriteDisplayMode(void)
{
    char szValue[80];

    sprintf(szValue, "%d - %d x %d x %d", GLI_fn_lIsFullScreenMode(), GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight(), GLI_fn_lDisplayModeBPP());
    GAM_fn_vWriteStringInUbiIniFile("Gli_Mode", szValue);
}

/* without a setting: a window, the largest multiple of 640 x 480 for which the desktop has room */
static void fn_vChooseDisplayMode(void)
{
    char     szValue[80];
    SDL_Rect stDesktop;
    int      lTimes = 1;

    if (SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &stDesktop))
        lTimes = max(1, min(stDesktop.w / 640, (stDesktop.h - C_lTitleBar) / 480));
    sprintf(szValue, "0 - %d x %d x 32", 640 * lTimes, 480 * lTimes);
    GLI_fn_vParseDisplayModeIni(szValue);
    GAM_fn_vWriteDisplayMode();
}

/* 0x0042DC80 */
void GAM_fn_vReadUbiIniFileForGame(void)
{
    char szValue[260];

    szValue[0] = 0;
    GAM_fn_vReadStringInUbiIniFile("GLI_Mode", 255, szValue);
    if (szValue[0] != 0)
        GLI_fn_vParseDisplayModeIni(szValue);
    else
        fn_vChooseDisplayMode();
    GLI_fn_vSetTrilinear(GAM_fn_lReadIntInUbiIniFile("TriLinear", 1));
    GLI_g_ucInterpolation = GAM_fn_lReadIntInUbiIniFile("Interpolation", 1) != 0;
    strcpy(szValue, "Agp");
    GAM_fn_vReadStringInUbiIniFile("TexturesMem", 255, szValue);
    GLI_PC_fn_vParseTexturesMemIni(szValue);
    g_iSoundOnHD = GAM_fn_lReadIntInUbiIniFile("SoundOnHD", 0);
    g_iComplete = GAM_fn_lReadIntInUbiIniFile("Complete", 1);
    strcpy(szValue, "Gamedata");
    GAM_fn_vReadStringInUbiIniFile("StartDirectory", 260, szValue);
    fn_vSetGameDataPath(szValue);
}
