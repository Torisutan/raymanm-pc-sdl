#include "GLI.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/Render.h"
#include "GLI/Material.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "GLI/Tex.h"
#include "VIG/Specif/PC_Vignette.h"
#include <stdlib.h>
#include <string.h>

GLI_tdstTexture          *GLI_g_p_stBlitTexture = NULL;         /* 0x00611268 */
ACP_tdxHandleOfMaterial   GLI_g_hBlitMaterial = 0;           /* 0x0061126C */
GLI_tdstTexture          *GLI_g_p_stRenderingTexture = NULL;       /* 0x00611270 */

/* 0x00424080 */
unsigned char *GLI_fn_p_ucLockSurfaceForBlit(GLI_tdstSurface *p_stSurface)
{
    return p_stSurface->p_ucPixels;
}

/* 0x004240B0 */
void GLI_fn_vUnlockSurfaceForBlit(GLI_tdstSurface *p_stSurface, unsigned char **pp_ucBuffer)
{
    *pp_ucBuffer = NULL;
}

/* 0x004240D0 */
void GLI_fn_vGetPixelFormatOfSurface(GLI_tdstSurface *p_stSurface, GLD_tdstPixelFormat *p_stPixelFormat)
{
    unsigned char b16Bits = p_stSurface->ePixel == GLI_ePixelR5G6B5;

    p_stPixelFormat->bAlpha = FALSE;
    p_stPixelFormat->lPixelNbBits = b16Bits ? 16 : 32;
    p_stPixelFormat->ulPixelMask = b16Bits ? 0xFFFF : 0xFFFFFF;
    p_stPixelFormat->lPixelNbBytes = b16Bits ? 2 : 4;
    p_stPixelFormat->lRedNbBits = b16Bits ? 5 : 8;
    p_stPixelFormat->lRedShift = b16Bits ? 11 : 16;
    p_stPixelFormat->ulRedMask = b16Bits ? 0xF800 : 0xFF0000;
    p_stPixelFormat->lGreenNbBits = b16Bits ? 6 : 8;
    p_stPixelFormat->lGreenShift = b16Bits ? 5 : 8;
    p_stPixelFormat->ulGreenMask = b16Bits ? 0x7E0 : 0xFF00;
    p_stPixelFormat->lBlueNbBits = b16Bits ? 5 : 8;
    p_stPixelFormat->lBlueShift = 0;
    p_stPixelFormat->ulBlueMask = b16Bits ? 0x1F : 0xFF;
    p_stPixelFormat->lAlphaNbBits = 0;
    p_stPixelFormat->lAlphaShift = 0;
    p_stPixelFormat->ulAlphaMask = 0;
}

/* 0x004241C0 */
void GLI_fn_vBlitSurfaceForBlitInBackBuffer(GLI_tdstSurface *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam)
{
    GLI_fn_vBlitToTarget(p_stSurface, lLeft, lTop, lRight - lLeft, lBottom - lTop);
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
        GLI_g_p_stBlitTexture->p_stSpecParam = GLI_fn_p_vCreateTexture(512, 512, 0);
        GLI_g_p_stBlitTexture->ucIsLoaded = 1;
    }
}

/* the texture for a video; NULL when it is too large */
/* 0x004243D0 */
void GLI_fn_vGetBlitTexture(void **_pp_vTexture, unsigned long ulWidth, unsigned long ulHeight)
{
    if (ulWidth <= 512 && ulHeight <= 512)
        *_pp_vTexture = GLI_g_p_stBlitTexture->p_stSpecParam;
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
        GLI_g_p_stRenderingTexture->p_stSpecParam = GLI_fn_p_vCreateTexture(512, 512, 0);
        GLI_g_p_stRenderingTexture->ucIsLoaded = 1;
    }
    GLI_fn_vSetTarget(GLI_g_p_stRenderingTexture->p_stSpecParam, 512, 512);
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
void GLI_fn_vFreeSurfaceForBlit(GLI_tdstSurface **pp_stSurface)
{
    free(*pp_stSurface);
    *pp_stSurface = NULL;
}

/* 0x004243A0 */
void GLI_fn_vReleaseBlitTexture(void)
{
    GLI_fn_vReleaseTexture(GLI_g_p_stBlitTexture->p_stSpecParam);
    GLI_g_p_stBlitTexture->p_stSpecParam = NULL;
    GLI_g_p_stBlitTexture->ucIsLoaded = 0;
}

/* 0x004248B0 */
void GLI_fn_vReleaseRenderingTexture(void)
{
    if (GLI_g_p_stRenderingTexture != NULL)
    {
        GLI_fn_vReleaseTexture(GLI_g_p_stRenderingTexture->p_stSpecParam);
        GLI_fn_vFreeRenderingTexture(GLI_g_p_stRenderingTexture);
        GLI_g_p_stRenderingTexture = NULL;
    }
}

/* 0x00423F90 */
unsigned char GLI_fn_ucCreateSurfaceForBlit(GLI_tdstSurface **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixelWanted)
{
    unsigned char ucBitsPerPixel = ucBitsPerPixelWanted == 16 ? 16 : 32;

    *pp_stSurface = calloc(1, sizeof(GLI_tdstSurface) + lWidth * lHeight * (ucBitsPerPixel >> 3));
    (*pp_stSurface)->lWidth = lWidth;
    (*pp_stSurface)->lHeight = lHeight;
    (*pp_stSurface)->ePixel = ucBitsPerPixel == 16 ? GLI_ePixelR5G6B5 : GLI_ePixelX8R8G8B8;
    (*pp_stSurface)->p_ucPixels = (unsigned char *)(*pp_stSurface + 1);
    return ucBitsPerPixel;
}
