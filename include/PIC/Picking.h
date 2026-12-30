#ifndef PICKING_H
#define PICKING_H

#ifdef __cplusplus
extern "C" {
#endif

#include "GLD/GLD_Pub.h"
#include "GLI/vertex.h"
#include "GLI/polygon.h"
#include "PIC/Pick_st.h"

struct COL_tdstCollideObject_;
extern int PIC_bIntersectSegmentWithGeometricObject(MTH3D_tdstVector *p_stCameraPos,
                                              MTH3D_tdstVector *p_stVertex12,
                                              struct COL_tdstCollideObject_ *p_stObject ,
                                              PIC_tdstPickedObject *p_stPickedObject);

#ifdef __cplusplus
};
#endif

#endif
