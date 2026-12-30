#ifndef GLI_SPECIF_PC_GLOBALS_H
#define GLI_SPECIF_PC_GLOBALS_H
#include "MTH/MTH3D.h"
#include "GLI/PixFmt.h"
#include "GLI/Specif/PC_BigGlobals.h"

struct GLI_tdstTexture_;
struct GLI_tdstInternalGlobalValuesFor3dEngine_;
struct GLI_tdstAligned2DVector_;
struct GLI_tdstAligned3DVector_;
struct GLI_tdst2DUVValues_;
struct GLD_tdstViewportAttributes_;
struct GEO_tdstColor;

typedef struct GLI_PC_stProgressUi
{
    char                szName[0x208];
    unsigned char       ucBitsPerPixel;
    struct SDL_Surface *p_stSurface;              /* +0x20c RM: a picture in place of the buffer */
    unsigned char      *p_ucBuffer;
    long                lBufferDimC;
    long                lBufferDim8;
    unsigned char       ucProgressBarEnabled;
    unsigned long       ulProgressBarDivisor;
    unsigned long       ulProgressBarAccum;
    unsigned long       ulProgressBarLastPos;
    unsigned long       ulProgressBarCurPos;
    unsigned long       ulBarXStart;
    unsigned long       ulBarYStart;
    unsigned long       ulBarXEnd;
    unsigned long       ulBarYEnd;
    float               a_xBorderBlend[4];
    float               a_xBackgroundBlend[4];
    float               a_xCornerBlend[4][4];
} GLI_PC_tdstProgressUi;

extern void *GLI_gs_p_ConvertBufferMipMapping;

extern unsigned long GLI_g_ulNumberOfLoadedTexture;

extern long GLI_gs_lNumberOfTextureToCreate;

extern struct GLI_tdstTexture_ *GLI_gs_aDEFTableOfTextureAlreadyRead[1024];

extern unsigned long GLI_gs_aDEFTableOfTextureMemoryChannels[1024];

extern struct GLI_tdstInternalGlobalValuesFor3dEngine_ *GLI_BIG_GLOBALS;

extern unsigned long GLI_gsCurrentMemoryChannel;

extern unsigned char VIG_g_bExtendedVignettesEnabled;

extern MTH_tdxReal a3_xSinEffectBase[3];

extern MTH_tdxReal GLI_fSinEffectBase;

extern GLI_PC_tdstProgressUi VIG_g_stActualVignette;

#endif
