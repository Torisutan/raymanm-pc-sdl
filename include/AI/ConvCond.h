#if !defined(__CONV_COND_H__)
#define __CONV_COND_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeCondId_;

EXTERN_AI_DLL enum tdeCondId_ fn_eGetNbCond();
#define M_IsConditionIdValid(eCondId) ((eCondId)<fn_eGetNbCond())
EXTERN_AI_DLL unsigned char fn_ucGetConditionUltraOperator(enum tdeCondId_ eCondId);

	tdp_fn_p_stConditionFunctionPtr fn_p_fn_pGetConditionFunctionPtr(enum tdeCondId_ eCondId);

#if !defined(OPTIMIZED_COMMAND)

	#if defined(_AI_LIB_)
		#define M_CONDITION_ENTRY(a,b,g,c,d,e) a,c,d,e
	#endif

#endif

#undef EXTERN_AI_DLL

#endif
