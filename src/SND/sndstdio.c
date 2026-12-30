#define _CRTIMP
#include <SDL3/SDL_stdinc.h>
#include "SND/sndstdio.h"
#include "FIL/FIL_Pub.h"
#include "FIL/Specif/PC_Path.h"
#include <stdio.h>
#include <string.h>

/**** Sound.cnt of Rayman Arena: the files Rayman M has under World\Sound, by the same names ****/

static FIL_tdxHandleToConcatFile gs_hConcatFile = NULL; /* Arena 0x0065A4A8 */
static char gs_szConcatFile[FILENAME_MAX];

/* Rayman Arena 0x0047AA40 */
void SND_fn_vCloseConcatFile(void)
{
    FIL_fn_vCloseConcatFile(&gs_hConcatFile);
}

/* Rayman Arena 0x0047A9C0 */
void SND_fn_vOpenConcatFile(char *czName)
{
    SND_fn_vCloseConcatFile();
    SDL_strlcpy(gs_szConcatFile, czName, sizeof(gs_szConcatFile));
    gs_hConcatFile = FIL_fn_vOpenConcatFile(gs_szConcatFile);
}

/* the name as Sound.cnt has it, NULL for a file of another folder */
static const char *fn_czGetNameInConcatFile(const char *czName)
{
    static const char s_czFolder[] = "\\World\\Sound\\";
    const char *czFound;

    if (gs_hConcatFile == NULL)
        return NULL;
    czFound = SDL_strcasestr(czName, s_czFolder);
    return czFound != NULL ? czFound + sizeof(s_czFolder) - 1 : NULL;
}

static FIL_tdstConcatFileElement *fn_p_stFindInConcatFile(const char *czName)
{
    const char *czNameInFile = fn_czGetNameInConcatFile(czName);
    const char *czLast;
    char        czComplete[260];
    unsigned long i;

    if (czNameInFile == NULL)
        return NULL;
    czLast = strrchr(czNameInFile, '\\');
    czLast = czLast != NULL ? czLast + 1 : czNameInFile;
    for (i = 0; i < gs_hConcatFile->ulNumberOfFile; i++)
    {
        if (SDL_strcasecmp(czLast, gs_hConcatFile->d_stConcatFileElement[i].p_szFileName))
            continue;
        FIL_fn_vBuildConcatCompleteFileName(czComplete, gs_hConcatFile, i);
        if (SDL_strcasecmp(czNameInFile, czComplete) == 0)
            return &gs_hConcatFile->d_stConcatFileElement[i];
    }
    return NULL;
}

/* the library asks for a folder with a point behind it */
static SndBool fn_bIsFolderOfConcatFile(const char *czName)
{
    const char *czNameInFile = fn_czGetNameInConcatFile(czName);
    unsigned long i;
    size_t uiLength;

    if (czNameInFile == NULL)
        return FALSE;
    if (strcmp(czNameInFile, ".") == 0)
        return TRUE;
    for (i = 0; i < gs_hConcatFile->ulNumberOfPath; i++)
    {
        uiLength = strlen(gs_hConcatFile->d_szPathList[i]);
        if (SDL_strncasecmp(czNameInFile, gs_hConcatFile->d_szPathList[i], uiLength) == 0 && strcmp(czNameInFile + uiLength, "\\.") == 0)
            return TRUE;
    }
    return FALSE;
}

/* Rayman Arena 0x0047AA50 */
SndBool SND_fn_bIsFileExist(const char *czName)
{
    return fn_p_stFindInConcatFile(czName) != NULL || fn_bIsFolderOfConcatFile(czName) || FIL_fn_bIsPathExist(czName);
}

/**** Files ****/

