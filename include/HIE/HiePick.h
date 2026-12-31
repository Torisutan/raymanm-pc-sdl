/* HIE/HiePick.h -- functions of HIE/HiePick.c for other files. */
#ifndef HIE_HIEPICK_H
#define HIE_HIEPICK_H

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
char HIE_cDetectObjectIntersectSegmentWithSuperObject(struct MTH3D_tdstVector_ *p_stVertexA, struct MTH3D_tdstVector_ *p_stVectAB, struct HIE_tdstSuperObject_ *_hSprObj, char cTypeOfSearch, void **a_hHandleOnResult, short *p_NbOfObjectsFound);

#endif
