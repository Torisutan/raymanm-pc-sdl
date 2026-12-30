#if !defined(__CONV_VAR_H__)
#define __CONV_VAR_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"
#include "AI/EnumVar.h"
#include "SAI/SAI_Enum.h"
#include "GAM/InitEnum.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeVariableType_;

tdp_fn_ucGetDsgVarFunctionPtr fn_p_fn_pGetDsgVarGetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId);
tdp_fn_ucSetDsgVarFunctionPtr fn_p_fn_pGetDsgVarSetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId);

EXTERN_AI_DLL enum tdeVariableType_ fn_GetDsgVarType(enum tdeDsgVarTypeId_ eDsgVarTypeId);
EXTERN_AI_DLL enum tdeDsgVarTypeId_ fn_eGetNbDsgVarType();
#define M_IsDsgVarTypeIdValid(eDsgVarTypeId) ((eDsgVarTypeId)<fn_eGetNbDsgVarType())

#undef EXTERN_AI_DLL

#endif
