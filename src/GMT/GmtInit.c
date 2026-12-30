#include <stddef.h>

#include "HDL/GmtHandl.h"

#define __DeclareGlobalFunctionPointersVariableGmt_h__
#include "GMT/GmtStruc.h"
#undef __DeclareGlobalFunctionPointersVariableGmt_h__
#include "GMT/GmtProto.h"
#include "GMT/GmtVProt.h"

/* 0x00402EB0 */
void GMT_fn_vInitFor3DOS(void)
{
    GMT_p_fn_hVirtualCreate = &GMT_fn_hCreateFor3DOS;
    GMT_p_fn_vVirtualCopy   = &GMT_fn_vCopyFor3DOS;
    GMT_p_fn_vVirtualDestroy = &GMT_fn_vDestroyFor3DOS;
    GMT_fn_vInitGameMaterialErrorAndMemory();
}

