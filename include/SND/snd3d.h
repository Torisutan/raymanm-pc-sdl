/* SND/snd3d.h -- C functions of SND/snd3d.cpp for other files. */
#ifndef SND_SND3D_H
#define SND_SND3D_H

#include "SND/snddef.h"
#include "SND/sndtype.h"

#ifdef __cplusplus
extern "C" {
#endif

int SND_fn_hGetCurrentSoundHandle(void);
int SND_fn_s32AddSemaphoreSound(int s32_SemaphoreId, int s32_SemaphoreSize);
int SND_fn_bRemoveSemaphoreSound(int s32_SemaphoreId);
int SND_fn_s32SendRequestSemaphoreSound(int s32_SemaphoreId, SND_tdxObjectId x_ObjectId, SND_tdxObjectId x_ChannelId, int s32_TypeId, SND_tduRefEvt u_RefEvt, int s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc);
int SND_fn_s32SendRequestSound(SND_tdxObjectId x_ObjectId, SND_tdxObjectId x_ChannelId, int s32_TypeId, SND_tduRefEvt u_RefEvt, int s32_Prio, SND_td_pfn_vSoundCallback pfn_Proc);
int SND_fn_s32GetSoundHandleState(SND_tdxObjectId x_ObjectId, int s32_TypeId, int s32_HandleId);
int SND_fn_bIsSoundPlaying(SND_tduRefEvt u_RefEvt);
void SND_fn_vSynchroSound(void);
SndReal SND_fn_rGetPosSound(int handle);
void SND_fn_vSetNearestMicro(int lValue);
void SND_fn_vDisplayError(unsigned short uwErrNum, char *message);
void SND_fn_vSetDopplerFactorSound(SndReal factor);
void SND_fn_vChangeVolumeSound(SND_tdxObjectId indice, int type, int lNewVolume);
void SND_fn_vSetStereoSound(SndBool active);
void SND_PrintUsedStaticMemory(void);
SndBool SND_fn_bGetStereoSound(void);
SndBool SND_fn_bIsMusicPlayingSound(void);
SND_tdstBlockEvent *SND_fn_pstGetLastEventForObjectTypeSound(int type);

#ifdef __cplusplus
}
#endif

#endif
