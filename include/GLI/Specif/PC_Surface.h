/* GLI/Specif/PC_Surface.h -- functions of GLI/Specif/PC_Surface.c for other files. */
#ifndef GLI_SPECIF_PC_SURFACE_H
#define GLI_SPECIF_PC_SURFACE_H
#include "GLD/GLD_Pub.h"
#include <SDL3/SDL_gpu.h>

struct GLI_tdstTexture_;
void FUN_00424230(void);
void FUN_004243D0(SDL_GPUTexture **pp_stTexture, unsigned long ulWidth, unsigned long ulHeight);
void FUN_004245A0(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulLeft, unsigned long ulTop, unsigned long ulRight, unsigned long ulBottom);
void FUN_00424670(void);
void FUN_00424860(void);
struct GLI_tdstTexture_ *FUN_004248A0(void);
void FUN_00424AA0(unsigned char *p_ucDst, unsigned char *p_ucSrc, long lWidth, long lHeight);
int FUN_00424B50(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
void FUN_004243A0(void);
void FUN_004248B0(void);

#endif
