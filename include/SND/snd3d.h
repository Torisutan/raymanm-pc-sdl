/* SND/snd3d.h -- C functions of SND/snd3d.cpp for other files. */
#ifndef SND_SND3D_H
#define SND_SND3D_H

#include "SND/snddef.h"
#include "SND/sndtype.h"

#ifdef __cplusplus
extern "C" {
#endif

long __stdcall SND_fn_hGetCurrentSoundHandle(void);
long __stdcall SND_fn_s32AddSemaphoreSound(long s32_SemaphoreId, long s32_SemaphoreSize);
long __stdcall SND_fn_bRemoveSemaphoreSound(long s32_SemaphoreId);
long __stdcall SND_fn_s32SendRequestSemaphoreSound(long s32_SemaphoreId, long s32_ObjectId, long s32_ChannelId, long s32_TypeId, SND_tduRefEvt u_RefEvt, long s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc);
long __stdcall SND_fn_s32SendRequestSound(long s32_ObjectId, long s32_ChannelId, long s32_TypeId, SND_tduRefEvt u_RefEvt, long s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc);
long __stdcall SND_fn_s32GetSoundHandleState(long s32_ObjectId, long s32_TypeId, long s32_HandleId);
long __stdcall SND_fn_bIsSoundPlaying(SND_tduRefEvt u_RefEvt);
void SND_fn_vSynchroSound(void);
SndReal SND_fn_rGetPosSound(long handle);
void __stdcall SND_fn_vSetNearestMicro(long lValue);
void __stdcall SND_fn_vDisplayError(unsigned short uwErrNum, char *message);
void SND_fn_vSetDopplerFactorSound(SndReal factor);
void SND_fn_vChangeVolumeSound(long indice, long type, long lNewVolume);
void SND_fn_vSetStereoSound(SndBool active);
void SND_PrintUsedStaticMemory(void);
SndBool SND_fn_bGetStereoSound(void);
SndBool SND_fn_bIsMusicPlayingSound(void);
SND_tdstBlockEvent *SND_fn_pstGetLastEventForObjectTypeSound(long type);

#ifdef __cplusplus
}
#endif

#endif
