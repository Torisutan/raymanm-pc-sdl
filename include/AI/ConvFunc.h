#if !defined(__CONV_FUNC_H__)
#define __CONV_FUNC_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeFuncId_;

EXTERN_AI_DLL enum tdeFuncId_ fn_eGetNbFunc();
#define M_IsFuncIdValid(eFuncId) ((eFuncId)<fn_eGetNbFunc())
EXTERN_AI_DLL unsigned char fn_ucGetFunctionUltraOperator(enum tdeFuncId_ eFuncId);

	tdp_fn_p_stFunctionFunctionPtr fn_p_fn_pGetFunctionFunctionPtr(enum tdeFuncId_ eFuncId);

#if !defined(OPTIMIZED_COMMAND)

	#if defined(_AI_LIB_)
		#define M_FUNCTION_ENTRY(a,b,english,c,d,e,f) a,c,d,e,f
	#endif

#endif

#undef EXTERN_AI_DLL

#endif
