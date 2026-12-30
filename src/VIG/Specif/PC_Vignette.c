#include "ERM/CpaError.h"
#include "FIL/Specif/PC_File.h"

#include "GEO/color.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_Texture.h"
#include "VIG/Specif/PC_Vignette.h"

#include "GAM/GameITF.h"
#include "FIL/Specif/PC_PicBMP.h"
#include "FIL/Specif/PC_PicJPG.h"
#include "FIL/Specif/PC_PicPNG.h"
#include "FIL/Specif/PC_PicTGA.h"
#include "FIL/Specif/PC_Picture.h"
#include "GLI/Specif/PC_Surface.h"

unsigned char g_ucVIGModuleId = C_ucModuleNotInitialized;

GLI_PC_tdstProgressUi VIG_g_stActualVignette;
unsigned char VIG_g_bExtendedVignettesEnabled;

unsigned short VIG_g_hGLDDevice = 0;
unsigned short VIG_g_hGLDViewport = 0;
unsigned char *VIG_g_p_ucTmpBuffer = NULL;
struct FIL_tdstConcatFile_ *VIG_g_hConcatVignetteFile = NULL;
char VIG_g_szVignettesPath[100];

#include "NET/netsession.h"
#include <string.h>

char VIG_g_szBankOfLanguage[256];

/* 0x0040C040 */
void VIG_fn_vFirstInit(void)
{
    Erm_M_InitErrMsg(VIG);
}

/* 0x0040C060 */
void VIG_fn_vInitVignette(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    GLD_bGetViewportAttributes(VIG_g_hGLDDevice, VIG_g_hGLDViewport, &stViewAttrib);
}

/* 0x0040C0B0 */
void VIG_fn_vOpenBigFileVignette(char *path)
{
    VIG_g_hConcatVignetteFile = FIL_fn_vOpenConcatFile(path);
    if (VIG_g_hConcatVignetteFile == NULL)
        fn_vFileNotFound(path);
}

/* 0x0040C160 */
void VIG_fn_vCloseBigFileVignette(void)
{
    FIL_fn_vCloseConcatFile(&VIG_g_hConcatVignetteFile);
}

/* 0x0040C170 */
void GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1, unsigned short p_uArg2)
{
    VIG_g_hGLDDevice   = p_uArg1;
    VIG_g_hGLDViewport = p_uArg2;
}

/* 0x0040C6D0 */
void VIG_fn_vRefreshBarToVignette(unsigned long old_progress, unsigned long new_progress)
{
    unsigned long ulWidth, ulHeight;
    unsigned long ulX, ulY;
    unsigned long ulYUp, ulYDown, ulXLeft, ulXRight;
    float         a_xColor[4];

    if (old_progress < new_progress)
    {
        VIG_g_stActualVignette.p_ucBuffer = GLI_fn_p_ucLockSurfaceForBlit(VIG_g_stActualVignette.p_stSurface);
        ulWidth  = VIG_g_stActualVignette.ulBarXEnd - VIG_g_stActualVignette.ulBarXStart;
        ulHeight = VIG_g_stActualVignette.ulBarYEnd - VIG_g_stActualVignette.ulBarYStart;
        for (ulY = VIG_g_stActualVignette.ulBarYStart + 2; ulY <= VIG_g_stActualVignette.ulBarYEnd - 2U; ulY++)
        {
            ulYUp   = ulY - VIG_g_stActualVignette.ulBarYStart;
            ulYDown = VIG_g_stActualVignette.ulBarYEnd - ulY;
            for (ulX = VIG_g_stActualVignette.ulBarXStart + old_progress + 2; ulX <= VIG_g_stActualVignette.ulBarXStart + new_progress + 1; ulX++)
            {
                ulXLeft  = ulX - VIG_g_stActualVignette.ulBarXStart;
                ulXRight = VIG_g_stActualVignette.ulBarXEnd - ulX;
                a_xColor[0] = (VIG_g_stActualVignette.a_xCornerBlend[0][0] * (double)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][0] * (double)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][0] * (double)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][0] * (double)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (double)(ulWidth * ulHeight));
                a_xColor[1] = (VIG_g_stActualVignette.a_xCornerBlend[0][1] * (double)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][1] * (double)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][1] * (double)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][1] * (double)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (double)(ulWidth * ulHeight));
                a_xColor[2] = VIG_g_stActualVignette.a_xCornerBlend[0][2] * (double)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (double)(ulWidth * ulHeight) + (VIG_g_stActualVignette.a_xCornerBlend[1][2] * (double)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][2] * (double)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][2] * (double)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (double)(ulWidth * ulHeight));
                a_xColor[3] = (VIG_g_stActualVignette.a_xCornerBlend[0][3] * (double)((ulWidth - ulXLeft) * (ulHeight - ulYUp)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[1][3] * (double)((ulWidth - ulXRight) * (ulHeight - ulYUp)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[2][3] * (double)((ulWidth - ulXLeft) * (ulHeight - ulYDown)) / (double)(ulWidth * ulHeight) + VIG_g_stActualVignette.a_xCornerBlend[3][3] * (double)((ulWidth - ulXRight) * (ulHeight - ulYDown)) / (double)(ulWidth * ulHeight));
                if (ulX <= VIG_g_stActualVignette.ulBarXEnd - 2U)
                    VIG_fn_vSetPointToMemoryBuffer(ulX, ulY, a_xColor);
            }
        }
        GLI_fn_vUnlockSurfaceForBlit(VIG_g_stActualVignette.p_stSurface, &VIG_g_stActualVignette.p_ucBuffer);
    }
}

