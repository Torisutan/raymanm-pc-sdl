/* FIL/Specif/PC_Directory.c -- lists of files and folders. Retail: 0x0044D570..0x0044D9A0 over _findfirst. */
#include <string.h>
#include <SDL3/SDL.h>
#include "ERM/CpaError.h"
#include "GLI/Memory.h"
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_Directory.h"
#include "FIL/Specif/PC_Path.h"

/* the order of the names on a Windows disk */
static int SDLCALL fn_iCompareNames(const void *p_vA, const void *p_vB)
{
    const char *szA = *(const char **)p_vA;
    const char *szB = *(const char **)p_vB;

    while (*szA && SDL_toupper((unsigned char)*szA) == SDL_toupper((unsigned char)*szB))
        szA++, szB++;
    return SDL_toupper((unsigned char)*szA) - SDL_toupper((unsigned char)*szB);
}

/* 0x0044D1C0. The part of the name from its first '*' may have more folders: "Demos/" "*" "/" "*.sav". The names in the list
 * begin behind the part before it. */
FIL_tdxHandleToFileNameList FIL_fn_hSearchFile(char *_szFileName, unsigned char bFolders)
{
    FIL_tdxHandleToFileNameList hFileNameList;
    FIL_tdxHandleToFileNameListElement p_stElem;
    SDL_PathInfo stInfo;
    char   szFolder[260];
    char   szPath[520];
    char  *p_cPattern;
    char **d_szName;
    int    i, iNbNames;

    hFileNameList = (FIL_tdxHandleToFileNameList)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileNameList_), 1);
    LST2_M_DynamicInitAnchor(&hFileNameList->hFileNameListAnchor);

    SDL_strlcpy(szFolder, _szFileName, sizeof(szFolder));
    for (p_cPattern = strchr(szFolder, '*'); p_cPattern[-1] != '/' && p_cPattern[-1] != '\\'; p_cPattern--)
        ;
    p_cPattern[-1] = 0;
    FIL_fn_vFindPath(szFolder);
    d_szName = SDL_GlobDirectory(szFolder, p_cPattern, SDL_GLOB_CASEINSENSITIVE, &iNbNames);
    if (d_szName == NULL)
        return hFileNameList;
    SDL_qsort(d_szName, iNbNames, sizeof(char *), fn_iCompareNames);
    for (i = 0; i < iNbNames; i++)
    {
        SDL_snprintf(szPath, sizeof(szPath), "%s/%s", szFolder, d_szName[i]);
        if (!SDL_GetPathInfo(szPath, &stInfo) || (stInfo.type == SDL_PATHTYPE_DIRECTORY) != bFolders)
            continue;
        p_stElem = (FIL_tdxHandleToFileNameListElement)HMU_fn_p_vMalloc(sizeof(struct FIL_tdstFileNameListElement_), 1);
        LST2_M_DynamicInitElement(p_stElem);
        p_stElem->szFileName = (char *)HMU_fn_p_vMalloc(strlen(d_szName[i]) + 1, 1);
        strcpy(p_stElem->szFileName, d_szName[i]);
        while ((p_cPattern = strchr(p_stElem->szFileName, '\\')) != NULL)
            *p_cPattern = '/';
        LST2_M_DynamicAddTail(&hFileNameList->hFileNameListAnchor, p_stElem);
    }
    SDL_free(d_szName);
    return hFileNameList;
}

unsigned long FIL_fn_ulGetNumberOfFiles(FIL_tdstFileNameList *hFileNameList)
{
    return hFileNameList->hFileNameListAnchor.lNumberOfElementsDyn;
}
