/* GEO/GEO_Ed/ElemEd.h -- functions of GEO/GEO_Ed/ElemEd.c for other files. */
#ifndef GEO_GEO_ED_ELEMED_H
#define GEO_GEO_ED_ELEMED_H

struct GEO_tdstGeometricObject_;
void GEO_vGetFaceOfIndexedTriangles(struct GEO_tdstGeometricObject_* hObject, short hElement, short xIndexOfFace, short* p_xPoint1, short* p_xPoint2, short* p_xPoint3);

#endif