/* 0x00485450 */
SndBool SND_fn_bOpenStdFile(tdstStdFile *p_stFile, const char *czName, const char *czMode)
{
    FIL_tdstConcatFileElement *p_stElement = fn_p_stFindInConcatFile(czName);

    p_stFile->bInConcatFile = p_stElement != NULL;
    p_stFile->bEnd = FALSE;
    if (p_stElement == NULL)
    {
        p_stFile->p_stFile = FIL_fn_p_stOpenFile(czName, czMode);
        return p_stFile->p_stFile != NULL;
    }
    /* each has the container open for itself: several sounds are read at the same time */
    p_stFile->p_stFile = FIL_fn_p_stOpenFile(gs_szConcatFile, "rb");
    p_stFile->lOffset = p_stElement->lOffset;
    p_stFile->lLength = (long)p_stElement->ulFileLength;
    p_stFile->ulXorCode = gs_hConcatFile->bUseXorCode ? p_stElement->ulXorCode : 0;
    if (p_stFile->p_stFile == NULL)
        return FALSE;
    fseek(p_stFile->p_stFile, p_stFile->lOffset, SEEK_SET);
    return TRUE;
}

/* 0x00485460 */
int SND_fn_iCloseStdFile(tdstStdFile *p_stFile)
{
    int iResult = fclose(p_stFile->p_stFile);

    p_stFile->p_stFile = NULL;
    return iResult;
}

/* 0x00485470 */
int SND_fn_iSeekStdFile(tdstStdFile *p_stFile, long lOffset, int iFrom)
{
    if (p_stFile->bInConcatFile)
    {
        if (iFrom == SEEK_CUR)
            lOffset += SND_fn_iTellStdFile(p_stFile);
        else if (iFrom == SEEK_END)
            lOffset += p_stFile->lLength;
        if (lOffset >= 0)
        {
            fseek(p_stFile->p_stFile, p_stFile->lOffset + lOffset, SEEK_SET);
            p_stFile->bEnd = FALSE;
        }
    }
    else
        fseek(p_stFile->p_stFile, lOffset, iFrom);
    return SND_fn_iTellStdFile(p_stFile);
}

/* 0x00485490 */
int SND_fn_iTellStdFile(tdstStdFile *p_stFile)
{
    int iPos = ftell(p_stFile->p_stFile);

    return p_stFile->bInConcatFile ? iPos - p_stFile->lOffset : iPos;
}

/* 0x004854A0 */
unsigned int SND_fn_uiReadStdFile(void *pv_Data, unsigned int uiSize, unsigned int uiCount, tdstStdFile *p_stFile)
{
    unsigned char *p_ucData = (unsigned char *)pv_Data;
    unsigned int   uiWanted = uiSize * uiCount;
    unsigned int   uiLeft, uiRead, i;
    int            iPos;

    if (!p_stFile->bInConcatFile)
        return fread(pv_Data, uiSize, uiCount, p_stFile->p_stFile);
    if (uiWanted == 0)
        return 0;
    iPos = SND_fn_iTellStdFile(p_stFile);
    uiLeft = iPos < p_stFile->lLength ? p_stFile->lLength - iPos : 0;
    uiRead = fread(p_ucData, 1, uiWanted < uiLeft ? uiWanted : uiLeft, p_stFile->p_stFile);
    p_stFile->bEnd = uiRead < uiWanted;
    /* the code covers whole groups of four bytes, what is left at the end of the file is plain */
    for (i = 0; i < uiRead && (long)(iPos + i) < (p_stFile->lLength & ~3L); i++)
        p_ucData[i] ^= (unsigned char)(p_stFile->ulXorCode >> (8 * ((iPos + i) & 3)));
    return uiRead / uiSize;
}

/* 0x004854B0 */
unsigned int SND_fn_uiWriteStdFile(const void *pv_Data, unsigned int uiSize, unsigned int uiCount, tdstStdFile *p_stFile)
{
    return fwrite(pv_Data, uiSize, uiCount, p_stFile->p_stFile);
}

/* 0x004854C0 */
int SND_fn_iIsEndOfStdFile(tdstStdFile *p_stFile)
{
    return p_stFile->bInConcatFile ? p_stFile->bEnd : feof(p_stFile->p_stFile);
}

/* 0x004854D0 */
SndBool SND_fn_bLoadDataInMemAndSwap(void *adr, unsigned long ulNbBytes, char *czFileName, unsigned long ulOffset, SndBool bSwap)
{
    return FALSE;
}

/* 0x004854E0 */
SndBool SND_fn_bLoadDataInMem(void *adr, unsigned long ulNbBytes, char *czFileName, unsigned long ulOffset)
{
    return FALSE;
}
