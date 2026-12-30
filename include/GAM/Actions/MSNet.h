#ifndef __MSNET_H__
#define __MSNET_H__

#include "MTH/MTH_flt.h"
#include "GAM/STRUCTUR/Objects.h"

struct tdstEngineObject_;

typedef struct tdstMSNetElement_
{
	long lNotUsed00;
	long lNotUsed04;
	long a13_lNotUsed08[13];
} tdstMSNetElement;

typedef struct tdstMSNet_
{
	long lFlags;	/* 1 has shared variables, 2 custom bits, 4 AI custom bits, 8 an always object lives on without its owner */
	char cOwner;
	char cSharePosition;
	char cNotUsed06;
	char cShareRotation;
	char cNotUsed08;
	MTH_tdxReal xNotUsed0C;
	MTH_tdxReal xNotUsed10;
	void *p_vSharedSlot;
	long lNotUsed18;
	long lNotUsed1C;
	tdstMSNetElement a3_stNotUsed20[3];
	long lNotUsedD4;
	long a6_lNotUsedD8[6];
} tdstMSNet;

typedef struct tdstMSNet_ *MS_tdxHandleToMSNet;

extern long fn_lNetDeleteSlot(struct tdstEngineObject_ *p_stObject, unsigned long ulRank);
extern void fn_vNetInitValueSAI(MS_tdxHandleToMSNet hMSNet);
extern void fn_vNetFreeInitValueSAI(MS_tdxHandleToMSNet hMSNet);
extern void fn_vNetReset(MS_tdxHandleToMSNet hMSNet);

struct tdstEngineObject_;
unsigned long fn_ulNetSizeOf(void);
void fn_vNetAlloc(struct tdstEngineObject_ *p_stObject);
void fn_vNetFree(struct tdstEngineObject_ *p_stObject);
void fn_vNetInit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void fn_vNetCopyClone(struct tdstEngineObject_ *p_stObjectDest, struct tdstEngineObject_ *p_stObjectSrc);
void fn_vNetDesinit(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit);

#endif
