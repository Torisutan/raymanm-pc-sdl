#include <windows.h>
#include "GLI/GLD.h"
#include "GLD/GLD_Pub.h"
#include "GLD/GLD_Pu1.h"
#include "GLI/Specif/SDL_Render.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/PixFmt.h"
#include "VIG/Specif/PC_Vignette.h"
#include "GAM/GameITF.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"

unsigned long GLI_g_ulFadeCurrentFrameOut;           /* 0x0084B65C */
unsigned long GLI_g_ulFadeNumberOfFrameOut;          /* 0x0084B660 */
unsigned long GLI_g_ulFadeCurrentFrameIn;            /* 0x0084B664 */
unsigned long GLI_g_ulFadeNumberOfFrameIn;           /* 0x0084B668 */
extern struct GLI_tdstMaterial_ *DAT_00847AB4;


/* 0x0040F620 */
long GLI_fn_lIsFullScreenMode(void)
{
    return DAT_0084B690.bFullScreen;
}

/* 0x0040F630 */
long GLI_fn_lDisplayModeWidth(void)
{
    return DAT_0084B690.lWidth;
}

/* 0x0040F640 */
long GLI_fn_lDisplayModeHeight(void)
{
    return DAT_0084B690.lHeight;
}

/* 0x0040F650 */
long GLI_fn_lDisplayModeBPP(void)
{
    return DAT_0084B690.lBitsPerPixel;
}

/* 0x0040F660 */
long GLI_fn_lGetBrightness(void)
{
    return 100;
}

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */
void FUN_0040F7E0(unsigned long ulNumberOfFrame);
void FUN_0040F800(void);
void GLI_fn_vInitInstantFadeIn(unsigned long ulNumberOfFrame);
void FUN_0040FAA0(void);

/* 0x0040F670 */
void GLI_fn_vDoCompleteFadeOut(unsigned long ulNumberOfFrame)
{
    GLD_tdstViewportAttributes stViewAttrib;
    SDL_Rect stDest = { 0 };
    SDL_Surface *p_stSurface;

    FUN_0040F7E0(ulNumberOfFrame);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    stDest.w = stViewAttrib.dwWidth;
    stDest.h = stViewAttrib.dwHeight;
    p_stSurface = GLI_fn_p_stGetPicture(1);
    while (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        GLI_fn_vBlitToTarget(p_stSurface, &stDest);
        FUN_0040F800();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
}

/* 0x0040F7E0 */
void FUN_0040F7E0(unsigned long ulNumberOfFrame)
{
    GLI_g_ulFadeNumberOfFrameOut = ulNumberOfFrame;
    GLI_g_ulFadeCurrentFrameOut = 0;
}

/* 0x0040F800 */
void FUN_0040F800(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    if (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        GLI_g_ulFadeCurrentFrameOut++;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        if (GLI_g_ulFadeCurrentFrameOut == GLI_g_ulFadeNumberOfFrameOut)
        {
            FUN_0041C280(0.0f, (double)stViewAttrib.dwWidth, 0.0f, (double)stViewAttrib.dwHeight, DAT_00847AB4, 0xFF000000);
            GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
            FUN_0041C280(0.0f, (double)stViewAttrib.dwWidth, 0.0f, (double)stViewAttrib.dwHeight, DAT_00847AB4, 0xFF000000);
        }
        else
            FUN_0041C280(0.0f, (double)stViewAttrib.dwWidth, 0.0f, (double)stViewAttrib.dwHeight, DAT_00847AB4, ((GLI_g_ulFadeCurrentFrameOut * 255) / GLI_g_ulFadeNumberOfFrameOut) << 24);
    }
}

/* 0x0040F930 */
void FUN_0040F930(unsigned long ulNumberOfFrame)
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
        FUN_0040FAA0();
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
void FUN_0040FAA0(void)
{
    GLD_tdstViewportAttributes stViewAttrib;

    if (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        GLI_g_ulFadeCurrentFrameIn++;
        GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
        FUN_0041C280(0.0f, (double)stViewAttrib.dwWidth, 0.0f, (double)stViewAttrib.dwHeight, DAT_00847AB4, ((GLI_g_ulFadeNumberOfFrameIn * 255 - GLI_g_ulFadeCurrentFrameIn * 255) / GLI_g_ulFadeNumberOfFrameIn) << 24);
    }
}

/* 0x0040FB40 */
long GLI_fn_lGetNumberOfDisplayModes(void)
{
    return 0;
}

long __cdecl GLI_fn_lGetDisplayModeDescription(long lMode, char *szName)
{
    return 1;
}

long __cdecl GLI_fn_lRequestNewDisplayMode(long lSlot)
{
    return 1;
}

long __cdecl GLI_lIsDisplayModeAvailable(long lSlot)
{
    return 1;
}

void __cdecl GLI_fn_vSetBrightness(long lValue)
{
}
