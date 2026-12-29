/* SND/sndslider.h -- C functions of SND/sndslider.cpp for other files. */
#ifndef SND_SNDSLIDER_H
#define SND_SNDSLIDER_H

#ifdef __cplusplus
extern "C" {
#endif

long __stdcall SND_fn_s32AddVolumeLineSound(void);
void SND_fn_vSetVolumeLineSound(long s32_LineId, long s32_VolValue);
long SND_fn_s32GetVolumeLineSound(long s32_LineId);
long SND_fn_lCreateMicroSound(void);

#ifdef __cplusplus
}
#endif

#endif
