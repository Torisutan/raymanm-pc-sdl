#if !defined(__CONV_PROC_H__)
#define __CONV_PROC_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeProcedureId_;

#if defined(__DEBUG_AI__) || defined(ACTIVE_EDITOR) || defined (U64_AIDEBUG)
#endif

#if defined(ACTIVE_EDITOR)
#endif

EXTERN_AI_DLL enum tdeProcedureId_ fn_eGetNbProcedure();
#define M_IsProcedureIdValid(eProcId) ((eProcId) < fn_eGetNbProcedure())
EXTERN_AI_DLL unsigned char fn_ucGetProcedureUltraOperator(enum tdeProcedureId_ eProcId);

	tdp_fn_p_stProcedureFunctionPtr fn_p_fn_pGetProcedureFunctionPtr(enum tdeProcedureId_ eProcedureId);

#if !defined(OPTIMIZED_COMMAND)

	#if defined(ACTIVE_EDITOR)
		#define M_PROCEDURE_ENTRY(a,b,english,c,d,e) a,b,english,c,d,e
		void fn_vDefineProcedureEntry(enum tdeProcedureId_ eProcedureId,char *szProcedureEditorName,char *szProcedureEditorName_En,char *szProcedureScriptName,tdp_fn_p_stProcedureFunctionPtr p_fn_p_stProcedureFunction,char *szProcedureTypeInParam);
	#elif defined(_AI_LIB_)
		#define M_PROCEDURE_ENTRY(a,b,english,c,d,e) a,c,d,e
	void fn_vDefineProcedureEntry(enum tdeProcedureId_ eProcedureId,char *szProcedureScriptName,tdp_fn_p_stProcedureFunctionPtr p_fn_p_stProcedureFunction,char *szProcedureTypeInParam);
	#endif

	#if defined(__DEBUG_AI__)
	#endif

#endif

#undef EXTERN_AI_DLL

#endif
