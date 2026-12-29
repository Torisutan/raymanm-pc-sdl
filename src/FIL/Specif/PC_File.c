#include "FIL/Specif/PC_File.h"
#include "ERM/CpaError.h"
#include "GLI/Memory.h"

#include <stdio.h>
#include <string.h>
#include <SDL3/SDL.h>


#define s_fseek       fseek
#define s_fread       fread
#define s_ftell       ftell
#define s_fclose      fclose
#define s_fopen       fopen

typedef struct {
    char     aucFourCc[4];
    unsigned long ulPayloadSize;
    char     aucType[4];
} FIL_tdstRiffHeaderScratch;
typedef struct {
    char     aucFourCc[4];
    unsigned long ulChunkSize;
} FIL_tdstRiffChunkScratch;
typedef char FIL_RiffScratch_size_check[
    (sizeof(FIL_tdstRiffHeaderScratch) == 0x0C &&
     sizeof(FIL_tdstRiffChunkScratch)  == 0x08) ? 1 : -1];
unsigned char g_stInternalGeneral;
#define FIL_g_aucRiffHeaderScratch ((char *)&FIL_g_stRiffHeaderScratch)
#define FIL_g_aucRiffTypeScratch   ((char *)FIL_g_stRiffHeaderScratch.aucType)
#define FIL_g_aucRiffChunkScratch  ((char *)&FIL_g_stRiffChunkScratch)

#include "FIL/FIL_Pub.h"

unsigned char g_ucFILModuleId = 0xFF;

#include "FIL/Specif/PC_Path.h"
#include "GAM/specif/PC/LoadGame.h"


#pragma pack(push, 1)
typedef struct
{
    unsigned short usType;
    unsigned long  ulSize;
    unsigned long  ulReserved;
    unsigned long  ulOffBits;
} FIL_tdstPcBmpFileHeader;

typedef struct
{
    unsigned long  ulSize;
    long           lWidth;
    long           lHeight;
    unsigned short usPlanes;
    unsigned short usBitCount;
    unsigned long  ulCompression;
    unsigned long  ulSizeImage;
    unsigned long  ulXPelsPerMeter;
    unsigned long  ulYPelsPerMeter;
    unsigned long  ulClrUsed;
    unsigned long  ulClrImportant;
} FIL_tdstPcBmpInfoHeader;

typedef struct
{
    FIL_tdstPcBmpFileHeader stFileHeader;
    FIL_tdstPcBmpInfoHeader stInfoHeader;
} FIL_tdstPcBmpHeader;
#pragma pack(pop)

char FIL_g_aaszPathRegistry[FIL_PATH_BUFFER_COUNT][FIL_PATH_BUFFER_SIZE];

/* 0x0044D250 */
void FIL_fn_vDestroySearchedFile(FIL_tdxHandleToFileNameList _hFileNameList)
{
    FIL_tdxHandleToFileNameListElement hElement, hNextElement;
    long i;

    LST2_M_DynamicForEachMovingElementOf(&_hFileNameList->hFileNameListAnchor, hElement, hNextElement, i)
    {
        FIL_fn_vDestroyOnElementInFileNameList(hElement);
    }
    HMU_fn_vFree(&_hFileNameList, 1);
}

/* 0x0044D290 */
void __cdecl FIL_fn_vDestroyOnElementInFileNameList(FIL_tdxHandleToFileNameListElement hFileNameListElement)
{
    LST2_M_DynamicIsolate(hFileNameListElement);

    HMU_fn_vFree((void **)&hFileNameListElement->szFileName, 1);
    HMU_fn_vFree((void **)&hFileNameListElement, 1);
}

/* 0x0050CA20 */
void __cdecl fn_vSetEngineDLLPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(1), szDirectory);
}




/* 0x0050CA40 */
char *fn_szGetEngineDLLPath(void)
{
    return FIL_PATH_BUFFER(1);
}

/* 0x0050CA50 */
void fn_vSetGameDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(0), szDirectory);
    _strupr(FIL_PATH_BUFFER(0));
}

/* 0x0050CA80 */
char *fn_szGetGameDataPath(void)
{
    return FIL_PATH_BUFFER(0);
}

/* 0x0050CAB0, the folder of the saves */
char *FUN_0050cab0(void)
{
    static char szFolder[260];

    SDL_snprintf(szFolder, sizeof(szFolder), "%sSaveGame", FIL_fn_szGetUserFolder());
    FUN_0042DA30("RaymanM", "SaveDir", sizeof(szFolder), szFolder);
    return szFolder;
}

/* 0x0050CB60 */
void FUN_0050CB60(char *p_szPath)
{
    strcpy(FIL_PATH_BUFFER(13), p_szPath);
}

/* 0x0050CB80 */
char *FUN_0050CB80(void)
{
    return FIL_PATH_BUFFER(13);
}

/* 0x0050CB90 */
void fn_vSetWorldDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(3), szDirectory);
}

/* 0x0050CBB0 */
void fn_vSetLevelsDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(4), szDirectory);
}

/* 0x0050CBD0 */
char *fn_szGetLevelsDataPath(void)
{
    return FIL_PATH_BUFFER(4);
}

/* 0x0050CBE0 */
void fn_vSetVignettesDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(8), szDirectory);
}

/* 0x0050CC00 */
char *fn_szGetVignettesDataPath(void)
{
    return FIL_PATH_BUFFER(8);
}

/* 0x0050CC10 */
void fn_vSetOptionsDataPath(char *szDirectory)
{
    strcpy(FIL_PATH_BUFFER(9), szDirectory);
}

/* 0x0044D1A0 */
void FIL_fn_vFirstInit(void)
{
    if (g_ucFILModuleId == C_ucModuleNotInitialized)
        g_ucFILModuleId = Erm_fn_ucInitErrMsg();
    g_stInternalGeneral = 0xff;
}


/* 0x0044D320 */
unsigned char __cdecl FIL_fn_bIsFileExist(char *_szFileName)
{
    return FIL_fn_bIsPathExist(_szFileName);
}


/* 0x0044D350 */
unsigned char __cdecl FIL_fn_bValidatePath(char *_p_szFileName)
{
    char szFolder[260];

    SDL_strlcpy(szFolder, _p_szFileName, sizeof(szFolder));
    FIL_fn_vFindPath(szFolder);
    if (strrchr(szFolder, '/') == NULL)
        return 1;
    *strrchr(szFolder, '/') = 0;
    return SDL_CreateDirectory(szFolder);
}


/* 0x0044D530 */
unsigned long __cdecl FIL_fn_ulGetFileSize(char *szFileName)
{
    FILE *p_stFile = FIL_fn_p_stOpenFile(szFileName, "rb");
    long lLength = 0;

    if (p_stFile) {
        fseek(p_stFile, 0, SEEK_END);
        lLength = ftell(p_stFile);
        fclose(p_stFile);
    }

    return (unsigned long)lLength;
}
