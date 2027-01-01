/* GLI/Specif/SDL_Render.c -- the renderer, on SDL_GPU (retail: Direct3D 8).
 *
 * Copies to the card cannot be made while something is drawn. So the draws of a frame are collected with the state each one has,
 * and go to the card in one command buffer: first the copies, then the draws. docs/RENDERER.md has what the game uses. */

#include <SDL3/SDL.h>
#include "GLI/Specif/Render.h"
#include "GLI/Specif/SDL_Shaders.h"
#include "VIG/Specif/PC_Vignette.h"
#include "app/regress.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/* the two constant blocks of GLI/Specif/Render.hlsl */
typedef struct tdstVertexConstants_
{
    GLI_tdstDrawMatrix stWorld, stView, stProjection, stNormal;
    GLI_tdstDrawMatrix a2_stTexture[2];
    GLI_tdstDeviceMaterial stMaterial;
    GEO_tdstColor stAmbient;
    float a4_xViewport[4];
    float a4_xFog[4];
    Sint32 a4_lFlags[4];
    Sint32 a4_lTextureFlags[4];
} tdstVertexConstants;

typedef struct tdstPixelConstants_
{
    Sint32 a2_a4_lColor[2][4];
    Sint32 a2_a4_lAlpha[2][4];
    float a4_xFogColor[4];
    float a4_xAlphaLimit[4];
} tdstPixelConstants;

typedef struct tdstVertex_
{
    float xX, xY, xZ, xRHW;
    MTH3D_tdstVector stNormal;
    Uint32 ulColor;
    float a2_a2_xUV[2][2];
} tdstVertex;

/* the pixel programs, in the order of gs_a_p_stPixelShader */
enum { C_ucPixelMain, C_ucPixelOneStage, C_ucPixelModulate, C_ucNbPixelShaders };

/* everything a pipeline depends on */
typedef struct tdstPipelineKey_
{
    Uint8 ucSrcBlend, ucDstBlend;       /* 0: no blending */
    Uint8 ucZFunc;                      /* 0: no test */
    Uint8 ucZWrite, ucCullMode, ucStrip;
    Uint8 ucPixelShader;
} tdstPipelineKey;

typedef struct tdstDraw_
{
    tdstVertexConstants stVertex;
    tdstPixelConstants stPixel;
    GLI_tdstDeviceLight a8_stLight[8];
    tdstPipelineKey stKey;
    SDL_GPUTextureSamplerBinding a2_stTexture[2];
} tdstDrawState;

typedef enum { E_Draw, E_Clear, E_Target } tdeCommand;

typedef struct tdstCommand_
{
    tdeCommand eType;
    Uint32 ulState;                     /* draw: index of the state, first index and number */
    Uint32 ulFirst, ulNumber;
    SDL_GPUBuffer *p_stVertices;        /* NULL: those of the frame */
    const void *p_vSource;              /* element: its buffers and layer, sprites: NULL */
    int lPass;
    Uint32 ulFirstVertex, ulNbVertices; /* of those of the frame */
    SDL_GPUTexture *p_stColor, *p_stDepth;  /* target */
    unsigned char bDepth, bColor;       /* clear */
    SDL_FColor stColor;
} tdstCommand;

/* an array that grows, emptied when the frame has gone to the card */
typedef struct tdstArray_
{
    void *d_vData;
    Uint32 ulNumber, ulMax;
} tdstArray;

/* vertices that stay on the card: a page is filled from its beginning, and empty again when all that is in it has been released */
typedef struct tdstPage_
{
    SDL_GPUBuffer *p_stBuffer;
    Uint32 ulSize, ulUsed, ulReleased;
    Uint32 ulFrame;                     /* emptied then: what is drawn in that frame still needs it */
} tdstPage;

/* vertices of the frame that go into a page as well */
typedef struct tdstKeep_
{
    SDL_GPUBuffer *p_stBuffer;
    Uint32 ulFrom, ulTo, ulNumber;
} tdstKeep;

/* a draw and its like in the frame before, C_ulNone without one, and the camera it is seen with */
typedef struct tdstPair_
{
    Uint32 ulBefore, ulNext, ulCamera;
    unsigned char bWorld, bVertices;    /* what moves between the two */
} tdstPair;

typedef struct tdstCameraPair_
{
    GLI_tdstDrawMatrix stView, stProjection;
    float a4_xViewport[4];
    GLI_tdstDrawMatrix stViewBefore, stProjectionBefore;
    unsigned char bFound;
} tdstCameraPair;

#define C_ulNone 0xFFFFFFFF
#define C_ulNbHeads 1024
#define C_xMaxStep 3.0f                 /* what moves farther in a frame jumps */
#define C_ulMaxPipelines 256
#define C_ulPageSize 65536

static SDL_GPUDevice *gs_p_stDevice;
static SDL_Window *gs_p_stWindow;
static SDL_GPUShader *gs_p_stVertexShader, *gs_a_p_stPixelShader[C_ucNbPixelShaders];
static SDL_GPUTextureFormat gs_eDepthFormat;
static SDL_GPUTexture *gs_p_stScreen, *gs_p_stScreenDepth, *gs_p_stPresented;
static SDL_GPUTexture *gs_p_stTargetDepth, *gs_p_stWhite, *gs_p_stBlit;
static int gs_lScreenWidth, gs_lScreenHeight, gs_lTargetWidth, gs_lTargetHeight, gs_lTargetDepthWidth, gs_lTargetDepthHeight;
static int gs_lBlitWidth, gs_lBlitHeight;
static SDL_Rect gs_stViewport;

static SDL_GPUSampler *gs_a_p_stSampler[2][2][3];
static struct { tdstPipelineKey stKey; SDL_GPUGraphicsPipeline *p_stPipeline; } gs_a_stPipeline[C_ulMaxPipelines];
static Uint32 gs_ulNbPipelines;

static tdstArray gs_stVertices, gs_stIndices, gs_stStates, gs_stCommands, gs_stKeeps;
static tdstArray gs_stVerticesBefore, gs_stStatesBefore, gs_stCommandsBefore;   /* of the frame before, for GLI_g_ucInterpolation */
static tdstArray gs_stPairs, gs_stCameras;
static float gs_xPart = 1.0f;                       /* of the way from the frame before to this one */
static Uint64 gs_ulLastShown, gs_ulRefresh;         /* pictures between frames: when the last one was, and how far they are apart */
static unsigned char gs_bCopied, gs_bPaired, gs_bPartOfFrame;
static SDL_GPUTexture *gs_p_stColor, *gs_p_stDepth; /* the target goes on over the end of a frame */
static tdstArray gs_stPages;                         /* stays over the frames */
static Uint32 gs_ulFrame = 1;
static SDL_GPUBuffer *gs_p_stVertexBuffer, *gs_p_stIndexBuffer;
static SDL_GPUTransferBuffer *gs_p_stTransfer;
static Uint32 gs_ulVertexSize, gs_ulIndexSize, gs_ulTransferSize;

static SDL_GPUCommandBuffer *gs_p_stCommandBuffer;  /* open while there are copies */
static SDL_GPUCommandBuffer *gs_p_stWindowBuffer;   /* open while the window's next picture is taken */
static SDL_GPUTexture *gs_p_stWindowPicture;
static Uint32        gs_ulWindowWidth, gs_ulWindowHeight;
static SDL_GPUCopyPass *gs_p_stCopyPass;

static void fn_vFatal(void)
{
    SDL_LogError(SDL_LOG_CATEGORY_GPU, "%s", SDL_GetError());
    if (REGRESS_fn_bActive()) /* nobody closes the box */
        _Exit(3);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, SDL_GetWindowTitle(gs_p_stWindow), SDL_GetError(), gs_p_stWindow);
    exit(1);
}

static void *fn_p_vCheck(void *p_v)
{
    if (p_v == NULL)
        fn_vFatal();
    return p_v;
}

static void *fn_p_vAdd(tdstArray *p_stArray, Uint32 ulNumber, Uint32 ulSize)
{
    void *p_v;

    if (p_stArray->ulNumber + ulNumber > p_stArray->ulMax)
    {
        p_stArray->ulMax = (p_stArray->ulNumber + ulNumber) * 2;
        p_stArray->d_vData = fn_p_vCheck(SDL_realloc(p_stArray->d_vData, (size_t)p_stArray->ulMax * ulSize));
    }
    p_v = (char *)p_stArray->d_vData + (size_t)p_stArray->ulNumber * ulSize;
    p_stArray->ulNumber += ulNumber;
    return p_v;
}

/*------------------------------------------------ start and end ------------------------------------------------*/

#define M_Shader(Name) #Name, gs_a_uc##Name##Dxil, sizeof(gs_a_uc##Name##Dxil), gs_a_uc##Name##Spirv, sizeof(gs_a_uc##Name##Spirv), \
    gs_a_uc##Name##Metal, sizeof(gs_a_uc##Name##Metal)

static SDL_GPUShader *fn_p_stCreateShader(SDL_GPUShaderStage eStage, const char *szName, const unsigned char *p_ucDxil, size_t ulDxil,
                                          const unsigned char *p_ucSpirv, size_t ulSpirv, const unsigned char *p_ucMetal, size_t ulMetal)
{
    SDL_GPUShaderCreateInfo stInfo = { 0 };
    SDL_GPUShaderFormat ulFormats = SDL_GetGPUShaderFormats(gs_p_stDevice);

    if (ulFormats & SDL_GPU_SHADERFORMAT_DXIL)
    {
        stInfo.format = SDL_GPU_SHADERFORMAT_DXIL;
        stInfo.code = p_ucDxil;
        stInfo.code_size = ulDxil;
    }
    else if (ulFormats & SDL_GPU_SHADERFORMAT_SPIRV)
    {
        stInfo.format = SDL_GPU_SHADERFORMAT_SPIRV;
        stInfo.code = p_ucSpirv;
        stInfo.code_size = ulSpirv;
    }
    else
    {
        stInfo.format = SDL_GPU_SHADERFORMAT_MSL;
        stInfo.code = p_ucMetal;
        stInfo.code_size = ulMetal;
    }
    stInfo.stage = eStage;
    stInfo.entrypoint = szName;
    stInfo.num_samplers = eStage == SDL_GPU_SHADERSTAGE_VERTEX ? 0 : 2;
    stInfo.num_uniform_buffers = eStage == SDL_GPU_SHADERSTAGE_VERTEX ? 2 : 1;
    return fn_p_vCheck(SDL_CreateGPUShader(gs_p_stDevice, &stInfo));
}

static SDL_GPUTexture *fn_p_stCreate(SDL_GPUTextureFormat eFormat, SDL_GPUTextureUsageFlags ulUsage, int lWidth, int lHeight, int lNbLevels)
{
    SDL_GPUTextureCreateInfo stInfo = { 0 };

    stInfo.format = eFormat;
    stInfo.usage = ulUsage;
    stInfo.width = lWidth;
    stInfo.height = lHeight;
    stInfo.layer_count_or_depth = 1;
    stInfo.num_levels = lNbLevels;
    return fn_p_vCheck(SDL_CreateGPUTexture(gs_p_stDevice, &stInfo));
}

static void fn_vCreateScreen(int lWidth, int lHeight)
{
    gs_lScreenWidth = lWidth;
    gs_lScreenHeight = lHeight;
    gs_p_stScreen = GLI_fn_p_vCreateTexture(lWidth, lHeight, 0);
    gs_p_stPresented = GLI_fn_p_vCreateTexture(lWidth, lHeight, 0);
    gs_p_stScreenDepth = fn_p_stCreate(gs_eDepthFormat, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, lWidth, lHeight, 1);
    GLI_fn_vSetTarget(NULL, 0, 0);
    GLI_fn_vClearTarget(1, 1, 0);
}

