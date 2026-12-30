#ifndef SND_SNDMEM_H
#define SND_SNDMEM_H

#include "SND/snddef.h"

typedef enum e_ucSndStaticBlocks_{
	E_ucSndBlockMain, 
	E_ucSndBlockMap,
#if defined(U64) || defined(NITRO)
	E_ucSnd64BlockMain,
	E_ucTmpSnd64BlockMain,
#endif
	E_ucSndMaxBlocksNb
} e_ucSndStaticBlocks;

#endif
