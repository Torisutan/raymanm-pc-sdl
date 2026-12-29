#ifndef MAT_MATSPROT_H
#define MAT_MATSPROT_H

struct MAT_tdstTransformation_;
void MAT_fn_vInvertRotation(struct MAT_tdstTransformation_ *_hDest, struct MAT_tdstTransformation_ *_hSource);

struct MAT_tdstTransformation_;
struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;
void MAT_fn_vRotateAroundAxisNoTranslation(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstVector_* _p_stAxisVector, float _xAngle);
void MAT_fn_vSetXRotation(struct MAT_tdstTransformation_* _hTransform, float _xXAngle);
void MAT_fn_vSetZRotation(struct MAT_tdstTransformation_* _hTransform, float _xXAngle);
void MAT_fn_vGetRotationMatrix(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstMatrix_* _p_stRotationMatrix);
void MAT_fn_vSetRotationMatrix(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstMatrix_* _p_stRotationMatrix);
unsigned char MAT_fn_bAreRotationEquivalent(struct MAT_tdstTransformation_* _hTransform1, struct MAT_tdstTransformation_* _hTransform2);

#endif
