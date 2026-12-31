/* GLI/Specif/PC_Surface.h -- functions of GLI/Specif/PC_Surface.c for other files. */
#ifndef GLI_SPECIF_PC_SURFACE_H
#define GLI_SPECIF_PC_SURFACE_H
#include "GLD/GLD_Pub.h"

struct GLI_tdstTexture_;
void GLI_fn_vCreateBlitTexture(void);
void GLI_fn_vGetBlitTexture(void **_pp_vTexture, unsigned int ulWidth, unsigned int ulHeight);
void GLI_fn_vDrawBlitTexture(unsigned int ulWidth, unsigned int ulHeight, unsigned int ulLeft, unsigned int ulTop, unsigned int ulRight, unsigned int ulBottom);
void GLI_fn_vBeginRenderingToTexture(void);
void GLI_fn_vEndRenderingToTexture(void);
struct GLI_tdstTexture_ *GLI_fn_p_stGetRenderingTexture(void);
void GLI_fn_vConvert24bTo32b(unsigned char *p_ucDst, unsigned char *p_ucSrc, int lWidth, int lHeight);
int GLI_fn_bSnapShotOfViewport(GLD_tdhDevice hDevice, GLD_tdhViewport hViewport, unsigned int ulWidth, unsigned int ulHeight, unsigned char *p_ucBuffer);
void GLI_fn_vReleaseBlitTexture(void);
void GLI_fn_vReleaseRenderingTexture(void);

#endif
