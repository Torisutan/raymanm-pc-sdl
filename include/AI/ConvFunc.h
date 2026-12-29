#if !defined(__CONV_FUNC_H__)
#define __CONV_FUNC_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeFuncId_;

#if defined(__DEBUG_AI__) || defined(ACTIVE_EDITOR)
	EXTERN_AI_DLL char *szFindFunctionScriptNameFromId(enum tdeFuncId_ eFuncId);
#endif

#if defined(ACTIVE_EDITOR)
	EXTERN_AI_DLL char *szGetFunctionTypeOutParamFromId(enum tdeFuncId_ eFuncId);
	EXTERN_AI_DLL enum tdeFuncId_ fn_eFindFunctionIdFromEditorName(char *szFunction);
	EXTERN_AI_DLL char *szFindFunctionEditorNameFromId(enum tdeFuncId_ eFuncId);
#endif

EXTERN_AI_DLL char *szGetFunctionTypeInParamFromId(enum tdeFuncId_ eFuncId);
EXTERN_AI_DLL enum tdeFuncId_ fn_eGetNbFunc();
EXTERN_AI_DLL enum tdeFuncId_ fn_eFindFunctionIdFromScriptName(char *szFunction);
#define M_IsFuncIdValid(eFuncId) ((eFuncId)<fn_eGetNbFunc())
EXTERN_AI_DLL unsigned char fn_ucGetFunctionUltraOperator(enum tdeFuncId_ eFuncId);
enum tdeFuncId_ fn_eGetFunctionOfEdition(enum tdeFuncId_ eFuncId);

	tdp_fn_p_stFunctionFunctionPtr fn_p_fn_pGetFunctionFunctionPtr(enum tdeFuncId_ eFuncId);

#if !defined(OPTIMIZED_COMMAND)

	void fn_vSetFunctionUltraOperator(enum tdeFuncId_ eFuncId,unsigned char bFlag);

	#if defined(ACTIVE_EDITOR)
		#define M_FUNCTION_ENTRY(a,b,english,c,d,e,f) a,b,english,c,d,e,f
		void fn_vDefineFunctionEntry(enum tdeFuncId_ eFuncId,char *szFunctionEditorName,char *szFunctionEditorName_En,char *szFunctionScriptName,tdp_fn_p_stFunctionFunctionPtr p_fn_p_stFunctionFunction,char *szFunctionTypeInParam,char *szFunctionTypeOutParam);
	#elif defined(_AI_LIB_)
		#define M_FUNCTION_ENTRY(a,b,english,c,d,e,f) a,c,d,e,f
		void fn_vDefineFunctionEntry(enum tdeFuncId_ eFuncId,char *szFunctionScriptName,tdp_fn_p_stFunctionFunctionPtr p_fn_p_stFunctionFunction,char *szFunctionTypeInParam,char *szFunctionTypeOutParam);
	#endif

	#if defined(__DEBUG_AI__)
		void fn_vInitFunctionTable(tdp_fn_p_stFunctionFunctionPtr fn_p_stDefaultFunctionFunctionPointer);
		void fn_vCheckFunctionTable(tdp_fn_p_stFunctionFunctionPtr fn_p_stDefaultFunctionFunctionPointer);
	#endif

#endif

#undef EXTERN_AI_DLL

#endif
