#ifndef GLI_SPECIF_PC_TEXTURE_H
#define GLI_SPECIF_PC_TEXTURE_H

#include "FIL/FIL_Pub.h"
#include "GLI/Specif/PC_Globals.h"

extern struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile;

void GLI_vDownLoadTexture(int bReload);

void GLI_vDivideBitmapSurfaceBy2(unsigned long *p_ulSrc,
                                        long *p_lDst,
                                        int lWidth,
                                        int lHeight);

void GLI_vDivideBitmapSurfaceBy2NonZero(unsigned long *pSrc,
                                               unsigned long *pDst,
                                               int lWidth,
                                               int lHeight,
                                               unsigned long ulChroma);

void GLI_vDivideBitmapBy2InXNonZero(unsigned long *pSrc,
                              unsigned long *pDst,
                              int lWidth,
                              int lHeight,
                              unsigned long ulChroma);

void GLI_vDivideBitmapBy2InYNonZero(unsigned long *pSrc,
                              unsigned long *pDst,
                              int lWidth,
                              int lHeight,
                              unsigned long ulChroma);

void TEX_vMirrorX(unsigned long *pBuffer, int lHeight, int lWidth);

void TEX_vMirrorY_WithInversion(unsigned long *pBuffer, int lHeight, int lWidth);

void TEX_vMirrorY(unsigned long *pBuffer, int lHeight, int lWidth);

void GLI_vResetNZProperties(unsigned long *pPixels,
                              int lHeight,
                              int lWidth,
                              unsigned long ulReplacement);

void GLI_vComputeAlphaChannelForNZ(unsigned long *pPixels,
                              int lHeight,
                              int lWidth,
                              unsigned long ulKey);

void GLI_fn_vFilterNZForAlphaTest(unsigned long *pPixels,
                              unsigned long  ulWidth,
                              int       lHeight,
                              unsigned long  ulKey);

void GLI_vComputeNZFiltering(struct GLI_tdstTexture_ *p_stTexture, unsigned long *p_ulBuffer);

void GLI_xLoadTextureTGA(struct GLI_tdstTexture_ *p_stTexture, char *p_szFileName, unsigned long *pBuffer);

void GLI_xLoadTextureBMP(struct GLI_tdstTexture_ *p_stTexture, char *p_szFileName, unsigned long *pBuffer);

void GLI_vDivideBitmapSurfaceBy2Palette(unsigned char *pIndexBuffer,
                                               unsigned char *pPalette,
                                               int            lStride,
                                               int            lHeight);

void GLI_PC_fn_vParseTexturesMemIni(char *szValue);

extern long g_lTextureMode;

long GLI_lGetLog2n(long lSize);

void GLI_vReloadTextures(void);

void VIG_fn_vAddToProgressBar(long lIncrement);

#endif
