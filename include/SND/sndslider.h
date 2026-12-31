/* SND/sndslider.h -- C functions of SND/sndslider.cpp for other files. */
#ifndef SND_SNDSLIDER_H
#define SND_SNDSLIDER_H

#ifdef __cplusplus
extern "C" {
#endif

int SND_fn_s32AddVolumeLineSound(void);
void SND_fn_vSetVolumeLineSound(int s32_LineId, int s32_VolValue);
int SND_fn_s32GetVolumeLineSound(int s32_LineId);
int SND_fn_lCreateMicroSound(void);

#ifdef __cplusplus
}
#endif

#endif