void GLI_fn_vStartRender(void *_p_vWindow, int lWidth, int lHeight)
{
    static const Uint32 c_ulWhite = 0xFFFFFFFF;
    SDL_Window *p_stWindow = _p_vWindow;
    SDL_PropertiesID ulProperties;

    gs_p_stWindow = p_stWindow;
    ulProperties = SDL_CreateProperties();
    SDL_SetBooleanProperty(ulProperties, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, false); /* SDL has it on */
    SDL_SetBooleanProperty(ulProperties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_DXIL_BOOLEAN, true);
    SDL_SetBooleanProperty(ulProperties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
    SDL_SetBooleanProperty(ulProperties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_MSL_BOOLEAN, true);
    /* graphics of Macs before 2015 too: all they lack is writing to sRGB textures, which the game does not */
    SDL_SetBooleanProperty(ulProperties, SDL_PROP_GPU_DEVICE_CREATE_METAL_ALLOW_MACFAMILY1_BOOLEAN, true);
    /* everything is clipped at the near and the far end: a card need not be able to clamp there (Raspberry Pi 4) */
    SDL_SetBooleanProperty(ulProperties, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_DEPTH_CLAMPING_BOOLEAN, false);
    gs_p_stDevice = SDL_CreateGPUDeviceWithProperties(ulProperties);
    SDL_DestroyProperties(ulProperties);
    if (gs_p_stDevice == NULL || !SDL_ClaimWindowForGPUDevice(gs_p_stDevice, p_stWindow))
        fn_vFatal();
    SDL_SetGPUAllowedFramesInFlight(gs_p_stDevice, 1);      /* two are as fast, but the picture comes a frame later */
    if (REGRESS_fn_bActive() && SDL_WindowSupportsGPUPresentMode(gs_p_stDevice, p_stWindow, SDL_GPU_PRESENTMODE_IMMEDIATE))
        SDL_SetGPUSwapchainParameters(gs_p_stDevice, p_stWindow, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, SDL_GPU_PRESENTMODE_IMMEDIATE);

    gs_p_stVertexShader = fn_p_stCreateShader(SDL_GPU_SHADERSTAGE_VERTEX, M_Shader(VertexMain));
    gs_a_p_stPixelShader[C_ucPixelMain] = fn_p_stCreateShader(SDL_GPU_SHADERSTAGE_FRAGMENT, M_Shader(PixelMain));
    gs_a_p_stPixelShader[C_ucPixelOneStage] = fn_p_stCreateShader(SDL_GPU_SHADERSTAGE_FRAGMENT, M_Shader(PixelOneStage));
    gs_a_p_stPixelShader[C_ucPixelModulate] = fn_p_stCreateShader(SDL_GPU_SHADERSTAGE_FRAGMENT, M_Shader(PixelModulate));
    gs_eDepthFormat = SDL_GPUTextureSupportsFormat(gs_p_stDevice, SDL_GPU_TEXTUREFORMAT_D24_UNORM, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET)
        ? SDL_GPU_TEXTUREFORMAT_D24_UNORM : SDL_GPU_TEXTUREFORMAT_D32_FLOAT;

    gs_p_stWhite = GLI_fn_p_vCreateTexture(1, 1, 1);
    GLI_fn_vLoadTexture(gs_p_stWhite, 1, 1, 1, GLI_ePixelA8R8G8B8, &c_ulWhite);
    fn_vCreateScreen(lWidth, lHeight);
}

double GLI_fn_xGetRefreshRate(void)
{
    const SDL_DisplayMode *p_stMode;

    if (REGRESS_fn_bActive())
        return 60.0;
    p_stMode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(gs_p_stWindow));
    return p_stMode != NULL ? p_stMode->refresh_rate : 0.0;
}

static void fn_vSubmit(void);
static void fn_vGiveWindow(void);

static void fn_vReleaseScreen(void)
{
    fn_vSubmit();
    fn_vGiveWindow();
    SDL_WaitForGPUIdle(gs_p_stDevice);
    SDL_ReleaseGPUTexture(gs_p_stDevice, gs_p_stScreen);
    SDL_ReleaseGPUTexture(gs_p_stDevice, gs_p_stScreenDepth);
    SDL_ReleaseGPUTexture(gs_p_stDevice, gs_p_stPresented);
    gs_stCommandsBefore.ulNumber = 0;
}

void GLI_fn_vResizePicture(int lWidth, int lHeight)
{
    fn_vReleaseScreen();
    fn_vCreateScreen(lWidth, lHeight);
}

void GLI_fn_vStopRender(void)
{
    Uint32 i;

    if (gs_p_stDevice == NULL)
        return;
    fn_vReleaseScreen();
    for (i = 0; i < gs_ulNbPipelines; i++)
        SDL_ReleaseGPUGraphicsPipeline(gs_p_stDevice, gs_a_stPipeline[i].p_stPipeline);
    gs_ulNbPipelines = 0;
    for (i = 0; i < 12; i++)
        SDL_ReleaseGPUSampler(gs_p_stDevice, (&gs_a_p_stSampler[0][0][0])[i]);
    SDL_zeroa(gs_a_p_stSampler);
    SDL_ReleaseGPUTexture(gs_p_stDevice, gs_p_stTargetDepth);
    SDL_ReleaseGPUTexture(gs_p_stDevice, gs_p_stWhite);
    SDL_ReleaseGPUTexture(gs_p_stDevice, gs_p_stBlit);
    for (i = 0; i < gs_stPages.ulNumber; i++)
        SDL_ReleaseGPUBuffer(gs_p_stDevice, ((tdstPage *)gs_stPages.d_vData)[i].p_stBuffer);
    gs_stPages.ulNumber = 0;
    SDL_ReleaseGPUBuffer(gs_p_stDevice, gs_p_stVertexBuffer);
    SDL_ReleaseGPUBuffer(gs_p_stDevice, gs_p_stIndexBuffer);
    SDL_ReleaseGPUTransferBuffer(gs_p_stDevice, gs_p_stTransfer);
    SDL_ReleaseGPUShader(gs_p_stDevice, gs_p_stVertexShader);
    for (i = 0; i < C_ucNbPixelShaders; i++)
        SDL_ReleaseGPUShader(gs_p_stDevice, gs_a_p_stPixelShader[i]);
    SDL_ReleaseWindowFromGPUDevice(gs_p_stDevice, gs_p_stWindow);
    SDL_DestroyGPUDevice(gs_p_stDevice);
    gs_p_stDevice = NULL;
    gs_p_stTargetDepth = gs_p_stBlit = NULL;
    gs_lTargetDepthWidth = gs_lTargetDepthHeight = gs_lBlitWidth = gs_lBlitHeight = 0;
    gs_p_stVertexBuffer = gs_p_stIndexBuffer = NULL;
    gs_p_stTransfer = NULL;
    gs_ulVertexSize = gs_ulIndexSize = gs_ulTransferSize = 0;
}

/*------------------------------------------------ to the card ------------------------------------------------*/

static SDL_GPUBlendFactor fn_eBlendFactor(Uint8 ucBlend, unsigned char bAlpha)
{
    switch (ucBlend)
    {
    case GLI_C_lBlendZero:        return SDL_GPU_BLENDFACTOR_ZERO;
    case GLI_C_lBlendSrcColor:    return bAlpha ? SDL_GPU_BLENDFACTOR_SRC_ALPHA : SDL_GPU_BLENDFACTOR_SRC_COLOR;
    case GLI_C_lBlendSrcAlpha:    return SDL_GPU_BLENDFACTOR_SRC_ALPHA;
    case GLI_C_lBlendInvSrcAlpha: return SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
    case GLI_C_lBlendDstColor:    return bAlpha ? SDL_GPU_BLENDFACTOR_DST_ALPHA : SDL_GPU_BLENDFACTOR_DST_COLOR;
    default:                      return SDL_GPU_BLENDFACTOR_ONE;
    }
}

static SDL_GPUGraphicsPipeline *fn_p_stGetPipeline(const tdstPipelineKey *p_stKey)
{
    static const SDL_GPUVertexBufferDescription c_stBuffer = { 0, sizeof(tdstVertex), SDL_GPU_VERTEXINPUTRATE_VERTEX, 0 };
    static const SDL_GPUVertexAttribute c_a_stAttribute[] =
    {
        { 0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, offsetof(tdstVertex, xX) },
        { 1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(tdstVertex, stNormal) },
        { 2, 0, SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM, offsetof(tdstVertex, ulColor) },
        { 3, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(tdstVertex, a2_a2_xUV[0]) },
        { 4, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(tdstVertex, a2_a2_xUV[1]) },
    };
    SDL_GPUGraphicsPipelineCreateInfo stInfo = { 0 };
    SDL_GPUColorTargetDescription stTarget = { 0 };
    Uint32 i;

    for (i = 0; i < gs_ulNbPipelines; i++)
        if (!memcmp(&gs_a_stPipeline[i].stKey, p_stKey, sizeof(*p_stKey)))
            return gs_a_stPipeline[i].p_stPipeline;
    if (gs_ulNbPipelines == C_ulMaxPipelines)
    {
        SDL_SetError("Too many pipelines");
        fn_vFatal();
    }

    stTarget.format = SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM;
    stTarget.blend_state.enable_blend = p_stKey->ucSrcBlend != 0;
    stTarget.blend_state.src_color_blendfactor = fn_eBlendFactor(p_stKey->ucSrcBlend, 0);
    stTarget.blend_state.dst_color_blendfactor = fn_eBlendFactor(p_stKey->ucDstBlend, 0);
    stTarget.blend_state.src_alpha_blendfactor = fn_eBlendFactor(p_stKey->ucSrcBlend, 1);
    stTarget.blend_state.dst_alpha_blendfactor = fn_eBlendFactor(p_stKey->ucDstBlend, 1);
    stTarget.blend_state.color_blend_op = stTarget.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    /* the alpha of the target stays 1: retail's targets had none */
    stTarget.blend_state.enable_color_write_mask = true;
    stTarget.blend_state.color_write_mask = SDL_GPU_COLORCOMPONENT_R | SDL_GPU_COLORCOMPONENT_G | SDL_GPU_COLORCOMPONENT_B;

    stInfo.vertex_shader = gs_p_stVertexShader;
    stInfo.fragment_shader = gs_a_p_stPixelShader[p_stKey->ucPixelShader];
    stInfo.vertex_input_state.vertex_buffer_descriptions = &c_stBuffer;
    stInfo.vertex_input_state.num_vertex_buffers = 1;
    stInfo.vertex_input_state.vertex_attributes = c_a_stAttribute;
    stInfo.vertex_input_state.num_vertex_attributes = SDL_arraysize(c_a_stAttribute);
    stInfo.primitive_type = p_stKey->ucStrip ? SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP : SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    stInfo.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
    stInfo.rasterizer_state.cull_mode = p_stKey->ucCullMode == GLI_C_lCullCW ? SDL_GPU_CULLMODE_BACK
        : p_stKey->ucCullMode == GLI_C_lCullCCW ? SDL_GPU_CULLMODE_FRONT : SDL_GPU_CULLMODE_NONE;
    stInfo.rasterizer_state.enable_depth_clip = true;
    stInfo.depth_stencil_state.enable_depth_test = p_stKey->ucZFunc != 0;
    stInfo.depth_stencil_state.enable_depth_write = p_stKey->ucZWrite;
    stInfo.depth_stencil_state.compare_op = p_stKey->ucZFunc == GLI_C_lDepthEqual ? SDL_GPU_COMPAREOP_EQUAL
        : p_stKey->ucZFunc == GLI_C_lDepthLessEqual ? SDL_GPU_COMPAREOP_LESS_OR_EQUAL : SDL_GPU_COMPAREOP_ALWAYS;
    stInfo.target_info.color_target_descriptions = &stTarget;
    stInfo.target_info.num_color_targets = 1;
    stInfo.target_info.depth_stencil_format = gs_eDepthFormat;
    stInfo.target_info.has_depth_stencil_target = true;

    gs_a_stPipeline[i].stKey = *p_stKey;
    gs_a_stPipeline[i].p_stPipeline = fn_p_vCheck(SDL_CreateGPUGraphicsPipeline(gs_p_stDevice, &stInfo));
    gs_ulNbPipelines++;
    return gs_a_stPipeline[i].p_stPipeline;
}

