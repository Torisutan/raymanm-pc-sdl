#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_endian.h>
#include "GLI/Cache.h"
#include "GLI/Specif/PC_Texture.h"

#include "GAM/GameITF.h"
#include "GLI.h"
#include "FIL/Specif/PC_Picture.h"
#include "FIL/Specif/PC_PicGF.h"
#include "FIL/Specif/PC_ByteOrder.h"
#include "GLI/Tex.h"

int g_lTextureMode = 6;

#include "GLI/Specif/Render.h"
#include "GAM/Edition.h"

#define GLI_HALF_SUM_MASK_32 0x7f7f7f7fu

void                 *GLI_gs_p_ConvertBufferMipMapping;
unsigned int          GLI_g_ulNumberOfLoadedTexture;
struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];
unsigned int          GLI_gs_aDEFTableOfTextureMemoryChannels[1024];
unsigned int          GLI_gsCurrentMemoryChannel;

struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile = NULL;

/* 0x0040E910 */
void GLI_PC_fn_vParseTexturesMemIni(char *szValue)
{
    if (!SDL_strcasecmp(szValue, "Vram"))
        g_lTextureMode = 0;
    else if (!SDL_strcasecmp(szValue, "Vram+"))
        g_lTextureMode = 1;
    else if (!SDL_strcasecmp(szValue, "Vram4"))
        g_lTextureMode = 2;
    else if (!SDL_strcasecmp(szValue, "Vram8"))
        g_lTextureMode = 3;
    else if (!SDL_strcasecmp(szValue, "Agp"))
        g_lTextureMode = 6;
    else if (!SDL_strcasecmp(szValue, "Agp4"))
        g_lTextureMode = 4;
    else if (!SDL_strcasecmp(szValue, "Agp8"))
        g_lTextureMode = 5;
    else
        g_lTextureMode = 6;
}

/* 0x0040E9F0 */
int GLI_lGetTextureMode(void)
{
    return g_lTextureMode;
}

/* 0x0040EA00 */
void GLI_TEX_vSignalCurrentMemoryChannel(unsigned char ucChannel)
{
    GLI_gsCurrentMemoryChannel = ucChannel;
}

/* 0x0040EA10 */
void GLI_TEX_vKillMemoryChannel(unsigned char ucChannel)
{
    GLI_vUnloadTexture();
    GLI_fn_vUnallocTextureInChannel(ucChannel);
}

/* 0x0040EA30 */
int GLI_lGetLog2n(int lSize)
{
    if (lSize > 0x2000)
        return 13;
    if (lSize > 0x1000)
        return 12;
    if (lSize > 0x800)
        return 11;
    if (lSize > 0x400)
        return 10;
    if (lSize > 0x200)
        return 9;
    if (lSize > 0x100)
        return 8;
    if (lSize > 0x80)
        return 7;
    if (lSize > 0x40)
        return 6;
    if (lSize > 0x20)
        return 5;
    if (lSize > 0x10)
        return 4;
    if (lSize > 0x8)
        return 3;
    if (lSize > 0x4)
        return 2;
    return (lSize > 2);
}

#define GLI_M_vAveragePair32Chroma(Dst, ulA, ulB, ulChroma)                 \
    if ((((ulA) ^ (ulChroma)) & 0x00ffffffu) != 0) { \
        if ((((ulB) ^ (ulChroma)) & 0x00ffffffu) != 0) { \
            (Dst) = GLI_AveragePair32((ulA), (ulB));                        \
            if ((((ulChroma) ^ (Dst)) & 0x00ffffffu) == 0) (Dst) ^= 0x100u; \
        }                                                                   \
        else (Dst) = (ulA);                                                 \
    }                                                                       \
    else (Dst) = (ulB);

#define GLI_PC_C_ulColorMask  0x00ffffffU
#define GLI_PC_C_ulAlphaMask  0xff000000U
#define GLI_PC_C_ulRedMask    0x00ff0000U
#define GLI_PC_C_ulGreenMask  0x0000ff00U
#define GLI_PC_C_ulBlueMask   0x000000ffU

