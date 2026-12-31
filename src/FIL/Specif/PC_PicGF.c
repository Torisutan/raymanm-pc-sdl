#include "FIL/Specif/PC_ByteOrder.h"
#include "FIL/Specif/PC_MemFile.h"
#include "FIL/Specif/PC_Picture.h"
#include "GLI/Memory.h"
#include "FIL/Specif/PC_PicGF.h"
#include "FIL/Specif/PC_Path.h"
#include <stdio.h>
#include <string.h>

#pragma pack(push, 1)
typedef struct FIL_tdstRMGFFileHeader_
{
    unsigned int ulFormat;
    unsigned int ulWidth;
    unsigned int ulHeight;
    unsigned char ucBpp;
    unsigned char ucNbLevels;
    unsigned char ucRLECode;
} FIL_tdstRMGFFileHeader;
#pragma pack(pop)
typedef struct FIL_tdstRMGF_
{
    FIL_tdstRMGFFileHeader stHeader;
    unsigned char *p_ucBitMap;
} FIL_tdstRMGF;

extern void FIL_fn_vLoadGF(char *, char *, FIL_tdstGF *);

/* 0x0044C8D0 */
void FIL_fn_vSaveGF(char *p_szFileName, FIL_tdstGF *p_stGF)
{
    unsigned int a_ulCount[256];
    FIL_tdstRMGF stGF;
    unsigned char *p_ucSaved, *p_ucPixel;
    unsigned int ulNbPixels, ulPaletteSize, ulPixel, ulCount, i;
    int lPlane;
    unsigned char ucCount;
    FILE *p_stFile;

    stGF.stHeader.ulWidth = p_stGF->lWidth;
    stGF.stHeader.ucRLECode = 0;
    stGF.stHeader.ulHeight = p_stGF->lHeight;
    stGF.stHeader.ucBpp = p_stGF->ucBytesPerPixel;
    stGF.stHeader.ulFormat = p_stGF->lFormat;
    stGF.stHeader.ucNbLevels = p_stGF->ucNbLevels;
    ulNbPixels = FIL_fn_ulGetNumberOfPixels(p_stGF);
    ulPaletteSize = (p_stGF->ucBytesPerPixel == 1) ? 0x400 : 0;
    p_ucSaved = p_stGF->p_ucBitMap;
    stGF.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * ulNbPixels + ulPaletteSize, 1);
    memcpy(stGF.p_ucBitMap, p_stGF->p_ucBitMap, p_stGF->ucBytesPerPixel * ulNbPixels + ulPaletteSize);
    p_stGF->p_ucBitMap = stGF.p_ucBitMap;
    FIL_fn_vInvertPicture(p_stGF);
    memset(a_ulCount, 0, sizeof(a_ulCount));
    for (i = ulPaletteSize; i < p_stGF->ucBytesPerPixel * ulNbPixels + ulPaletteSize; i++)
        a_ulCount[stGF.p_ucBitMap[i]]++;
    for (i = 0; i < 256; i++)
        if (a_ulCount[i] < a_ulCount[stGF.stHeader.ucRLECode])
            stGF.stHeader.ucRLECode = (unsigned char)i;
    FIL_fn_bValidatePath(p_szFileName);
    p_stFile = FIL_fn_p_stOpenFile(p_szFileName, "wb");
    if (p_stFile)
    {
        FIL_fn_vConvertNumbers(&stGF.stHeader.ulFormat, 4, 3);
        fwrite(&stGF.stHeader, sizeof(stGF.stHeader), 1, p_stFile);
        if (p_stGF->ucBytesPerPixel == 1)
        {
            fwrite(stGF.p_ucBitMap, 1, ulPaletteSize, p_stFile);
            stGF.p_ucBitMap += ulPaletteSize;
        }
        for (lPlane = 0; lPlane < p_stGF->ucBytesPerPixel; lPlane++)
        {
            ulPixel = 0;
            while (ulPixel < ulNbPixels)
            {
                p_ucPixel = &stGF.p_ucBitMap[ulPixel * p_stGF->ucBytesPerPixel + lPlane];
                if (*p_ucPixel == stGF.stHeader.ucRLECode)
                {
                    if (ulPixel < ulNbPixels - 1)
                    {
                        ulCount = 1;
                        while (ulCount < 256 && ulCount + ulPixel < ulNbPixels && stGF.p_ucBitMap[(ulPixel + ulCount) * p_stGF->ucBytesPerPixel + lPlane] == stGF.p_ucBitMap[(ulPixel + ulCount - 1) * p_stGF->ucBytesPerPixel + lPlane])
                            ulCount++;
                        if (ulCount == 256 || ulCount + ulPixel == ulNbPixels)
                            ulCount--;
                        ucCount = (unsigned char)ulCount;
                        fwrite(&stGF.stHeader.ucRLECode, 1, 1, p_stFile);
                        fwrite(&stGF.p_ucBitMap[ulPixel * p_stGF->ucBytesPerPixel + lPlane], 1, 1, p_stFile);
                        fwrite(&ucCount, 1, 1, p_stFile);
                        ulPixel += ucCount;
                    }
                    else
                    {
                        ucCount = 1;
                        fwrite(&stGF.stHeader.ucRLECode, 1, 1, p_stFile);
                        fwrite(&stGF.p_ucBitMap[ulPixel * p_stGF->ucBytesPerPixel + lPlane], 1, 1, p_stFile);
                        fwrite(&ucCount, 1, 1, p_stFile);
                        ulPixel += ucCount;
                    }
                }
                else if (ulPixel < ulNbPixels - 4)
                {
                    if (*p_ucPixel == stGF.p_ucBitMap[(ulPixel + 1) * p_stGF->ucBytesPerPixel + lPlane] && *p_ucPixel == stGF.p_ucBitMap[(ulPixel + 2) * p_stGF->ucBytesPerPixel + lPlane] && *p_ucPixel == stGF.p_ucBitMap[(ulPixel + 3) * p_stGF->ucBytesPerPixel + lPlane])
                    {
                        ulCount = 1;
                        while (stGF.p_ucBitMap[(ulPixel + ulCount) * p_stGF->ucBytesPerPixel + lPlane] == stGF.p_ucBitMap[(ulPixel + ulCount - 1) * p_stGF->ucBytesPerPixel + lPlane] && ulCount < 256 && ulCount + ulPixel < ulNbPixels)
                            ulCount++;
                        if (ulCount == 256)
                            ulCount = 255;
                        if (ulCount + ulPixel == ulNbPixels)
                            ulCount--;
                        ucCount = (unsigned char)ulCount;
                        fwrite(&stGF.stHeader.ucRLECode, 1, 1, p_stFile);
                        fwrite(&stGF.p_ucBitMap[ulPixel * p_stGF->ucBytesPerPixel + lPlane], 1, 1, p_stFile);
                        fwrite(&ucCount, 1, 1, p_stFile);
                        ulPixel += ucCount;
                    }
                    else
                    {
                        fwrite(p_ucPixel, 1, 1, p_stFile);
                        ulPixel++;
                    }
                }
                else
                {
                    fwrite(p_ucPixel, 1, 1, p_stFile);
                    ulPixel++;
                }
            }
        }
        fclose(p_stFile);
        if (p_stGF->ucBytesPerPixel == 1)
            stGF.p_ucBitMap -= ulPaletteSize;
    }
    HMU_fn_vFree((void **)&stGF.p_ucBitMap, 1);
    p_stGF->p_ucBitMap = p_ucSaved;
}

