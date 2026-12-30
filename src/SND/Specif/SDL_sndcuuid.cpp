#include <SDL3/SDL.h>
#include "RND/RND_Rand.h"
#include "SND/sndresdata.hpp"

/* 0x0046C1E0. Retail took the counter of the processor (rdtsc), which gives a new value at every call; the number
 * of calls does that for the slower performance counter. */
void usnd::CUUID::f_vGenerate(void)
{
    static bool  bFirst = true;
    static unsigned int uiNbCalls = 0;
    unsigned int uiCounter;
    SDL_Time     llTime = 0;
    Uint32       ulLow, ulHigh;

    uiCounter = (unsigned int)SDL_GetPerformanceCounter();
    m_uiLowWord = uiCounter + uiNbCalls++;
    if (bFirst)
    {
        RND_fn_vSetRandSeed(uiCounter);
        bFirst = false;
    }

    int iRandom = RND_fn_iRand();

    SDL_GetCurrentTime(&llTime);
    SDL_TimeToWindows(llTime, &ulLow, &ulHigh);
    m_uiHighWord = (ulHigh << 13) | ((ulLow >> 19) & 0x1F0) | (iRandom & 0xF);
    if (m_uiHighWord == 0)
        m_uiHighWord = 1;
    if (m_uiLowWord == 0)
        m_uiLowWord = 1;
}
