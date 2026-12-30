#include "GLI/Init_Gli.h"
#include "GLI.h"
#include "GLI/Material.h"
#include "GLI/watrplan.h"
#include "GLI/matstack.h"
#include "GLI/Specif/SDL_Render.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GAM/Clock.h"
#include "GAM/GameITF.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DrawObj.h"
#include "GLI/Specif/PC_Surface.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "GLI/Tex.h"
#include "TMR/TimerPrv.h"

long g_lGliInit = 0;                                 /* 0x005C0294 */

/* 0x0040D9A0 */
long GLI_xIsGliInit(void)
{
    return g_lGliInit == 1;
}

GLI_tdstInternalGlobalValuesFor3dEngine *GLI_BIG_GLOBALS; /* 0x0084BF24 */
extern struct GLI_tdstMaterial_ *gs_hDefaultMaterial; /* 0x008483A0 */
#include "GLI/Specif/PC_DevInfo.h"
#include "ERM/Specif/cpaer.h"
long GLI_g_lUnknown84BF20;                        /* 0x0084BF20 */
long GLI_g_lFirstInit = 1;                               /* 0x005AE62C */
extern unsigned long GLI_g_ulFrameLength;
void GLI_fn_vInitDrawing(unsigned long ulWidth, unsigned long ulHeight);
void GLI_fn_vInitDevice(unsigned long ulWidth, unsigned long ulHeight);

/* 0x0040D9B0 */
void GLI_xInitGli(void)
{
    if (g_lGliInit == 0)
    {
        g_lGliInit = 2;
        if (GLI_g_lFirstInit)
        {
            GLI_BIG_GLOBALS = (GLI_tdstInternalGlobalValuesFor3dEngine *)HMU_fn_p_vMalloc(sizeof(GLI_tdstInternalGlobalValuesFor3dEngine), 1);
            GLI_BIG_GLOBALS->GLD_RenderingCounter = -1;
            GLI_BIG_GLOBALS->p_stActiveFog = NULL;
            GLI_BIG_GLOBALS->p_stLastComputedFog = NULL;
            GLI_BIG_GLOBALS->xFogIsOn = 0;
            GLI_BIG_GLOBALS->lAMirrorIsDetected = 0;
            GLI_BIG_GLOBALS->bDrawMirrorSymetric = 0;
            GLI_BIG_GLOBALS->lDisplayMenuIsDetected = 0;
            GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
            GLI_BIG_GLOBALS->p_stCurrentCamera = NULL;
            GLI_BIG_GLOBALS->p_TheZListe = NULL;
            GLI_BIG_GLOBALS->p_stLightMapTexture = NULL;
            GLI_g_lUnknown84BF20 = 0;
            GLI_xCreateMaterial(&gs_hDefaultMaterial);
            GLI_Material_fn_lSetTextureOp(gs_hDefaultMaterial, 0, 2);
            GLI_vIniTextRead();
            GLI_vInitWaterplaneModule();
            FUN_00402EA0();
            GLI_xInitMatrixStack();
        }
        GLI_fn_vInitDrawing(GLI_fn_lDisplayModeWidth(), GLI_fn_lDisplayModeHeight());
        if (GLI_g_lFirstInit)
            GLI_g_lFirstInit = 0;
        if (GLI_g_stCaps.xRefreshRate < 40.0f || GLI_g_stCaps.xRefreshRate >= 210.0f)
        {
            GLI_g_stCaps.xRefreshRate = 60.0f;
            GLI_g_stCaps.ulDriverCaps |= 0x40;
        }
        GLI_g_ulFrameLength = (unsigned long)((double)fn_ulTimerTickPerSecond(1) / GLI_g_stCaps.xRefreshRate);
        fn_vInitFrameLenght();
        g_lGliInit = 1;
        GLI_fn_vCreateBlitTexture();
    }
}

/* 0x0040DB60 */
void GLI_vCloseGli(void)
{
    if (g_lGliInit == 1)
    {
        GLI_fn_vReleaseBlitTexture();
        g_lGliInit = 3;
        GLI_fn_vCloseDevice();
        g_lGliInit = 0;
    }
}

float GLI_g_a512_fLightMapTable[512];                /* 0x0084B720 */

