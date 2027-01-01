#include "GLI/Specif/Render.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "VIG/Specif/PC_Vignette.h"
#include "GAM/GameITF.h"
#include "GLI/Specif/PC_DrawObj.h"

unsigned int GLI_g_ulFadeCurrentFrameOut;            /* 0x0084B65C */
unsigned int GLI_g_ulFadeNumberOfFrameOut;           /* 0x0084B660 */
unsigned int GLI_g_ulFadeCurrentFrameIn;             /* 0x0084B664 */
unsigned int GLI_g_ulFadeNumberOfFrameIn;            /* 0x0084B668 */
extern struct GLI_tdstMaterial_ *GLI_g_hFadeMaterial;

/* 0x0040F620 */
int GLI_fn_lIsFullScreenMode(void)
{
    return GLI_g_stDisplayMode.bFullScreen;
}

/* 0x0040F630 */
int GLI_fn_lDisplayModeWidth(void)
{
    return GLI_g_stDisplayMode.lWidth;
}

/* 0x0040F640 */
int GLI_fn_lDisplayModeHeight(void)
{
    return GLI_g_stDisplayMode.lHeight;
}

/* 0x0040F650 */
int GLI_fn_lDisplayModeBPP(void)
{
    return GLI_g_stDisplayMode.lBitsPerPixel;
}

/* the size of the picture from the one asked for */
void GLI_fn_vSetWidescreen(unsigned char bWidescreen)
{
    GLI_g_ucWidescreen = bWidescreen;
    GLI_g_stDisplayMode.lWidth = GLI_g_stRequestedDisplayMode.lWidth;
    if (!bWidescreen && GLI_g_stDisplayMode.lWidth * 3 > GLI_g_stDisplayMode.lHeight * 4)
        GLI_g_stDisplayMode.lWidth = GLI_g_stDisplayMode.lHeight * 4 / 3;
}

/* 0x0040F660 */
int GLI_fn_lGetBrightness(void)
{
    return 100;
}

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */
void GLI_fn_vInitInstantFadeOut(unsigned int ulNumberOfFrame);
void GLI_fn_vDoInstantFadeOut(void);

/* 0x0040F670 */
void GLI_fn_vDoCompleteFadeOut(unsigned int ulNumberOfFrame)
{
    GLD_tdstViewportAttributes stViewAttrib;
    GLI_tdstSurface *p_stSurface;

    GLI_fn_vInitInstantFadeOut(ulNumberOfFrame);
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    p_stSurface = GLI_fn_p_stGetPicture(1);
    while (GLI_g_ulFadeCurrentFrameOut < GLI_g_ulFadeNumberOfFrameOut)
    {
        GLI_fn_vBlitToTarget(p_stSurface, 0, 0, stViewAttrib.dwWidth, stViewAttrib.dwHeight);
        GLI_fn_vDoInstantFadeOut();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
}

/* 0x0040F7E0 */
void GLI_fn_vInitInstantFadeOut(unsigned int ulNumberOfFrame)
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
void GLI_fn_vDoCompleteFadeIn(unsigned int ulNumberOfFrame)
{
    GLD_tdstViewportAttributes stViewAttrib;
    GLI_tdstSurface *p_stSurface;

    GLI_fn_vInitInstantFadeIn(ulNumberOfFrame);
    GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
    GLD_bGetViewportAttributes(0, 0, &stViewAttrib);
    p_stSurface = GLI_fn_p_stGetPicture(0);
    while (GLI_g_ulFadeCurrentFrameIn < GLI_g_ulFadeNumberOfFrameIn)
    {
        GLI_fn_vBlitToTarget(p_stSurface, 0, 0, stViewAttrib.dwWidth, stViewAttrib.dwHeight);
        GLI_fn_vDoInstantFadeIn();
        GLD_bFlipDeviceWithSynchro(fn_hGetGLDDevice(0), C_DefaultSynchro);
    }
    GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
}

/* 0x0040FA80 */
void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame)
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
int GLI_fn_lGetNumberOfDisplayModes(void)
{
    return 0;
}

int GLI_fn_lGetDisplayModeDescription(int lMode, char *szName)
{
    return 1;
}

int GLI_fn_lRequestNewDisplayMode(int lSlot)
{
    return 1;
}

int GLI_lIsDisplayModeAvailable(int lSlot)
{
    return 1;
}

void GLI_fn_vSetBrightness(int lValue)
{
}