static SDL_GPUSampler *fn_p_stGetSampler(const GLI_tdstTextureStage *p_stStage, int lMipFilter)
{
    unsigned char bClampU = p_stStage->lAddressU == GLI_C_lAddressClamp, bClampV = p_stStage->lAddressV == GLI_C_lAddressClamp;
    SDL_GPUSampler **pp_stSampler = &gs_a_p_stSampler[bClampU][bClampV][lMipFilter];
    SDL_GPUSamplerCreateInfo stInfo = { 0 };

    if (*pp_stSampler == NULL)
    {
        stInfo.min_filter = stInfo.mag_filter = SDL_GPU_FILTER_LINEAR;
        stInfo.mipmap_mode = lMipFilter == GLI_C_lMipLinear ? SDL_GPU_SAMPLERMIPMAPMODE_LINEAR : SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
        stInfo.address_mode_u = bClampU ? SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE : SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
        stInfo.address_mode_v = bClampV ? SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE : SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
        stInfo.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
        stInfo.max_lod = lMipFilter == GLI_C_lMipNone ? 0.0f : 1000.0f;
        *pp_stSampler = fn_p_vCheck(SDL_CreateGPUSampler(gs_p_stDevice, &stInfo));
    }
    return *pp_stSampler;
}

/* the open copy pass */
static SDL_GPUCopyPass *fn_p_stCopy(void)
{
    if (gs_p_stCopyPass == NULL)
    {
        gs_p_stCommandBuffer = fn_p_vCheck(SDL_AcquireGPUCommandBuffer(gs_p_stDevice));
        gs_p_stCopyPass = SDL_BeginGPUCopyPass(gs_p_stCommandBuffer);
    }
    return gs_p_stCopyPass;
}

static void fn_vGrowBuffer(SDL_GPUBuffer **pp_stBuffer, Uint32 *p_ulSize, Uint32 ulNeeded, SDL_GPUBufferUsageFlags ulUsage)
{
    SDL_GPUBufferCreateInfo stInfo = { 0 };

    if (*p_ulSize < ulNeeded)
    {
        SDL_ReleaseGPUBuffer(gs_p_stDevice, *pp_stBuffer);
        stInfo.usage = ulUsage;
        stInfo.size = *p_ulSize = ulNeeded * 2;
        *pp_stBuffer = fn_p_vCheck(SDL_CreateGPUBuffer(gs_p_stDevice, &stInfo));
    }
}

static void fn_vCopyVertices(void)
{
    Uint32 ulVertices = gs_stVertices.ulNumber * sizeof(tdstVertex), ulIndices = gs_stIndices.ulNumber * sizeof(Uint32);
    SDL_GPUTransferBufferCreateInfo stInfo = { 0 };
    SDL_GPUTransferBufferLocation stFrom = { 0 };
    SDL_GPUBufferRegion stTo = { 0 };
    const tdstKeep *p_stKeep = gs_stKeeps.d_vData;
    Uint32 i;
    char *p_c;

    if (ulVertices + ulIndices == 0)
        return;
    fn_vGrowBuffer(&gs_p_stVertexBuffer, &gs_ulVertexSize, ulVertices, SDL_GPU_BUFFERUSAGE_VERTEX);
    fn_vGrowBuffer(&gs_p_stIndexBuffer, &gs_ulIndexSize, ulIndices, SDL_GPU_BUFFERUSAGE_INDEX);
    if (gs_ulTransferSize < ulVertices + ulIndices)
    {
        SDL_ReleaseGPUTransferBuffer(gs_p_stDevice, gs_p_stTransfer);
        stInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
        stInfo.size = gs_ulTransferSize = (ulVertices + ulIndices) * 2;
        gs_p_stTransfer = fn_p_vCheck(SDL_CreateGPUTransferBuffer(gs_p_stDevice, &stInfo));
    }
    p_c = fn_p_vCheck(SDL_MapGPUTransferBuffer(gs_p_stDevice, gs_p_stTransfer, true));
    memcpy(p_c, gs_stVertices.d_vData, ulVertices);
    memcpy(p_c + ulVertices, gs_stIndices.d_vData, ulIndices);
    SDL_UnmapGPUTransferBuffer(gs_p_stDevice, gs_p_stTransfer);

    stFrom.transfer_buffer = gs_p_stTransfer;
    if (ulVertices != 0)
    {
        stTo.buffer = gs_p_stVertexBuffer;
        stTo.size = ulVertices;
        SDL_UploadToGPUBuffer(fn_p_stCopy(), &stFrom, &stTo, true);
    }
    if (ulIndices != 0)
    {
        stFrom.offset = ulVertices;
        stTo.buffer = gs_p_stIndexBuffer;
        stTo.size = ulIndices;
        SDL_UploadToGPUBuffer(fn_p_stCopy(), &stFrom, &stTo, true);
    }
    for (i = 0; i < gs_stKeeps.ulNumber; i++, p_stKeep++)
    {
        stFrom.offset = p_stKeep->ulFrom * sizeof(tdstVertex);
        stTo.buffer = p_stKeep->p_stBuffer;
        stTo.offset = p_stKeep->ulTo * sizeof(tdstVertex);
        stTo.size = p_stKeep->ulNumber * sizeof(tdstVertex);
        SDL_UploadToGPUBuffer(fn_p_stCopy(), &stFrom, &stTo, false);
    }
}

static void fn_vDrawCommand(SDL_GPURenderPass *p_stPass, const tdstCommand *p_stCommand, const tdstDrawState *p_stState)
{
    const float *a4_x = p_stState->stVertex.a4_xViewport;
    SDL_GPUViewport stViewport = { 0 };
    SDL_GPUBufferBinding stBinding = { 0 };

    stViewport.x = a4_x[0];
    stViewport.y = a4_x[1];
    stViewport.w = a4_x[2];
    stViewport.h = a4_x[3];
    stViewport.max_depth = 1.0f;
    SDL_SetGPUViewport(p_stPass, &stViewport);
    SDL_BindGPUGraphicsPipeline(p_stPass, fn_p_stGetPipeline(&p_stState->stKey));
    stBinding.buffer = p_stCommand->p_stVertices != NULL ? p_stCommand->p_stVertices : gs_p_stVertexBuffer;
    SDL_BindGPUVertexBuffers(p_stPass, 0, &stBinding, 1);
    stBinding.buffer = gs_p_stIndexBuffer;
    SDL_BindGPUIndexBuffer(p_stPass, &stBinding, SDL_GPU_INDEXELEMENTSIZE_32BIT);
    SDL_BindGPUFragmentSamplers(p_stPass, 0, p_stState->a2_stTexture, 2);
    SDL_PushGPUVertexUniformData(gs_p_stCommandBuffer, 0, &p_stState->stVertex, sizeof(p_stState->stVertex));
    SDL_PushGPUVertexUniformData(gs_p_stCommandBuffer, 1, p_stState->a8_stLight, sizeof(p_stState->a8_stLight));
    SDL_PushGPUFragmentUniformData(gs_p_stCommandBuffer, 0, &p_stState->stPixel, sizeof(p_stState->stPixel));
    SDL_DrawGPUIndexedPrimitives(p_stPass, p_stCommand->ulNumber, 1, p_stCommand->ulFirst, 0, 0);
}

/*------------------------------------------------ between two frames ------------------------------------------------*/

/* A screen that is faster than the game shows pictures between the last two frames: the draws of the newer one, each on its way from
   where its like was in the frame before. The game and its clock know nothing of it. */

static float fn_xDistance(const float *a3_xA, const float *a3_xB)
{
    float xX = a3_xA[0] - a3_xB[0], xY = a3_xA[1] - a3_xB[1], xZ = a3_xA[2] - a3_xB[2];

    return SDL_sqrtf(xX * xX + xY * xY + xZ * xZ);
}

static void fn_vMix(float *d_xDest, const float *d_xBefore, const float *d_xNow, int lNumber)
{
    int i;

    for (i = 0; i < lNumber; i++)
        d_xDest[i] = d_xBefore[i] == d_xNow[i] ? d_xNow[i] : d_xBefore[i] + (d_xNow[i] - d_xBefore[i]) * gs_xPart;
}

/* turned by less than about 60 degrees; two lengths of nothing are alike */
static unsigned char fn_bAlike(const GLI_tdstDrawMatrix *p_stA, const GLI_tdstDrawMatrix *p_stB)
{
    static const float c_a3_xZero[3] = { 0.0f, 0.0f, 0.0f };
    const float *a4_xA, *a4_xB;
    int i;

    for (i = 0; i < 3; i++)
    {
        a4_xA = p_stA->a4_a4_f[i];
        a4_xB = p_stB->a4_a4_f[i];
        if (fn_xDistance(a4_xA, a4_xB) > SDL_max(fn_xDistance(a4_xA, c_a3_xZero), fn_xDistance(a4_xB, c_a3_xZero)))
            return 0;
    }
    return 1;
}

/* where the camera stands: the view brings it to the origin */
static void fn_vCameraPosition(float *a3_xDest, const GLI_tdstDrawMatrix *p_stView)
{
    int i;

    for (i = 0; i < 3; i++)
        a3_xDest[i] = -(p_stView->a4_a4_f[3][0] * p_stView->a4_a4_f[i][0] + p_stView->a4_a4_f[3][1] * p_stView->a4_a4_f[i][1] + p_stView->a4_a4_f[3][2] * p_stView->a4_a4_f[i][2]);
}

static Uint32 fn_ulHead(const tdstCommand *p_stCommand, const tdstDrawState *p_stState)
{
    const void *p_v = p_stCommand->p_vSource != NULL ? p_stCommand->p_vSource : p_stState->a2_stTexture[0].texture;

    return (Uint32)((((size_t)p_v >> 4) ^ ((size_t)p_v >> 14)) + p_stCommand->lPass + p_stCommand->ulNumber) % C_ulNbHeads;
}

