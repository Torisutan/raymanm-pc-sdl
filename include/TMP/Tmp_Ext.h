#if !defined(__Tmp_Ext_h__)
#define __Tmp_Ext_h__

#include "HMU.h"

#if defined(__cplusplus)
extern "C"
{
#endif

#define TMP_M_p_Malloc(ulSize) HMU_fn_p_vMalloc(ulSize, 1)
#define TMP_M_Free(p_vPointer) HMU_fn_vFree((void **)&p_vPointer, 1)

#if defined(__cplusplus)
}
#endif

#endif
