#if !defined(__CONV_OPER_H__)
#define __CONV_OPER_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeOperatorId_;

#if defined(ACTIVE_EDITOR)
	EXTERN_AI_DLL char *szGetOperatorTypeInParamFromId(enum tdeOperatorId_ eOperatorId);
	EXTERN_AI_DLL char *szGetOperatorTypeOutParamFromId(enum tdeOperatorId_ eOperatorId);
	EXTERN_AI_DLL enum tdeOperatorId_ fn_eFindOperatorIdFromEditorName(char *szOperator);
	EXTERN_AI_DLL char *szFindOperatorEditorNameFromId(enum tdeOperatorId_ eOperatorId);
	EXTERN_AI_DLL char *szFindOperatorScriptNameFromId(enum tdeOperatorId_ eOperatorId);
#endif

EXTERN_AI_DLL enum tdeOperatorId_ fn_eFindOperatorIdFromScriptName(char *szOperator);
EXTERN_AI_DLL enum tdeOperatorId_ fn_eGetNbOperator();
#define M_IsOperatorIdValid(eOperatorId) ((eOperatorId)<fn_eGetNbOperator())

	tdp_fn_p_stOperatorFunctionPtr fn_p_fn_pGetOperatorFunctionPtr(enum tdeOperatorId_ eOperatorId);

#if !defined(OPTIMIZED_COMMAND)

	#if defined(ACTIVE_EDITOR)
		#define M_OPERATOR_ENTRY(a,b,c,d,e,f) a,b,c,d,e,f
		void fn_vDefineOperatorEntry(enum tdeOperatorId_ eOperatorId,char *szOperatorEditorName,char *szOperatorScriptName,tdp_fn_p_stOperatorFunctionPtr p_fn_p_stOperatorFunction,char *szOperatorTypeInParam,char *szOperatorTypeOutParam);
	#elif defined(_AI_LIB_)
		#define M_OPERATOR_ENTRY(a,b,c,d,e,f) a,c,d,e,f
		void fn_vDefineOperatorEntry(enum tdeOperatorId_ eOperatorId,char *szOperatorScriptName,tdp_fn_p_stOperatorFunctionPtr p_fn_p_stOperatorFunction,char *szOperatorTypeInParam,char *szOperatorTypeOutParam);
	#endif

	#if defined(__DEBUG_AI__)
		void fn_vInitOperatorTable(tdp_fn_p_stOperatorFunctionPtr fn_p_stDefaultOperatorFunctionPointer);
		void fn_vCheckOperatorTable(tdp_fn_p_stOperatorFunctionPtr fn_p_stDefaultOperatorFunctionPointer);
	#endif

#endif

#undef EXTERN_AI_DLL

#endif
