#ifndef __PC_PICTURE_H__
#define __PC_PICTURE_H__

#include "FIL/FIL_Pub.h"

typedef struct FIL_tdstPictureColor_
{
    long lType;
    union
    {
        struct { unsigned long ulR, ulG, ulB, ulA; } stInt;
        struct { float fR, fG, fB, fA; } stFloat;
    } u;
} FIL_tdstPictureColor;

unsigned long FIL_fn_ulGetNumberOfPixels(FIL_tdstGF *p_stGF);
void FIL_fn_vFreePicture(FIL_tdstGF *p_stGF);
void FIL_fn_vInvertPicture(FIL_tdstGF *p_stGF);
void FIL_fn_vSwapRedAndBlue(FIL_tdstGF *p_stGF);
void FIL_fn_vAddColor(FIL_tdstPictureColor *p_stDst, FIL_tdstPictureColor *p_stSrc);
void FIL_fn_vDivideColor(FIL_tdstPictureColor *p_stColor, float fDiv);

void FIL_fn_vHalvePicture(FIL_tdstGF *p_v, FIL_tdstGF *p_stGF, long lParam);

#endif
