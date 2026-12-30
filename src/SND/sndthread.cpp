#include <SDL3/SDL.h>
#include "SND/smap.hpp"
#include "SND/sndthread.hpp"

usnd::CCritSect usnd::g_oPlayCritSect;

struct tdstCritSect
{
    SDL_Mutex *m_p_stMutex;
};

struct tdstTimer
{
    void        *m_pvParam;
    tdpfn_vTimer m_pfnTimer;
    SDL_TimerID  m_uiId;
};

/* 0x0047B450 */
unsigned int usnd_uiCreateCritSect(void)
{
    tdstCritSect *p_stCritSect = (tdstCritSect *)usnd_malloc(sizeof(tdstCritSect));

    if (!p_stCritSect)
        return (unsigned int)p_stCritSect;
    p_stCritSect->m_p_stMutex = SDL_CreateMutex();
    return (unsigned int)p_stCritSect;
}

/* 0x0047B490 */
void usnd_vDeleteCritSect(unsigned int uiCS)
{
    tdstCritSect *p_stCritSect = (tdstCritSect *)uiCS;

    if (p_stCritSect)
    {
        SDL_DestroyMutex(p_stCritSect->m_p_stMutex);
        usnd_free(p_stCritSect);
    }
}

/* 0x0047B4B0 */
void usnd_vEnterCritSect(unsigned int uiCS)
{
    SDL_LockMutex(((tdstCritSect *)uiCS)->m_p_stMutex);
}

/* 0x0047B4E0 */
void usnd_vLeaveCritSect(unsigned int uiCS)
{
    SDL_UnlockMutex(((tdstCritSect *)uiCS)->m_p_stMutex);
}

/* 0x0047B500 */
static Uint32 SDLCALL fn_uiTimerCallback(void *p_vUser, SDL_TimerID uiId, Uint32 uiInterval)
{
    tdstTimer *p_stTimer = (tdstTimer *)p_vUser;

    p_stTimer->m_pfnTimer(uiId, p_stTimer->m_pvParam);
    return uiInterval;
}

/* 0x0047B520 */
tdstTimer *fn_uiCreateTimer(unsigned int uiDelay, unsigned int uiResolution, tdpfn_vTimer pfn_vTimer, void *pv_Param)
{
    tdstTimer *p_stTimer = (tdstTimer *)SDL_malloc(sizeof(tdstTimer));

    p_stTimer->m_pfnTimer = pfn_vTimer;
    p_stTimer->m_pvParam = pv_Param;
    p_stTimer->m_uiId = SDL_AddTimer(uiDelay, fn_uiTimerCallback, p_stTimer);
    if (!p_stTimer->m_uiId)
    {
        SDL_free(p_stTimer);
        return 0;
    }
    return p_stTimer;
}

/* 0x0047B570 */
void fn_vDeleteTimer(tdstTimer *p_stTimer)
{
    SDL_RemoveTimer(p_stTimer->m_uiId);
    SDL_free(p_stTimer);
}
