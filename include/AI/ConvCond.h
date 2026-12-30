#if !defined(__CONV_COND_H__)
#define __CONV_COND_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeCondId_;

#if defined(__DEBUG_AI__) || defined (U64_AIDEBUG)
#endif

#if defined(ACTIVE_EDITOR)
#endif

EXTERN_AI_DLL enum tdeCondId_ fn_eGetNbCond();
#define M_IsConditionIdValid(eCondId) ((eCondId)<fn_eGetNbCond())
EXTERN_AI_DLL unsigned char fn_ucGetConditionUltraOperator(enum tdeCondId_ eCondId);

	tdp_fn_p_stConditionFunctionPtr fn_p_fn_pGetConditionFunctionPtr(enum tdeCondId_ eCondId);

#if !defined(OPTIMIZED_COMMAND)

	#if defined(ACTIVE_EDITOR)
		#define M_CONDITION_ENTRY(a,b,g,c,d,e) a,b,g,c,d,e
		void fn_vDefineConditionEntry(enum tdeCondId_ eCondId,char *szConditionEditorName,char *szConditionEditorName_En,char *szConditionScriptName,tdp_fn_p_stConditionFunctionPtr p_fn_p_stConditionFunction,char *szConditionTypeInParam);
	#elif defined(_AI_LIB_)
		#define M_CONDITION_ENTRY(a,b,g,c,d,e) a,c,d,e
		void fn_vDefineConditionEntry(enum tdeCondId_ eCondId,char *szConditionScriptName,tdp_fn_p_stConditionFunctionPtr p_fn_p_stConditionFunction,char *szConditionTypeInParam);
	#endif

	#if defined(__DEBUG_AI__)
	#endif
#endif

#undef EXTERN_AI_DLL

#endif