#define GLI_PC_M_AddNeighbourColor(_ulPixel)                                    \
    if ((_ulPixel) & GLI_PC_C_ulAlphaMask)                                      \
    {                                                                           \
        xR += (double)(((_ulPixel) & GLI_PC_C_ulRedMask) >> 16) * (float)(1.0f / 9.0f);          \
        xG += (double)(((_ulPixel) & GLI_PC_C_ulGreenMask) >> 8) * (float)(1.0f / 9.0f);         \
        xB += (double)((_ulPixel) & GLI_PC_C_ulBlueMask) * (float)(1.0f / 9.0f);                 \
    }

#define GLI_PC_C_ulEvenChannelMask  0xfefefefeU

#define GLI_PC_M_MixNeighbourColor(_ulPixel)                                    \
    if ((_ulPixel) & GLI_PC_C_ulAlphaMask)                                      \
        ulColor = (((_ulPixel) & GLI_PC_C_ulEvenChannelMask) >> 1) + ((ulColor & GLI_PC_C_ulEvenChannelMask) >> 1);

#include "GLI/Specif/PC_TextureFormat.h"
#include "TEX.H"

int GLI_gs_lConvertBufferMipMappingSizeInBytes;

#include "GLI/mater_st.h"
#include "ERM/CpaError.h"
#include <stdio.h>
#include <string.h>

/* 0x0040EAF0 */
void GLI_fn_vOpenBigFileTextures(char *p_szArchivePath)
{
    GLI_g_hConcatTexturesFile = FIL_fn_vOpenConcatFile(p_szArchivePath);
    if (GLI_g_hConcatTexturesFile == NULL)
        fn_vFileNotFound(p_szArchivePath);
}

/* 0x0040EBA0 */
void GLI_fn_vCloseBigFileTextures(void)
{
    FIL_fn_vCloseConcatFile(&GLI_g_hConcatTexturesFile);
}

/* 0x0040EBB0 */
void GLI_xCreateTexture(GLI_tdstTexture **h_stTexture)
{
    *h_stTexture = (GLI_tdstTexture *)HMU_fn_p_vMalloc(sizeof(GLI_tdstTexture), 0);
    memset(*h_stTexture, 0, sizeof(GLI_tdstTexture));
    TEX_vSetTextureLoadPriority(*h_stTexture, 20);
}

/* 0x0040EBE0 */
GLI_tdstTexture *GLI_fn_p_stCreateRenderingTexture(unsigned short uwHeight, unsigned short uwWidth)
{
    GLI_tdstTexture *p_stTexture;

    p_stTexture = (GLI_tdstTexture *)HMU_fn_p_vMalloc(sizeof(GLI_tdstTexture), 1);
    memset(p_stTexture, 0, sizeof(GLI_tdstTexture));
    p_stTexture->uwHeight = p_stTexture->uwRealHeight = uwHeight;
    p_stTexture->uwWidth = p_stTexture->uwRealWidth = uwWidth;
    TEX_vSetTextureLoadPriority(p_stTexture, 20);
    return p_stTexture;
}

/* 0x0040EC30 */
void GLI_fn_vFreeRenderingTexture(GLI_tdstTexture *p_stTexture)
{
    HMU_fn_vFree((void **)&p_stTexture, 1);
}

