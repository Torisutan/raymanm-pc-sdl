#include "GAM.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_Path.h"
#include "GAM/GameITF.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_Texture.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern long g_iSoundOnHD;
extern long g_iComplete;
unsigned char DAT_00879BB0;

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
void GAM_fn_vReadStringInUbiIniFile(char *szSection, char *szKey, long lSize, char *szValue)
{
    char szIniFile[260];

    sprintf(szIniFile, "%sUbi.ini", FIL_fn_szGetUserFolder());
    FIL_fn_vReadIniString(szIniFile, szSection, szKey, szValue, lSize);
}

long GAM_fn_lReadIntInUbiIniFile(char *szKey, long lDefault)
{
    char szValue[32];

    sprintf(szValue, "%ld", lDefault);
    GAM_fn_vReadStringInUbiIniFile("RaymanM", szKey, sizeof(szValue), szValue);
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

char g_szTexturesFileName[256];

/* 0x0042DB40 */
char *GAM_fn_szGetTexturesFileName(void)
{
    strcpy(g_szTexturesFileName, "tex32.cnt");
    GAM_fn_vReadStringInUbiIniFile("RaymanM", "TexturesFile", 255, g_szTexturesFileName);
    return g_szTexturesFileName;
}

char g_szVignettesFileName[256];

/* 0x0042DBE0 */
char *GAM_fn_szGetVignettesFileName(void)
{
    strcpy(g_szVignettesFileName, "vignette.cnt");
    GAM_fn_vReadStringInUbiIniFile("RaymanM", "VignettesFile", 255, g_szVignettesFileName);
    return g_szVignettesFileName;
}

/* 0x0042DC80 */
void GAM_fn_vReadUbiIniFileForGame(void)
{
    char szValue[260];

    strcpy(szValue, "0 - 640 x 480 x 32");
    GAM_fn_vReadStringInUbiIniFile("RaymanM", "GLI_Mode", 255, szValue);
    GLI_fn_vParseDisplayModeIni(szValue);
    GLI_fn_vSetTrilinear(GAM_fn_lReadIntInUbiIniFile("TriLinear", 1));
    strcpy(szValue, "Agp");
    GAM_fn_vReadStringInUbiIniFile("RaymanM", "TexturesMem", 255, szValue);
    GLI_PC_fn_vParseTexturesMemIni(szValue);
    g_iSoundOnHD = GAM_fn_lReadIntInUbiIniFile("SoundOnHD", 0);
    g_iComplete = GAM_fn_lReadIntInUbiIniFile("Complete", 1);
    DAT_00879BB0 = 0;
    strcpy(szValue, "Gamedata");
    GAM_fn_vReadStringInUbiIniFile("RaymanM", "StartDirectory", 260, szValue);
    fn_vSetGameDataPath(szValue);
}
