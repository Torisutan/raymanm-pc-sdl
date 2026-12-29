/* GMT/GmtFunc.h -- functions of GMT/GmtFunc.c for other files. */
#ifndef GMT_GMTFUNC_H
#define GMT_GMTFUNC_H

struct GMT_tdstCollideMaterial_;
struct MTH3D_tdstVector_;
struct MTH3D_tdstVector_*GMT_fn_p_stGetCollideMaterialDirectionHandle(struct GMT_tdstCollideMaterial_* hCollideMaterial);
float GMT_fn_xGetCollideMaterialCoeff(struct GMT_tdstCollideMaterial_* hCollideMaterial);
unsigned short GMT_fn_wGetCollideMaterialTypeForAi(struct GMT_tdstCollideMaterial_* hCollideMaterial);

#endif
