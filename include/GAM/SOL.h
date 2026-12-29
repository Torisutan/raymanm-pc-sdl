#ifndef __SOL_H__
#define __SOL_H__

#include "MTH/MTH3D.h"

#include "POS/PosPubSt.h"

typedef enum tdeSOL_ObjType_ {
    eSOL_Error = 0,
    eSOL_SPO = 1,
    eSOL_Character = 2,
    eSOL_Waypoint = 3,
} tdeSOL_ObjType;

typedef enum tdeSOL_ObjPersistence_ {
    eSOL_UnknownPersistence = 0,
    eSOL_Persistent = 1,
    eSOL_NonPersistent = 2,
} tdeSOL_ObjPersistence;

typedef struct tdstSuperObjectLinks_
{
	struct HIE_tdstSuperObject_ * h_SPORef;
	MAT_tdstTransformation POS_SPO_Init;
	unsigned long ulNbLinkedObjects;
	unsigned long ulNbLinksAllocated;
	long LinkedObj;
	tdeSOL_ObjType * eTypeOfLinkedObj;
	struct MAT_tdstTransformation_ * POS_InitOfLinkedObj;
	tdeSOL_ObjPersistence * ePersistenceOfLinkedObj;
} tdstSuperObjectLinks;

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstSuperObjectLinks_;
struct tdstSuperObjectLinks_ *SOL_SearchSOLFromSPO(struct HIE_tdstSuperObject_ *_hSPO);
void fn_v_SetRotationOneCharacterImmediateTeleportation(struct HIE_tdstSuperObject_ *_hPerso, struct MTH3D_tdstVector_ *_p_stI, struct MTH3D_tdstVector_ *_p_stJ, struct MTH3D_tdstVector_ *_p_stK);

struct HIE_tdstSuperObject_;
struct WP_tdstWayPoint_;
struct tdstSuperObjectLinks_;
void fn_vReinitSOL(struct tdstSuperObjectLinks_* _hSOL);
void GAM_fn_vInitTableOfMovedOnes(void);
void GAM_fn_vAddMovedOneToTable(struct HIE_tdstSuperObject_* _hSpo, MTH3D_tdstVector* _p_stMove);
unsigned char GAM_fn_bIsMovedOne(struct HIE_tdstSuperObject_* _hSpo, MTH3D_tdstVector* _p_stMove);
unsigned int GAM_AlreadyReferencedInSOLinks(tdstSuperObjectLinks* _hSOL, void* _pLinkedObj);
void GAM_fn_vAddObjetToSOLinks(tdstSuperObjectLinks* _hSOL, void* _pLinkedObj, tdeSOL_ObjType _eType, MAT_tdstTransformation* p_MatrixInit, tdeSOL_ObjPersistence _ePersistence);
void GAM_fn_vDeleteObjetFromSOLinks(tdstSuperObjectLinks* _hSOL, unsigned int ulPos);
int fn_b_ObjectAlreadyTreatedWithSPO(int _iNbOfTreatedObjects, void** _p_a_TreatedObjects, void* hObject);
void fn_v_TranslateOneSpoImmediateTeleportation(struct HIE_tdstSuperObject_* _hLinkedSpo, MTH3D_tdstVector* _p_stTranslation);
void fn_v_TranslateOneWaypointImmediateTeleportation(struct WP_tdstWayPoint_* _hWP, MTH3D_tdstVector* _p_stTranslation);
void fn_v_RotateOneWayPointLinkedToOneSPO(struct WP_tdstWayPoint_* _hWP, MAT_tdstTransformation* p_Transformation);
void fn_v_RotateOneSpoLinkedToOneSPO(struct HIE_tdstSuperObject_* _hLinkedSpo, MAT_tdstTransformation* p_Transformation);
void fn_v_TranslateOneCharacterImmediateTeleportation(struct HIE_tdstSuperObject_* _hPerso, MTH3D_tdstVector* _p_stTranslation);
void fn_v_RotateOneCharacterLinkedToOneSPO(struct HIE_tdstSuperObject_* _hPerso, MAT_tdstTransformation* _p_Transformation);
void fn_v_TranslateSOL(struct tdstSuperObjectLinks_* _hSOL, MTH3D_tdstVector* _p_stTranslation);

#endif
