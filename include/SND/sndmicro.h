/* SND/sndmicro.h -- C functions of SND/sndmicro.cpp for other files. */
#ifndef SND_SNDMICRO_H
#define SND_SNDMICRO_H

#ifdef __cplusplus
extern "C" {
#endif

void SND_fn_vDestroyMicroSound(long s32_MicroId);
void SND_fn_vSetRetMicroSound(tdstAllRetMicroSound *pst_IMicro);

#ifdef __cplusplus
}
#endif

#endif