/* 0x0040C1A0 */
void VIG_fn_vRefreshActualVignette(void)
{
    if (VIG_g_stActualVignette.p_stSurface != NULL)
        VIG_fn_vDisplayVignette(0);
}

/* 0x0040C1C0 */
void VIG_fn_vDisplayVignette(unsigned char bFade)
{
    GLD_tdstViewportAttributes stViewAttrib;

    GLD_bGetViewportAttributes(VIG_g_hGLDDevice, VIG_g_hGLDViewport, &stViewAttrib);
    GLI_fn_vBlitSurfaceForBlitInBackBuffer(VIG_g_stActualVignette.p_stSurface, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8, stViewAttrib.dwClipLeftInPix, stViewAttrib.dwClipTopInPix, stViewAttrib.dwClipRightInPix, stViewAttrib.dwClipBottomInPix, 0);
    if (bFade)
        GLI_fn_vDoCompleteFadeIn(4);
    else
        GLD_bFlipDeviceWithSynchro(VIG_g_hGLDDevice, C_NoSynchro);
}

/* 0x0040C270 */
void VIG_fn_vDisplayBarToVignette(void)
{
    if (VIG_g_stActualVignette.ucProgressBarEnabled && VIG_g_stActualVignette.ulProgressBarCurPos > VIG_g_stActualVignette.ulProgressBarLastPos)
        VIG_fn_vDisplayVignette(0);
}

/* 0x0040C2A0 */
void GLI_RefreshUiSurfaceUnsynchronized(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    GLD_bGetViewportAttributes(VIG_g_hGLDDevice, VIG_g_hGLDViewport, &stViewAttrib);
    GLI_fn_vBlitSurfaceForBlitInBackBuffer(VIG_g_stActualVignette.p_stSurface, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8, stViewAttrib.dwClipLeftInPix, stViewAttrib.dwClipTopInPix, stViewAttrib.dwClipRightInPix, stViewAttrib.dwClipBottomInPix, 0);
}

