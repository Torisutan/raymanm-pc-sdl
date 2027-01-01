#include "TMR/Specif/SDL_Timer.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/Render.h"
#include "VIG/Specif/PC_Vignette.h"
#include "GLI/Init_Gli.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "app/regress.h"
#include <SDL3/SDL_timer.h>
#include <stdlib.h>
#include <string.h>

GLI_tdstDisplayMode  GLI_g_stRequestedDisplayMode;          /* 0x0084B680 */
GLI_tdstDisplayMode  GLI_g_stDisplayMode;                /* 0x0084B690 */
unsigned char        GLI_g_ucWidescreen = 1;
unsigned char        GLI_g_ucTrilinear;                   /* 0x0084B6A6 */
unsigned int         GLI_g_ulTimeOfLastFlip = 0;               /* 0x005C02AC */
unsigned int         GLI_g_ulTimeOfFlip = 0;            /* 0x005C02B0 */
unsigned char        GLI_g_ucHasWaitedForFlip = 0;               /* 0x005C02B4 */
unsigned char        GLI_g_ucInterpolation = 0;           /* pictures between the frames on a fast screen */
static Uint64        gs_ulLastFlip;                       /* GLI_g_ulTimeOfLastFlip, finer */
unsigned char        GLI_g_ucFirstFlip = 1;               /* 0x005AE6B8 */
void               **GLI_g_d_hGeometricObjects = NULL;             /* 0x0061529C */
unsigned int         GLI_g_ulNbGeometricObjects = 0;            /* 0x006152A0 */
void               **GLI_g_d_hRadiositiesOfGeometricObjects = NULL;             /* 0x006152A4 */

#define GLI_C_lShortestFrame 15     /* in milliseconds: not more than 70 pictures a second */

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */

GLI_tdstRenderStates   GLI_g_stRenderStates;             /* 0x008473A0 */
GLI_tdstTextureStage   GLI_g_a2_stTextureStage[2];       /* 0x00847440 */
GLI_tdstDeviceMaterial GLI_g_stDeviceMaterial;           /* 0x008473E0 */

/* 0x0040E240 */
void GLI_fn_vCloseDevice(void)
{
    GLI_fn_vStopRender();
}

/* 0x0040E320 */
void GLI_DRV_vClearDevice(int bClearZBuffer, int bClearTarget, unsigned int ulColor)
{
    if (GLI_xIsGliInit())
        GLI_fn_vClearTarget(bClearZBuffer != 0, bClearTarget != 0, ((ulColor & 0xFF) << 16) | (ulColor & 0xFF00) | ((ulColor >> 16) & 0xFF));
}

/* 0x0040E390 */
void GLI_DRV_vClearZBufferRegion(int lParam1, int lParam2, int lParam3, int lParam4)
{
    GLI_DRV_vClearDevice(TRUE, FALSE, 0);
}

/* the time since the last flip, as a part of the shortest frame there is */
static float GLI_fn_xPartOfFrame(void)
{
    return SDL_min((float)(SDL_GetTicksNS() - gs_ulLastFlip) / (GLI_C_lShortestFrame * 1000000.0f), 1.0f);
}

/* in place of most of the original's loop, which keeps the processor busy; the clock of a test run does not go on meanwhile */
static void fn_vSleepUntil(unsigned int ulTicks)
{
    Uint64 ulNow = SDL_GetTicksNS(), ulEnd = SDL_MS_TO_NS(ulTicks);

    if (!REGRESS_fn_bActive() && ulNow < ulEnd)
        SDL_DelayPrecise(ulEnd - ulNow);
}

