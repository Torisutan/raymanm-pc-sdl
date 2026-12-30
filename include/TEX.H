#if !defined __GLI_TEX_H__
#define __GLI_TEX_H__

#include "GLD/GLD_Pub.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define TEX_C_QNORMAL       20
#define TEX_C_QHIGH         30
#define TEX_C_QLOW          10

#define TEX_C_NO_MIPMAPPING 1
#define TEX_C_BILINEAR      2
#define TEX_C_TRILINEAR     3

#define GLI_C_lCylingU                   1
#define GLI_C_lCylingV                   2
#define GLI_C_lCylingUV                  3

#define GLI_C_lMirrorU	                 4
#define GLI_C_lMirrorV	                 8
#define GLI_C_lMirrorUV	                12
#define GLI_C_lSpecialMirrorForShadow   16

#define TEX_C_M8INT   1
#define TEX_C_M16ARGB 2
#define TEX_C_M16RGB  3
#define TEX_C_M8P     4

#define TEX_C_NZFILTERING_ON    1
#define TEX_C_NZFILTERING_OFF   2

#define TEX_C_VRAM    0
#define TEX_C_VRAMAGP 1
#define TEX_C_VRAM4   2
#define TEX_C_VRAM8   3
#define TEX_C_AGP4    4
#define TEX_C_AGP8    5
#define TEX_C_AGP     6

typedef struct TEX_tdstPalette_
{
  unsigned char a1024_uccolors[1024];
} TEX_tdstPalette;

#define C_lMaxNumberOfTexture 1024
#define GLI_TEXIsUnallocated 0xC0DE0005

extern void              TEX_vSetTextureTilingMode       (struct GLI_tdstTexture_ *p_stTexture, int bTilingX , int bTilingY );
extern void              TEX_vSetTextureCyclingMode      (struct GLI_tdstTexture_ *_p_stTexture, unsigned char _ucNewCyclingMode );

long GLI_lGetTextureMode();
void GLI_xCreateTexture ( struct GLI_tdstTexture_ **h_stTexture );
void GLI_vComputeTextures( void );
void GLI_TEX_vSignalCurrentMemoryChannel(unsigned char ucCurrentChannel);
void GLI_TEX_vKillMemoryChannel(unsigned char ucCurrentChannel);

void GLI_vUnloadTexture(void);

#ifdef __cplusplus
}
#endif

#endif
