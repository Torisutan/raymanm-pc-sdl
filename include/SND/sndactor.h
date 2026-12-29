/* SND/sndactor.h -- C functions of SND/sndactor.cpp for other files. */
#ifndef SND_SNDACTOR_H
#define SND_SNDACTOR_H

#include "SND/snddef.h"
#include "SND/sndtype.h"

#ifdef __cplusplus
extern "C" {
#endif

int SND_fn_iInitSound(SND_tdstInitStruct *p_stInit);
long SND_fn_iDesInitSound(void);
void __stdcall SND_fn_vGetDefaultRollOff(RollOffParam *rolloff);
void __stdcall SND_fn_vSetDefaultRollOff(RollOffParam *rolloff);
long SND_fn_lAddObjectTypeSound2(tdstAllRetObjectSound *pst_IActor, long s32_VolId);
void SND_fn_vKillObjectSound2(long s32_ObjectId, long s32_TypeId);
void SND_fn_vKillAllObjectTypeSound(long s32_TypeId);
void SND_fn_vPauseAllObjectTypeSound(long s32_TypeId);
void SND_fn_vResumeAllObjectTypeSound(long s32_TypeId);
void SND_fn_vPauseSound(void);
void SND_fn_vResumeSound(void);
void __stdcall SND_fn_vKillAllObjectSound(void);

#ifdef __cplusplus
}
#endif

#endif
