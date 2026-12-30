#ifndef MMG_SPECIF_SDL_CPAMMG_H
#define MMG_SPECIF_SDL_CPAMMG_H

/* one lock for all blocks of the memory manager */
void Mmg_fn_vCreateCriticalSection(void);
void Mmg_fn_vEnterCriticalSection(void);
void Mmg_fn_vLeaveCriticalSection(void);

unsigned long Mmg_fn_ulGetCurrentThreadId(void);

#endif
