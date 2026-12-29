#ifndef __HMU_H__
#define __HMU_H__


#if defined(__cplusplus)
extern "C"
{
#endif

extern void *HMU_fn_p_vMalloc(unsigned long ulSize, unsigned char bTempMalloc);
extern void HMU_fn_vFree(void *p_vVariable, unsigned char bTempMalloc);   /* address of the pointer; it is set to NULL */

extern void *HMU_fn_pvSndMalloc(unsigned long ulSize);
extern void HMU_fn_vSndFree(void **p_vPointer);

extern void HMU_fn_vFirstInit(void);
extern void HMU_fn_vInitNormalFixMemory(unsigned long _ulNormalMemSize);
extern void HMU_fn_vInitTempFixMemory(unsigned long _ulTempMemSize);
extern void HMU_fn_vInitNormalLevelMemory(unsigned long _ulNormalMemSize);
extern void HMU_fn_vInitTempLevelMemory(unsigned long _ulTempMemSize);
extern void HMU_fn_vDeleteLevelMemories(void);
extern void HMU_fn_vSetMemoriesInFixMode(void);
extern void HMU_fn_vSetMemoriesInLevelMode(void);
extern void HMU_fn_vSetActualNormalMemoryBlock(unsigned char ucBlocNumber);
extern void HMU_fn_vSetActualTempMemoryBlock(unsigned char ucBlocNumber);
extern unsigned char HMU_fn_ucGetActualNormalMemoryBlockUsed(void);
extern unsigned char HMU_fn_ucGetActualTempMemoryBlockUsed(void);
extern unsigned char HMU_fn_ucGetFixNormalMemoryBlock(void);
extern unsigned char HMU_fn_ucGetLevelNormalMemoryBlock(void);
extern void HMU_fn_vInitBinaryMemory(unsigned long _ulNormalMemSize);
extern void HMU_fn_vSetMemoriesInBinaryMode(void);

#if defined(__cplusplus)
}
#endif

#endif
