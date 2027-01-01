/* FIL/Specif/PC_Path.c -- names of files and folders, the user's folder and settings files (no retail counterpart).
 *
 * The data and the code spell names in their own way: '\\' between folders, any mixture of upper and lower case. Windows
 * does not care, other systems do. */
#include <SDL3/SDL.h>
#include "FIL/Specif/PC_Path.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define C_lPathSize 1024

/**** Names ****/

typedef struct
{
    const char *szName;
    char        szFound[C_lPathSize];
} tdstSearch;

static SDL_EnumerationResult SDLCALL fn_eCompareName(void *p_vSearch, const char *szFolder, const char *szName)
{
    tdstSearch *p_stSearch = (tdstSearch *)p_vSearch;

    if (strlen(szName) != strlen(p_stSearch->szName) || SDL_strcasecmp(szName, p_stSearch->szName))
        return SDL_ENUM_CONTINUE;
    strcpy(p_stSearch->szFound, szName);
    return SDL_ENUM_SUCCESS;
}

void FIL_fn_vFindPath(char *szPath)
{
    tdstSearch stSearch;
    char *p_cName, *p_cEnd;
    char  cEnd, cFirst;

    for (p_cName = szPath; (p_cName = strchr(p_cName, '\\')) != NULL; )
        *p_cName = '/';
    if (SDL_GetPathInfo(szPath, NULL))
        return;
    for (p_cName = szPath; *p_cName; p_cName = p_cEnd + (cEnd != 0))
    {
        p_cEnd = p_cName + strcspn(p_cName, "/");
        cEnd = *p_cEnd;
        *p_cEnd = 0;
        stSearch.szFound[0] = 0;
        if (*p_cName && !SDL_GetPathInfo(szPath, NULL) && strlen(p_cName) < C_lPathSize)
        {
            char szName[C_lPathSize];

            strcpy(szName, p_cName);
            stSearch.szName = szName;
            cFirst = *p_cName;
            *p_cName = 0;
            SDL_EnumerateDirectory(*szPath ? szPath : ".", fn_eCompareName, &stSearch);
            *p_cName = cFirst;
            if (stSearch.szFound[0] == 0)
            {
                *p_cEnd = cEnd;
                return;
            }
            memcpy(p_cName, stSearch.szFound, strlen(stSearch.szFound));
        }
        *p_cEnd = cEnd;
    }
}

unsigned char FIL_fn_bIsPathExist(const char *szPath)
{
    char szFound[C_lPathSize];

    SDL_strlcpy(szFound, szPath, sizeof(szFound));
    FIL_fn_vFindPath(szFound);
    return SDL_GetPathInfo(szFound, NULL);
}

FILE *FIL_fn_p_stOpenFile(const char *szName, const char *szMode)
{
    char szFound[C_lPathSize];

    SDL_strlcpy(szFound, szName, sizeof(szFound));
    FIL_fn_vFindPath(szFound);
    return fopen(szFound, szMode);
}

/**** The user's folder ****/

static char gs_szUserFolder[C_lPathSize];

char *FIL_fn_szGetUserFolder(void)
{
    return gs_szUserFolder;
}

/* the retail game kept its settings in the Windows folder and its saves in the game's; Windows moves what an old program
 * writes there into the user's VirtualStore. Copies them, once: what is there already stays. */
