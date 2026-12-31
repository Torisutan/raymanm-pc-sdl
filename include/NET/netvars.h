/* NET/netvars.h -- C functions of NET/netvars.cpp for other files. */
#ifndef NET_NETVARS_H
#define NET_NETVARS_H

#include "MTH/MTH3D.h"

#ifdef __cplusplus
extern "C" {
#endif

void *NET_fn_p_vNewVectorVar(unsigned int ulVarId, unsigned int ulFlag, unsigned int ulNumber, unsigned int ulMode, int l1, int lTimeOut, MTH3D_tdstVector *p_stVariable);
void *NET_fn_p_vNewVectorVarWithSize(unsigned int ulVarId, unsigned int ulFlag, int l1a, int l1b, int l2a, int l2b, int l3a, int l3b, unsigned int ulMode, int l4, int lTimeOut, MTH3D_tdstVector *p_stVariable);
void *NET_fn_p_vNewRealVar(unsigned int ulVarId, unsigned int ulFlag, unsigned int ulNumber, unsigned int ulMode, int l1, int lTimeOut, float *p_fVariable);
void *NET_fn_p_vNewRealVarWithSize(unsigned int ulVarId, unsigned int ulFlag, int l1, int l2, unsigned int ulMode, int l3, int lTimeOut, float *p_fVariable);
void *NET_fn_p_vNewIntegerVar(unsigned int ulVarId, unsigned int ulFlag, unsigned int ulMode, int l1, int lTimeOut, int lNbBits, int *p_lVariable);
void *NET_fn_p_vNewIntegerVarWithSize(unsigned int ulVarId, unsigned int ulFlag, unsigned int ulMode, int l1, int lTimeOut, int lNbBits, int *p_lVariable);
void *NET_fn_p_vNewUnsignedVar(unsigned int ulVarId, unsigned int ulFlag, unsigned int ulMode, int l1, int lTimeOut, int lNbBits, int *p_lVariable);
void *NET_fn_p_vNewPersoVar(unsigned int ulVarId, unsigned int ulFlag, int *p_lVariable);
void *NET_fn_p_vNewBooleanVar(unsigned int ulVarId, unsigned int ulFlag, char *p_cVariable);

#ifdef __cplusplus
}
#endif

#endif
