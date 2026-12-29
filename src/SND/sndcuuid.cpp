#include <stdlib.h>
#include "TMR/Specif/SDL_Timer.h"
#include "RND/RND_Rand.h"
#include "SND/sndresdata.hpp"

using namespace usnd;

CUUID usnd::CUUID::ms_NULL(0, 0);

/* 0x0046C1B0 */
usnd::CUUID::CUUID(void)
{
}

/* 0x0046C1C0 */
usnd::CUUID::CUUID(const CUUID &ro_Id) : m_uiHighWord(ro_Id.m_uiHighWord), m_uiLowWord(ro_Id.m_uiLowWord)
{
}

/* 0x0046C1E0. Retail took the counter of the processor (rdtsc), which gives a new value at every call; the number
 * of calls does that for the slower performance counter. */
void usnd::CUUID::f_vGenerate(void)
{
    static bool  bFirst = true;
    static unsigned int uiNbCalls = 0;
    stTimerCount stCounter;
    SDL_Time     llTime = 0;
    Uint32       ulLow, ulHigh;

    fn_vTimerGetCounter(C_wTimerFrequencyMedium, &stCounter);
    m_uiLowWord = stCounter.m_ulLowPart + uiNbCalls++;
    if (bFirst)
    {
        RND_fn_vSetRandSeed(stCounter.m_ulLowPart);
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

/* 0x0046C270 */
void usnd::CUUID::f_vReadFromFlow(CSrcFlow &ro_Flow)
{
    ReadFromFlow(ro_Flow, m_uiHighWord);
    ReadFromFlow(ro_Flow, m_uiLowWord);
}

/* 0x0046C2A0 */
void usnd::CUUID::f_vWriteToFlow(CDestFlow &ro_Flow) const
{
    WriteToFlow(ro_Flow, m_uiHighWord);
    WriteToFlow(ro_Flow, m_uiLowWord);
}
