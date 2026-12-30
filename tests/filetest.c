/*
 * tests/filetest.c -- names of files, lists, settings files and the user's folder, in the folder given as argument (empty, its
 * name with letters outside ASCII). tools/filetest.py runs it, on Windows and on Linux. The exit code is the number of errors.
 */
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#define setenv(szName, szValue, i) _putenv_s(szName, szValue)
#else
#include <unistd.h>
#endif
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_Directory.h"
#include "FIL/Specif/PC_Path.h"

static int gs_iChecks, gs_iErrors;

#define CHECK(x) fn_vCheck(__LINE__, #x, (x) != 0)
#define CHECK_SZ(sz, szWanted) fn_vCheckString(__LINE__, sz, szWanted)

static void fn_vCheck(int iLine, const char *szWhat, int bRight)
{
    gs_iChecks++;
    if (!bRight)
        gs_iErrors++, printf("line %d: %s\n", iLine, szWhat);
}

static void fn_vCheckString(int iLine, const char *szIs, const char *szWanted)
{
    gs_iChecks++;
    if (strcmp(szIs, szWanted))
        gs_iErrors++, printf("line %d: \"%s\", not \"%s\"\n", iLine, szIs, szWanted);
}

/* the memory of the engine */
void *HMU_fn_p_vMalloc(unsigned long ulSize, unsigned char ucAlign) { return calloc(1, ulSize); }

static void fn_vWrite(const char *szName, const char *szText)
{
    FILE *p_stFile = FIL_fn_p_stOpenFile(szName, "wb");

    CHECK(p_stFile != NULL);
    if (p_stFile)
        fwrite(szText, 1, strlen(szText), p_stFile), fclose(p_stFile);
}

static char *fn_szRead(const char *szName)
{
    static char szText[1000];
    FILE *p_stFile = FIL_fn_p_stOpenFile(szName, "rb");

    szText[0] = 0;
    if (p_stFile)
        szText[fread(szText, 1, 999, p_stFile)] = 0, fclose(p_stFile);
    return szText;
}

static char *fn_szFind(const char *szName)
{
    static char szPath[300];

    strcpy(szPath, szName);
    FIL_fn_vFindPath(szPath);
    return szPath;
}

static char *fn_szList(char *szPattern, unsigned char bFolders)
{
    static char szAll[1000];
    FIL_tdxHandleToFileNameList hList = FIL_fn_hSearchFile(szPattern, bFolders);
    FIL_tdxHandleToFileNameListElement hElement;
    long i;

    szAll[0] = 0;
    LST2_M_DynamicForEachElementOf(&hList->hFileNameListAnchor, hElement, i)
        strcat(strcat(szAll, hElement->szFileName), "|");
    return szAll;
}

static void fn_vNames(void)
{
    char *szCwd = SDL_GetCurrentDirectory();
    char  szAbsolute[1000];

    SDL_CreateDirectory("TribeBin/World/Levels/Pirate1");
    SDL_CreateDirectory("TribeBin/World/Levels/crypt_2");
    fn_vWrite("TRIBEBIN\\World\\levels\\Pirate1\\Pirate1.LVL", "level");
    CHECK(SDL_GetPathInfo("TribeBin/World/Levels/Pirate1/Pirate1.LVL", NULL));
    CHECK_SZ(fn_szRead("tribeBIN/world\\LEVELS/pirate1/PIRATE1.lvl"), "level");
    /* an existing name may stay as it is where case does not count; a missing one gets the spelling of its folders */
    CHECK_SZ(fn_szFind("tribebin\\world\\Nothing\\x.y") + 0, SDL_GetPathInfo("tribebin", NULL) ? "tribebin/world/Nothing/x.y" : "TribeBin/World/Nothing/x.y");
    CHECK(FIL_fn_bIsPathExist("tribebin\\world"));
    CHECK(FIL_fn_bIsPathExist("tribebin\\world\\."));
    CHECK(!FIL_fn_bIsPathExist("tribebin\\worl"));
    CHECK(!FIL_fn_bIsPathExist("tribebin\\world2"));
    CHECK(!FIL_fn_bIsPathExist("no\\world"));
    CHECK(FIL_fn_p_stOpenFile("tribebin\\none.lvl", "rb") == NULL);
    SDL_snprintf(szAbsolute, sizeof(szAbsolute), "%sTRIBEBIN\\WORLD\\Levels\\pirate1\\pirate1.lvl", szCwd);
    CHECK_SZ(fn_szRead(szAbsolute), "level");
    SDL_free(szCwd);

    CHECK_SZ(fn_szList("TRIBEBIN\\World\\Levels/*", 1), "crypt_2|Pirate1|");
    CHECK_SZ(fn_szList("TribeBin/World/Levels/*", 0), "");
    CHECK_SZ(fn_szList("TribeBin/World/None/*", 1), "");
    SDL_CreateDirectory("Demos/Level2"), SDL_CreateDirectory("Demos/Level1/Deep");
    fn_vWrite("Demos/first.sav", ""), fn_vWrite("Demos/Level2/b.SAV", ""), fn_vWrite("Demos/Level2/A.sav", "");
    fn_vWrite("Demos/Level1/c.sav", ""), fn_vWrite("Demos/Level1/c.txt", ""), fn_vWrite("Demos/Level1/Deep/d.sav", "");
    CHECK_SZ(fn_szList("Demos/*/*.sav", 0), "Level1/c.sav|Level2/A.sav|Level2/b.SAV|");
}

