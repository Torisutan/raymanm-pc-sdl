#ifndef __HMU_PRIV_H__
#define __HMU_PRIV_H__

#include <string.h>
#include "HMU.h"
#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"

#define E_uwHMUStartOfWarning 10

typedef enum e_ucHMUStaticBlocks_
{
	E_ucHMUFixNormalMemoryBlock = 0,
	E_ucHMUFixTempMemoryBlock,
	E_ucHMULevelNormalMemoryBlock,
	E_ucHMULevelTempMemoryBlock,
	E_ucHMUBinaryMemoryBlock,
	E_ucHMUMaxBlocksNb
} e_ucHMUStaticBlocks;

typedef struct HMU_tdstMemoryStructure_
{
	e_ucHMUStaticBlocks	m_eActualNormalMemoryBlock;
	e_ucHMUStaticBlocks	m_eActualTempMemoryBlock;
	unsigned char		bUseDynamicMemory[E_ucHMUMaxBlocksNb];
	unsigned char		bIsInitialized[E_ucHMUMaxBlocksNb];
	unsigned int		u32NumberOfAllocation[E_ucHMUMaxBlocksNb];
} HMU_tdstMemoryStructure;

extern unsigned char g_ucHMUModuleId;
extern unsigned char HMU_g_bInitialized;
extern HMU_tdstMemoryStructure HMU_g_stMemoryStructure;

void HMU_fn_vCreateCriticalSection(void);
/* HMU serves the sound's thread too and chooses its block under its own lock. SAV2 and INO choose theirs without it in channel 0,
 * GLD in the channel of its thread, from 1 on: HMU has the last channel for itself */
#define HMU_C_ucMmgChannel 9

void HMU_fn_vEnterCriticalSection(void);
void HMU_fn_vLeaveCriticalSection(void);
unsigned char HMU_fn_bIsInitialized(void);

#endif
