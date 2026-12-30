#if !defined(__CONV_KEY_H__)
#define __CONV_KEY_H__

#include "AI/Specif/AIOption.h"
#include "AI/TypePtr.h"

#undef extern
#define EXTERN_AI_DLL extern

enum tdeKeyWordId_;

EXTERN_AI_DLL enum tdeKeyWordId_ fn_eGetNbKeyWord();
#define M_IsKeyWordIdValid(eKeyWordId) ((eKeyWordId)<fn_eGetNbKeyWord())

	tdp_fn_p_stKeyWordFunctionPtr fn_p_fn_pGetKeyWordFunctionPtr(enum tdeKeyWordId_ eKeyWordId);

#if !defined(OPTIMIZED_COMMAND)

	#if defined(_AI_LIB_)
		#define M_KEYWORD_ENTRY(a,b,g,c,d,e,f) a,c,d,e,f
	#endif

#endif

#undef EXTERN_AI_DLL

#endif
