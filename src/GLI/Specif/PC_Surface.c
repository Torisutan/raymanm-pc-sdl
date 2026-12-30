#include <SDL3/SDL.h>
#include "GLI.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/SDL_Render.h"
#include "GLI/Material.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "GLI/Tex.h"
#include <string.h>

GLI_tdstTexture          *GLI_g_p_stBlitTexture = NULL;         /* 0x00611268 */
ACP_tdxHandleOfMaterial   GLI_g_hBlitMaterial = 0;           /* 0x0061126C */
GLI_tdstTexture          *GLI_g_p_stRenderingTexture = NULL;       /* 0x00611270 */

/* 0x00424080 */
unsigned char *GLI_fn_p_ucLockSurfaceForBlit(SDL_Surface *p_stSurface)
{
    return (unsigned char *)p_stSurface->pixels;
}

/* 0x004240B0 */
void GLI_fn_vUnlockSurfaceForBlit(SDL_Surface *p_stSurface, unsigned char **pp_ucBuffer)
{
    *pp_ucBuffer = NULL;
}

/* 0x004240D0 */
void GLI_fn_vGetPixelFormatOfSurface(SDL_Surface *p_stSurface, GLD_tdstPixelFormat *p_stPixelFormat)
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
void GLI_fn_vBlitSurfaceForBlitInBackBuffer(SDL_Surface *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam)
{
    SDL_Rect stDest = { lLeft, lTop, lRight - lLeft, lBottom - lTop };

    GLI_fn_vBlitToTarget(p_stSurface, &stDest);
}

/* 0x00424230 */
void GLI_fn_vCreateBlitTexture(void)
{
    GEO_tdstColor stColor = { 1.0f, 1.0f, 1.0f, 1.0f };

    if (GLI_g_p_stBlitTexture == NULL || GLI_g_p_stBlitTexture->p_stSpecParam == NULL)
    {
        if (GLI_g_p_stBlitTexture == NULL)
        {
            GLI_xCreateTexture(&GLI_g_p_stBlitTexture);
            TEX_vSetTextureCyclingMode(GLI_g_p_stBlitTexture, 0);
            TEX_vSetTextureLoadPriority(GLI_g_p_stBlitTexture, 30);
            TEX_vSetTextureTilingMode(GLI_g_p_stBlitTexture, FALSE, FALSE);
            strcpy(GLI_g_p_stBlitTexture->szFileName, "BlitTexture");
            GLI_g_p_stBlitTexture->lNumberOfLod = 1;
            GLI_g_p_stBlitTexture->uwWidth = 512;
            GLI_g_p_stBlitTexture->uwRealWidth = 512;
            GLI_g_p_stBlitTexture->uwHeight = 512;
            GLI_g_p_stBlitTexture->uwRealHeight = 512;
            GLI_xCreateMaterial(&GLI_g_hBlitMaterial);
            GLI_xSetMaterialType(GLI_g_hBlitMaterial, 0xFFFFFFF7);
            GLI_xSetMaterialTexture(GLI_g_hBlitMaterial, GLI_g_p_stBlitTexture);
            GLI_Material_fn_lSetTextureOp(GLI_g_hBlitMaterial, 0, 2);
            GLI_xSetMaterialAmbientCoef(GLI_g_hBlitMaterial, &stColor);
        }
        GLI_g_p_stBlitTexture->p_stSpecParam = GLI_fn_p_stCreateTexture(512, 512, 0);
        GLI_g_p_stBlitTexture->ucIsLoaded = 1;
    }
}

/* the texture for a video; NULL when it is too large */
/* 0x004243D0 */
void GLI_fn_vGetBlitTexture(SDL_GPUTexture **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight)
{
    if (ulWidth <= 512 && ulHeight <= 512)
        *pp_stTexture = (SDL_GPUTexture *)GLI_g_p_stBlitTexture->p_stSpecParam;
}

/* 0x004245A0 */
void GLI_fn_vDrawBlitTexture(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom)
{
    GLD_tdstViewportAttributes stViewAttrib;

    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    GLI_vDraw2DSpriteWithUVWithOptimization(&stViewAttrib, (double)ulLeft, (double)ulRight, (double)ulTop, (double)ulBottom, ulWidth * (1.0 / 512.0f), 0.0f, ulHeight * (1.0 / 512.0f), 0.0f, GLI_g_hBlitMaterial);
}

/* 0x00424670 */
void GLI_fn_vBeginRenderingToTexture(void)
{
    if (GLI_g_p_stRenderingTexture == NULL)
    {
        GLI_g_p_stRenderingTexture = GLI_fn_p_stCreateRenderingTexture(512, 512);
        TEX_vSetTextureCyclingMode(GLI_g_p_stRenderingTexture, 0);
        TEX_vSetTextureLoadPriority(GLI_g_p_stRenderingTexture, 30);
        TEX_vSetTextureTilingMode(GLI_g_p_stRenderingTexture, FALSE, FALSE);
        strcpy(GLI_g_p_stRenderingTexture->szFileName, "RenderingTexture");
        GLI_g_p_stRenderingTexture->lNumberOfLod = 1;
        GLI_g_p_stRenderingTexture->p_stSpecParam = GLI_fn_p_stCreateTexture(512, 512, 0);
        GLI_g_p_stRenderingTexture->ucIsLoaded = 1;
    }
    GLI_fn_vSetTarget((SDL_GPUTexture *)GLI_g_p_stRenderingTexture->p_stSpecParam, 512, 512);
    GLI_DRV_vClearZBufferRegion(0, 0, 0, 0);
}

/* 0x00424860 */
void GLI_fn_vEndRenderingToTexture(void)
{
    GLI_fn_vSetTarget(NULL, 0, 0);
}

/* 0x004248A0 */
GLI_tdstTexture *GLI_fn_p_stGetRenderingTexture(void)
{
    return GLI_g_p_stRenderingTexture;
}

/* 0x00424AA0 */
void GLI_fn_vConvert24bTo32b(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight)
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
int GLI_fn_bSnapShotOfViewport(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    return GLI_fn_bGetPictureOfScreen(ulWidth, ulHeight, p_ucBuffer);
}

/* 0x00424050 */
void GLI_fn_vFreeSurfaceForBlit(SDL_Surface **pp_stSurface)
{
    SDL_DestroySurface(*pp_stSurface);
    *pp_stSurface = NULL;
}

/* 0x004243A0 */
void GLI_fn_vReleaseBlitTexture(void)
{
    GLI_fn_vReleaseTexture((SDL_GPUTexture *)GLI_g_p_stBlitTexture->p_stSpecParam);
    GLI_g_p_stBlitTexture->p_stSpecParam = NULL;
    GLI_g_p_stBlitTexture->ucIsLoaded = 0;
}

/* 0x004248B0 */
void GLI_fn_vReleaseRenderingTexture(void)
{
    if (GLI_g_p_stRenderingTexture != NULL)
    {
        GLI_fn_vReleaseTexture((SDL_GPUTexture *)GLI_g_p_stRenderingTexture->p_stSpecParam);
        GLI_fn_vFreeRenderingTexture(GLI_g_p_stRenderingTexture);
        GLI_g_p_stRenderingTexture = NULL;
    }
}

/* 0x00423F90 */
unsigned char GLI_fn_ucCreateSurfaceForBlit(SDL_Surface **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted)
{
    *pp_stSurface = SDL_CreateSurface(lWidth, lHeight, ucBitsPerPixelWanted == 16 ? SDL_PIXELFORMAT_RGB565 : SDL_PIXELFORMAT_XRGB8888);
    return ucBitsPerPixelWanted == 16 ? 16 : 32;
}