/* 0x0040EC40 */
int GLI_fn_lReadTextureFile(GLI_tdstTexture *p_stTexture, char *szFileName, void *pBuffer)
{
    FIL_tdstGF stGF, stSmall;
    char szPath[260];
    unsigned char *p_ucBuffer = (unsigned char *)pBuffer;
    unsigned int ulSize;
    int lLod, lFormat;
    unsigned int lWidth, lHeight;

    if (p_stTexture->ulTextureCaps & 0x20000)
    {
        p_stTexture->uwHeight = 1;
        p_stTexture->uwRealHeight = 1;
    }
    strcpy(szPath, szFileName);
    strcpy(strrchr(szPath, '.'), ".gf");
    FIL_fn_vLoadGFFromConcatFile(GLI_g_hConcatTexturesFile, GLI_fn_szGetTexturesPath(), szPath, &stGF);
    if (stGF.ucBytesPerPixel == 0)
        return 0;
    p_stTexture->uwRealWidth = p_stTexture->uwWidth = (unsigned short)stGF.lWidth;
    p_stTexture->uwRealHeight = p_stTexture->uwHeight = (unsigned short)stGF.lHeight;
    ulSize = FIL_fn_ulGetNumberOfPixels(&stGF);
    memcpy(p_ucBuffer, stGF.p_ucBitMap, stGF.ucBytesPerPixel * ulSize);
    if (!(p_stTexture->ulTextureCaps & 0x20000) && p_stTexture->lNumberOfLod)
    {
        if (stGF.ucNbLevels == 0)
        {
            lWidth = stGF.lWidth;
            lHeight = stGF.lHeight;
            p_ucBuffer += stGF.ucBytesPerPixel * lHeight * lWidth;
            if (stGF.ucBytesPerPixel != 3)
                FIL_fn_vConvertNumbers(stGF.p_ucBitMap, stGF.ucBytesPerPixel, lWidth * lHeight);
            for (lLod = 1; lLod < p_stTexture->lNumberOfLod; lLod++)
            {
                if (lWidth != 1)
                    lWidth = (unsigned int)lWidth >> 1;
                if (lHeight != 1)
                    lHeight = (unsigned int)lHeight >> 1;
                if (p_stTexture->ulTextureCaps & 0x100)
                    FIL_fn_vHalvePicture(&stSmall, &stGF, 0x613);
                else
                    FIL_fn_vHalvePicture(&stSmall, &stGF, 0);
                memcpy(p_ucBuffer, stSmall.p_ucBitMap, stSmall.ucBytesPerPixel * stSmall.lHeight * stSmall.lWidth);
                if (stSmall.ucBytesPerPixel != 3)
                    FIL_fn_vConvertNumbers(p_ucBuffer, stSmall.ucBytesPerPixel, stSmall.lHeight * stSmall.lWidth);
                p_ucBuffer += stSmall.ucBytesPerPixel * lHeight * lWidth;
                FIL_fn_vFreePicture(&stGF);
                stGF = stSmall;
            }
        }
        else
            p_stTexture->lNumberOfLod = stGF.ucNbLevels;
    }
    if (p_stTexture->ulTextureCaps & 0x20000)
    {
        p_stTexture->uwRealHeight = p_stTexture->uwRealWidth;
        p_stTexture->uwHeight = p_stTexture->uwWidth;
        if (stGF.lFormat == 0x378 || stGF.lFormat == 0x22B8)
        {
            unsigned int *p_ulFirst = (unsigned int *)pBuffer;
            unsigned int *p_ulDst = p_ulFirst + p_stTexture->uwRealWidth;
            unsigned int x, y, ulValue, ulWidth = p_stTexture->uwRealWidth;

            for (y = 1; y < ulWidth; y++)
            {
                for (x = 0; x < ulWidth; x++)
                {
                    ulValue = (SDL_Swap32LE(p_ulFirst[x]) & 0xFF) - (SDL_Swap32LE(p_ulFirst[0]) & 0xFF) + (SDL_Swap32LE(p_ulFirst[y]) & 0xFF);
                    if (ulValue > 0xFF)
                        ulValue = 0xFF;
                    *p_ulDst++ = SDL_Swap32LE(((((0xFFFFFF00 | ulValue) << 8) | ulValue) << 8) | ulValue);
                }
            }
        }
    }
    switch (stGF.lFormat)
    {
    case 0x22B8:
    case 0x115C:
        if (!(p_stTexture->ulTextureCaps & 0x100))
            p_stTexture->ulTextureCaps |= 8;
        break;
    case 0x613:
        p_stTexture->ulTextureCaps |= 0x100;
        break;
    case 0x760: /* 1888, only Rayman Arena has it: 32 bits, of which the alpha is on or off */
        p_stTexture->ulTextureCaps = (p_stTexture->ulTextureCaps & ~8U) | 0x100;
        break;
    }
    lFormat = stGF.lFormat;
    FIL_fn_vFreePicture(&stGF);
    return lFormat;
}