static void fn_vTakeOverRetailFiles(const char *szIniFile)
{
    const char *szStore = getenv("LOCALAPPDATA");
    const char *szWindows = getenv("SystemRoot");
    char *szGame = SDL_GetCurrentDirectory();
    char  szFrom[C_lPathSize], szTo[C_lPathSize];
    char **d_szSave;
    int   i, j, iNbSaves;

    for (i = szStore ? 0 : 1; i < 2; i++)
    {
        const char *szRoot = i == 0 ? szStore : "";
        const char *szVirtual = i == 0 ? "/VirtualStore" : "";

        if (szWindows && !SDL_GetPathInfo(szIniFile, NULL))
        {
            SDL_snprintf(szFrom, sizeof(szFrom), "%s%s%s/UbiSoft/Ubi.ini", szRoot, szVirtual, i == 0 ? szWindows + 2 : szWindows);
            FIL_fn_vFindPath(szFrom);
            SDL_CopyFile(szFrom, szIniFile);
        }
        if (szGame == NULL)
            continue;
        SDL_snprintf(szFrom, sizeof(szFrom), "%s%s%sMenu/SaveGame", szRoot, szVirtual, i == 0 ? szGame + 2 : szGame);
        FIL_fn_vFindPath(szFrom);
        d_szSave = SDL_GlobDirectory(szFrom, "*.sav", SDL_GLOB_CASEINSENSITIVE, &iNbSaves);
        for (j = 0; d_szSave && j < iNbSaves; j++)
        {
            char szSave[C_lPathSize];

            SDL_snprintf(szSave, sizeof(szSave), "%s/%s", szFrom, d_szSave[j]);
            SDL_snprintf(szTo, sizeof(szTo), "%sSaveGame/%s", gs_szUserFolder, d_szSave[j]);
            if (!SDL_GetPathInfo(szTo, NULL))
                SDL_CopyFile(szSave, szTo);
        }
        SDL_free(d_szSave);
    }
    SDL_free(szGame);
}

/* The folder has the name of the game, so that each edition has its own. A launcher names the place for it in RECOMPLAUNCHER_DATA; RAYMANM_USER_DIR
 * names the folder itself. Without any (no home folder) it is the game's own. */
void FIL_fn_vInitUserFolder(const char *szGame)
{
    const char *szWanted = getenv("RAYMANM_USER_DIR");
    const char *szLauncher = getenv("RECOMPLAUNCHER_DATA");
    char  szFile[C_lPathSize];
    char *szPref;
    int   bFirstStart;

    if (szWanted && *szWanted)
        SDL_snprintf(gs_szUserFolder, sizeof(gs_szUserFolder), "%s/", szWanted);
    else if (szLauncher && *szLauncher)
        SDL_snprintf(gs_szUserFolder, sizeof(gs_szUserFolder), "%s/%s/", szLauncher, szGame);
    else if ((szPref = SDL_GetPrefPath(NULL, szGame)) != NULL)
    {
        SDL_strlcpy(gs_szUserFolder, szPref, sizeof(gs_szUserFolder));
        SDL_free(szPref);
    }
    SDL_snprintf(szFile, sizeof(szFile), "%sSaveGame", gs_szUserFolder);
    bFirstStart = !SDL_GetPathInfo(szFile, NULL);       /* a launcher may have written settings already */
    SDL_CreateDirectory(szFile);
    SDL_snprintf(szFile, sizeof(szFile), "%sUbi.ini", gs_szUserFolder);
    if (bFirstStart || !SDL_GetPathInfo(szFile, NULL))
        fn_vTakeOverRetailFiles(szFile);
    if (!SDL_GetPathInfo(szFile, NULL))
    {
        char szSection[64];

        SDL_SaveFile(szFile, szSection, SDL_snprintf(szSection, sizeof(szSection), "[%s]\r\n", szGame));
    }
}

/**** Settings files ****/

/* length of the line without spaces, tabs and the end of the line behind it */
static size_t fn_ulTrim(const char *p_cStart, size_t ulLength)
{
    while (ulLength && strchr(" \t\r\n", p_cStart[ulLength - 1]))
        ulLength--;
    return ulLength;
}

/* Looks for the key. Found: 1, its value is *p_p_cValue, *p_ulLength long. Not found: 0, *p_p_cValue is the place for a new
 * line in the section, NULL without the section. */