/* 0x0044CD10 */
void FIL_fn_vLoadGFWithoutInvertPicture(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FIL_fn_vLoadGF(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FIL_fn_vInvertPicture(p_stGF);
}

/* 0x0044CD40 */
void FIL_fn_vLoadGF(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    char szFileName[260];
    FIL_tdstMemFile stFile;
    FIL_tdstRMGF stGF;
    unsigned int ulNbPixels, ulPaletteSize, ulPlane, ulPixel, i;
    unsigned char ucByte, ucRepeatVal, ucRepeatCount;

    if (p_szFileName)
    {
        if (p_szPath && *p_szPath)
            sprintf(szFileName, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szFileName, "%s", p_szFileName);
        FIL_fn_vOpenMemFile(&stFile, szFileName, "rb", 0);
    }
    else
        FIL_fn_vOpenMemFile(&stFile, p_szPath, "", 1);
    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNbLevels = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->lWidth = 0;
    p_stGF->lHeight = 0;
    p_stGF->lFormat = 0;
    if (stFile.p_vCurrent)
    {
        FIL_fn_ulReadMemFile(&stGF.stHeader, sizeof(stGF.stHeader), 1, &stFile);
        FIL_fn_vConvertNumbers(&stGF.stHeader.ulFormat, 4, 3);
        if (stGF.stHeader.ulFormat == 0x613 || stGF.stHeader.ulFormat == 0x235 || stGF.stHeader.ulFormat == 0x115C || stGF.stHeader.ulFormat == 0x58)
        {
            p_stGF->ucNbLevels = stGF.stHeader.ucNbLevels;
            p_stGF->ucBytesPerPixel = stGF.stHeader.ucBpp;
            p_stGF->lWidth = stGF.stHeader.ulWidth;
            p_stGF->lHeight = stGF.stHeader.ulHeight;
            p_stGF->lFormat = stGF.stHeader.ulFormat;
            ulNbPixels = FIL_fn_ulGetNumberOfPixels(p_stGF);
            ulPaletteSize = (p_stGF->ucBytesPerPixel == 1) ? 0x400 : 0;
            stGF.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * ulNbPixels + ulPaletteSize, 1);
            p_stGF->p_ucBitMap = stGF.p_ucBitMap;
            if (p_stGF->ucBytesPerPixel == 1)
            {
                FIL_fn_ulReadMemFile(stGF.p_ucBitMap, 1, ulPaletteSize, &stFile);
                stGF.p_ucBitMap += ulPaletteSize;
            }
            for (ulPlane = 0; ulPlane < stGF.stHeader.ucBpp; ulPlane++)
            {
                ulPixel = 0;
                while (ulPixel < ulNbPixels)
                {
                    FIL_fn_ulReadMemFile(&ucByte, 1, 1, &stFile);
                    if (ucByte == stGF.stHeader.ucRLECode)
                    {
                        FIL_fn_ulReadMemFile(&ucRepeatVal, 1, 1, &stFile);
                        FIL_fn_ulReadMemFile(&ucRepeatCount, 1, 1, &stFile);
                        for (i = 0; i < ucRepeatCount; i++)
                            stGF.p_ucBitMap[(ulPixel + i) * p_stGF->ucBytesPerPixel + ulPlane] = ucRepeatVal;
                        ulPixel += ucRepeatCount;
                    }
                    else
                    {
                        stGF.p_ucBitMap[ulPixel * p_stGF->ucBytesPerPixel + ulPlane] = ucByte;
                        ulPixel++;
                    }
                }
            }
            if (p_stGF->ucBytesPerPixel == 1)
                stGF.p_ucBitMap -= ulPaletteSize;
            FIL_fn_vCloseMemFile(&stFile);
        }
    }
}

