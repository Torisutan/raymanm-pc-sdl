#include <SDL3/SDL.h>
#include "MMG/Specif/SDL_CpaMmg.h"

static SDL_Mutex *gs_p_stMutex;

void Mmg_fn_vCreateCriticalSection(void)
{
    gs_p_stMutex = SDL_CreateMutex();
}

void Mmg_fn_vEnterCriticalSection(void)
{
    SDL_LockMutex(gs_p_stMutex);
}

void Mmg_fn_vLeaveCriticalSection(void)
{
    SDL_UnlockMutex(gs_p_stMutex);
}

unsigned long Mmg_fn_ulGetCurrentThreadId(void)
{
    return (unsigned long)SDL_GetCurrentThreadID();
}
