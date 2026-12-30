#include "cpa_std.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GAM.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_Path.h"
#include "GAM/GameITF.h"
#include "GAM/GameITF.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_Texture.h"
#include "ERM/Specif/cpaer.h"
#include "NET/netmenu.h"

extern long g_iSoundOnHD;
extern long g_iComplete;
unsigned char DAT_00879BB0;


/* 0x0042D270 */
void FUN_0042D270(void)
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
    if (strstr(GAM_PC_fn_szGetCmdLine(), "-GSLaunch"))
        NET_fn_vStartLaunchedGame();
    else
        NET_fn_vStopLaunchedGame();
    FUN_0042D270();
}

/* 0x0042DA30. szValue holds the default */
void FUN_0042DA30(char *szSection, char *szKey, long lSize, char *szValue)
{
    char szIniFile[260];

    sprintf(szIniFile, "%sUbi.ini", FIL_fn_szGetUserFolder());
    FIL_fn_vReadIniString(szIniFile, szSection, szKey, szValue, lSize);
}

long GAM_fn_lReadIntInUbiIniFile(char *szKey, long lDefault)
{
    char szValue[32];

    sprintf(szValue, "%ld", lDefault);
    FUN_0042DA30("RaymanM", szKey, sizeof(szValue), szValue);
    return atol(szValue);
}

/* 0x0042DAC0 */
void GAM_fn_vWriteStringInUbiIniFile(char *szSection, char *szKey, char *szValue)
{
    char szIniFile[260];

    sprintf(szIniFile, "%sUbi.ini", FIL_fn_szGetUserFolder());
    FIL_fn_vWriteIniString(szIniFile, szSection, szKey, szValue);
}

/* the defaults stand for what the setup program of the game wrote */

char g_szUnknown00879AA0[256];

/* 0x0042DB40 */
char *FUN_0042DB40(void)
{
    strcpy(g_szUnknown00879AA0, "tex32.cnt");
    FUN_0042DA30("RaymanM", "TexturesFile", 255, g_szUnknown00879AA0);
    return g_szUnknown00879AA0;
}

char g_szUnknown00879980[256];

/* 0x0042DBE0 */
char *FUN_0042DBE0(void)
{
    strcpy(g_szUnknown00879980, "vignette.cnt");
    FUN_0042DA30("RaymanM", "VignettesFile", 255, g_szUnknown00879980);
    return g_szUnknown00879980;
}

/* 0x0042DC80 */
void GAM_fn_vReadUbiIniFileForGame(void)
{
    char szValue[260];

    strcpy(szValue, "0 - 640 x 480 x 32");
    FUN_0042DA30("RaymanM", "GLI_Mode", 255, szValue);
    FUN_0040E540(szValue);
    FUN_0040E6A0(GAM_fn_lReadIntInUbiIniFile("TriLinear", 1));
    strcpy(szValue, "Agp");
    FUN_0042DA30("RaymanM", "TexturesMem", 255, szValue);
    GLI_PC_fn_vParseTexturesMemIni(szValue);
    g_iSoundOnHD = GAM_fn_lReadIntInUbiIniFile("SoundOnHD", 0);
    g_iComplete = GAM_fn_lReadIntInUbiIniFile("Complete", 1);
    DAT_00879BB0 = 0;
    strcpy(szValue, "Gamedata");
    FUN_0042DA30("RaymanM", "StartDirectory", 260, szValue);
    fn_vSetGameDataPath(szValue);
}
