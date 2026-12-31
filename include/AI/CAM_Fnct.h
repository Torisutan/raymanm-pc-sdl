/* AI/CAM_Fnct.h -- functions of AI/CAM_Fnct.c for other files. */
#ifndef AI_CAM_FNCT_H
#define AI_CAM_FNCT_H

struct GLD_tdstViewportAttributes_;
struct MTH3D_tdstVector_;
void fn_vGetViewportCoordinates(struct MTH3D_tdstVector_* pDestination2D, struct MTH3D_tdstVector_* pWorldPoint, struct GLD_tdstViewportAttributes_* _p_stViewport);
unsigned char fn_bIsBesideViewport(const struct GLD_tdstViewportAttributes_* _p_stViewport, float xX);

#endif