/* the same draw of the frame before: of several the nearest */
static void fn_vFindBefore(tdstPair *p_stPair, const tdstCommand *p_stCommand, const tdstDrawState *p_stState, Uint32 *a_ulHead, Uint32 *d_ulNext)
{
    const tdstCommand *p_stBefore;
    const tdstDrawState *p_stStateBefore;
    Uint32 *p_ulLink, *p_ulBest = NULL;
    float xDistance, xBest = 0.0f;

    for (p_ulLink = &a_ulHead[fn_ulHead(p_stCommand, p_stState)]; *p_ulLink != C_ulNone; p_ulLink = &d_ulNext[*p_ulLink])
    {
        p_stBefore = (tdstCommand *)gs_stCommandsBefore.d_vData + *p_ulLink;
        p_stStateBefore = (tdstDrawState *)gs_stStatesBefore.d_vData + p_stBefore->ulState;
        if (p_stBefore->p_vSource != p_stCommand->p_vSource || p_stBefore->lPass != p_stCommand->lPass || p_stBefore->ulNumber != p_stCommand->ulNumber
            || p_stStateBefore->a2_stTexture[0].texture != p_stState->a2_stTexture[0].texture || p_stStateBefore->stKey.ucStrip != p_stState->stKey.ucStrip
            || memcmp(p_stStateBefore->stVertex.a4_xViewport, p_stState->stVertex.a4_xViewport, sizeof(p_stState->stVertex.a4_xViewport)))
            continue;
        xDistance = fn_xDistance(p_stStateBefore->stVertex.stWorld.a4_a4_f[3], p_stState->stVertex.stWorld.a4_a4_f[3]);
        if (p_ulBest == NULL || xDistance < xBest)
        {
            p_ulBest = p_ulLink;
            xBest = xDistance;
        }
    }
    if (p_ulBest == NULL)
        return;
    p_stPair->ulBefore = *p_ulBest;
    *p_ulBest = d_ulNext[*p_ulBest];
    p_stBefore = (tdstCommand *)gs_stCommandsBefore.d_vData + p_stPair->ulBefore;
    p_stStateBefore = (tdstDrawState *)gs_stStatesBefore.d_vData + p_stBefore->ulState;
    p_stPair->bWorld = xBest <= C_xMaxStep && fn_bAlike(&p_stStateBefore->stVertex.stWorld, &p_stState->stVertex.stWorld);
    p_stPair->bVertices = p_stPair->bWorld && p_stCommand->p_stVertices == NULL && p_stBefore->p_stVertices == NULL && p_stBefore->ulNbVertices == p_stCommand->ulNbVertices;
}

/* the camera of a draw, known by its matrices and its viewport */
static Uint32 fn_ulFindCamera(const tdstDrawState *p_stState, Uint32 ulLast)
{
    tdstCameraPair *p_stCamera;
    Uint32 i;

    for (i = 0; i <= gs_stCameras.ulNumber; i++)
    {
        Uint32 ulCamera = i == 0 ? ulLast : i - 1;

        if (ulCamera >= gs_stCameras.ulNumber)
            continue;
        p_stCamera = (tdstCameraPair *)gs_stCameras.d_vData + ulCamera;
        if (!memcmp(&p_stCamera->stView, &p_stState->stVertex.stView, sizeof(p_stCamera->stView))
            && !memcmp(&p_stCamera->stProjection, &p_stState->stVertex.stProjection, sizeof(p_stCamera->stProjection))
            && !memcmp(p_stCamera->a4_xViewport, p_stState->stVertex.a4_xViewport, sizeof(p_stCamera->a4_xViewport)))
            return ulCamera;
    }
    p_stCamera = fn_p_vAdd(&gs_stCameras, 1, sizeof(tdstCameraPair));
    p_stCamera->stView = p_stCamera->stViewBefore = p_stState->stVertex.stView;
    p_stCamera->stProjection = p_stCamera->stProjectionBefore = p_stState->stVertex.stProjection;
    memcpy(p_stCamera->a4_xViewport, p_stState->stVertex.a4_xViewport, sizeof(p_stCamera->a4_xViewport));
    p_stCamera->bFound = 0;
    return gs_stCameras.ulNumber - 1;
}

/* finds for every draw of the frame its like in the one before */
static void fn_vPair(void)
{
    static tdstArray s_stNext;
    Uint32 a_ulHead[C_ulNbHeads];
    const tdstCommand *p_stCommand = gs_stCommandsBefore.d_vData;
    const tdstDrawState *p_stState, *p_stStateBefore;
    tdstCameraPair *p_stCamera;
    tdstPair *p_stPair;
    float a3_xA[3], a3_xB[3];
    Uint32 *d_ulNext, ulHead, ulCamera = 0, i;

    memset(a_ulHead, 0xFF, sizeof(a_ulHead));
    s_stNext.ulNumber = 0;
    d_ulNext = fn_p_vAdd(&s_stNext, gs_stCommandsBefore.ulNumber, sizeof(Uint32));
    for (i = gs_stCommandsBefore.ulNumber; i-- > 0;)
    {
        p_stState = (tdstDrawState *)gs_stStatesBefore.d_vData + p_stCommand[i].ulState;
        if (p_stCommand[i].eType != E_Draw || p_stState->stVertex.a4_lFlags[0])
            continue;
        ulHead = fn_ulHead(&p_stCommand[i], p_stState);
        d_ulNext[i] = a_ulHead[ulHead];
        a_ulHead[ulHead] = i;
    }

    gs_stPairs.ulNumber = gs_stCameras.ulNumber = 0;
    p_stPair = fn_p_vAdd(&gs_stPairs, gs_stCommands.ulNumber, sizeof(tdstPair));
    p_stCommand = gs_stCommands.d_vData;
    for (i = 0; i < gs_stCommands.ulNumber; i++, p_stPair++, p_stCommand++)
    {
        p_stPair->ulBefore = p_stPair->ulCamera = C_ulNone;
        p_stPair->bWorld = p_stPair->bVertices = 0;
        p_stState = (tdstDrawState *)gs_stStates.d_vData + p_stCommand->ulState;
        if (p_stCommand->eType != E_Draw || p_stState->stVertex.a4_lFlags[0])
            continue;
        fn_vFindBefore(p_stPair, p_stCommand, p_stState, a_ulHead, d_ulNext);
        p_stPair->ulCamera = ulCamera = fn_ulFindCamera(p_stState, ulCamera);
        p_stCamera = (tdstCameraPair *)gs_stCameras.d_vData + ulCamera;
        if (p_stPair->ulBefore == C_ulNone || p_stCommand->p_vSource == NULL || p_stCamera->bFound)
            continue;
        p_stCamera->bFound = 1;
        p_stStateBefore = (tdstDrawState *)gs_stStatesBefore.d_vData + ((tdstCommand *)gs_stCommandsBefore.d_vData)[p_stPair->ulBefore].ulState;
        fn_vCameraPosition(a3_xA, &p_stStateBefore->stVertex.stView);
        fn_vCameraPosition(a3_xB, &p_stState->stVertex.stView);
        if (fn_xDistance(a3_xA, a3_xB) <= C_xMaxStep && fn_bAlike(&p_stStateBefore->stVertex.stView, &p_stState->stVertex.stView))
        {
            p_stCamera->stViewBefore = p_stStateBefore->stVertex.stView;
            p_stCamera->stProjectionBefore = p_stStateBefore->stVertex.stProjection;
        }
    }
}

/* the vertices of the frame, moved for this picture, to the card */
static void fn_vCopyMovedVertices(void)
{
    const tdstCommand *p_stCommand = gs_stCommands.d_vData;
    const tdstPair *p_stPair = gs_stPairs.d_vData;
    const tdstVertex *p_stBefore, *p_stNow;
    SDL_GPUTransferBufferLocation stFrom = { 0 };
    SDL_GPUBufferRegion stTo = { 0 };
    tdstVertex *d_stVertex, *p_stDest;
    Uint32 i, j, ulGroup;

    if (gs_stVertices.ulNumber == 0)
        return;
    d_stVertex = fn_p_vCheck(SDL_MapGPUTransferBuffer(gs_p_stDevice, gs_p_stTransfer, true));
    memcpy(d_stVertex, gs_stVertices.d_vData, gs_stVertices.ulNumber * sizeof(tdstVertex));
    for (i = 0; i < gs_stCommands.ulNumber; i++, p_stCommand++, p_stPair++)
    {
        if (!p_stPair->bVertices)
            continue;
        p_stBefore = (tdstVertex *)gs_stVerticesBefore.d_vData + ((tdstCommand *)gs_stCommandsBefore.d_vData)[p_stPair->ulBefore].ulFirstVertex;
        p_stNow = (tdstVertex *)gs_stVertices.d_vData + p_stCommand->ulFirstVertex;
        p_stDest = d_stVertex + p_stCommand->ulFirstVertex;
        ulGroup = p_stCommand->p_vSource == NULL && p_stCommand->ulNbVertices % 4 == 0 ? 4 : p_stCommand->ulNbVertices;
        for (j = 0; j < p_stCommand->ulNbVertices; j++)
        {
            /* sprites come and go: another one in the place of the last is farther away */
            if (j % ulGroup == 0 && fn_xDistance(&p_stBefore[j].xX, &p_stNow[j].xX) > (p_stCommand->p_vSource == NULL ? 1.0f : C_xMaxStep))
            {
                j += ulGroup - 1;
                continue;
            }
            fn_vMix(&p_stDest[j].xX, &p_stBefore[j].xX, &p_stNow[j].xX, 3);
            fn_vMix(&p_stDest[j].stNormal.xX, &p_stBefore[j].stNormal.xX, &p_stNow[j].stNormal.xX, 3);
        }
    }
    SDL_UnmapGPUTransferBuffer(gs_p_stDevice, gs_p_stTransfer);
    stFrom.transfer_buffer = gs_p_stTransfer;
    stTo.buffer = gs_p_stVertexBuffer;
    stTo.size = gs_stVertices.ulNumber * sizeof(tdstVertex);
    SDL_UploadToGPUBuffer(fn_p_stCopy(), &stFrom, &stTo, true);
}

static void fn_vMoveState(tdstDrawState *p_stState, const tdstPair *p_stPair)
{
    const tdstCameraPair *p_stCamera;
    const tdstVertexConstants *p_stBefore;
    GLI_tdstDrawMatrix stNow;
    int i, j;

    if (p_stPair->ulCamera == C_ulNone)
        return;
    p_stCamera = (tdstCameraPair *)gs_stCameras.d_vData + p_stPair->ulCamera;
    fn_vMix(p_stState->stVertex.stView.a4_a4_f[0], p_stCamera->stViewBefore.a4_a4_f[0], p_stCamera->stView.a4_a4_f[0], 16);
    fn_vMix(p_stState->stVertex.stProjection.a4_a4_f[0], p_stCamera->stProjectionBefore.a4_a4_f[0], p_stCamera->stProjection.a4_a4_f[0], 16);
    if (!p_stPair->bWorld)
        return;
    p_stBefore = &((tdstDrawState *)gs_stStatesBefore.d_vData)[((tdstCommand *)gs_stCommandsBefore.d_vData)[p_stPair->ulBefore].ulState].stVertex;
    stNow = p_stState->stVertex.stWorld;
    fn_vMix(p_stState->stVertex.stWorld.a4_a4_f[0], p_stBefore->stWorld.a4_a4_f[0], stNow.a4_a4_f[0], 16);
    stNow = p_stState->stVertex.stNormal;
    fn_vMix(p_stState->stVertex.stNormal.a4_a4_f[0], p_stBefore->stNormal.a4_a4_f[0], stNow.a4_a4_f[0], 16);
    for (i = 0; i < 2; i++)
    {
        if (!(p_stState->stVertex.a4_lTextureFlags[i] & p_stBefore->a4_lTextureFlags[i] & 1))
            continue;
        stNow = p_stState->stVertex.a2_stTexture[i];
        for (j = 0; j < 16; j++)        /* a texture that runs starts again from the other side */
            if (SDL_fabsf(stNow.a4_a4_f[0][j] - p_stBefore->a2_stTexture[i].a4_a4_f[0][j]) > 0.25f)
                break;
        if (j == 16)
            fn_vMix(p_stState->stVertex.a2_stTexture[i].a4_a4_f[0], p_stBefore->a2_stTexture[i].a4_a4_f[0], stNow.a4_a4_f[0], 16);
    }
}