/* 0x0040C300 */
void VIG_fn_vSetPointToMemoryBuffer(                                         int x,
                                         int y,
                                         float *p_xBlendDesc)
{
    if (x >= 0 && x < VIG_g_stActualVignette.lBufferDimC && y >= 0 && y < VIG_g_stActualVignette.lBufferDim8)
    {
        if (VIG_g_stActualVignette.ucBitsPerPixel == 32)
        {
            GEO_tdstColor  stColor;
            double         xRed;     /* retail never rounds it */

            xRed = (double)((VIG_g_stActualVignette.p_ucBuffer[(VIG_g_stActualVignette.lBufferDimC * y + x) * 4] * (1.0 / 255.0)) * p_xBlendDesc[3] + p_xBlendDesc[0] * (1.0 - p_xBlendDesc[3]));
            stColor.xG = (double)((VIG_g_stActualVignette.p_ucBuffer[(VIG_g_stActualVignette.lBufferDimC * y + x) * 4 + 1] * (1.0 / 255.0)) * p_xBlendDesc[3] + p_xBlendDesc[1] * (1.0 - p_xBlendDesc[3]));
            stColor.xB = (double)((VIG_g_stActualVignette.p_ucBuffer[(VIG_g_stActualVignette.lBufferDimC * y + x) * 4 + 2] * (1.0 / 255.0)) * p_xBlendDesc[3] + p_xBlendDesc[2] * (1.0 - p_xBlendDesc[3]));
            VIG_g_stActualVignette.p_ucBuffer[(VIG_g_stActualVignette.lBufferDimC * y + x) * 4]     = (unsigned char)(xRed * 255.0f);
            VIG_g_stActualVignette.p_ucBuffer[(VIG_g_stActualVignette.lBufferDimC * y + x) * 4 + 1] = (unsigned char)((double)stColor.xG * 255.0f);
            VIG_g_stActualVignette.p_ucBuffer[(VIG_g_stActualVignette.lBufferDimC * y + x) * 4 + 2] = (unsigned char)((double)stColor.xB * 255.0f);
        }
        else if (VIG_g_stActualVignette.ucBitsPerPixel == 16)
        {
            GEO_tdstColor  stColor;
            double         xRed;     /* retail never rounds it */
            unsigned short *p_usPixel;
            unsigned short usPixel;
            GLD_tdstPixelFormat stPixelFormat;
            long           lRedLoss, lGreenLoss, lBlueLoss;
            unsigned char uc;
            GLI_fn_vGetPixelFormatOfSurface(VIG_g_stActualVignette.p_stSurface, &stPixelFormat);
            lRedLoss = 8 - stPixelFormat.lRedNbBits;
            lGreenLoss = 8 - stPixelFormat.lGreenNbBits;
            lBlueLoss = 8 - stPixelFormat.lBlueNbBits;
            p_usPixel = &((unsigned short *)VIG_g_stActualVignette.p_ucBuffer)[VIG_g_stActualVignette.lBufferDimC * y + x];
            usPixel = *p_usPixel;
            xRed = (double)((double)(unsigned short)(((usPixel & (unsigned short)stPixelFormat.ulRedMask) >> stPixelFormat.lRedShift) << lRedLoss) * p_xBlendDesc[3] + p_xBlendDesc[0] * (1.0 - p_xBlendDesc[3]) * 255.0);
            stColor.xG = (double)((double)(unsigned short)(((usPixel & (unsigned short)stPixelFormat.ulGreenMask) >> stPixelFormat.lGreenShift) << lGreenLoss) * p_xBlendDesc[3] + p_xBlendDesc[1] * (1.0 - p_xBlendDesc[3]) * 255.0);
            stColor.xB = (double)((double)(unsigned short)(((usPixel & (unsigned short)stPixelFormat.ulBlueMask) >> stPixelFormat.lBlueShift) << lBlueLoss) * p_xBlendDesc[3] + p_xBlendDesc[2] * (1.0 - p_xBlendDesc[3]) * 255.0);
            uc = (unsigned char)xRed;
            uc >>= lRedLoss;
            usPixel = ((unsigned short)uc << stPixelFormat.lRedShift);
            uc = (unsigned char)stColor.xG;
            uc >>= lGreenLoss;
            usPixel |= ((unsigned short)uc << stPixelFormat.lGreenShift);
            uc = (unsigned char)stColor.xB;
            uc >>= lBlueLoss;
            usPixel |= ((unsigned short)uc << stPixelFormat.lBlueShift);
            *p_usPixel = usPixel;
        }
    }
}

