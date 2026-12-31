#pragma once

#include "acp_base.h"
#include "HDL/HDL.h"

typedef struct GLD_stPixelFormat
{
    ACP_tdxIndex  xFormatNumber;
    ACP_tdxBool   bAlpha;
    int           lPixelNbBits;
    unsigned int  ulPixelMask;
    int           lPixelNbBytes;
    int           lRedNbBits;
    int           lRedShift;
    unsigned int  ulRedMask;
    int           lGreenNbBits;
    int           lGreenShift;
    unsigned int  ulGreenMask;
    int           lBlueNbBits;
    int           lBlueShift;
    unsigned int  ulBlueMask;
    int           lAlphaNbBits;
    int           lAlphaShift;
    unsigned int  ulAlphaMask;
} GLD_tdstPixelFormat, *GLD_tdpstPixelFormat;

void GLD_vSetDefinedPixelFormat ( GLD_tdpstPixelFormat p_stPixelFormat, ACP_tdxIndex xPixelFormatNumber );

ACP_tdxBool GLD_bGetPixelFormatOfDevice(GLD_tdpstPixelFormat p_stDstPixelFormat,
                                                short hDev, short hVP);
void GLD_vBitmapConvert16bPixelFormat(GLD_tdpstPixelFormat p_stDstPixelFormat,
                                              GLD_tdpstPixelFormat p_stSrcPixelFormat,
                                              unsigned short *p_usBuffer, int lBufferSize);
void GLD_vBitmapConvert24bTo16bPixelFormat(unsigned short *p_usDstBuffer,
                                                   unsigned char *p_ucSrcBuffer,
                                                   int lWidth, int lHeight);

