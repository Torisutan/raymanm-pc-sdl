#ifndef MMG_SPECIF_PC_CPAMMG_H
#define MMG_SPECIF_PC_CPAMMG_H

#include <SDL3/SDL_mutex.h>
#include <SDL3/SDL_thread.h>

extern SDL_Mutex *g_p_stMmgMutex;

#define MMG_PC_M_ulGetCurrentThreadId() ((unsigned long)SDL_GetCurrentThreadID())

#endif
