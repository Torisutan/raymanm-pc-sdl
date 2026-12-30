/* Mat/matspscl.h -- functions of Mat/matspscl.c for other files. */
#ifndef MAT_MATSPSCL_H
#define MAT_MATSPSCL_H

struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;
void MAT_fn_vFirstInit(void);
void MAT_fn_vGetScale(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stScaleVector);
double MAT_fn_xGetXScale(struct MAT_tdstTransformation_* _hTransform);

#endif
