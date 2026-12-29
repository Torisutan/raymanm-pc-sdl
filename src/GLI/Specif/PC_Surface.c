#include "GLI.h"
#include "GLD/GLD_Pub.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/SDL_Render.h"
#include "GLI/Material.h"
#include "GEO/color.h"
#include "TEX.H"
#include <stdio.h>
#include <string.h>
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "GLI/Tex.h"
#include "VIG/Specif/PC_Vignette.h"

GLI_tdstTexture          *DAT_00611268 = NULL;         /* 0x00611268 */
ACP_tdxHandleOfMaterial   DAT_0061126C = 0;           /* 0x0061126C */
GLI_tdstTexture          *DAT_00611270 = NULL;       /* 0x00611270 */

/* 0x00424080 */
unsigned char *__cdecl FUN_00424080(SDL_Surface *p_stSurface)
{
    return (unsigned char *)p_stSurface->pixels;
}

/* 0x004240B0 */
void __cdecl FUN_004240B0(SDL_Surface *p_stSurface, unsigned char **pp_ucBuffer)
{
    *pp_ucBuffer = NULL;
}

/* 0x004240D0 */
void __cdecl FUN_004240D0(SDL_Surface *p_stSurface, GLD_tdstPixelFormat *p_stPixelFormat)
{
    const SDL_PixelFormatDetails *p_stDetails = SDL_GetPixelFormatDetails(p_stSurface->format);

    p_stPixelFormat->bAlpha = p_stDetails->Abits != 0;
    p_stPixelFormat->lPixelNbBits = p_stDetails->bits_per_pixel;
    p_stPixelFormat->ulPixelMask = p_stDetails->Rmask | p_stDetails->Gmask | p_stDetails->Bmask | p_stDetails->Amask;
    p_stPixelFormat->lPixelNbBytes = p_stDetails->bytes_per_pixel;
    p_stPixelFormat->lRedNbBits = p_stDetails->Rbits;
    p_stPixelFormat->lRedShift = p_stDetails->Rshift;
    p_stPixelFormat->ulRedMask = p_stDetails->Rmask;
    p_stPixelFormat->lGreenNbBits = p_stDetails->Gbits;
    p_stPixelFormat->lGreenShift = p_stDetails->Gshift;
    p_stPixelFormat->ulGreenMask = p_stDetails->Gmask;
    p_stPixelFormat->lBlueNbBits = p_stDetails->Bbits;
    p_stPixelFormat->lBlueShift = p_stDetails->Bshift;
    p_stPixelFormat->ulBlueMask = p_stDetails->Bmask;
    p_stPixelFormat->lAlphaNbBits = p_stDetails->Abits;
    p_stPixelFormat->lAlphaShift = p_stDetails->Ashift;
    p_stPixelFormat->ulAlphaMask = p_stDetails->Amask;
}

/* 0x004241C0 */
void __cdecl GLI_fn_vBlitSurfaceForBlitInBackBuffer(SDL_Surface *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam)
{
    SDL_Rect stDest = { lLeft, lTop, lRight - lLeft, lBottom - lTop };

    GLI_fn_vBlitToTarget(p_stSurface, &stDest);
}

/* 0x00424230 */
void __cdecl FUN_00424230(void)
{
    GEO_tdstColor stColor = { 1.0f, 1.0f, 1.0f, 1.0f };

    if (DAT_00611268 == NULL || DAT_00611268->p_stSpecParam == NULL)
    {
        if (DAT_00611268 == NULL)
        {
            GLI_xCreateTexture(&DAT_00611268);
            TEX_vSetTextureCyclingMode(DAT_00611268, 0);
            FUN_00424CC0(DAT_00611268, 30);
            TEX_vSetTextureTilingMode(DAT_00611268, FALSE, FALSE);
            strcpy(DAT_00611268->szFileName, "BlitTexture");
            DAT_00611268->lNumberOfLod = 1;
            DAT_00611268->uwWidth = 512;
            DAT_00611268->uwRealWidth = 512;
            DAT_00611268->uwHeight = 512;
            DAT_00611268->uwRealHeight = 512;
            GLI_xCreateMaterial(&DAT_0061126C);
            GLI_xSetMaterialType(DAT_0061126C, 0xFFFFFFF7);
            GLI_xSetMaterialTexture(DAT_0061126C, DAT_00611268);
            GLI_Material_fn_lSetTextureOp(DAT_0061126C, 0, 2);
            GLI_xSetMaterialAmbientCoef(DAT_0061126C, &stColor);
        }
        DAT_00611268->p_stSpecParam = GLI_fn_p_stCreateTexture(512, 512, 0);
        DAT_00611268->ucIsLoaded = 1;
    }
}