/* 0x0040E3A0 */
void GLI_DRV_vFlipDevice(void)
{
    unsigned char bBetween = 0, bShown = 0;

    if (!GLI_xIsGliInit())
        return;
    if (GLI_g_ucFirstFlip)
    {
        GLI_g_ucFirstFlip = 0;
        GLI_g_ulTimeOfFlip = GLI_g_ulTimeOfLastFlip = TMR_fn_ulGetTicks();
        GLI_fn_vPresent();
    }
    else
    {
        unsigned int ulTime = TMR_fn_ulGetTicks();

        bBetween = GLI_fn_bCanPresentBetween();
        GLI_g_ucHasWaitedForFlip = 0;
        if (!bBetween)
        {
            GLI_fn_vPresent();      /* before the wait: what follows, the input first of all, is as new as it can be */
            fn_vSleepUntil(GLI_g_ulTimeOfLastFlip + GLI_C_lShortestFrame);
        }
        while (1)
        {
            GLI_g_ulTimeOfFlip = ulTime;
            if ((GLI_g_ulTimeOfFlip - GLI_g_ulTimeOfLastFlip) >= GLI_C_lShortestFrame)
                break;
            if (bBetween)
            {
                if (GLI_fn_bPresentBetween(GLI_fn_xPartOfFrame, gs_ulLastFlip + GLI_C_lShortestFrame * 1000000))
                    bShown = 1;
                else
                    SDL_DelayNS(200000);
            }
            ulTime = TMR_fn_ulGetTicks();
            GLI_g_ucHasWaitedForFlip = 1;
        }
        GLI_g_ulTimeOfLastFlip = GLI_g_ulTimeOfFlip;
    }
    gs_ulLastFlip = SDL_GetTicksNS();
    GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
    GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
    if (bShown)
        GLI_fn_vEndPresentBetween();
    else if (bBetween)
        GLI_fn_vPresent();
    else
        GLI_fn_vWaitForScreen();
}

/* 0x0040E460 */
void GLI_fn_vCreateBuffersOfGeometricObjects(void)
{
    void **p_v1 = GLI_g_d_hGeometricObjects;
    void **p_v2 = GLI_g_d_hRadiositiesOfGeometricObjects;
    void **p_vEnd = p_v1 + GLI_g_ulNbGeometricObjects;

    for (; p_v1 < p_vEnd; p_v1++, p_v2++)
        GLI_fn_lCreateBuffersOfObject(*p_v1, *p_v2);
}

/* 0x0040E4A0 */
void GLI_fn_vFreeBuffersOfGeometricObjects(void)
{
    void **p_v = GLI_g_d_hGeometricObjects;
    void **p_vEnd = p_v + GLI_g_ulNbGeometricObjects;

    for (; p_v < p_vEnd; p_v++)
        GLI_fn_vFreeBuffersOfObject(*p_v);
}

/* 0x0040E540 */
void GLI_fn_vParseDisplayModeIni(char *p_szMode)
{
    char *p_cParse;

    GLI_g_stDisplayMode.bFullScreen = GLI_g_stRequestedDisplayMode.bFullScreen = (*p_szMode == '1');
    if ((p_cParse = strchr(p_szMode, '-')) != NULL)
    {
        GLI_g_stDisplayMode.lWidth = GLI_g_stRequestedDisplayMode.lWidth = atoi(p_cParse + 1);
        if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
        {
            GLI_g_stDisplayMode.lHeight = GLI_g_stRequestedDisplayMode.lHeight = atoi(p_cParse + 1);
            if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
                GLI_g_stDisplayMode.lBitsPerPixel = GLI_g_stRequestedDisplayMode.lBitsPerPixel = atoi(p_cParse + 1);
        }
    }
}

/* 0x0040E6A0 */
void GLI_fn_vSetTrilinear(unsigned char ucValue)
{
    GLI_g_ucTrilinear = ucValue;
}

/* 0x0040E6E0 */
void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial)
{
    GLI_fn_vDrawWorldTriangle(_p_stViewport, c, uvs, pVisualMaterial);
}

/* 0x0040E6F0 */
int GLI_fn_bGetPictureOfScreen(unsigned int ulWidth, unsigned int ulHeight, unsigned char *p_ucBuffer)
{
    GLI_tdstSurface *p_stPicture;
    unsigned int ulX, ulY;

    if (!p_ucBuffer)
        return FALSE;
    p_stPicture = GLI_fn_p_stGetPicture(1);
    for (ulY = 0; ulY < ulHeight && ulY < (unsigned int)p_stPicture->lHeight; ulY++)
        for (ulX = 0; ulX < ulWidth && ulX < (unsigned int)p_stPicture->lWidth; ulX++)
            memcpy(p_ucBuffer + (ulY * ulWidth + ulX) * 3, p_stPicture->p_ucPixels + (ulY * p_stPicture->lWidth + ulX) * 4, 3);
    GLI_fn_vFreeSurfaceForBlit(&p_stPicture);
    return TRUE;
}

/* 0x0040E890 */
void GLI_fn_vDisableMipMapping(void)
{
    GLI_g_stRenderStates.lMipFilter = GLI_C_lMipNone;
}

/* 0x0040E8B0 */
void GLI_fn_vEnableMipMapping(void)
{
    GLI_g_stRenderStates.lMipFilter = GLI_g_ucTrilinear ? GLI_C_lMipLinear : GLI_C_lMipPoint;
}
