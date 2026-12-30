#pragma once

#include "acp_base.h"
#include "HDL/HDL.h"
#include "GAM/GAMLst.h"
#include "GAM/ObjsTbls.h"
#include "GEO.h"

typedef struct tdstFamilyList_
{
 LST2_M_DynamicElementDeclaration(tdxHandleToFamilyList)

 long otObjectFamilyType;

 LST2_M_StaticAnchorDeclaration(tdxHandleToState) hForStateArray;

 LST2_M_StaticAnchorDeclaration(tdxHandleToSubAnim) hForSubAnimArray;

 tdxHandleToObjectsTablesList h_DefaultObjectsTable;
 LST2_M_StaticAnchorDeclaration(tdxHandleToObjectsTablesList) hForObjectsTablesList;

 GEO_tdxHandleToBoundingSphere hBoundingSphere;

 unsigned long ulNumberOfChannels;

 unsigned char ucPriority;

 unsigned char ucOptimized;

 unsigned char ucStorageBank;
 unsigned char ucProperties;
} tdstFamily;

#include "GAM/STRUCTUR/StdObjSt.h"
#include "GAM/GAMHandl.h"

extern void fn_vLastDesinitFamilyStructure();
extern void fn_vDesinitFamilyStructureForPriority(unsigned char ucPriority);

extern GEO_tdxHandleToBoundingSphere fn_vGetBoundingVolumeOfFamily(tdxHandleToFamilyList h_Family);
#if defined (ACTIVE_EDITOR)
#endif

extern tdxHandleToObjectsTablesList fn_hGetObjectsTableOfFamilyByIndex(tdxHandleToFamilyList _hFamily, ACP_tdxIndex _xIndex);

unsigned char fn_bGetFamilyProperty(tdxHandleToFamilyList h_Family, unsigned char ucPropertyMask);
