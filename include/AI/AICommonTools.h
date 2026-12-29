/* AI/AICommonTools.h -- functions of AI/AICommonTools.c for other files. */
#ifndef AI_AICOMMONTOOLS_H
#define AI_AICOMMONTOOLS_H

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
void fn_GetPersoSighting(struct MTH3D_tdstVector_* p_stVector, struct HIE_tdstSuperObject_* p_SuperObjPerso);
void fn_GetPersoNegativeSighting(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso);
void fn_GetPersoHorizon(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso);
void fn_GetPersoBanking(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso);
int fn_bCollideWithGround(struct HIE_tdstSuperObject_* hPerso);
float fn_xAngleVectorXOY(struct MTH3D_tdstVector_* stVectorU, struct MTH3D_tdstVector_* stVectorV);
float fn_xAngleVectorVertical(struct MTH3D_tdstVector_* stVectorU, struct MTH3D_tdstVector_* stVectorV);
void fn_RotateVectorByAngle(struct MTH3D_tdstVector_* vector1, float xAngle, struct MTH3D_tdstVector_* vector2);
void fn_CollisionRayCast(struct HIE_tdstSuperObject_* hSender, struct MTH3D_tdstVector_* p_vPoint, struct MTH3D_tdstVector_* p_vDirection, unsigned long ulMode);
int fn_bIsValidObject(struct HIE_tdstSuperObject_ *pPerso);

#endif
