/* GLI/Specif/PC_Surface.h -- functions of GLI/Specif/PC_Surface.c for other files. */
#ifndef GLI_SPECIF_PC_SURFACE_H
#define GLI_SPECIF_PC_SURFACE_H
#include "GLD/GLD_Pub.h"
#include <SDL3/SDL_gpu.h>

struct GLI_tdstTexture_;
void GLI_fn_vCreateBlitTexture(void);
void GLI_fn_vGetBlitTexture(SDL_GPUTexture **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight);
void GLI_fn_vDrawBlitTexture(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom);
void GLI_fn_vBeginRenderingToTexture(void);
void GLI_fn_vEndRenderingToTexture(void);
struct GLI_tdstTexture_ *GLI_fn_p_stGetRenderingTexture(void);
void GLI_fn_vConvert24bTo32b(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);
int GLI_fn_bSnapShotOfViewport(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
void GLI_fn_vReleaseBlitTexture(void);
void GLI_fn_vReleaseRenderingTexture(void);

#endif
