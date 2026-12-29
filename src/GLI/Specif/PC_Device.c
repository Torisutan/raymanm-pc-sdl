#include "GLI.h"
#include "TMR/Specif/SDL_Timer.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/SDL_Render.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GLI/Init_Gli.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
#include "ERM/Specif/cpaer.h"

GLI_tdstDisplayMode  DAT_0084B680;          /* 0x0084B680 */
GLI_tdstDisplayMode  DAT_0084B690;                /* 0x0084B690 */
unsigned char        DAT_0084B6A6;                   /* 0x0084B6A6 */
float                GLI_g_xUnknown84B6C0;               /* 0x0084B6C0 */
unsigned long        DAT_005C02AC = 0;               /* 0x005C02AC */
unsigned long        DAT_005C02B0 = 0;            /* 0x005C02B0 */
unsigned char        DAT_005C02B4 = 0;               /* 0x005C02B4 */
unsigned char        DAT_005AE6B8 = 1;               /* 0x005AE6B8 */
void               **GLI_g_d_vUnknown61529C = NULL;             /* 0x0061529C */
unsigned long        GLI_g_ulNbUnknown6152A0 = 0;            /* 0x006152A0 */
void               **GLI_g_d_vUnknown6152A4 = NULL;             /* 0x006152A4 */

extern GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */

GLI_tdstRenderStates   DAT_008473A0;             /* 0x008473A0 */
GLI_tdstTextureStage   DAT_00847440[2];       /* 0x00847440 */
GLI_tdstDeviceMaterial DAT_008473E0;           /* 0x008473E0 */

/* 0x0040E240 */
void FUN_0040E240(void)
{
    GLI_fn_vStopRender();
}

/* 0x0040E320 */
void __cdecl FUN_0040E320(BOOL bClearZBuffer, BOOL bClearTarget, unsigned long ulColor)
{
    if (GLI_xIsGliInit())
        GLI_fn_vClearTarget(bClearZBuffer != 0, bClearTarget != 0, ((ulColor & 0xFF) << 16) | (ulColor & 0xFF00) | ((ulColor >> 16) & 0xFF));
}

/* 0x0040E390 */
void __cdecl FUN_0040E390(long lParam1, long lParam2, long lParam3, long lParam4)
{
    FUN_0040E320(TRUE, FALSE, 0);
}

/* 0x0040E3A0 */
void __cdecl FUN_0040E3A0(void)
{
    if (!GLI_xIsGliInit())
        return;
    if (DAT_005AE6B8)
    {
        DAT_005AE6B8 = 0;
        DAT_005C02B0 = DAT_005C02AC = TMR_fn_ulGetTicks();
    }
    else
    {
        unsigned long ulTime = TMR_fn_ulGetTicks();

        DAT_005C02B4 = 0;
        while (1)
        {
            DAT_005C02B0 = ulTime;
            if ((DAT_005C02B0 - DAT_005C02AC) != 0 && 1000 / (DAT_005C02B0 - DAT_005C02AC) <= 70)
                break;
            ulTime = TMR_fn_ulGetTicks();
            DAT_005C02B4 = 1;
        }
        DAT_005C02AC = DAT_005C02B0;
    }
    GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
    GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
    GLI_fn_vPresent();
}

/* 0x0040E460 */
void __cdecl FUN_0040E460(void)
{
    void **p_v1 = GLI_g_d_vUnknown61529C;
    void **p_v2 = GLI_g_d_vUnknown6152A4;
    void **p_vEnd = p_v1 + GLI_g_ulNbUnknown6152A0;

    for (; p_v1 < p_vEnd; p_v1++, p_v2++)
        FUN_00412AC0(*p_v1, *p_v2);
}

/* 0x0040E4A0 */
void __cdecl FUN_0040E4A0(void)
{
    void **p_v = GLI_g_d_vUnknown61529C;
    void **p_vEnd = p_v + GLI_g_ulNbUnknown6152A0;

    for (; p_v < p_vEnd; p_v++)
        FUN_00412C10(*p_v);
}

/* 0x0040E540 */
void __cdecl FUN_0040E540(char *p_szMode)
{
    char *p_cParse;

    DAT_0084B690.bFullScreen = DAT_0084B680.bFullScreen = (*p_szMode == '1');
    GLI_g_xUnknown84B6C0 = 1.0f;
    if ((p_cParse = strchr(p_szMode, '-')) != NULL)
    {
        DAT_0084B690.lWidth = DAT_0084B680.lWidth = atoi(p_cParse + 1);
        if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
        {
            DAT_0084B690.lHeight = DAT_0084B680.lHeight = atoi(p_cParse + 1);
            if ((p_cParse = strchr(p_cParse + 1, 'x')) != NULL)
                DAT_0084B690.lBitsPerPixel = DAT_0084B680.lBitsPerPixel = atoi(p_cParse + 1);
        }
    }
}

/* 0x0040E6A0 */
void __cdecl FUN_0040E6A0(unsigned char ucValue)
{
    DAT_0084B6A6 = ucValue;
}

/* 0x0040E6E0 */
void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial)
{
    FUN_00418240(_p_stViewport, c, uvs, pVisualMaterial);
}

/* 0x0040E6F0 */
BOOL FUN_0040E6F0(unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer)
{
    SDL_Surface *p_stPicture, *p_stDest;

    if (!p_ucBuffer)
        return FALSE;
    p_stPicture = GLI_fn_p_stGetPicture(1);
    p_stDest = SDL_CreateSurfaceFrom(ulWidth, ulHeight, SDL_PIXELFORMAT_BGR24, p_ucBuffer, ulWidth * 3);
    SDL_BlitSurface(p_stPicture, NULL, p_stDest, NULL);
    SDL_DestroySurface(p_stDest);
    SDL_DestroySurface(p_stPicture);
    return TRUE;
}

/* 0x0040E890 */
void __cdecl FUN_0040E890(void)
{
    DAT_008473A0.lMipFilter = GLI_C_lMipNone;
}

/* 0x0040E8B0 */
void __cdecl FUN_0040E8B0(void)
{
    DAT_008473A0.lMipFilter = DAT_0084B6A6 ? GLI_C_lMipLinear : GLI_C_lMipPoint;
}
