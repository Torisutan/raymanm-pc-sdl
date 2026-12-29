#ifndef MGT_SPECIF_PC_MGT_H
#define MGT_SPECIF_PC_MGT_H

#include "acp_base.h"
#include "MGT/MGTStruc.h"

struct HIE_tdstSuperObject_;
struct tdstMSMagnet_;

extern MGT_tdstModifiedObject *MGT_g_aDEF_hModifiedObjects[20];
extern short MGT_g_xMaxIndexOfActivatedMagnet;
extern short MGT_g_xMaxIndexOfModifiedObject;
extern struct HIE_tdstSuperObject_ *MGT_g_aDEF_hActivatedMagnets[8];

void MGT_fn_vUpdateModifiedObjectsList(void);

void MGT_fn_vUpdateInfluence(struct tdstMSMagnet_ *p_target, ACP_tdxBool);

void MGT_fn_vSetMagnetModificationUse(struct tdstMSMagnet_ *p_target, ACP_tdxBool bUsed);

void MGT_fn_vUpdateActivatedMagnetsList(void);

void MGT_fn_vDeleteMagnetFromMagnetList(short sMagnetIdx);
void MGT_fn_vDeleteMSMagnetIfNeeded(short sMagnetIdx);
void MGT_fn_vComputeInfluence(struct HIE_tdstSuperObject_ *hMagnetSO, struct tdstMSMagnet_ *p_stTarget, short sMagnetIdx);

void MGT_fn_vDeleteMagnetModificationToModifiedObject(MGT_tdstMagnetModification *p_stMod);
void MGT_fn_vAddMagnetModificationToModifiedObject(MGT_tdstMagnetModification *p_stMod);
void MGT_fn_vDeleteModifiedObject(short sModuleIdx);
void MGT_fn_vDeleteMagnetModification(MGT_tdstMagnetModification *p_stMod);
MGT_tdstMagnetModification *MGT_fn_hCreateMagnetModification(short sActivatedMagnet, short sModuleIdx);

void MGT_fn_hDeleteIfExistsMagnetModification(short sModuleIdx, short sSubTag);
void MGT_fn_vDeleteModifiedObjectIfNeeded(short sModuleIdx);
MGT_tdstMagnetModification *MGT_fn_hFindOrAddMagnetModification(short sSubTag, short sModuleIdx, void *p_stGeo);
void MGT_fn_vClearModifiedPointsOfMagnetModification(void *p_stSub);
void MGT_fn_vClearInfluencedPointsOfMagnetModification(void *p_stSub);
unsigned char MGT_fn_bIsExistModifiedPointsOnMagnetModification(void *p_stSub);

#endif
