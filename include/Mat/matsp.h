#ifndef MAT_MATSP_H
#define MAT_MATSP_H
#include "POS/PosPubSt.h"

struct MAT_tdstTransformation_;
void MAT_fn_vFastInvert(struct MAT_tdstTransformation_ *_hDest, struct MAT_tdstTransformation_ *_hSource);

struct MAT_tdstTransformation_;
struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;
struct MTH4D_tdstVector_;
void MAT_fn_vComposeWithoutTranslation(struct MAT_tdstTransformation_* _hDest, struct MAT_tdstTransformation_* _hA, struct MAT_tdstTransformation_* _hB);
void MAT_fn_vSetRotationMatrixAndTranslation(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstMatrix_* _p_stMatrix, struct MTH3D_tdstVector_* _p_stTranslation);
void MAT_fn_vInitTransformationAndType(struct MAT_tdstTransformation_* _hTransform, MAT_tdeTranformationType _eType, struct MTH3D_tdstVector_* _p_stI, struct MTH3D_tdstVector_* _p_stJ, struct MTH3D_tdstVector_* _p_stK, struct MTH3D_tdstVector_* _p_stTranslation);
void MAT_fn_vInitTransformationWithNonDiagonalScale(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stScale, struct MTH4D_tdstVector_* _p_stQuat);
void MAT_fn_vInitTransformationWithNormQuaternion(struct MAT_tdstTransformation_* _hTransform, struct MTH4D_tdstVector_* _p_stQuat);

#endif