static int fn_bFindIniKey(char *p_cText, const char *szSection, const char *szKey, char **p_p_cValue, size_t *p_ulLength)
{
    char  *p_cLine, *p_cNext, *p_cEqual;
    int    bInSection = 0;

    *p_p_cValue = NULL;
    for (p_cLine = p_cText; *p_cLine; p_cLine = p_cNext)
    {
        p_cNext = p_cLine + strcspn(p_cLine, "\n");
        if (*p_cNext)
            p_cNext++;
        p_cLine += strspn(p_cLine, " \t");
        if (*p_cLine == '[')
        {
            if (bInSection)
                return 0;
            bInSection = !SDL_strncasecmp(p_cLine + 1, szSection, strlen(szSection)) && p_cLine[1 + strlen(szSection)] == ']';
        }
        else if (bInSection && (p_cEqual = (char *)memchr(p_cLine, '=', p_cNext - p_cLine)) != NULL
            && fn_ulTrim(p_cLine, p_cEqual - p_cLine) == strlen(szKey) && !SDL_strncasecmp(p_cLine, szKey, strlen(szKey)))
        {
            p_cEqual++;
            while (*p_cEqual == ' ' || *p_cEqual == '\t')
                p_cEqual++;
            *p_p_cValue = p_cEqual;
            *p_ulLength = fn_ulTrim(p_cEqual, p_cNext - p_cEqual);
            return 1;
        }
        if (bInSection && fn_ulTrim(p_cLine, p_cNext - p_cLine))
            *p_p_cValue = p_cNext;
    }
    return 0;
}

static char *fn_p_cLoadIniFile(const char *szFile)
{
    char szFound[C_lPathSize];

    SDL_strlcpy(szFound, szFile, sizeof(szFound));
    FIL_fn_vFindPath(szFound);
    return (char *)SDL_LoadFile(szFound, NULL);     /* with a 0 behind the text */
}

void FIL_fn_vReadIniString(const char *szFile, const char *szSection, const char *szKey, char *szValue, int lSize)
{
    char  *p_cText = fn_p_cLoadIniFile(szFile);
    char  *p_cValue;
    size_t ulLength;

    if (p_cText && fn_bFindIniKey(p_cText, szSection, szKey, &p_cValue, &ulLength))
        SDL_strlcpy(szValue, p_cValue, SDL_min(ulLength + 1, (size_t)lSize));
    SDL_free(p_cText);
}

void FIL_fn_vWriteIniString(const char *szFile, const char *szSection, const char *szKey, const char *szValue)
{
    char  *p_cText = fn_p_cLoadIniFile(szFile);
    char  *p_cPlace;
    char  *p_cNew = NULL;
    size_t ulLength;
    int    iLength;

    if (p_cText == NULL)
        p_cText = SDL_strdup("");
    if (fn_bFindIniKey(p_cText, szSection, szKey, &p_cPlace, &ulLength))
        iLength = SDL_asprintf(&p_cNew, "%.*s%s%s", (int)(p_cPlace - p_cText), p_cText, szValue, p_cPlace + ulLength);
    else if (p_cPlace)
        iLength = SDL_asprintf(&p_cNew, "%.*s%s%s=%s\r\n%s", (int)(p_cPlace - p_cText), p_cText, p_cPlace[-1] == '\n' ? "" : "\r\n",
            szKey, szValue, p_cPlace);
    else
        iLength = SDL_asprintf(&p_cNew, "%s%s[%s]\r\n%s=%s\r\n", p_cText,
            *p_cText && p_cText[strlen(p_cText) - 1] != '\n' ? "\r\n" : "", szSection, szKey, szValue);
    if (iLength > 0)
        SDL_SaveFile(szFile, p_cNew, iLength);
    SDL_free(p_cNew);
    SDL_free(p_cText);
}

int FIL_fn_bRemoveFile(const char *szPath)
{
    char szFound[260];

    SDL_strlcpy(szFound, szPath, sizeof(szFound));
    FIL_fn_vFindPath(szFound);
    return SDL_GetPathInfo(szFound, NULL) && SDL_RemovePath(szFound);
}