/* 0x0040EF40 */
int GLI_fn_lLoadTextureInBuffer(GLI_tdstTexture *p_stTexture, void *pBuffer, unsigned int ulUnused)
{
    int lSize;

    if (p_stTexture)
    {
        GLI_g_ulNumberOfLoadedTexture++;
        if (p_stTexture->ulTextureCaps & 0x8000)
        {
            lSize = GLI_fn_lReadTextureFile(p_stTexture, p_stTexture->szFileName, pBuffer);
            p_stTexture->p_vBitMap = pBuffer;
            return lSize;
        }
    }
    return 0;
}

/* 0x0040EF80 */
void GLI_vRealyComputeLod(GLI_tdstTexture *p_stTexture)
{
    if ((p_stTexture->uwHeight > 1) && (p_stTexture->uwWidth > 1))
    {
        int lLodH = GLI_lGetLog2n(p_stTexture->uwHeight);
        int lLodW = GLI_lGetLog2n(p_stTexture->uwWidth);

        if (lLodH > lLodW)
            p_stTexture->lNumberOfLod = GLI_lGetLog2n(p_stTexture->uwHeight) + 1;
        else
            p_stTexture->lNumberOfLod = GLI_lGetLog2n(p_stTexture->uwWidth) + 1;
    }
}

/* 0x0040EFD0 */
void TEX_fn_vComputeLODForAllTextures(void)
{
    int lIdx;

    lIdx = 0;
    do {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] != GLI_TEXIsUnallocated &&
            GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]->lNumberOfLod != 0) {
            GLI_vRealyComputeLod(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]);
        }
        lIdx++;
    } while (lIdx < 1024);
}

extern void GLI_DRV_vDownLoadTextures(int lNumber, int lTextureMode, int bReload);

/* 0x0040F010 */
void GLI_vComputeTextures(void)
{
    GLI_vUnloadTexture();
    TEX_fn_vComputeLODForAllTextures();
    GLI_vDownLoadTexture(0);
}

/* 0x0040F030 */
void GLI_vUnloadTexture(void)
{
    GLI_DRV_vUnLoadTextures();
}

/* 0x0040F040 */
void GLI_vAllocLoadingBloc(void)
{
    GLI_gs_lConvertBufferMipMappingSizeInBytes = GLI_lGetBigestSizeOfTexture();
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        GLI_gs_p_ConvertBufferMipMapping = HMU_fn_p_vMalloc(GLI_gs_lConvertBufferMipMappingSizeInBytes, 1);
}

/* 0x0040F060 */
void GLI_vUnAllocLoadingBloc(void)
{
    if (GLI_gs_lConvertBufferMipMappingSizeInBytes != 0)
        HMU_fn_vFree(&GLI_gs_p_ConvertBufferMipMapping, 1);
}

/* 0x0040F080 */
void GLI_vDownLoadTexture(int bReload)
{
    GLI_vAllocLoadingBloc();
    GLI_g_ulNumberOfLoadedTexture = 0;
    GLI_DRV_vDownLoadTextures(0, GLI_lGetTextureMode(), bReload);
    GLI_vUnAllocLoadingBloc();
}

/* 0x0040F0B0 */
void GLI_vReloadTextures(void)
{
    GLI_vDownLoadTexture(1);
}

/* 0x0040F1F0 */
void GLI_fn_vTextureError(GLI_tdstTexture *p_stTexture, int lError, char *szText)
{
    char szMessage[128];

    sprintf(szMessage, "texture.c :%s : %X -> ", szText, lError);
    if (p_stTexture)
        Erm_fn_v_PrintErrMsg(szMessage, p_stTexture->szFileName);
    else
        Erm_fn_v_PrintErrMsg(szMessage, "Unknown texture name");
}

/* Rayman Arena, end of 0x0040EBF0: a picture with alpha on or off is tested, not blended */
static void GLI_fn_vSetAlphaTestOfMaterials(void)
{
    struct GLI_tdstMaterial_ *p_stMaterial;
    GLI_tdstTexture *p_stTexture;
    unsigned int i;

    for (i = 0; i < GLI_g_ulNumberOfVisualMaterials; i++)
    {
        p_stMaterial = GLI_g_pArrayOfVisualMaterial[i];
        p_stTexture = p_stMaterial->a_stMultiMaterial[0].pst_Texture;
        if (p_stMaterial->ulNbTextureStages <= 1 && p_stTexture != NULL
            && (p_stTexture->bIsAvailable == 0x613 || p_stTexture->bIsAvailable == 0x760)
            && p_stMaterial->a_stMultiMaterial[0].c_Operator == 3)
            p_stMaterial->a_stMultiMaterial[0].c_Operator = 8;
    }
}

