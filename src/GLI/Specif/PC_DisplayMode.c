#include <SDL3/SDL.h>
#include "GLI/Specif/SDL_Render.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "VIG/Specif/PC_Vignette.h"
#include "GAM/GameITF.h"
#include "GLI/Specif/PC_DrawObj.h"

unsigned long GLI_g_ulFadeCurrentFrameOut;           /* 0x0084B65C */
unsigned long GLI_g_ulFadeNumberOfFrameOut;          /* 0x0084B660 */
unsigned long GLI_g_ulFadeCurrentFrameIn;            /* 0x0084B664 */
unsigned long GLI_g_ulFadeNumberOfFrameIn;           /* 0x0084B668 */
extern struct GLI_tdstMaterial_ *GLI_g_hFadeMaterial;

/* 0x0040F620 */
long GLI_fn_lIsFullScreenMode(void)
{
    return GLI_g_stDisplayMode.bFullScreen;
}

/* 0x0040F630 */
long GLI_fn_lDisplayModeWidth(void)
{
    return GLI_g_stDisplayMode.lWidth;
}

/* 0x0040F640 */
long GLI_fn_lDisplayModeHeight(void)
{
    return GLI_g_stDisplayMode.lHeight;
}

/* 0x0040F650 */
long GLI_fn_lDisplayModeBPP(void)
{
    return GLI_g_stDisplayMode.lBitsPerPixel;
}

/* 0x0040F660 */
long GLI_fn_lGetBrightness(void)
{
    return 100;
}

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */
void GLI_fn_vInitInstantFadeOut(unsigned long ulNumberOfFrame);
void GLI_fn_vDoInstantFadeOut(void);

/* 0x0040F670 */
void GLI_fn_vDoCompleteFadeOut(unsigned long ulNumberOfFrame)
{
    GLD_tdstViewportAttributes stViewAttrib;
    SDL_Rect stDest = { 0 };
    SDL_Surface *p_stSurface;

    GLI_fn_vInitInstantFadeOut(ulNumberOfFrame);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    stDest.w = stViewAttrib.dwWidth;
    stDest.h = stViewAttrib.dwHeight;
    p_stSurface = GLI_fn_p_stGetPicture(1);
    while (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        GLI_fn_vBlitToTarget(p_stSurface, &stDest);
        GLI_fn_vDoInstantFadeOut();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
}

/* 0x0040F7E0 */
void GLI_fn_vInitInstantFadeOut(unsigned long ulNumberOfFrame)
{
    GLI_g_ulFadeNumberOfFrameOut = ulNumberOfFrame;
    GLI_g_ulFadeCurrentFrameOut = 0;
}

/* 0x0040F800 */
void GLI_fn_vDoInstantFadeOut(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    if (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        GLI_g_ulFadeCurrentFrameOut++;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        if (GLI_g_ulFadeCurrentFrameOut == GLI_g_ulFadeNumberOfFrameOut)
        {
            GLI_fn_vDrawColoredRectangle(0.0f, (double)stViewAttrib.dwWidth, 0.0f, (double)stViewAttrib.dwHeight, GLI_g_hFadeMaterial, 0xFF000000);
            GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
            GLI_fn_vDrawColoredRectangle(0.0f, (double)stViewAttrib.dwWidth, 0.0f, (double)stViewAttrib.dwHeight, GLI_g_hFadeMaterial, 0xFF000000);
        }
        else
            GLI_fn_vDrawColoredRectangle(0.0f, (double)stViewAttrib.dwWidth, 0.0f, (double)stViewAttrib.dwHeight, GLI_g_hFadeMaterial, ((GLI_g_ulFadeCurrentFrameOut * 255) / GLI_g_ulFadeNumberOfFrameOut) << 24);
    }
}

/* 0x0040F930 */
void GLI_fn_vDoCompleteFadeIn(unsigned long ulNumberOfFrame)
{
    GLD_tdstViewportAttributes stViewAttrib;
    SDL_Rect stDest = { 0 };
    SDL_Surface *p_stSurface;

    GLI_fn_vInitInstantFadeIn(ulNumberOfFrame);
    GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    stDest.w = stViewAttrib.dwWidth;
    stDest.h = stViewAttrib.dwHeight;
    p_stSurface = GLI_fn_p_stGetPicture(0);
    while (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        GLI_fn_vBlitToTarget(p_stSurface, &stDest);
        GLI_fn_vDoInstantFadeIn();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
}

/* 0x0040FA80 */
void GLI_fn_vInitInstantFadeIn(unsigned long ulNumberOfFrame)
{
    GLI_g_ulFadeNumberOfFrameIn = ulNumberOfFrame;
    GLI_g_ulFadeCurrentFrameIn = 0;
}

/* 0x0040FAA0 */
void GLI_fn_vDoInstantFadeIn(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    if (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        GLI_g_ulFadeCurrentFrameIn++;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        GLI_fn_vDrawColoredRectangle(0.0f, (double)stViewAttrib.dwWidth, 0.0f, (double)stViewAttrib.dwHeight, GLI_g_hFadeMaterial, ((GLI_g_ulFadeNumberOfFrameIn * 255 - GLI_g_ulFadeCurrentFrameIn * 255) / GLI_g_ulFadeNumberOfFrameIn) << 24);
    }
}

/* 0x0040FB40 */
long GLI_fn_lGetNumberOfDisplayModes(void)
{
    return 0;
}

long GLI_fn_lGetDisplayModeDescription(long lMode, char *szName)
{
    return 1;
}

long GLI_fn_lRequestNewDisplayMode(long lSlot)
{
    return 1;
}

long GLI_lIsDisplayModeAvailable(long lSlot)
{
    return 1;
}

void GLI_fn_vSetBrightness(long lValue)
{
}