/* a whole frame that begins with an empty screen can be drawn more than once */
static unsigned char fn_bCanMove(void)
{
    const tdstCommand *p_stCommand = gs_stCommands.d_vData;
    Uint32 i;

    if (gs_bPartOfFrame || gs_stCommandsBefore.ulNumber == 0)
        return 0;
    for (i = 0; i < gs_stCommands.ulNumber && p_stCommand[i].eType == E_Target; i++)
        ;
    return i < gs_stCommands.ulNumber && p_stCommand[i].eType == E_Clear && p_stCommand[i].bColor;
}

/*------------------------------------------------ the frame ------------------------------------------------*/

/* the copies, then the draws; the command buffer stays open for what the caller adds. Can be repeated until fn_vEndFrame */
static void fn_vReplay(void)
{
    static SDL_GPUTexture *s_p_stFirstColor, *s_p_stFirstDepth;
    SDL_GPURenderPass *p_stPass = NULL;
    SDL_GPUColorTargetInfo stColor = { 0 };
    SDL_GPUDepthStencilTargetInfo stDepth = { 0 };
    const tdstCommand *p_stCommand = gs_stCommands.d_vData;
    const tdstDrawState *p_stState;
    tdstDrawState stMoved;
    unsigned char bMove = gs_xPart < 1.0f && fn_bCanMove();
    Uint32 i;

    if (!gs_bCopied)
    {
        fn_vCopyVertices();
        s_p_stFirstColor = gs_p_stColor;
        s_p_stFirstDepth = gs_p_stDepth;
        gs_bCopied = 1;
    }
    gs_p_stColor = s_p_stFirstColor;
    gs_p_stDepth = s_p_stFirstDepth;
    if (bMove)
    {
        if (!gs_bPaired)
            fn_vPair();
        gs_bPaired = 1;
        fn_vCopyMovedVertices();
    }
    fn_p_stCopy();
    SDL_EndGPUCopyPass(gs_p_stCopyPass);
    gs_p_stCopyPass = NULL;

    stDepth.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE;
    stDepth.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE;
    stDepth.clear_depth = 1.0f;
    for (i = 0; i < gs_stCommands.ulNumber; i++, p_stCommand++)
    {
        if (p_stCommand->eType != E_Draw && p_stPass != NULL)
        {
            SDL_EndGPURenderPass(p_stPass);
            p_stPass = NULL;
        }
        if (p_stCommand->eType == E_Target)
        {
            gs_p_stColor = p_stCommand->p_stColor;
            gs_p_stDepth = p_stCommand->p_stDepth;
        }
        else
        {
            if (p_stPass == NULL)
            {
                unsigned char bClear = p_stCommand->eType == E_Clear;

                stColor.texture = gs_p_stColor;
                stColor.load_op = bClear && p_stCommand->bColor ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
                stColor.clear_color = p_stCommand->stColor;
                stDepth.texture = gs_p_stDepth;
                stDepth.load_op = bClear && p_stCommand->bDepth ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
                p_stPass = SDL_BeginGPURenderPass(gs_p_stCommandBuffer, &stColor, 1, &stDepth);
            }
            if (p_stCommand->eType == E_Draw)
            {
                p_stState = (tdstDrawState *)gs_stStates.d_vData + p_stCommand->ulState;
                if (bMove)
                {
                    stMoved = *p_stState;
                    fn_vMoveState(&stMoved, (tdstPair *)gs_stPairs.d_vData + i);
                    p_stState = &stMoved;
                }
                fn_vDrawCommand(p_stPass, p_stCommand, p_stState);
            }
        }
    }
    if (p_stPass != NULL)
        SDL_EndGPURenderPass(p_stPass);
}

static void fn_vSwap(tdstArray *p_stA, tdstArray *p_stB)
{
    tdstArray stA = *p_stA;

    *p_stA = *p_stB;
    *p_stB = stA;
}

/* bWhole: the picture is complete, the next one may start from it */
static void fn_vEndFrame(unsigned char bWhole)
{
    gs_stCommandsBefore.ulNumber = 0;
    if (bWhole && !gs_bPartOfFrame && GLI_g_ucInterpolation)
    {
        fn_vSwap(&gs_stVertices, &gs_stVerticesBefore);
        fn_vSwap(&gs_stStates, &gs_stStatesBefore);
        fn_vSwap(&gs_stCommands, &gs_stCommandsBefore);
    }
    gs_bPartOfFrame = !bWhole;
    gs_bCopied = gs_bPaired = 0;
    gs_stVertices.ulNumber = gs_stIndices.ulNumber = gs_stStates.ulNumber = gs_stCommands.ulNumber = gs_stKeeps.ulNumber = 0;
    gs_ulFrame++;
}

static void fn_vSubmit(void)
{
    if (gs_stCommands.ulNumber == 0 && gs_p_stCopyPass == NULL)
        return;
    gs_xPart = 1.0f;
    fn_vReplay();
    fn_vEndFrame(0);
    if (!SDL_SubmitGPUCommandBuffer(gs_p_stCommandBuffer))
        fn_vFatal();
    gs_p_stCommandBuffer = NULL;
}

/*------------------------------------------------ draws ------------------------------------------------*/

/* normals go through the inverse of the matrix, transposed */
static void fn_vNormalMatrix(GLI_tdstDrawMatrix *p_stDest, const GLI_tdstDrawMatrix *p_stSrc)
{
    const float (*m)[4] = p_stSrc->a4_a4_f;
    float xDet;
    int i, j;

    memset(p_stDest, 0, sizeof(*p_stDest));
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            p_stDest->a4_a4_f[i][j] = (double)m[(i + 1) % 3][(j + 1) % 3] * m[(i + 2) % 3][(j + 2) % 3] - (double)m[(i + 1) % 3][(j + 2) % 3] * m[(i + 2) % 3][(j + 1) % 3];
    xDet = (double)m[0][0] * p_stDest->a4_a4_f[0][0] + (double)m[0][1] * p_stDest->a4_a4_f[0][1] + (double)m[0][2] * p_stDest->a4_a4_f[0][2];
    if (xDet != 0.0f)
        for (i = 0; i < 3; i++)
            for (j = 0; j < 3; j++)
                p_stDest->a4_a4_f[i][j] /= xDet;
}

static void fn_vColor(float *a4_x, unsigned int ulColor)
{
    a4_x[0] = (double)((ulColor >> 16) & 0xFF) / 255.0f;
    a4_x[1] = (double)((ulColor >> 8) & 0xFF) / 255.0f;
    a4_x[2] = (double)(ulColor & 0xFF) / 255.0f;
    a4_x[3] = (double)((ulColor >> 24) & 0xFF) / 255.0f;
}

/* texture x diffuse, in either order */
static unsigned char fn_bModulate(const Sint32 *a3_lStage)
{
    return a3_lStage[0] == GLI_C_lOpModulate && ((a3_lStage[1] == GLI_C_lArgTexture && a3_lStage[2] == GLI_C_lArgDiffuse)
        || (a3_lStage[1] == GLI_C_lArgDiffuse && a3_lStage[2] == GLI_C_lArgTexture));
}

/* a draw with the state as it is now; p_stVertices as in tdstCommand */
static void fn_vAddDraw(const tdstCommand *p_stSource, Uint32 ulFirst, Uint32 ulNumber, unsigned char bStrip, unsigned char bScreen, unsigned char bColor)
{
    const GLI_tdstRenderStates *p_stRS = &GLI_g_stRenderStates;
    tdstDrawState stState, *p_stLast;
    tdstCommand *p_stCommand;
    int i;

    memset(&stState, 0, sizeof(stState));       /* states are compared as a whole */
    stState.stVertex.a4_xViewport[0] = (float)gs_stViewport.x;
    stState.stVertex.a4_xViewport[1] = (float)gs_stViewport.y;
    stState.stVertex.a4_xViewport[2] = (float)gs_stViewport.w;
    stState.stVertex.a4_xViewport[3] = (float)gs_stViewport.h;
    stState.stVertex.a4_lFlags[0] = bScreen;
    stState.stVertex.a4_lFlags[1] = bColor;
    if (!bScreen)
    {
        stState.stVertex.stWorld = p_stRS->stWorld;
        stState.stVertex.stView = p_stRS->stView;
        stState.stVertex.stProjection = p_stRS->stProjection;
        fn_vNormalMatrix(&stState.stVertex.stNormal, &p_stRS->stWorld);
        stState.stVertex.a4_lFlags[2] = p_stRS->lLighting != 0;
        stState.stVertex.a4_lFlags[3] = p_stRS->lNormalizeNormals != 0;
        if (p_stRS->lLighting)
        {
            stState.stVertex.stMaterial = GLI_g_stDeviceMaterial;
            fn_vColor(&stState.stVertex.stAmbient.xR, p_stRS->ulAmbientColor);
            stState.stVertex.a4_lTextureFlags[2] = p_stRS->lNbLights;
            memcpy(stState.a8_stLight, p_stRS->a8_stLight, p_stRS->lNbLights * sizeof(GLI_tdstDeviceLight));
        }
        if (p_stRS->lFog)
        {
            stState.stVertex.a4_xFog[0] = p_stRS->xFogStart;
            stState.stVertex.a4_xFog[1] = p_stRS->xFogEnd;
            stState.stVertex.a4_lTextureFlags[3] = 1;
            fn_vColor(stState.stPixel.a4_xFogColor, p_stRS->ulFogColor);
        }
    }
    stState.stPixel.a4_xAlphaLimit[0] = p_stRS->lAlphaTest ? 191.5f / 255.0f : -1.0f;

    for (i = 0; i < 2; i++)
    {
        const GLI_tdstTextureStage *p_stStage = &GLI_g_a2_stTextureStage[i];
        unsigned char bOn = GLI_g_a2_stTextureStage[0].lColorOp != GLI_C_lOpOff && p_stStage->lColorOp != GLI_C_lOpOff;

        stState.a2_stTexture[i].texture = bOn && p_stStage->p_vTexture != NULL ? p_stStage->p_vTexture : gs_p_stWhite;
        stState.a2_stTexture[i].sampler = fn_p_stGetSampler(p_stStage, i == 0 ? p_stRS->lMipFilter : GLI_C_lMipNone);
        stState.stPixel.a2_a4_lColor[i][0] = stState.stPixel.a2_a4_lAlpha[i][0] = GLI_C_lOpOff;
        if (!bOn)
            continue;
        stState.stPixel.a2_a4_lColor[i][0] = p_stStage->lColorOp;
        stState.stPixel.a2_a4_lColor[i][1] = p_stStage->lColorArg1;
        stState.stPixel.a2_a4_lColor[i][2] = p_stStage->lColorArg2;
        stState.stPixel.a2_a4_lAlpha[i][0] = p_stStage->lAlphaOp;
        stState.stPixel.a2_a4_lAlpha[i][1] = p_stStage->lAlphaArg1;
        stState.stPixel.a2_a4_lAlpha[i][2] = p_stStage->lAlphaArg2;
        if (bScreen)
            continue;
        if (p_stStage->lTransform)
        {
            stState.stVertex.a4_lTextureFlags[i] |= 1;
            stState.stVertex.a2_stTexture[i] = p_stStage->stMatrix;
        }
        if (p_stStage->lCoordinate == GLI_C_lCameraNormal)
            stState.stVertex.a4_lTextureFlags[i] |= 2;
    }

    if (p_stRS->lAlphaBlend)
    {
        stState.stKey.ucSrcBlend = (Uint8)p_stRS->lSrcBlend;
        stState.stKey.ucDstBlend = (Uint8)p_stRS->lDstBlend;
    }
    if (p_stRS->lZTest)
    {
        stState.stKey.ucZFunc = (Uint8)p_stRS->lZFunc;
        stState.stKey.ucZWrite = p_stRS->lZWriteEnable != 0;
    }
    stState.stKey.ucCullMode = (Uint8)p_stRS->lCullMode;
    stState.stKey.ucStrip = bStrip;
    if (!p_stRS->lAlphaTest && stState.stPixel.a2_a4_lColor[1][0] == GLI_C_lOpOff)
        stState.stKey.ucPixelShader = fn_bModulate(stState.stPixel.a2_a4_lColor[0]) && fn_bModulate(stState.stPixel.a2_a4_lAlpha[0])
            ? C_ucPixelModulate : C_ucPixelOneStage;

    p_stLast = gs_stStates.ulNumber ? (tdstDrawState *)gs_stStates.d_vData + gs_stStates.ulNumber - 1 : NULL;
    if (p_stLast == NULL || memcmp(p_stLast, &stState, sizeof(stState)))
        *(tdstDrawState *)fn_p_vAdd(&gs_stStates, 1, sizeof(tdstDrawState)) = stState;
    else if (!bStrip)
    {
        p_stCommand = (tdstCommand *)gs_stCommands.d_vData + gs_stCommands.ulNumber - 1;
        if (p_stCommand->eType == E_Draw && p_stCommand->p_stVertices == p_stSource->p_stVertices && p_stCommand->ulFirst + p_stCommand->ulNumber == ulFirst)
        {
            p_stCommand->ulNumber += ulNumber;
            if (p_stCommand->ulFirstVertex + p_stCommand->ulNbVertices == p_stSource->ulFirstVertex)
                p_stCommand->ulNbVertices += p_stSource->ulNbVertices;
            return;
        }
    }
    p_stCommand = fn_p_vAdd(&gs_stCommands, 1, sizeof(tdstCommand));
    *p_stCommand = *p_stSource;
    p_stCommand->eType = E_Draw;
    p_stCommand->ulState = gs_stStates.ulNumber - 1;
    p_stCommand->ulFirst = ulFirst;
    p_stCommand->ulNumber = ulNumber;
}