/* 0x0040C5B0 */
void VIG_fn_vAddBarToVignette(void)
{
    unsigned long ulX, ulY;

    if (VIG_g_stActualVignette.ulProgressBarDivisor == 0)
        VIG_g_stActualVignette.ulProgressBarDivisor = 100;
    VIG_g_stActualVignette.p_ucBuffer = GLI_fn_p_ucLockSurfaceForBlit(VIG_g_stActualVignette.p_stSurface);
    for (ulY = VIG_g_stActualVignette.ulBarYStart; ulY <= VIG_g_stActualVignette.ulBarYEnd; ulY++)
        for (ulX = VIG_g_stActualVignette.ulBarXStart; ulX <= VIG_g_stActualVignette.ulBarXEnd; ulX++)
            VIG_fn_vSetPointToMemoryBuffer(ulX, ulY, VIG_g_stActualVignette.a_xBackgroundBlend);
    for (ulX = VIG_g_stActualVignette.ulBarXStart + 1; ulX <= VIG_g_stActualVignette.ulBarXEnd - 1; ulX++)
    {
        VIG_fn_vSetPointToMemoryBuffer(ulX, VIG_g_stActualVignette.ulBarYStart, VIG_g_stActualVignette.a_xBorderBlend);
        VIG_fn_vSetPointToMemoryBuffer(ulX, VIG_g_stActualVignette.ulBarYEnd, VIG_g_stActualVignette.a_xBorderBlend);
    }
    for (ulY = VIG_g_stActualVignette.ulBarYStart; ulY <= VIG_g_stActualVignette.ulBarYEnd; ulY++)
    {
        VIG_fn_vSetPointToMemoryBuffer(VIG_g_stActualVignette.ulBarXStart, ulY, VIG_g_stActualVignette.a_xBorderBlend);
        VIG_fn_vSetPointToMemoryBuffer(VIG_g_stActualVignette.ulBarXEnd, ulY, VIG_g_stActualVignette.a_xBorderBlend);
    }
    GLI_fn_vUnlockSurfaceForBlit(VIG_g_stActualVignette.p_stSurface, &VIG_g_stActualVignette.p_ucBuffer);
    VIG_fn_vRefreshBarToVignette(0, VIG_g_stActualVignette.ulProgressBarCurPos);
}

/* 0x0040C930 */
void VIG_fn_vAddToProgressBar(long lIncrement)
{
    unsigned long ulSpan;

    ulSpan = VIG_g_stActualVignette.ulBarXEnd - VIG_g_stActualVignette.ulBarXStart - 3;
    NET_fn_vUpdate();
    if (VIG_g_stActualVignette.ucProgressBarEnabled)
    {
        VIG_g_stActualVignette.ulProgressBarAccum += lIncrement;
        VIG_g_stActualVignette.ulProgressBarCurPos = ulSpan * VIG_g_stActualVignette.ulProgressBarAccum / VIG_g_stActualVignette.ulProgressBarDivisor;
        if (VIG_g_stActualVignette.ulProgressBarCurPos > VIG_g_stActualVignette.ulProgressBarLastPos && VIG_g_stActualVignette.ulProgressBarCurPos - VIG_g_stActualVignette.ulProgressBarLastPos > ulSpan / 10 / 5)
        {
            VIG_fn_vRefreshBarToVignette(VIG_g_stActualVignette.ulProgressBarLastPos, VIG_g_stActualVignette.ulProgressBarCurPos);
            VIG_fn_vDisplayBarToVignette();
            VIG_g_stActualVignette.ulProgressBarLastPos = VIG_g_stActualVignette.ulProgressBarCurPos;
        }
    }
}

/* 0x0040CD40 */
void VIG_fn_vLoadVignetteInStructure(char *p_szName)
{
    VIG_fn_vFreeVignette();
    VIG_fn_vLoadBMPVignette(p_szName);
}

/* 0x0040CD50 */
void VIG_fn_vFreeVignette(void)
{
    VIG_g_stActualVignette.ucProgressBarEnabled = 0;
    VIG_g_stActualVignette.szName[0] = 0;
    if (VIG_g_stActualVignette.p_stSurface != NULL)
        GLI_fn_vFreeSurfaceForBlit(&VIG_g_stActualVignette.p_stSurface);
}