/* the texture for a video; NULL when it is too large */
/* 0x004243D0 */
void __cdecl FUN_004243D0(SDL_GPUTexture **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight)
{
    if (ulWidth <= 512 && ulHeight <= 512)
        *pp_stTexture = (SDL_GPUTexture *)DAT_00611268->p_stSpecParam;
}

/* 0x004245A0 */
void __cdecl FUN_004245A0(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom)
{
    GLD_tdstViewportAttributes stViewAttrib;

    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    GLI_vDraw2DSpriteWithUVWithOptimization(&stViewAttrib, (double)ulLeft, (double)ulRight, (double)ulTop, (double)ulBottom, ulWidth * (1.0 / 512.0f), 0.0f, ulHeight * (1.0 / 512.0f), 0.0f, DAT_0061126C);
}

/* 0x00424670 */
void __cdecl FUN_00424670(void)
{
    if (DAT_00611270 == NULL)
    {
        DAT_00611270 = FUN_0040EBE0(512, 512);
        TEX_vSetTextureCyclingMode(DAT_00611270, 0);
        FUN_00424CC0(DAT_00611270, 30);
        TEX_vSetTextureTilingMode(DAT_00611270, FALSE, FALSE);
        strcpy(DAT_00611270->szFileName, "RenderingTexture");
        DAT_00611270->lNumberOfLod = 1;
        DAT_00611270->p_stSpecParam = GLI_fn_p_stCreateTexture(512, 512, 0);
        DAT_00611270->ucIsLoaded = 1;
    }
    GLI_fn_vSetTarget((SDL_GPUTexture *)DAT_00611270->p_stSpecParam, 512, 512);
    FUN_0040E390(0, 0, 0, 0);
}

/* 0x00424860 */
void __cdecl FUN_00424860(void)
{
    GLI_fn_vSetTarget(NULL, 0, 0);
}

/* 0x004248A0 */
GLI_tdstTexture *__cdecl FUN_004248A0(void)
{
    return DAT_00611270;
}

/* 0x00424AA0 */
void __cdecl FUN_00424AA0(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight)
{
    long lNbPixels;

    for (lNbPixels = lWidth * lHeight; lNbPixels > 0; lNbPixels--)
    {
        *p_ucDst++ = *p_ucSrc++;
        *p_ucDst++ = *p_ucSrc++;
        *p_ucDst = *p_ucSrc++;
        p_ucDst += 2;
    }
}


/* 0x00424B50 */
BOOL FUN_00424B50(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    return FUN_0040E6F0(ulWidth, ulHeight, p_ucBuffer);
}

/* 0x00424050 */
void __cdecl GLI_fn_vFreeSurfaceForBlit(SDL_Surface **pp_stSurface)
{
    SDL_DestroySurface(*pp_stSurface);
    *pp_stSurface = NULL;
}

/* 0x004243A0 */
void __cdecl FUN_004243A0(void)
{
    GLI_fn_vReleaseTexture((SDL_GPUTexture *)DAT_00611268->p_stSpecParam);
    DAT_00611268->p_stSpecParam = NULL;
    DAT_00611268->ucIsLoaded = 0;
}

/* 0x004248B0 */
void __cdecl FUN_004248B0(void)
{
    if (DAT_00611270 != NULL)
    {
        GLI_fn_vReleaseTexture((SDL_GPUTexture *)DAT_00611270->p_stSpecParam);
        FUN_0040EC30(DAT_00611270);
        DAT_00611270 = NULL;
    }
}

/* 0x00423F90 */
unsigned char __cdecl FUN_00423F90(SDL_Surface **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted)
{
    *pp_stSurface = SDL_CreateSurface(lWidth, lHeight, ucBitsPerPixelWanted == 16 ? SDL_PIXELFORMAT_RGB565 : SDL_PIXELFORMAT_XRGB8888);
    return ucBitsPerPixelWanted == 16 ? 16 : 32;
}
