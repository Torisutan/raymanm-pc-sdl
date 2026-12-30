#ifndef __VIG_PC_VIGNETTE_H__
#define __VIG_PC_VIGNETTE_H__
#include "GLI/PixFmt.h"

#define VIG_PC_C_lVignetteWidth     0x280
#define VIG_PC_C_lVignetteHeight    0x1e0

extern unsigned short VIG_g_hGLDDevice;

extern unsigned short VIG_g_hGLDViewport;

extern unsigned char *VIG_g_p_ucTmpBuffer;

extern struct FIL_tdstConcatFile_ *VIG_g_hConcatVignetteFile;

void VIG_fn_vSetPointToMemoryBuffer(int x, int y, float *p_xBlendDesc);

void VIG_fn_vRefreshBarToVignette(unsigned long ulOldProgress, unsigned long ulNewProgress);

void VIG_fn_vAddBarToVignette(void);

void VIG_fn_vDisplayBarToVignette(void);

void GLI_RefreshUiSurfaceUnsynchronized(void);

extern unsigned char g_ucVIGModuleId;

void VIG_fn_vFirstInit(void);

void GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1,
                              unsigned short p_uArg2);

void VIG_fn_vRefreshActualVignette(void);

void VIG_fn_vInitVignette(void);

void VIG_fn_vDisplayVignette(unsigned char bFade);

void VIG_fn_vLoadBMPVignette(char *p_szName);

void VIG_fn_vFreeVignette(void);

struct GLI_PC_stProgressUi;

void VIG_fn_vLoadVignetteInStructure(char *p_szName);

void VIG_fn_vOpenBigFileVignette(char *path);

void VIG_fn_vCloseBigFileVignette(void);

/* Rayman M: pictures, GLI/Specif/PC_Surface.c (names not known) */
struct GLI_tdstSurface_;
unsigned char GLI_fn_ucCreateSurfaceForBlit(struct GLI_tdstSurface_ **pp_stSurface, long lWidth, long lHeight, unsigned char ucBitsPerPixel);
void GLI_fn_vFreeSurfaceForBlit(struct GLI_tdstSurface_ **pp_stSurface);
unsigned char *GLI_fn_p_ucLockSurfaceForBlit(struct GLI_tdstSurface_ *p_stSurface);
void GLI_fn_vUnlockSurfaceForBlit(struct GLI_tdstSurface_ *p_stSurface, unsigned char **pp_ucBuffer);
void GLI_fn_vGetPixelFormatOfSurface(struct GLI_tdstSurface_ *p_stSurface, GLD_tdstPixelFormat *p_stPixelFormat);
void GLI_fn_vBlitSurfaceForBlitInBackBuffer(struct GLI_tdstSurface_ *p_stSurface, long lWidth, long lHeight, long lLeft, long lTop, long lRight, long lBottom, long lParam);

#endif
