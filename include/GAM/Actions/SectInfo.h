#ifndef RAYMAN2_GAM_ACTIONS_SECTINFO_H
#define RAYMAN2_GAM_ACTIONS_SECTINFO_H

#include "GAM/InitEnum.h"
#include "GAM/STRUCTUR/Objects.h"
#include "acp_base.h"

#if defined(D_SectInfo_StructureDefine)
typedef struct tdstSectInfo_
{
   HIE_tdstSuperObject *hCurrentSector;
   SECT_tdxHandleOfElementLstCharacter hNodeInSector;
   MTH3D_tdstVector stPreviousPosition;
   HIE_tdstSuperObject *hSectorSynchroCharacter;
} tdstSectInfo;
#endif

typedef struct tdstSectInfo_ * MS_tdxHandleToSectInfo;

struct tdstEngineObject_;
extern unsigned long fn_ulSectInfoSizeOf();
extern void fn_vSectInfoAlloc(struct tdstEngineObject_ *p_stObject);
extern MS_tdxHandleToSectInfo fn_h_SectInfoRealAlloc();
extern void fn_vSectInfoFree(struct tdstEngineObject_ *p_stObject);
extern void fn_vSectInfoInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern void fn_vSectInfoDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern void fn_vSectInfoCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc);

extern HIE_tdstSuperObject * fn_h_SectInfoGetCurrentSector(MS_tdxHandleToSectInfo h_SectInfo);
void fn_vSectInfoSetCurrentSector(MS_tdxHandleToSectInfo h_SectInfo,HIE_tdstSuperObject *hCurrentSector);

extern HIE_tdstSuperObject * GAM_fn_hGetCurrentSector(HIE_tdstSuperObject * _hCharacter);

extern void fn_vInsertObjectInSectorList(HIE_tdstSuperObject * hSector,HIE_tdstSuperObject * hCharacter);
extern void fn_vRemoveObjectInSectorList(HIE_tdstSuperObject * hCharacter);
extern void fn_vSectInfoInitForSingleCharacter(HIE_tdstSuperObject * hCharacter,struct MTH3D_tdstVector_ * hPosition);
extern void GAM_fn_vSectInfoTestChangeSectorForCharacter(HIE_tdstSuperObject * _hCharacter);

extern HIE_tdstSuperObject * g_hCharacterLauchingSoundEvents;
void fn_vSectInfoLaunchEventsFromS1ToS2(HIE_tdxHandleToSuperObject _hSector1,HIE_tdxHandleToSuperObject _hSector2);

struct HIE_tdstSuperObject_;
struct tdstEngineObject_;
ACP_tdxBool fn_bIsInFix(struct tdstEngineObject_ *p_stObject);
void GAM_fn_vSetObjectSectorSynchro(struct HIE_tdstSuperObject_ *hCharacter, struct HIE_tdstSuperObject_ *hSynchroCharacter);

#endif
