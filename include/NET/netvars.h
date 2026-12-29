/* NET/netvars.h -- C functions of NET/netvars.cpp for other files. */
#ifndef NET_NETVARS_H
#define NET_NETVARS_H

#include "MTH/MTH3D.h"

#ifdef __cplusplus
extern "C" {
#endif

void *FUN_0049B880(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulNumber, unsigned long ulMode, long l1, long lTimeOut, MTH3D_tdstVector *p_stVariable);
void *FUN_0049BE10(unsigned long ulVarId, unsigned long ulFlag, long l1a, long l1b, long l2a, long l2b, long l3a, long l3b, unsigned long ulMode, long l4, long lTimeOut, MTH3D_tdstVector *p_stVariable);
void *FUN_0049BF80(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulNumber, unsigned long ulMode, long l1, long lTimeOut, float *p_fVariable);
void *FUN_0049C270(unsigned long ulVarId, unsigned long ulFlag, long l1, long l2, unsigned long ulMode, long l3, long lTimeOut, float *p_fVariable);
void *FUN_0049C380(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulMode, long l1, long lTimeOut, long lNbBits, long *p_lVariable);
void *FUN_0049C670(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulMode, long l1, long lTimeOut, long lNbBits, long *p_lVariable);
void *NET_fn_p_vNewUnsignedVar(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulMode, long l1, long lTimeOut, long lNbBits, long *p_lVariable);
void *FUN_0049C770(unsigned long ulVarId, unsigned long ulFlag, long *p_lVariable);
void *FUN_0049C7B0(unsigned long ulVarId, unsigned long ulFlag, char *p_cVariable);

#ifdef __cplusplus
}
#endif

#endif