static unsigned char gs_bElementColor;
static tdstCommand gs_stElement;     /* what its draws have in common */

void GLI_fn_vInitKeptVertices(GLI_tdstElementBuffers *p_stBuffers)
{
    p_stBuffers->ulChange = 0;
    memset(p_stBuffers->a5_stKept, 0, sizeof(p_stBuffers->a5_stKept));
}

void GLI_fn_vReleaseKeptVertices(GLI_tdstElementBuffers *p_stBuffers)
{
    tdstPage *p_stPage;
    int i;

    for (i = 0; i < 5; i++)
    {
        if (p_stBuffers->a5_stKept[i].lPage == 0 || p_stBuffers->a5_stKept[i].lPage > (int)gs_stPages.ulNumber)
            continue;
        p_stPage = (tdstPage *)gs_stPages.d_vData + p_stBuffers->a5_stKept[i].lPage - 1;
        p_stPage->ulReleased += p_stBuffers->lNbVertices;
        if (p_stPage->ulReleased == p_stPage->ulUsed)
        {
            p_stPage->ulReleased = p_stPage->ulUsed = 0;
            p_stPage->ulFrame = gs_ulFrame;
        }
        p_stBuffers->a5_stKept[i].lPage = 0;
    }
}

/* a place on the card for the vertices of a layer */
static void fn_vFindPlace(GLI_tdstKeptVertices *p_stKept, Uint32 ulNumber)
{
    SDL_GPUBufferCreateInfo stInfo = { 0 };
    tdstPage *p_stPage = gs_stPages.d_vData;
    Uint32 i;

    for (i = 0; i < gs_stPages.ulNumber; i++, p_stPage++)
        if (p_stPage->ulFrame != gs_ulFrame && p_stPage->ulUsed + ulNumber <= p_stPage->ulSize)
            break;
    if (i == gs_stPages.ulNumber)
    {
        p_stPage = fn_p_vAdd(&gs_stPages, 1, sizeof(tdstPage));
        memset(p_stPage, 0, sizeof(*p_stPage));
        p_stPage->ulSize = SDL_max(ulNumber, C_ulPageSize);
        stInfo.usage = SDL_GPU_BUFFERUSAGE_VERTEX;
        stInfo.size = p_stPage->ulSize * sizeof(tdstVertex);
        p_stPage->p_stBuffer = fn_p_vCheck(SDL_CreateGPUBuffer(gs_p_stDevice, &stInfo));
    }
    p_stKept->lPage = i + 1;
    p_stKept->lFirst = p_stPage->ulUsed;
    p_stPage->ulUsed += ulNumber;
}

/* the vertices of an element with the colours of a layer, for the draws that follow; the state has to be set. Gives the first */
int GLI_fn_lAddElement(GLI_tdstElementBuffers *p_stBuffers, int lPass)
{
    int lStride = p_stBuffers->ulVertexSize / sizeof(float);
    int lNbSets = (p_stBuffers->ulVertexFormat >> 8) & 0xF;
    const float *p_xIn = p_stBuffers->d_xVertex + p_stBuffers->lFirstVertex * lStride;
    const unsigned int *p_ulColor = p_stBuffers->a5_d_ulColor[lPass];
    int lColor = p_stBuffers->ulVertexFormat & 0x40 ? 6 : -1;
    GLI_tdstKeptVertices *p_stKept = &p_stBuffers->a5_stKept[lPass];
    int lFirst;
    tdstVertex *p_stOut;
    tdstKeep *p_stKeep;
    int a2_lUV[2], i, j;

    for (j = 0; j < 2; j++)
        a2_lUV[j] = GLI_g_a2_stTextureStage[j].lCoordinate >= 0 && GLI_g_a2_stTextureStage[j].lCoordinate < lNbSets
            ? 6 + (lColor > 0) + 2 * GLI_g_a2_stTextureStage[j].lCoordinate : -1;
    if (p_ulColor != NULL)
        p_ulColor += p_stBuffers->lFirstVertex;
    gs_bElementColor = p_ulColor != NULL || lColor > 0;

    memset(&gs_stElement, 0, sizeof(gs_stElement));
    gs_stElement.p_vSource = p_stBuffers;
    gs_stElement.lPass = lPass;
    lFirst = gs_stElement.ulFirstVertex = gs_stVertices.ulNumber;
    if (p_stKept->ulSeen == 0 || p_stKept->ulChange != p_stBuffers->ulChange || memcmp(p_stKept->a2_lUV, a2_lUV, sizeof(a2_lUV)))
    {
        /* new or changed: from the frame's vertices, until it is drawn in another frame without a change */
        p_stKept->ulChange = p_stBuffers->ulChange;
        memcpy(p_stKept->a2_lUV, a2_lUV, sizeof(a2_lUV));
        p_stKept->ulSeen = gs_ulFrame;
        p_stKept->bOnCard = 0;
    }
    else if (p_stKept->bOnCard)
    {
        p_stKept->ulDrawn = gs_ulFrame;
        gs_stElement.p_stVertices = ((tdstPage *)gs_stPages.d_vData)[p_stKept->lPage - 1].p_stBuffer;
        return p_stKept->lFirst;
    }
    else if (p_stKept->ulSeen != gs_ulFrame && p_stKept->ulDrawn != gs_ulFrame && p_stBuffers->lNbVertices > 0)
    {
        if (p_stKept->lPage == 0)
            fn_vFindPlace(p_stKept, p_stBuffers->lNbVertices);
        p_stKeep = fn_p_vAdd(&gs_stKeeps, 1, sizeof(tdstKeep));
        p_stKeep->p_stBuffer = ((tdstPage *)gs_stPages.d_vData)[p_stKept->lPage - 1].p_stBuffer;
        p_stKeep->ulFrom = lFirst;
        p_stKeep->ulTo = p_stKept->lFirst;
        p_stKeep->ulNumber = p_stBuffers->lNbVertices;
        p_stKept->bOnCard = 1;
    }

    gs_stElement.ulNbVertices = p_stBuffers->lNbVertices;
    p_stOut = fn_p_vAdd(&gs_stVertices, p_stBuffers->lNbVertices, sizeof(tdstVertex));
    for (i = 0; i < p_stBuffers->lNbVertices; i++, p_xIn += lStride, p_stOut++)
    {
        p_stOut->xX = p_xIn[0];
        p_stOut->xY = p_xIn[1];
        p_stOut->xZ = p_xIn[2];
        p_stOut->xRHW = 1.0f;
        memcpy(&p_stOut->stNormal, p_xIn + 3, sizeof(p_stOut->stNormal));
        if (p_ulColor != NULL)
            p_stOut->ulColor = (Uint32)p_ulColor[i];
        else if (lColor > 0)
            memcpy(&p_stOut->ulColor, p_xIn + lColor, sizeof(Uint32));
        else
            p_stOut->ulColor = 0xFFFFFFFF;
        for (j = 0; j < 2; j++)
        {
            p_stOut->a2_a2_xUV[j][0] = a2_lUV[j] < 0 ? 0.0f : p_xIn[a2_lUV[j]];
            p_stOut->a2_a2_xUV[j][1] = a2_lUV[j] < 0 ? 0.0f : p_xIn[a2_lUV[j] + 1];
        }
    }
    return lFirst;
}

void GLI_fn_vDrawElement(int lFirstVertex, const short *d_xIndex, int lNbIndices, unsigned char bStrip)
{
    Uint32 ulFirst = gs_stIndices.ulNumber;
    Uint32 *p_ulIndex;
    int i;

    if (lNbIndices < 3)
        return;
    p_ulIndex = fn_p_vAdd(&gs_stIndices, lNbIndices, sizeof(Uint32));
    for (i = 0; i < lNbIndices; i++)
        p_ulIndex[i] = lFirstVertex + (unsigned short)d_xIndex[i];
    fn_vAddDraw(&gs_stElement, ulFirst, lNbIndices, bStrip, 0, gs_bElementColor);
}

static void fn_vAddQuads(int lNbVertices, unsigned char bQuads, unsigned char bScreen)
{
    static const Uint32 c_a_ulQuad[6] = { 0, 1, 2, 0, 2, 3 };
    Uint32 ulVertex = gs_stVertices.ulNumber - lNbVertices, ulFirst = gs_stIndices.ulNumber;
    int lNbIndices = bQuads ? lNbVertices / 4 * 6 : lNbVertices, i;
    Uint32 *p_ulIndex = fn_p_vAdd(&gs_stIndices, lNbIndices, sizeof(Uint32));
    tdstCommand stSource = { 0 };

    stSource.ulFirstVertex = ulVertex;
    stSource.ulNbVertices = lNbVertices;
    for (i = 0; i < lNbIndices; i++)
        p_ulIndex[i] = ulVertex + (bQuads ? i / 6 * 4 + c_a_ulQuad[i % 6] : i);
    fn_vAddDraw(&stSource, ulFirst, lNbIndices, 0, bScreen, 1);
}

