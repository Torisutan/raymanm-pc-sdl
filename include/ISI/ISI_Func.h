#ifndef ISI_ISI_FUNC_H
#define ISI_ISI_FUNC_H

#include "ISI/ISI_Ext.h"

void ISI_fn_vColISIToRGBA32Root(unsigned long *p_ulDst, short *p_sSrc, long lCount, float *p_fLightMap);
void ISI_fn_vColISIToRGBA32Square(unsigned long *p_ulDst, short *p_sSrc, long lCount, float *p_fLightMap);
void ISI_fn_vColISIToRGBA32Table(unsigned long *p_ulDst, short *p_sSrc, long lCount, float *p_fTable);

#endif