/* 0x0040DB90 */
void GLI_fn_vInitLightMapTable(GLI_tdstTexture *p_stTexture)
{
    unsigned char *p_ucBuffer = NULL;
    long lWidth = 0x200;
    long i;

    if (p_stTexture != NULL)
    {
        if (p_stTexture->uwRealHeight && p_stTexture->uwRealWidth)
        {
            lWidth = p_stTexture->uwRealHeight;
            p_ucBuffer = (unsigned char *)HMU_fn_p_vMalloc(p_stTexture->uwRealHeight * p_stTexture->uwRealWidth * 4, 1);
            GLI_fn_lReadTextureFile(p_stTexture, p_stTexture->szFileName, p_ucBuffer);
            if (p_stTexture->uwRealHeight > 0x200 || p_stTexture->uwRealWidth > 0x200)
            {
                abort();
            }
        }
        else
            FUN_00402EA0("Missing light map texture ...\n");
        for (i = 0; i < lWidth; i++)
        {
            double xValue;

            if (p_ucBuffer != NULL)
                xValue = (double)p_ucBuffer[i * p_stTexture->uwRealWidth * 4] * (float)(1.0f / 255.0f);
            else
                xValue = i * (1.0 / 512.0f);
            GLI_g_a512_fLightMapTable[i] = xValue * 2.0f;
        }
        if (p_ucBuffer != NULL)
            HMU_fn_vFree((void **)&p_ucBuffer, 1);
        TEX_vSetTextureIsLightMap(p_stTexture, 1);
    }
}

/* 0x0040DC80 */
void GLI_vEndofGeometricLoad(void)
{
    GLI_vComputeTextures();
}

/* 0x0040DC90 */
void GLI_vSignalCurrentMemoryChannel(unsigned char CurrentChannel)
{
    GLI_TEX_vSignalCurrentMemoryChannel(CurrentChannel);
}

/* 0x0040DCC0 */
void GLI_fn_vInitDrawing(unsigned long ulWidth, unsigned long ulHeight)
{
    if (GLI_BIG_GLOBALS->p_TheZListe == NULL)
        GLI_BIG_GLOBALS->p_TheZListe = HMU_fn_p_vMalloc(sizeof(GLI_tdstDrawList), 1);
    memset(GLI_BIG_GLOBALS->p_TheZListe, 0, sizeof(GLI_tdstDrawList));
    GLI_xClearViewingList();
    GLI_fn_vInitDevice(ulWidth, ulHeight);
    GLI_fn_vInitSpriteVertices();
}

/* starts the renderer and sets the first states */
/* 0x0040DDB0 */
void GLI_fn_vInitDevice(unsigned long ulWidth, unsigned long ulHeight)
{
    long i;

    memset(&GLI_g_stRenderStates, 0, sizeof(GLI_g_stRenderStates));
    memset(GLI_g_a2_stTextureStage, 0, sizeof(GLI_g_a2_stTextureStage));
    GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendOne;
    GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendZero;
    GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
    GLI_g_stRenderStates.lLighting = 1;
    GLI_g_stRenderStates.lZWriteEnable = 1;
    GLI_g_stRenderStates.lZTest = 1;
    GLI_g_stRenderStates.lZFunc = GLI_C_lDepthLessEqual;
    for (i = 0; i < 2; i++)
    {
        GLI_g_a2_stTextureStage[i].lAddressU = GLI_g_a2_stTextureStage[i].lAddressV = GLI_C_lAddressWrap;
        GLI_g_a2_stTextureStage[i].lCoordinate = i;
    }
    GLI_M_vSetTextureStage(0, GLI_C_lOpModulate, GLI_C_lArgTexture, GLI_C_lArgDiffuse, GLI_C_lOpArg1, GLI_C_lArgTexture, GLI_C_lArgCurrent);
    GLI_M_vSetTextureStage(1, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgCurrent, GLI_C_lOpOff, GLI_C_lArgTexture, GLI_C_lArgCurrent);
    GLI_fn_vEnableMipMapping();
    GLI_g_stDeviceMaterial.stDiffuse.xR = GLI_g_stDeviceMaterial.stDiffuse.xG = GLI_g_stDeviceMaterial.stDiffuse.xB = GLI_g_stDeviceMaterial.stDiffuse.xA = 1.0f;
    GLI_g_stDeviceMaterial.stAmbient = GLI_g_stDeviceMaterial.stDiffuse;
    GLI_g_stDeviceMaterial.stEmissive.xR = GLI_g_stDeviceMaterial.stEmissive.xG = GLI_g_stDeviceMaterial.stEmissive.xB = 0.0f;
    GLI_g_stDeviceMaterial.stEmissive.xA = 1.0f;
    if (!GLI_fn_bStartRender(GAM_fn_p_stGetWindow(), ulWidth, ulHeight))
    {
        Erm_fn_iMessageBox((char *)SDL_GetError(), "Rayman M", 0x30);
        exit(1);
    }
    GLI_g_stCaps.xRefreshRate = GLI_fn_xGetRefreshRate();
}
