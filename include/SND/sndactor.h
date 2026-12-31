/* SND/sndactor.h -- C functions of SND/sndactor.cpp for other files. */
#ifndef SND_SNDACTOR_H
#define SND_SNDACTOR_H

#include "SND/snddef.h"
#include "SND/sndtype.h"

#ifdef __cplusplus
extern "C" {
#endif

int SND_fn_iInitSound(SND_tdstInitStruct *p_stInit);
int SND_fn_iDesInitSound(void);
void SND_fn_vGetDefaultRollOff(RollOffParam *rolloff);
void SND_fn_vSetDefaultRollOff(RollOffParam *rolloff);
int SND_fn_lAddObjectTypeSound2(tdstAllRetObjectSound *pst_IActor, int s32_VolId);
void SND_fn_vKillObjectSound2(SND_tdxObjectId x_ObjectId, int s32_TypeId);
void SND_fn_vKillAllObjectTypeSound(int s32_TypeId);
void SND_fn_vPauseAllObjectTypeSound(int s32_TypeId);
void SND_fn_vResumeAllObjectTypeSound(int s32_TypeId);
void SND_fn_vPauseSound(void);
void SND_fn_vResumeSound(void);
void SND_fn_vKillAllObjectSound(void);

#ifdef __cplusplus
}
#endif

#endif