/* triangles, or quads whose corners follow each other around */
void GLI_fn_vDrawSprites(const GLI_tdstSpriteVertex *d_stVertex, int lNbVertices, unsigned char bQuads)
{
    tdstVertex *p_stOut;
    int i;

    if (lNbVertices < 3)
        return;
    p_stOut = fn_p_vAdd(&gs_stVertices, lNbVertices, sizeof(tdstVertex));
    memset(p_stOut, 0, lNbVertices * sizeof(tdstVertex));
    for (i = 0; i < lNbVertices; i++, p_stOut++, d_stVertex++)
    {
        p_stOut->xX = d_stVertex->stPosition.xX;
        p_stOut->xY = d_stVertex->stPosition.xY;
        p_stOut->xZ = d_stVertex->stPosition.xZ;
        p_stOut->xRHW = 1.0f;
        p_stOut->ulColor = (Uint32)d_stVertex->ulColor;
        p_stOut->a2_a2_xUV[0][0] = p_stOut->a2_a2_xUV[1][0] = d_stVertex->xU;
        p_stOut->a2_a2_xUV[0][1] = p_stOut->a2_a2_xUV[1][1] = d_stVertex->xV;
    }
    fn_vAddQuads(lNbVertices, bQuads, 0);
}

/* triangles, or quads, given in pixels of the target */
void GLI_fn_vDrawScreen(const GLI_tdstScreenVertex *d_stVertex, int lNbVertices, unsigned char bQuads)
{
    tdstVertex *p_stOut = fn_p_vAdd(&gs_stVertices, lNbVertices, sizeof(tdstVertex));
    int i;

    memset(p_stOut, 0, lNbVertices * sizeof(tdstVertex));
    for (i = 0; i < lNbVertices; i++, p_stOut++, d_stVertex++)
    {
        p_stOut->xX = d_stVertex->xX;
        p_stOut->xY = d_stVertex->xY;
        p_stOut->xZ = d_stVertex->xZ;
        p_stOut->xRHW = d_stVertex->xRHW;
        p_stOut->ulColor = (Uint32)d_stVertex->ulColor;
        p_stOut->a2_a2_xUV[0][0] = p_stOut->a2_a2_xUV[1][0] = d_stVertex->xU;
        p_stOut->a2_a2_xUV[0][1] = p_stOut->a2_a2_xUV[1][1] = d_stVertex->xV;
    }
    fn_vAddQuads(lNbVertices, bQuads, 1);
}

/* a rectangle that replaces what is there, with a texture or in one colour */
static void fn_vFill(const SDL_Rect *p_stRect, SDL_GPUTexture *p_stTexture, unsigned int ulColor, unsigned char bDepth, unsigned char bColor)
{
    static GLI_tdstRenderStates s_stStates;
    GLI_tdstTextureStage a2_stStage[2];
    GLI_tdstScreenVertex a4_stVertex[4];
    int i;

    s_stStates = GLI_g_stRenderStates;
    memcpy(a2_stStage, GLI_g_a2_stTextureStage, sizeof(a2_stStage));
    GLI_g_stRenderStates.lCullMode = GLI_C_lCullNone;
    GLI_g_stRenderStates.lAlphaTest = 0;
    GLI_g_stRenderStates.lAlphaBlend = !bColor;
    GLI_g_stRenderStates.lSrcBlend = GLI_C_lBlendZero;
    GLI_g_stRenderStates.lDstBlend = GLI_C_lBlendOne;
    GLI_g_stRenderStates.lZTest = GLI_g_stRenderStates.lZWriteEnable = bDepth;
    GLI_g_stRenderStates.lZFunc = GLI_C_lDepthAlways;
    GLI_g_stRenderStates.lMipFilter = GLI_C_lMipNone;
    GLI_M_vSetTextureStage(0, GLI_C_lOpArg1, p_stTexture ? GLI_C_lArgTexture : GLI_C_lArgDiffuse, 0, GLI_C_lOpArg1, GLI_C_lArgDiffuse, 0);
    GLI_g_a2_stTextureStage[0].lAddressU = GLI_g_a2_stTextureStage[0].lAddressV = GLI_C_lAddressClamp;
    GLI_g_a2_stTextureStage[0].p_vTexture = p_stTexture;
    GLI_g_a2_stTextureStage[1].lColorOp = GLI_C_lOpOff;
    for (i = 0; i < 4; i++)
    {
        a4_stVertex[i].xU = i == 1 || i == 2 ? 1.0f : 0.0f;
        a4_stVertex[i].xV = i >= 2 ? 1.0f : 0.0f;
        a4_stVertex[i].xX = p_stRect->x + (double)a4_stVertex[i].xU * p_stRect->w - 0.5f;
        a4_stVertex[i].xY = p_stRect->y + (double)a4_stVertex[i].xV * p_stRect->h - 0.5f;
        a4_stVertex[i].xZ = 1.0f;
        a4_stVertex[i].xRHW = 1.0f;
        a4_stVertex[i].ulColor = ulColor | 0xFF000000;
    }
    GLI_fn_vDrawScreen(a4_stVertex, 4, 1);
    GLI_g_stRenderStates = s_stStates;
    memcpy(GLI_g_a2_stTextureStage, a2_stStage, sizeof(a2_stStage));
}

/* the part of the target in the viewport */
void GLI_fn_vClearTarget(unsigned char bDepth, unsigned char bColor, unsigned int ulColor)
{
    tdstCommand *p_stCommand;

    if (gs_stViewport.x == 0 && gs_stViewport.y == 0 && gs_stViewport.w == gs_lTargetWidth && gs_stViewport.h == gs_lTargetHeight)
    {
        p_stCommand = fn_p_vAdd(&gs_stCommands, 1, sizeof(tdstCommand));
        memset(p_stCommand, 0, sizeof(*p_stCommand));
        p_stCommand->eType = E_Clear;
        p_stCommand->bDepth = bDepth;
        p_stCommand->bColor = bColor;
        fn_vColor(&p_stCommand->stColor.r, ulColor | 0xFF000000);
    }
    else
        fn_vFill(&gs_stViewport, NULL, ulColor, bDepth, bColor);
}

void GLI_fn_vSetViewport(int lLeft, int lTop, int lWidth, int lHeight)
{
    gs_stViewport.x = lLeft;
    gs_stViewport.y = lTop;
    gs_stViewport.w = lWidth;
    gs_stViewport.h = lHeight;
}

/*------------------------------------------------ textures ------------------------------------------------*/

/* without levels: one that can be drawn to, black */
void *GLI_fn_p_vCreateTexture(int lWidth, int lHeight, int lNbLevels)
{
    SDL_GPUTexture *p_stTexture;
    SDL_GPUCommandBuffer *p_stBuffer;
    SDL_GPUColorTargetInfo stColor = { 0 };

    if (lNbLevels > 0)
        return fn_p_stCreate(SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER, lWidth, lHeight, lNbLevels);
    p_stTexture = fn_p_stCreate(SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET, lWidth, lHeight, 1);
    p_stBuffer = fn_p_vCheck(SDL_AcquireGPUCommandBuffer(gs_p_stDevice));
    stColor.texture = p_stTexture;
    stColor.load_op = SDL_GPU_LOADOP_CLEAR;
    stColor.clear_color.a = 1.0f;
    SDL_EndGPURenderPass(SDL_BeginGPURenderPass(p_stBuffer, &stColor, 1, NULL));
    SDL_SubmitGPUCommandBuffer(p_stBuffer);
    return p_stTexture;
}

void GLI_fn_vLoadTexture(void *_p_vTexture, int lWidth, int lHeight, int lNbLevels, GLI_tdePixel ePixel, const void *p_vPixels)
{
    static const SDL_PixelFormat c_a_eFormat[] =    /* by GLI_tdePixel */
    {
        SDL_PIXELFORMAT_XRGB8888, SDL_PIXELFORMAT_ARGB8888, SDL_PIXELFORMAT_BGR24, SDL_PIXELFORMAT_RGB565, SDL_PIXELFORMAT_ARGB1555, SDL_PIXELFORMAT_ARGB4444
    };
    SDL_PixelFormat eFormat = c_a_eFormat[ePixel];
    const Uint8 *p_ucPixels = p_vPixels;
    SDL_GPUTransferBufferCreateInfo stInfo = { 0 };
    SDL_GPUTextureTransferInfo stFrom = { 0 };
    SDL_GPUTextureRegion stTo = { 0 };
    Uint8 *p_ucMapped;
    int i, w, h;

    if (gs_stCommands.ulNumber)     /* what is drawn already has the old picture */
        fn_vSubmit();
    for (i = 0, w = lWidth, h = lHeight; i < lNbLevels; i++, w = SDL_max(w / 2, 1), h = SDL_max(h / 2, 1))
        stInfo.size += w * h * 4;
    stInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    stFrom.transfer_buffer = fn_p_vCheck(SDL_CreateGPUTransferBuffer(gs_p_stDevice, &stInfo));
    p_ucMapped = fn_p_vCheck(SDL_MapGPUTransferBuffer(gs_p_stDevice, stFrom.transfer_buffer, false));
    stTo.texture = _p_vTexture;
    stTo.d = 1;
    for (i = 0, w = lWidth, h = lHeight; i < lNbLevels; i++, w = SDL_max(w / 2, 1), h = SDL_max(h / 2, 1))
    {
        SDL_ConvertPixels(w, h, eFormat, p_ucPixels, w * SDL_BYTESPERPIXEL(eFormat), SDL_PIXELFORMAT_ARGB8888, p_ucMapped + stFrom.offset, w * 4);
        stTo.mip_level = i;
        stTo.w = w;
        stTo.h = h;
        SDL_UploadToGPUTexture(fn_p_stCopy(), &stFrom, &stTo, false);
        p_ucPixels += w * h * SDL_BYTESPERPIXEL(eFormat);
        stFrom.offset += w * h * 4;
    }
    SDL_UnmapGPUTransferBuffer(gs_p_stDevice, stFrom.transfer_buffer);
    SDL_ReleaseGPUTransferBuffer(gs_p_stDevice, stFrom.transfer_buffer);
}

void GLI_fn_vReleaseTexture(void *_p_vTexture)
{
    int i;

    if (_p_vTexture == NULL || gs_p_stDevice == NULL)
        return;
    if (gs_stCommands.ulNumber)
        fn_vSubmit();
    for (i = 0; i < 2; i++)
        if (GLI_g_a2_stTextureStage[i].p_vTexture == _p_vTexture)
            GLI_g_a2_stTextureStage[i].p_vTexture = NULL;
    SDL_ReleaseGPUTexture(gs_p_stDevice, _p_vTexture);
}

void GLI_fn_vSetTarget(void *_p_vTexture, int lWidth, int lHeight)
{
    tdstCommand *p_stCommand;

    if (_p_vTexture != NULL && (gs_lTargetDepthWidth != lWidth || gs_lTargetDepthHeight != lHeight))
    {
        fn_vSubmit();
        SDL_ReleaseGPUTexture(gs_p_stDevice, gs_p_stTargetDepth);
        gs_p_stTargetDepth = fn_p_stCreate(gs_eDepthFormat, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET, lWidth, lHeight, 1);
        gs_lTargetDepthWidth = lWidth;
        gs_lTargetDepthHeight = lHeight;
    }
    p_stCommand = fn_p_vAdd(&gs_stCommands, 1, sizeof(tdstCommand));
    memset(p_stCommand, 0, sizeof(*p_stCommand));
    p_stCommand->eType = E_Target;
    p_stCommand->p_stColor = _p_vTexture ? _p_vTexture : gs_p_stScreen;
    p_stCommand->p_stDepth = _p_vTexture ? gs_p_stTargetDepth : gs_p_stScreenDepth;
    gs_lTargetWidth = _p_vTexture ? lWidth : gs_lScreenWidth;
    gs_lTargetHeight = _p_vTexture ? lHeight : gs_lScreenHeight;
    GLI_fn_vSetViewport(0, 0, gs_lTargetWidth, gs_lTargetHeight);
}

