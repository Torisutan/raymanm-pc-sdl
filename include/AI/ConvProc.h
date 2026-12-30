#if !defined(__CONV_PROC_H__)
#define __CONV_PROC_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeProcedureId_;

EXTERN_AI_DLL enum tdeProcedureId_ fn_eGetNbProcedure();
#define M_IsProcedureIdValid(eProcId) ((eProcId) < fn_eGetNbProcedure())
EXTERN_AI_DLL unsigned char fn_ucGetProcedureUltraOperator(enum tdeProcedureId_ eProcId);

	tdp_fn_p_stProcedureFunctionPtr fn_p_fn_pGetProcedureFunctionPtr(enum tdeProcedureId_ eProcedureId);

#if !defined(OPTIMIZED_COMMAND)

	#if defined(_AI_LIB_)
		#define M_PROCEDURE_ENTRY(a,b,english,c,d,e) a,c,d,e
	#endif

#endif

#undef EXTERN_AI_DLL

#endif
