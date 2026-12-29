#ifndef __MSUNK2C_H__
#define __MSUNK2C_H__

#include "MTH/MTH_flt.h"
#include "GAM/STRUCTUR/Objects.h"

struct tdstEngineObject_;

typedef struct tdstMSUnk2CElement_
{
	long lUnknown00;
	long lUnknown04;
	long a_lUnknown08[13];
} tdstMSUnk2CElement;

typedef struct tdstMSUnk2C_
{
	long lUnknown00;
	char cUnknown04;
	char cUnknown05;
	char cUnknown06;
	char cUnknown07;
	char cUnknown08;
	MTH_tdxReal xUnknown0C;
	MTH_tdxReal xUnknown10;
	void *hUnknown14;
	long lUnknown18;
	long lUnknown1C;
	tdstMSUnk2CElement a_stUnknown20[3];
	long lUnknownD4;
	long a_lUnknownD8[6];
} tdstMSUnk2C;

typedef struct tdstMSUnk2C_ *MS_tdxHandleToMSUnk2C;

extern long FUN_00443b30(struct tdstEngineObject_ *p_stObject, unsigned long ulRank);
extern void FUN_00443b70(MS_tdxHandleToMSUnk2C hMSUnk2C);
extern void FUN_00443bd0(MS_tdxHandleToMSUnk2C hMSUnk2C);
extern void FUN_00443c30(MS_tdxHandleToMSUnk2C hMSUnk2C);

struct tdstEngineObject_;
unsigned long FUN_00443990(void);
void FUN_004439a0(struct tdstEngineObject_ *p_stObject);
void FUN_004439f0(struct tdstEngineObject_ *p_stObject);
void FUN_00443a30(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void FUN_00443b00(struct tdstEngineObject_ *p_stObjectDest, struct tdstEngineObject_ *p_stObjectSrc);
void FUN_00443ad0(struct tdstEngineObject_ *p_stObject, enum tdeObjectTreeInit_ eObjectInit);

#endif
