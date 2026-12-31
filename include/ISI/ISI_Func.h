#ifndef ISI_ISI_FUNC_H
#define ISI_ISI_FUNC_H

#include "ISI/ISI_Ext.h"

void ISI_fn_vColISIToRGBA32Root(unsigned int *p_ulDst, short *p_sSrc, int lCount, float *p_fLightMap);
void ISI_fn_vColISIToRGBA32Square(unsigned int *p_ulDst, short *p_sSrc, int lCount, float *p_fLightMap);
void ISI_fn_vColISIToRGBA32Table(unsigned int *p_ulDst, short *p_sSrc, int lCount, float *p_fTable);

#endif