static char *fn_szIni(const char *szSection, const char *szKey, const char *szDefault, long lSize)
{
    static char szValue[100];

    strcpy(szValue, szDefault);
    FIL_fn_vReadIniString("test.ini", szSection, szKey, szValue, lSize);
    return szValue;
}

static void fn_vSettings(void)
{
    CHECK_SZ(fn_szIni("RaymanM", "Language", "English", 100), "English");       /* no file */
    fn_vWrite("test.ini", "[Rayman2]\r\nLanguage=Dutch\r\n\r\n[RAYMANM]\r\n Language = French \r\nGLI_Mode=1 - 640 x 480\r\nEmpty=\r\n\r\n[Last]\r\nA=1");
    CHECK_SZ(fn_szIni("RaymanM", "language", "English", 100), "French");
    CHECK_SZ(fn_szIni("RaymanM", "Language", "English", 4), "Fre");
    CHECK_SZ(fn_szIni("RaymanM", "Lang", "none", 100), "none");
    CHECK_SZ(fn_szIni("RaymanM", "Gli_Mode", "", 100), "1 - 640 x 480");
    CHECK_SZ(fn_szIni("RaymanM", "Empty", "default", 100), "");
    CHECK_SZ(fn_szIni("RaymanM", "A", "none", 100), "none");                    /* of another section */
    CHECK_SZ(fn_szIni("Rayman", "Language", "none", 100), "none");
    CHECK_SZ(fn_szIni("Last", "A", "none", 100), "1");
    FIL_fn_vWriteIniString("test.ini", "RaymanM", "Language", "German");
    FIL_fn_vWriteIniString("test.ini", "RaymanM", "New", "7");
    FIL_fn_vWriteIniString("test.ini", "Last", "B", "2");
    FIL_fn_vWriteIniString("test.ini", "Other", "C", "3");
    CHECK_SZ(fn_szRead("test.ini"), "[Rayman2]\r\nLanguage=Dutch\r\n\r\n[RAYMANM]\r\n Language = German \r\nGLI_Mode=1 - 640 x 480\r\nEmpty=\r\nNew=7\r\n\r\n"
        "[Last]\r\nA=1\r\nB=2\r\n[Other]\r\nC=3\r\n");
    FIL_fn_vWriteIniString("new.ini", "RaymanM", "A", "1");
    CHECK_SZ(fn_szRead("new.ini"), "[RaymanM]\r\nA=1\r\n");
}

/* first start: settings and saves of the retail game are copied, those of the VirtualStore before those of the game's folder */
static void fn_vUserFolder(void)
{
    char *szCwd = SDL_GetCurrentDirectory();
    char  szPath[1000], szStore[1000], szUser[1000];

    SDL_snprintf(szUser, sizeof(szUser), "%sUser", szCwd);
    setenv("RAYMANM_USER_DIR", szUser, 1);
    SDL_snprintf(szStore, sizeof(szStore), "%sLocal", szCwd);
    setenv("LOCALAPPDATA", szStore, 1);
    setenv("SystemRoot", "C:\\Windows.test", 1);
    SDL_CreateDirectory("Local/VirtualStore/Windows.test/UbiSoft");
    fn_vWrite("Local/VirtualStore/Windows.test/UbiSoft/Ubi.ini", "[RaymanM]\r\nLanguage=Italian\r\n");
    SDL_CreateDirectory("MENU/SaveGame");
    fn_vWrite("MENU/SaveGame/one.sav", "game"), fn_vWrite("MENU/SaveGame/two.sav", "game");
    SDL_snprintf(szPath, sizeof(szPath), "Local/VirtualStore%sMENU/SaveGame", szCwd + 2);
    SDL_CreateDirectory(szPath);
    strcat(szPath, "/one.sav");
    fn_vWrite(szPath, "store");

    FIL_fn_vInitUserFolder("RaymanM");
    CHECK_SZ(fn_szRead("User/Ubi.ini"), "[RaymanM]\r\nLanguage=Italian\r\n");
    CHECK_SZ(fn_szRead("User/SaveGame/one.sav"), "store");
    CHECK_SZ(fn_szRead("User/SaveGame/two.sav"), "game");
    CHECK_SZ(fn_szRead("MENU/SaveGame/one.sav"), "game");
    strcat(szUser, "/");
    CHECK_SZ(FIL_fn_szGetUserFolder(), szUser);

    /* later starts leave everything as it is */
    SDL_RemovePath("User/SaveGame/two.sav");
    fn_vWrite("User/SaveGame/one.sav", "mine");
    FIL_fn_vInitUserFolder("RaymanM");
    CHECK(!SDL_GetPathInfo("User/SaveGame/two.sav", NULL));
    CHECK_SZ(fn_szRead("User/SaveGame/one.sav"), "mine");

    /* without a retail game */
    SDL_snprintf(szUser, sizeof(szUser), "%sUser2", szCwd);
    setenv("RAYMANM_USER_DIR", szUser, 1);
    setenv("SystemRoot", "C:\\None", 1);
    FIL_fn_vInitUserFolder("Rayman Arena");
    CHECK_SZ(fn_szRead("User2/Ubi.ini"), "[Rayman Arena]\r\n");
    SDL_free(szCwd);
}

int main(int argc, char **argv)
{
    if (argc < 2 || chdir(argv[1]))
        return printf("no folder\n"), 1;
    fn_vNames();
    fn_vSettings();
    fn_vUserFolder();
    printf("%d checks\n%d errors\n", gs_iChecks, gs_iErrors);
    return gs_iErrors;
}