/* 0x0040C9E0 */
void VIG_fn_vLoadBMPVignette(char *p_szName)
{
    char                szFile[260];
    GLD_tdstPixelFormat stSrcFormat;
    GLD_tdstPixelFormat stDstFormat;
    FIL_tdstGF          stGF;
    unsigned char       ucBitsPerPixel;

    strcpy(szFile, p_szName);
    strcpy(VIG_g_szVignettesPath, fn_szGetVignettesDataPath());
    strcpy(strrchr(szFile, '.'), ".gf");
    FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(VIG_g_hConcatVignetteFile, VIG_g_szVignettesPath, szFile, &stGF);
    if (stGF.p_ucBitMap == NULL)
    {
        strcpy(strrchr(szFile, '.'), ".tga");
        FIL_fn_vLoadTGAWithoutInvertPicture(VIG_g_szVignettesPath, szFile, &stGF);
        if (stGF.p_ucBitMap == NULL)
        {
            strcpy(strrchr(szFile, '.'), ".jpg");
            FIL_fn_vLoadJPG(VIG_g_szVignettesPath, szFile, &stGF);
            if (stGF.p_ucBitMap == NULL)
            {
                strcpy(strrchr(szFile, '.'), ".png");
                FIL_fn_vLoadPNG(VIG_g_szVignettesPath, szFile, &stGF);
                if (stGF.p_ucBitMap == NULL)
                {
                    strcpy(strrchr(szFile, '.'), ".bmp");
                    FIL_fn_vLoadBMPWithoutInvertPicture(VIG_g_szVignettesPath, szFile, &stGF);
                    if (stGF.p_ucBitMap == NULL)
                    {
                        Erm_fn_ClearLastError(0);
                        Erm_fn_v_UpdateLastError(10, g_ucVIGModuleId, 0, 4, -1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
                        return;
                    }
                }
            }
        }
    }
    VIG_g_stActualVignette.lBufferDimC = stGF.lWidth;
    VIG_g_stActualVignette.lBufferDim8 = stGF.lHeight;
    ucBitsPerPixel = (unsigned char)(stGF.ucBytesPerPixel << 3);
    strcpy(VIG_g_stActualVignette.szName, szFile);
    if (VIG_g_stActualVignette.p_stSurface != NULL)
        GLI_fn_vFreeSurfaceForBlit(&VIG_g_stActualVignette.p_stSurface);
    VIG_g_stActualVignette.ucBitsPerPixel = GLI_fn_ucCreateSurfaceForBlit(&VIG_g_stActualVignette.p_stSurface, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8, ucBitsPerPixel);
    VIG_g_stActualVignette.p_ucBuffer = GLI_fn_p_ucLockSurfaceForBlit(VIG_g_stActualVignette.p_stSurface);
    if (VIG_g_stActualVignette.ucBitsPerPixel == ucBitsPerPixel)
        memcpy(VIG_g_stActualVignette.p_ucBuffer, stGF.p_ucBitMap, (unsigned long)(VIG_g_stActualVignette.ucBitsPerPixel * VIG_g_stActualVignette.lBufferDim8 * VIG_g_stActualVignette.lBufferDimC) >> 3);
    else if (VIG_g_stActualVignette.ucBitsPerPixel == 32 && ucBitsPerPixel == 24)
        GLI_fn_vConvert24bTo32b(VIG_g_stActualVignette.p_ucBuffer, stGF.p_ucBitMap, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8);
    else if (VIG_g_stActualVignette.ucBitsPerPixel == 16 && ucBitsPerPixel == 24)
    {
        GLD_vBitmapConvert24bTo16bPixelFormat((unsigned short *)VIG_g_stActualVignette.p_ucBuffer, stGF.p_ucBitMap, VIG_g_stActualVignette.lBufferDimC, VIG_g_stActualVignette.lBufferDim8);
        GLD_vSetDefinedPixelFormat(&stSrcFormat, 12);
        GLI_fn_vGetPixelFormatOfSurface(VIG_g_stActualVignette.p_stSurface, &stDstFormat);
        GLD_vBitmapConvert16bPixelFormat(&stDstFormat, &stSrcFormat, (unsigned short *)VIG_g_stActualVignette.p_ucBuffer, VIG_g_stActualVignette.lBufferDimC * VIG_g_stActualVignette.lBufferDim8 * 2);
    }
    else
    {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(10, g_ucVIGModuleId, 0, 5, -1, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
    }
    GLI_fn_vUnlockSurfaceForBlit(VIG_g_stActualVignette.p_stSurface, &VIG_g_stActualVignette.p_ucBuffer);
    FIL_fn_vFreePicture(&stGF);
}