/* loads all textures of the table and gives them to the card */
/* 0x0040F250 */
void GLI_DRV_vDownLoadTextures(int lNumber, int lTextureMode, int bReload)
{
    GLI_tdstTexture *p_stTexture;
    GLI_tdePixel ePixel;
    int i;

    for (i = 0; i < 1024; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != GLI_TEXIsUnallocated && GLI_gs_aDEFTableOfTextureAlreadyRead[i])
        {
            p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
            if (!p_stTexture->lNumberOfLod)
                p_stTexture->lNumberOfLod = 1;
            p_stTexture->uwWidth = p_stTexture->uwRealWidth;
            p_stTexture->uwHeight = p_stTexture->uwRealHeight;
            p_stTexture->bIsAvailable = GLI_fn_lLoadTextureInBuffer(p_stTexture, GLI_gs_p_ConvertBufferMipMapping, bReload);
            switch (p_stTexture->bIsAvailable)
            {
            case 0x378:  ePixel = GLI_ePixelR8G8B8;   break;
            case 0x22B8:
            case 0x760:  ePixel = GLI_ePixelA8R8G8B8; break;
            case 0x235:  ePixel = GLI_ePixelR5G6B5;   break;
            case 0x613:  ePixel = GLI_ePixelA1R5G5B5; break;
            case 0x115C: ePixel = GLI_ePixelA4R4G4B4; break;
            default:
                GLI_fn_vTextureError(p_stTexture, 0, "GLI_fn_vGetPixelFormat : Invalid format");
                continue;
            }
            p_stTexture->p_stSpecParam = GLI_fn_p_vCreateTexture(p_stTexture->uwWidth, p_stTexture->uwHeight, p_stTexture->lNumberOfLod);
            if (p_stTexture->p_vBitMap)
                GLI_fn_vLoadTexture(p_stTexture->p_stSpecParam, p_stTexture->uwWidth, p_stTexture->uwHeight, p_stTexture->lNumberOfLod, ePixel, p_stTexture->p_vBitMap);
            p_stTexture->ucIsLoaded = 1;
        }
    }
    if (GAM_g_eEdition == GAM_eRaymanArena)
        GLI_fn_vSetAlphaTestOfMaterials();
}

/* 0x0040F560 */
void GLI_DRV_vUnLoadTextures(void)
{
    GLI_tdstTexture *p_stTexture;
    int i;

    for (i = 0; i < 1024; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != GLI_TEXIsUnallocated)
        {
            p_stTexture = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
            if (p_stTexture && p_stTexture->ucIsLoaded)
            {
                GLI_fn_vReleaseTexture(p_stTexture->p_stSpecParam);
                p_stTexture->p_stSpecParam = NULL;
                p_stTexture->ucIsLoaded = 0;
            }
        }
    }
}

int TEX_fn_lGetTextureCaps(GLI_tdstTexture *p_stTexture)
{
    return p_stTexture->ulTextureCaps;
}

void TEX_fn_vSetTextureCaps(GLI_tdstTexture *p_stTexture, int _lTextureCaps)
{
    p_stTexture->ulTextureCaps = _lTextureCaps;
}

GLI_tdstTexture *GLI_fn_p_stFindTexture(const char *szFileName)
{
    int i;

    for (i = 0; i < 1024; i++)
    {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != GLI_TEXIsUnallocated && GLI_gs_aDEFTableOfTextureAlreadyRead[i] &&
            SDL_strcasecmp(GLI_gs_aDEFTableOfTextureAlreadyRead[i]->szFileName, szFileName) == 0)
            return GLI_gs_aDEFTableOfTextureAlreadyRead[i];
    }
    return NULL;
}
