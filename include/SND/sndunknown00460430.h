/* SND/sndunknown00460430.h -- C functions of SND/sndunknown00460430.cpp for other files. */
#ifndef SND_SNDUNKNOWN00460430_H
#define SND_SNDUNKNOWN00460430_H

#ifdef __cplusplus
extern "C" {
#endif

int __stdcall SND_fn_bInitDataLoadSnd(const char *szName);
int __stdcall SND_fn_bLoadBank(const char *szName);
int __stdcall SND_fn_bUnloadBank(const char *szName);
void __stdcall SND_fn_vFinishLoad(const char *szName);
char *FUN_00460B20(void);
void *__stdcall SND_fn_pstGetBlockEventFromId(unsigned int uiId);

#ifdef __cplusplus
}
#endif

#endif
