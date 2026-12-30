/* SND/sndbank.h -- C functions of SND/sndbank.cpp for other files. */
#ifndef SND_SNDBANK_H
#define SND_SNDBANK_H

#ifdef __cplusplus
extern "C" {
#endif

int SND_fn_bInitDataLoadSnd(const char *szName);
int SND_fn_bLoadBank(const char *szName);
int SND_fn_bUnloadBank(const char *szName);
void SND_fn_vFinishLoad(const char *szName);
char *SND_fn_czGetProjectDirectory(void);
void *SND_fn_pstGetBlockEventFromId(unsigned int uiId);

#ifdef __cplusplus
}
#endif

#endif
