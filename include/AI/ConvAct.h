#if !defined(__CONV_ACT_H__)
#define __CONV_ACT_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeMetaActionId_;

EXTERN_AI_DLL char *szGetMetaActionTypeInParamFromId(enum tdeMetaActionId_ eMetaActionId);

#if defined(ACTIVE_EDITOR)
#endif

EXTERN_AI_DLL enum tdeMetaActionId_ fn_eGetNbMetaAction(void);
#define M_IsMetaActionIdValid(eMetaActionId) ((eMetaActionId)<fn_eGetNbMetaAction())

tdp_fn_p_stMetaActionInitFunctionPtr fn_p_fn_pGetMetaActionInitFunctionPtr(enum tdeMetaActionId_ eMetaActionId);
tdp_fn_ucMetaActionFunctionPtr fn_p_fn_pGetMetaActionFunctionPtr(enum tdeMetaActionId_ eMetaActionId);

#if !defined(OPTIMIZED_COMMAND)

	#if defined(ACTIVE_EDITOR)
		#define M_METAACTION_ENTRY(a,b,english,c,d,e,f) a,b,english,c,d,e,f
		void fn_vDefineMetaActionEntry(enum tdeMetaActionId_ eMetaActionId,char *szMetaActionEditorName,char *szMetaActionEditorName_En,char *szMetaActionScriptName,tdp_fn_p_stMetaActionInitFunctionPtr p_fn_p_stMetaActionInitFunction,tdp_fn_ucMetaActionFunctionPtr p_fn_ucMetaActionFunction,char *szMetaActionTypeParam);
	#elif defined(_AI_LIB_)
		#define M_METAACTION_ENTRY(a,b,english,c,d,e,f) a,c,d,e,f
		void fn_vDefineMetaActionEntry(enum tdeMetaActionId_ eMetaActionId,char *szMetaActionScriptName,tdp_fn_p_stMetaActionInitFunctionPtr p_fn_p_stMetaActionInitFunction,tdp_fn_ucMetaActionFunctionPtr p_fn_ucMetaActionFunction,char *szMetaActionTypeParam);
	#endif

	#if defined(__DEBUG_AI__)
	#endif
#endif

#undef EXTERN_AI_DLL

#endif
