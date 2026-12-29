
#ifndef __MmgAI_H__
#define __MmgAI_H__

enum e_ucAIStaticBlocks
{
	E_ucAIBlockFix,
	E_ucAIBlockLevel,
	E_ucAIMaxBlocksNb
};

#undef EXTERN_MEMAI
#undef extern
#ifdef __DeclareGlobalVariableMmgAI_h__
#define EXTERN_MEMAI
#else
#define EXTERN_MEMAI extern
#endif

#endif
