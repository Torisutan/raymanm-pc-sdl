#if !defined(__CONV_OPER_H__)
#define __CONV_OPER_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeOperatorId_;

EXTERN_AI_DLL enum tdeOperatorId_ fn_eGetNbOperator();
#define M_IsOperatorIdValid(eOperatorId) ((eOperatorId)<fn_eGetNbOperator())

	tdp_fn_p_stOperatorFunctionPtr fn_p_fn_pGetOperatorFunctionPtr(enum tdeOperatorId_ eOperatorId);

#if !defined(OPTIMIZED_COMMAND)

	#if defined(_AI_LIB_)
		#define M_OPERATOR_ENTRY(a,b,c,d,e,f) a,c,d,e,f
	#endif

#endif

#undef EXTERN_AI_DLL

#endif
