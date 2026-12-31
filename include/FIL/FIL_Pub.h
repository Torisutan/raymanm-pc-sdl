#ifndef RAYMAN2_FIL_FIL_PUB_H
#define RAYMAN2_FIL_FIL_PUB_H

#include <stdio.h>
#include "LST/LstDef2.h"

typedef struct FIL_tdstFileNameListElement_ *FIL_tdxHandleToFileNameListElement;
typedef struct FIL_tdstFileNameList_ *FIL_tdxHandleToFileNameList;
typedef struct FIL_tdstConcatFileElement_ *FIL_tdxHandleToConcatFileElement;
typedef struct FIL_tdstConcatFile_ *FIL_tdxHandleToConcatFile;
typedef struct FIL_tdstFileInConcatFile_ *FIL_tdxHandleToFileInConcatFile;

LST2_M_DynamicUseListOf(FIL_tdxHandleToFileNameListElement);

typedef struct FIL_tdstFileNameListElement_
{
 LST2_M_DynamicElementDeclaration(FIL_tdxHandleToFileNameListElement)
 char *szFileName;
} FIL_tdstFileNameListElement_;

typedef struct FIL_tdstFileNameList_
{
 LST2_M_DynamicAnchorDeclaration(FIL_tdxHandleToFileNameListElement) hFileNameListAnchor;
} FIL_tdstFileNameList;

typedef struct FIL_tdstConcatFileElement_
{
    char *p_szFileName;
    int lPathNumber;
    int lOffset;
    unsigned int ulFileLength;
    unsigned int ulXorCode;
    unsigned int ulCheckSum;
} FIL_tdstConcatFileElement;

typedef struct FIL_tdstConcatFile_
{
    FILE *p_stFile;

    unsigned int ulNumberOfPath;
    unsigned int ulNumberOfFile;
    unsigned char bUseXorCode;
    unsigned char bUseCheckSum;

    unsigned char ucPathXorCode;
    unsigned char ucPathCheckSum;
    char **d_szPathList;

    FIL_tdstConcatFileElement *d_stConcatFileElement;
} FIL_tdstConcatFile;

typedef struct FIL_tdstFileInConcatFile_
{
    unsigned char bUseConcatFile;
    FILE *p_stFile;

    unsigned int ulFileLength;
    unsigned int ulFileActualSeek;
    unsigned int ulFileEndSeek;
    unsigned int ulFileXorCode;
    unsigned int ulFileCheckSum;

    unsigned int ulCacheSeek;
    unsigned int ulCacheSize;
    unsigned int ulCacheCheckSum;
    unsigned char *p_ucCache;
} FIL_tdstFileInConcatFile;

typedef struct FIL_tdstFileHeader_
{
    unsigned int	ulWidth;
    unsigned int	ulHeight;
    unsigned int	ulImageSize;
    int			lChromakeyIndex;
    unsigned short	uwNbColorInPalette;
    unsigned char	ucBpcInPalette;
    unsigned char	ucBpp;
    unsigned char	ucRLECode;
    unsigned char	ucRed;
    unsigned char	ucGreen;
    unsigned char	ucBlue;
    unsigned char	ucFormat;
    unsigned char	ucVersion;
} FIL_tdstFileHeader;

	#pragma pack(push,1)

typedef struct FIL_tdstRealGFFileHeader_
{
    unsigned int ulFormat;
    unsigned int ulWidth;
    unsigned int ulHeight;
    unsigned char ucBpp;
    unsigned char ucRLECode;
} FIL_tdstRealGFFileHeader;

	#pragma pack(pop)

typedef struct FIL_tdstGF_
{
 unsigned char *p_ucBitMap;
 unsigned char  ucNbLevels;
 unsigned char  ucBytesPerPixel;
 int            lWidth;
 int            lHeight;
 int            lFormat;
} FIL_tdstGF;

void FIL_fn_vFirstInit(void);

unsigned int FIL_fn_ulGetFileSize(char *_szFileName);
FIL_tdxHandleToFileNameList FIL_fn_hSearchFile(char *_szFileName, unsigned char bFolders);
void FIL_fn_vDestroySearchedFile(FIL_tdxHandleToFileNameList _hFileNameList);
void FIL_fn_vDestroyOnElementInFileNameList(FIL_tdxHandleToFileNameListElement hFileNameListElement);
unsigned char FIL_fn_bIsFileExist(char *_szFileName);
unsigned char FIL_fn_bValidatePath(char *_p_szFileName);

FIL_tdxHandleToConcatFile FIL_fn_hCreateConcatFileHandle(unsigned int ulNumberOfPath,unsigned int ulNumberOfFiles);
void fn_vDestroyConcatFileHandle(FIL_tdxHandleToConcatFile hConcatFile);
unsigned char FIL_fn_bSetConcatPathElement(FIL_tdxHandleToConcatFile hConcatFile,unsigned int ulPathNumber,char *p_szPathName);
unsigned char FIL_fn_bSetConcatFileElement(FIL_tdxHandleToConcatFile hConcatFile,unsigned int ulFileNumber,char *p_szFileName);
void FIL_fn_vBuildConcatCompleteFileName(char *szCompleteFilename,FIL_tdxHandleToConcatFile hConcatFile,unsigned int ulIndex);
FIL_tdxHandleToConcatFile FIL_fn_vOpenConcatFile(char *p_szFilename);
void FIL_fn_vCloseConcatFile(FIL_tdxHandleToConcatFile *hConcatFile);
FIL_tdxHandleToFileInConcatFile FIL_fn_hOpenFileInConcatFile(FIL_tdxHandleToConcatFile hConcatFile,char *p_szPath,char *p_szFilename);
void FIL_fn_vCloseFileInConcatFile(FIL_tdxHandleToFileInConcatFile *hHandleToFile);
int FIL_fn_lReadFileInConcatFile(void *p_vBuffer,int lSize,int lNumber,FIL_tdxHandleToFileInConcatFile hHandleToFile);

void FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, FIL_tdstGF *_p_stGF);

#endif
