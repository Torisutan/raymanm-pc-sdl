/* GLI/Specif/WII_Render.c -- the renderer of the Wii (GLI/Specif/Render.h). Nothing is drawn yet: a texture is only a name */
#ifdef GEKKO

#include <SDL3/SDL_stdinc.h>
#include "GLI/Specif/Render.h"
#include "VIG/Specif/PC_Vignette.h"

static int gs_lScreenWidth, gs_lScreenHeight;

void GLI_fn_vStartRender(void *_p_vWindow, int lWidth, int lHeight)
{
    gs_lScreenWidth = lWidth;
    gs_lScreenHeight = lHeight;
}

void GLI_fn_vStopRender(void)
{
}

double GLI_fn_xGetRefreshRate(void)
{
    return 60.0;
}

/* the picture is the whole screen */
void GLI_fn_vGetPictureInWindow(int lWindowWidth, int lWindowHeight, int *p_lLeft, int *p_lTop, int *p_lWidth, int *p_lHeight)
{
    *p_lLeft = *p_lTop = 0;
    *p_lWidth = lWindowWidth;
    *p_lHeight = lWindowHeight;
}

void GLI_fn_vClearTarget(unsigned char bDepth, unsigned char bColor, unsigned int ulColor)
{
}

void GLI_fn_vSetViewport(int lLeft, int lTop, int lWidth, int lHeight)
{
}

void GLI_fn_vInitKeptVertices(GLI_tdstElementBuffers *p_stBuffers)
{
}

void GLI_fn_vReleaseKeptVertices(GLI_tdstElementBuffers *p_stBuffers)
{
}

int GLI_fn_lAddElement(GLI_tdstElementBuffers *p_stBuffers, int lPass)
{
    return 0;
}

void GLI_fn_vDrawElement(int lFirstVertex, const short *d_xIndex, int lNbIndices, unsigned char bStrip)
{
}

void GLI_fn_vDrawSprites(const GLI_tdstSpriteVertex *d_stVertex, int lNbVertices, unsigned char bQuads)
{
}

void GLI_fn_vDrawScreen(const GLI_tdstScreenVertex *d_stVertex, int lNbVertices, unsigned char bQuads)
{
}

void GLI_fn_vPresent(void)
{
}

unsigned char GLI_fn_bCanPresentBetween(void)
{
    return 0;
}

unsigned char GLI_fn_bPresentBetween(float (*p_fn_xPart)(void), unsigned long long ulEnd)
{
    return 0;
}

void GLI_fn_vEndPresentBetween(void)
{
}

void *GLI_fn_p_vCreateTexture(int lWidth, int lHeight, int lNbLevels)
{
    return SDL_malloc(1);
}

void GLI_fn_vLoadTexture(void *_p_vTexture, int lWidth, int lHeight, int lNbLevels, GLI_tdePixel ePixel, const void *p_vPixels)
{
}

void GLI_fn_vReleaseTexture(void *_p_vTexture)
{
    SDL_free(_p_vTexture);
}

void GLI_fn_vSetTarget(void *_p_vTexture, int lWidth, int lHeight)
{
}

void GLI_fn_vBlitToTarget(const GLI_tdstSurface *p_stSurface, int lLeft, int lTop, int lWidth, int lHeight)
{
}

/* black */
GLI_tdstSurface *GLI_fn_p_stGetPicture(unsigned char bPresented)
{
    GLI_tdstSurface *p_stSurface;

    GLI_fn_ucCreateSurfaceForBlit(&p_stSurface, gs_lScreenWidth, gs_lScreenHeight, 32);
    return p_stSurface;
}

#endif
