#if !defined (__RND_Main_H__)
#define __RND_Main_H__

#include "MTH/MTH3D.h"

typedef unsigned long RND_tdxHandleToRandomIndex;

#if defined (__cplusplus)
extern "C"
{
#endif

extern void RND_fn_vFirstInitRandom(void);

extern RND_tdxHandleToRandomIndex RND_fn_hReserveANewHandleIndex(void);

extern void RND_fn_vComputeRandomTable(void);

extern void RDN_fn_vSetRandomSeed(RND_tdxHandleToRandomIndex _lIndexNumber, long _lNewSeed);
extern long RND_fn_lGetLongRandomValue(RND_tdxHandleToRandomIndex _lIndexNumber,long _lMin,long _lMax);
extern double RND_fn_xGetRealRandomValue(RND_tdxHandleToRandomIndex _lIndexNumber,MTH_tdxReal _xMin,MTH_tdxReal _xMax);

void RND_fn_vRemapRandomTable(void);

unsigned long RND_fn_ulGetUnsignedLongRandomValue(RND_tdxHandleToRandomIndex _lIndexNumber, unsigned long _ulMin, unsigned long _ulMax);

#if defined (__cplusplus)
}
#endif

#endif