/*------------------------------------------------ pictures ------------------------------------------------*/

/* stretched over the rectangle, whatever the viewport is */
void GLI_fn_vBlitToTarget(const GLI_tdstSurface *p_stSurface, int lLeft, int lTop, int lWidth, int lHeight)
{
    SDL_Rect stViewport = gs_stViewport;
    SDL_Rect stDest = { lLeft, lTop, lWidth, lHeight };

    if (gs_lBlitWidth != p_stSurface->lWidth || gs_lBlitHeight != p_stSurface->lHeight)
    {
        GLI_fn_vReleaseTexture(gs_p_stBlit);
        gs_p_stBlit = GLI_fn_p_vCreateTexture(p_stSurface->lWidth, p_stSurface->lHeight, 1);
        gs_lBlitWidth = p_stSurface->lWidth;
        gs_lBlitHeight = p_stSurface->lHeight;
    }
    GLI_fn_vLoadTexture(gs_p_stBlit, p_stSurface->lWidth, p_stSurface->lHeight, 1, p_stSurface->ePixel, p_stSurface->p_ucPixels);
    GLI_fn_vSetViewport(0, 0, gs_lTargetWidth, gs_lTargetHeight);
    fn_vFill(&stDest, gs_p_stBlit, 0xFFFFFFFF, 0, 1);
    gs_stViewport = stViewport;
}

/* what the screen shows, or what is drawn so far */
GLI_tdstSurface *GLI_fn_p_stGetPicture(unsigned char bPresented)
{
    GLI_tdstSurface *p_stSurface;
    SDL_GPUTransferBufferCreateInfo stInfo = { 0 };
    SDL_GPUTextureTransferInfo stTo = { 0 };
    SDL_GPUTextureRegion stFrom = { 0 };
    SDL_GPUFence *p_stFence;

    GLI_fn_ucCreateSurfaceForBlit(&p_stSurface, gs_lScreenWidth, gs_lScreenHeight, 32);
    fn_vSubmit();
    stInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD;
    stInfo.size = gs_lScreenWidth * gs_lScreenHeight * 4;
    stTo.transfer_buffer = fn_p_vCheck(SDL_CreateGPUTransferBuffer(gs_p_stDevice, &stInfo));
    stFrom.texture = bPresented ? gs_p_stPresented : gs_p_stScreen;
    stFrom.w = gs_lScreenWidth;
    stFrom.h = gs_lScreenHeight;
    stFrom.d = 1;
    SDL_DownloadFromGPUTexture(fn_p_stCopy(), &stFrom, &stTo);
    SDL_EndGPUCopyPass(gs_p_stCopyPass);
    gs_p_stCopyPass = NULL;
    p_stFence = fn_p_vCheck(SDL_SubmitGPUCommandBufferAndAcquireFence(gs_p_stCommandBuffer));
    gs_p_stCommandBuffer = NULL;
    SDL_WaitForGPUFences(gs_p_stDevice, true, &p_stFence, 1);
    SDL_ReleaseGPUFence(gs_p_stDevice, p_stFence);
    memcpy(p_stSurface->p_ucPixels, fn_p_vCheck(SDL_MapGPUTransferBuffer(gs_p_stDevice, stTo.transfer_buffer, false)), stInfo.size);
    SDL_UnmapGPUTransferBuffer(gs_p_stDevice, stTo.transfer_buffer);
    SDL_ReleaseGPUTransferBuffer(gs_p_stDevice, stTo.transfer_buffer);
    return p_stSurface;
}

/* the picture as large as the window has room for, in its own shape: in full screen the window has the size of the desktop */
void GLI_fn_vGetPictureInWindow(int lWindowWidth, int lWindowHeight, int *p_lLeft, int *p_lTop, int *p_lWidth, int *p_lHeight)
{
    *p_lWidth = lWindowWidth;
    *p_lHeight = lWindowHeight;
    if (gs_lScreenWidth == 0)
        ;                                   /* no picture yet: the whole window */
    else if (lWindowWidth * gs_lScreenHeight > lWindowHeight * gs_lScreenWidth)
        *p_lWidth = lWindowHeight * gs_lScreenWidth / gs_lScreenHeight;
    else
        *p_lHeight = lWindowWidth * gs_lScreenHeight / gs_lScreenWidth;
    *p_lLeft = (lWindowWidth - *p_lWidth) / 2;
    *p_lTop = (lWindowHeight - *p_lHeight) / 2;
}

/* takes the window's next picture if it is not there yet, with a command buffer of its own: it may be taken long before it is drawn.
   Gives whether there is one: none while the window is minimized, and without bWait none while the screen needs them all */
static unsigned char fn_bTakeWindow(unsigned char bWait)
{
    if (gs_p_stWindowBuffer == NULL)
        gs_p_stWindowBuffer = fn_p_vCheck(SDL_AcquireGPUCommandBuffer(gs_p_stDevice));
    if (gs_p_stWindowPicture == NULL
        && !(bWait ? SDL_WaitAndAcquireGPUSwapchainTexture : SDL_AcquireGPUSwapchainTexture)(gs_p_stWindowBuffer, gs_p_stWindow, &gs_p_stWindowPicture, &gs_ulWindowWidth, &gs_ulWindowHeight))
        fn_vFatal();
    return gs_p_stWindowPicture != NULL;
}

/* gives the window's picture to the screen */
static void fn_vGiveWindow(void)
{
    if (gs_p_stWindowBuffer != NULL && !SDL_SubmitGPUCommandBuffer(gs_p_stWindowBuffer))
        fn_vFatal();
    gs_p_stWindowBuffer = NULL;
    gs_p_stWindowPicture = NULL;
}

/* the drawn picture to the one that is kept, and into the window's if that is there */
static void fn_vShow(void)
{
    SDL_GPUBlitInfo stBlit = { 0 };
    int lLeft, lTop, lWidth, lHeight;

    stBlit.source.texture = gs_p_stScreen;
    stBlit.source.w = stBlit.destination.w = gs_lScreenWidth;
    stBlit.source.h = stBlit.destination.h = gs_lScreenHeight;
    stBlit.destination.texture = gs_p_stPresented;
    stBlit.load_op = SDL_GPU_LOADOP_DONT_CARE;
    stBlit.filter = SDL_GPU_FILTER_NEAREST;
    SDL_BlitGPUTexture(gs_p_stCommandBuffer, &stBlit);
    if (!SDL_SubmitGPUCommandBuffer(gs_p_stCommandBuffer))
        fn_vFatal();
    gs_p_stCommandBuffer = NULL;
    if (gs_p_stWindowPicture != NULL)
    {
        GLI_fn_vGetPictureInWindow(gs_ulWindowWidth, gs_ulWindowHeight, &lLeft, &lTop, &lWidth, &lHeight);
        stBlit.destination.texture = gs_p_stWindowPicture;
        stBlit.destination.x = lLeft;
        stBlit.destination.y = lTop;
        stBlit.destination.w = lWidth;
        stBlit.destination.h = lHeight;
        stBlit.load_op = SDL_GPU_LOADOP_CLEAR;
        stBlit.clear_color.a = 1.0f;
        stBlit.filter = SDL_GPU_FILTER_LINEAR;
        SDL_BlitGPUTexture(gs_p_stWindowBuffer, &stBlit);
    }
    fn_vGiveWindow();
}

/* whether pictures between the frames make sense: a screen that is faster than the game, and a frame that can be drawn again */
unsigned char GLI_fn_bCanPresentBetween(void)
{
    double xRate;

    if (!GLI_g_ucInterpolation || REGRESS_fn_bActive() || !fn_bCanMove())
        return 0;
    xRate = GLI_fn_xGetRefreshRate();
    gs_ulRefresh = xRate > 0.0 ? (Uint64)(1000000000.0 / xRate) : 0;
    return xRate == 0.0 || xRate > 70.0;
}

/* shows the picture at a part of the way to the frame that is drawn, if the window can take one; the frame stays as it is.
   The window may let the caller wait for the screen: not if that would last beyond ulEnd, the time of the next frame.
   xPart is asked for when the window is ready. Gives whether it was shown */
unsigned char GLI_fn_bPresentBetween(float (*p_fn_xPart)(void), unsigned long long ulEnd)
{
    Uint64 ulNow = SDL_GetTicksNS(), ulNext = gs_ulLastShown + gs_ulRefresh;

    if (ulNext < ulNow && gs_ulRefresh != 0)
        ulNext += (ulNow - ulNext + gs_ulRefresh - 1) / gs_ulRefresh * gs_ulRefresh;
    if (ulNext > ulEnd || !fn_bTakeWindow(0))
        return 0;
    gs_ulLastShown = SDL_GetTicksNS();
    gs_xPart = p_fn_xPart();
    fn_vReplay();
    fn_vShow();
    return 1;
}

/* the frame has been shown by GLI_fn_bPresentBetween */
void GLI_fn_vEndPresentBetween(void)
{
    fn_vEndFrame(1);
}

/* until the window takes the next picture: so the wait for the screen is over before the next frame begins */
void GLI_fn_vWaitForScreen(void)
{
    if (!REGRESS_fn_bActive())
        fn_bTakeWindow(1);
}

/* a test run shows one picture of thirty and keeps those it is asked for */
void GLI_fn_vPresent(void)
{
    static unsigned int s_ulLastShot = 0xFFFFFFFF;
    unsigned int ulPicture = REGRESS_fn_ulFrame() + 1;      /* as the original counts, which reads the input before it shows */
    GLI_tdstSurface *p_stSurface;
    SDL_Surface *p_stShot;
    char szName[32];

    gs_xPart = REGRESS_fn_bActive() ? REGRESS_fn_xPart() : 1.0f;
    fn_vReplay();
    fn_vEndFrame(1);
    if (!REGRESS_fn_bActive() || ulPicture % 30 == 0)
        fn_bTakeWindow(1);
    fn_vShow();
    if (REGRESS_fn_bActive() && ulPicture % 30 == 0)
        SDL_WaitForGPUIdle(gs_p_stDevice);      /* a test run does not wait for the screen: unfinished pictures would fill the memory */
    if (REGRESS_fn_bShot(ulPicture) && s_ulLastShot != ulPicture)
    {
        s_ulLastShot = ulPicture;
        p_stSurface = GLI_fn_p_stGetPicture(0);
        SDL_snprintf(szName, sizeof(szName), "shot%05u.bmp", s_ulLastShot);
        p_stShot = SDL_CreateSurfaceFrom(p_stSurface->lWidth, p_stSurface->lHeight, SDL_PIXELFORMAT_XRGB8888, p_stSurface->p_ucPixels, p_stSurface->lWidth * 4);
        SDL_SaveBMP(p_stShot, szName);
        SDL_DestroySurface(p_stShot);
        GLI_fn_vFreeSurfaceForBlit(&p_stSurface);
    }
}
