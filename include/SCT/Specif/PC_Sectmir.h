#ifndef SCT_SPECIF_PC_SECTMIR_H
#define SCT_SPECIF_PC_SECTMIR_H

void SCT_fn_vGetSymMatrixOfCameraInMirror(struct MAT_tdstTransformation_ *_p_stSourceMatrix,
                                            struct MAT_tdstTransformation_ *_p_stMirrorMatrix,
                                            struct MTH3D_tdstVector_         *_p_stReflectedPoint,
                                            struct MTH3D_tdstVector_         *_p_stPlaneNormal,
                                            struct MTH3D_tdstVector_         *_p_stPlanePoint);

#endif
