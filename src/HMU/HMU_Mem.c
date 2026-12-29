#include "HMU/HMU_Priv.h"
#include "MMG/CpaMmg.h"

unsigned char g_ucHMUModuleId = C_ucModuleNotInitialized;
HMU_tdstMemoryStructure HMU_g_stMemoryStructure;

unsigned long HMU_g_ulLastSndDirectAlloc;
void *HMU_g_p_vSndDirectSoundAlloc[1000];

/* 0x00403090 */
void *HMU_fn_p_vMalloc(unsigned long ulSize, unsigned char bTempMalloc)
{
	void *p_vReturn;
	e_ucHMUStaticBlocks eMemoryBlockUse;

	HMU_fn_vEnterCriticalSection();
	if (bTempMalloc)
		eMemoryBlockUse = HMU_fn_ucGetActualTempMemoryBlockUsed();
	else
		eMemoryBlockUse = HMU_fn_ucGetActualNormalMemoryBlockUsed();
	if (ulSize == 0)
	{
		Erm_M_ClearLastError(C_ucErmDefaultChannel);
		Erm_M_UpdateLastError(HMU, C_ucErmDefaultChannel, 4, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
	}
	if (bTempMalloc)
		Mmg_fn_vDisableAllocationError();
	Mmg_M_SetModeAlloc4Ch(HMU, eMemoryBlockUse, C_ucMmgDefaultChannel);
	p_vReturn = Mmg_fn_p_vAlloc4Ch(ulSize, C_ucMmgDefaultChannel);
	if (p_vReturn == NULL)
	{
		if (bTempMalloc)
		{
			if (!HMU_g_stMemoryStructure.bUseDynamicMemory[eMemoryBlockUse])
				HMU_g_stMemoryStructure.bUseDynamicMemory[eMemoryBlockUse] = 1;
			Mmg_M_SetModeAlloc4Ch(HMU, E_ucDynamic, C_ucMmgDefaultChannel);
			p_vReturn = Mmg_fn_p_vAlloc4Ch(ulSize, C_ucMmgDefaultChannel);
			if (p_vReturn == NULL)
			{
				Erm_M_ClearLastError(C_ucErmDefaultChannel);
				Erm_M_UpdateLastError(HMU, C_ucErmDefaultChannel, 6, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
			}
		}
		else
		{
			Erm_M_ClearLastError(C_ucErmDefaultChannel);
			Erm_M_UpdateLastError(HMU, C_ucErmDefaultChannel, 8, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
		}
	}
	Mmg_fn_vEnableAllocationError();
	if (!bTempMalloc && p_vReturn != NULL)
		memset(p_vReturn, 0, ulSize);
	HMU_g_stMemoryStructure.u32NumberOfAllocation[eMemoryBlockUse]++;
	HMU_fn_vLeaveCriticalSection();
	return p_vReturn;
}

/* 0x004031D0 */
void HMU_fn_vFree(void *p_vVariable, unsigned char bTempMalloc)
{
	void **p_vPointer = (void **)p_vVariable;
	void *p_vBeginBloc;
	unsigned short uwBlocId;
	e_ucHMUStaticBlocks eMemoryBlockUse;

	HMU_fn_vEnterCriticalSection();
	if (!HMU_fn_bIsInitialized())
	{
		HMU_fn_vLeaveCriticalSection();
		return;
	}
	Mmg_fn_vWhereIs(*p_vPointer, &uwBlocId, &p_vBeginBloc);
	if (uwBlocId == 0xFFFF)
	{
		if (bTempMalloc)
			eMemoryBlockUse = HMU_fn_ucGetActualTempMemoryBlockUsed();
		else
			eMemoryBlockUse = HMU_fn_ucGetActualNormalMemoryBlockUsed();
		Mmg_M_SetModeAlloc4Ch(HMU, E_ucDynamic, C_ucMmgDefaultChannel);
	}
	else
	{
		eMemoryBlockUse = (unsigned char)uwBlocId;
		if (!HMU_g_stMemoryStructure.bIsInitialized[eMemoryBlockUse])
		{
			HMU_fn_vLeaveCriticalSection();
			return;
		}
		Mmg_M_SetModeAlloc4Ch(HMU, (unsigned char)eMemoryBlockUse, C_ucMmgDefaultChannel);
	}
	HMU_g_stMemoryStructure.u32NumberOfAllocation[eMemoryBlockUse]--;
	Mmg_fn_vFree4Ch(*p_vPointer, C_ucMmgDefaultChannel);
	*p_vPointer = NULL;
	HMU_fn_vLeaveCriticalSection();
}

/* 0x00403290 */
void *HMU_fn_pvSndMalloc(unsigned long ulSize)
{
	static unsigned char bFirstTime = 1;
	unsigned long i;
	unsigned char ucOldHMUTempBloc;
	void *p_vReturn;

	/* the sound's thread allocates too: nobody may see the block in use while it is another one */
	HMU_fn_vEnterCriticalSection();
	if (bFirstTime)
	{
		memset(HMU_g_p_vSndDirectSoundAlloc, 0, sizeof(HMU_g_p_vSndDirectSoundAlloc));
		HMU_g_ulLastSndDirectAlloc = 0;
		bFirstTime = 0;
	}
	if (!HMU_fn_bIsInitialized())
	{
		p_vReturn = malloc(ulSize);
		for (i = 0; i < 1000 && HMU_g_p_vSndDirectSoundAlloc[i] != NULL; i++) ;
		if (i != 1000)
		{
			HMU_g_p_vSndDirectSoundAlloc[i] = p_vReturn;
			HMU_g_ulLastSndDirectAlloc = (i > HMU_g_ulLastSndDirectAlloc) ? i : HMU_g_ulLastSndDirectAlloc;
		}
		else
		{
			Erm_M_ClearLastError(C_ucErmDefaultChannel);
			Erm_M_UpdateLastError(HMU, C_ucErmDefaultChannel, 9, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
		}
	}
	else
	{
		ucOldHMUTempBloc = HMU_fn_ucGetActualTempMemoryBlockUsed();
		HMU_fn_vSetActualTempMemoryBlock(E_ucHMUFixTempMemoryBlock);
		p_vReturn = HMU_fn_p_vMalloc(ulSize, 1);
		HMU_fn_vSetActualTempMemoryBlock(ucOldHMUTempBloc);
	}
	HMU_fn_vLeaveCriticalSection();
	return p_vReturn;
}

/* 0x00403370 */
void HMU_fn_vSndFree(void **p_vPointer)
{
	unsigned long i;
	unsigned char ucOldHMUTempBloc;
	void *p_vBeginBloc;
	unsigned short uwBlocId;

	HMU_fn_vEnterCriticalSection();
	Mmg_fn_vWhereIs(*p_vPointer, &uwBlocId, &p_vBeginBloc);
	if (!HMU_fn_bIsInitialized() || uwBlocId == 0xFFFF)
	{
		for (i = 0; i <= HMU_g_ulLastSndDirectAlloc; i++)
		{
			if (HMU_g_p_vSndDirectSoundAlloc[i] == *p_vPointer)
			{
				free(*p_vPointer);
				*p_vPointer = NULL;
				HMU_g_p_vSndDirectSoundAlloc[i] = NULL;
				HMU_fn_vLeaveCriticalSection();
				return;
			}
		}
	}
	if (HMU_fn_bIsInitialized())
	{
		ucOldHMUTempBloc = HMU_fn_ucGetActualTempMemoryBlockUsed();
		HMU_fn_vSetActualTempMemoryBlock(E_ucHMUFixTempMemoryBlock);
		HMU_fn_vFree(p_vPointer, 1);
		HMU_fn_vSetActualTempMemoryBlock(ucOldHMUTempBloc);
	}
	HMU_fn_vLeaveCriticalSection();
}