/* 0x0044CFA0 */
void FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FIL_fn_vLoadGFFromConcatFile(hConcatFile, p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FIL_fn_vInvertPicture(p_stGF);
}

/* 0x0044CFD0 */
void FIL_fn_vLoadGFFromConcatFile(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    struct FIL_tdstFileInConcatFile_ *hStream;
    FIL_tdstRMGF stGF;
    unsigned int ulNbPixels, ulPaletteSize, ulPlane, ulPixel, i;
    unsigned char ucByte, ucRepeatVal, ucRepeatCount;

    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNbLevels = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->lWidth = 0;
    p_stGF->lHeight = 0;
    p_stGF->lFormat = 0;
    hStream = (struct FIL_tdstFileInConcatFile_ *)FIL_fn_hOpenFileInConcatFile(hConcatFile, p_szPath, p_szFileName);
    if (hStream)
    {
        FIL_fn_lReadFileInConcatFile(&stGF.stHeader, sizeof(stGF.stHeader), 1, hStream);
        FIL_fn_vConvertNumbers(&stGF.stHeader.ulFormat, 4, 3);
        p_stGF->ucNbLevels = stGF.stHeader.ucNbLevels;
        p_stGF->ucBytesPerPixel = stGF.stHeader.ucBpp;
        p_stGF->lWidth = stGF.stHeader.ulWidth;
        p_stGF->lHeight = stGF.stHeader.ulHeight;
        p_stGF->lFormat = stGF.stHeader.ulFormat;
        ulNbPixels = FIL_fn_ulGetNumberOfPixels(p_stGF);
        ulPaletteSize = (p_stGF->ucBytesPerPixel == 1) ? 0x400 : 0;
        stGF.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * ulNbPixels + ulPaletteSize, 1);
        p_stGF->p_ucBitMap = stGF.p_ucBitMap;
        if (p_stGF->ucBytesPerPixel == 1)
        {
            FIL_fn_lReadFileInConcatFile(stGF.p_ucBitMap, 1, ulPaletteSize, hStream);
            stGF.p_ucBitMap += ulPaletteSize;
        }
        for (ulPlane = 0; ulPlane < stGF.stHeader.ucBpp; ulPlane++)
        {
            ulPixel = 0;
            while (ulPixel < ulNbPixels)
            {
                FIL_fn_lReadFileInConcatFile(&ucByte, 1, 1, hStream);
                if (ucByte == stGF.stHeader.ucRLECode)
                {
                    FIL_fn_lReadFileInConcatFile(&ucRepeatVal, 1, 1, hStream);
                    FIL_fn_lReadFileInConcatFile(&ucRepeatCount, 1, 1, hStream);
                    for (i = 0; i < ucRepeatCount; i++)
                        stGF.p_ucBitMap[(ulPixel + i) * p_stGF->ucBytesPerPixel + ulPlane] = ucRepeatVal;
                    ulPixel += ucRepeatCount;
                }
                else
                {
                    stGF.p_ucBitMap[ulPixel * p_stGF->ucBytesPerPixel + ulPlane] = ucByte;
                    ulPixel++;
                }
            }
        }
        if (p_stGF->ucBytesPerPixel == 1)
            stGF.p_ucBitMap -= ulPaletteSize;
        FIL_fn_vCloseFileInConcatFile(&hStream);
    }
}
