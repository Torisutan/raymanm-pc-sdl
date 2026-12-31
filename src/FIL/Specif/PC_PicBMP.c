#include "FIL/Specif/PC_ByteOrder.h"
#include "FIL/Specif/PC_MemFile.h"
#include "FIL/Specif/PC_Picture.h"
#include "GLI/Memory.h"
#include "FIL/Specif/PC_PicBMP.h"
#include "FIL/Specif/PC_Path.h"
#include <stdio.h>

#pragma pack(push, 1)
typedef struct
{
    unsigned short usType;
    unsigned int   ulSize;
    unsigned int   ulReserved;
    unsigned int   ulOffBits;
} FIL_tdstPcBmpFileHeader;

typedef struct
{
    unsigned int   ulSize;
    int            lWidth;
    int            lHeight;
    unsigned short usPlanes;
    unsigned short usBitCount;
    unsigned int   ulCompression;
    unsigned int   ulSizeImage;
    unsigned int   ulXPelsPerMeter;
    unsigned int   ulYPelsPerMeter;
    unsigned int   ulClrUsed;
    unsigned int   ulClrImportant;
} FIL_tdstPcBmpInfoHeader;

typedef struct
{
    FIL_tdstPcBmpFileHeader stFileHeader;
    FIL_tdstPcBmpInfoHeader stInfoHeader;
} FIL_tdstPcBmpHeader;
#pragma pack(pop)

typedef struct FIL_tdstBMP_
{
    FIL_tdstPcBmpHeader stHeader;
    unsigned char *p_ucBitMap;
} FIL_tdstBMP;

static void fn_vConvertHeader(FIL_tdstPcBmpHeader *p_stHeader)
{
    FIL_fn_vConvertNumbers(&p_stHeader->stFileHeader.usType, 2, 1);
    FIL_fn_vConvertNumbers(&p_stHeader->stFileHeader.ulSize, 4, 3);
    FIL_fn_vConvertNumbers(&p_stHeader->stInfoHeader.ulSize, 4, 3);
    FIL_fn_vConvertNumbers(&p_stHeader->stInfoHeader.usPlanes, 2, 2);
    FIL_fn_vConvertNumbers(&p_stHeader->stInfoHeader.ulCompression, 4, 6);
}

/* 0x0044B760 */
void FIL_fn_vSaveBMP(char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FIL_tdstBMP stBmp;
    FILE *p_stFile;
    int x, y;

    stBmp.stHeader.stFileHeader.usType = 0x4D42;
    stBmp.stHeader.stFileHeader.ulSize = p_stGF->ucBytesPerPixel * p_stGF->lWidth * p_stGF->lHeight + sizeof(FIL_tdstPcBmpHeader);
    stBmp.stHeader.stFileHeader.ulReserved = 0;
    stBmp.stHeader.stFileHeader.ulOffBits = sizeof(FIL_tdstPcBmpHeader);
    stBmp.stHeader.stInfoHeader.ulSize = sizeof(FIL_tdstPcBmpInfoHeader);
    stBmp.stHeader.stInfoHeader.lWidth = p_stGF->lWidth;
    stBmp.stHeader.stInfoHeader.lHeight = p_stGF->lHeight;
    stBmp.stHeader.stInfoHeader.usPlanes = 1;
    stBmp.stHeader.stInfoHeader.usBitCount = p_stGF->ucBytesPerPixel * 8;
    stBmp.stHeader.stInfoHeader.ulCompression = 0;
    stBmp.stHeader.stInfoHeader.ulSizeImage = p_stGF->ucBytesPerPixel * p_stGF->lWidth * p_stGF->lHeight;
    stBmp.stHeader.stInfoHeader.ulXPelsPerMeter = 0;
    stBmp.stHeader.stInfoHeader.ulYPelsPerMeter = 0;
    stBmp.stHeader.stInfoHeader.ulClrUsed = 0;
    stBmp.stHeader.stInfoHeader.ulClrImportant = 0;
    stBmp.p_ucBitMap = p_stGF->p_ucBitMap;
    FIL_fn_bValidatePath(p_szFileName);
    p_stFile = FIL_fn_p_stOpenFile(p_szFileName, "wb");
    if (p_stFile)
    {
        fn_vConvertHeader(&stBmp.stHeader);
        fwrite(&stBmp.stHeader.stFileHeader, sizeof(FIL_tdstPcBmpFileHeader), 1, p_stFile);
        fwrite(&stBmp.stHeader.stInfoHeader, sizeof(FIL_tdstPcBmpInfoHeader), 1, p_stFile);
        for (y = p_stGF->lHeight - 1; y >= 0; y--)
            for (x = 0; x < p_stGF->lWidth; x++)
                fwrite(&stBmp.p_ucBitMap[(y * p_stGF->lWidth + x) * p_stGF->ucBytesPerPixel], 1, p_stGF->ucBytesPerPixel, p_stFile);
        fclose(p_stFile);
    }
}

extern void FIL_fn_vLoadBMP(char *, char *, FIL_tdstGF *);

/* 0x0044B880 */
void FIL_fn_vLoadBMPWithoutInvertPicture(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FIL_fn_vLoadBMP(p_szPath, p_szFileName, p_stGF);
    if (p_stGF->p_ucBitMap)
        FIL_fn_vInvertPicture(p_stGF);
}

/* 0x0044B8B0 */
void FIL_fn_vLoadBMP(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    char szFileName[260];
    FIL_tdstBMP stBmp;
    FIL_tdstMemFile stFile;
    unsigned int ulPaletteSize;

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
        FIL_fn_ulReadMemFile(&stBmp.stHeader.stFileHeader, sizeof(FIL_tdstPcBmpFileHeader), 1, &stFile);
        FIL_fn_ulReadMemFile(&stBmp.stHeader.stInfoHeader, sizeof(FIL_tdstPcBmpInfoHeader), 1, &stFile);
        fn_vConvertHeader(&stBmp.stHeader);
        if (stBmp.stHeader.stFileHeader.usType != 0x4D42 || stBmp.stHeader.stInfoHeader.usPlanes != 1
            || (stBmp.stHeader.stInfoHeader.usBitCount != 24 && stBmp.stHeader.stInfoHeader.usBitCount != 8)
            || stBmp.stHeader.stInfoHeader.ulCompression != 0)
        {
            FIL_fn_vCloseMemFile(&stFile);
            return;
        }
        {
            p_stGF->ucBytesPerPixel = stBmp.stHeader.stInfoHeader.usBitCount >> 3;
            p_stGF->lWidth = stBmp.stHeader.stInfoHeader.lWidth;
            p_stGF->lHeight = stBmp.stHeader.stInfoHeader.lHeight;
            if (stBmp.stHeader.stInfoHeader.usBitCount == 8)
            {
                p_stGF->lFormat = 8;
                ulPaletteSize = 0x400;
            }
            else
            {
                if (stBmp.stHeader.stInfoHeader.usBitCount == 24)
                    p_stGF->lFormat = 0x378;
                ulPaletteSize = 0;
            }
            stBmp.p_ucBitMap = (unsigned char *)HMU_fn_p_vMalloc(p_stGF->ucBytesPerPixel * p_stGF->lHeight * p_stGF->lWidth + ulPaletteSize, 1);
            p_stGF->p_ucBitMap = stBmp.p_ucBitMap;
            FIL_fn_ulReadMemFile(stBmp.p_ucBitMap, 1, p_stGF->ucBytesPerPixel * p_stGF->lWidth * p_stGF->lHeight + ulPaletteSize, &stFile);
        }
        FIL_fn_vCloseMemFile(&stFile);
    }
}
