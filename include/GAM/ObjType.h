#ifndef RAYMAN2_GAM_OBJTYPE_H
#define RAYMAN2_GAM_OBJTYPE_H

#include "LST/LstDef2.h"
#include "GAM/STRUCTUR/StdObjSt.h"

typedef struct tdstObjectTypeElement_ *tdhHandleToObjectTypeElement;

LST2_M_DynamicUseListOf(tdhHandleToObjectTypeElement);

typedef struct tdstObjectTypeElement_
{
 LST2_M_DynamicElementDeclaration(tdhHandleToObjectTypeElement)
 char *szName;
 unsigned char ucElementPriority;
 unsigned char ucPermanentId;
} tdstObjectTypeElement;

typedef struct tdstObjectType_
{
 LST2_M_DynamicAnchorDeclaration(tdhHandleToObjectTypeElement) hFamilyType;
 LST2_M_DynamicAnchorDeclaration(tdhHandleToObjectTypeElement) hModelType;
 LST2_M_DynamicAnchorDeclaration(tdhHandleToObjectTypeElement) hPersonalType;
} tdstObjectType;

void fn_vFirstInitObjectTypeStructure();
void fn_vLastDesinitObjectTypeStructure();

char *fn_szFindPersonalTypeNameOfPersonalType(tdObjectType otPersonalType);

#include "GAM/Header.h"
#include "SPO/HieHand.h"
EXTERN tdstObjectType g_stObjectTypes;

struct tdstEngineObject_;
struct tdstEngineObject_ *fn_p_stFindObjectByItsPersonalType(tdObjectType otPersonalType,HIE_tdxHandleToSuperObject p_stSuperObject);
unsigned char fn_ucFindFamilyIdOfFamilyType(int otType);
unsigned char fn_ucFindPersonalIdOfPersonalType(int otType);

#endif
