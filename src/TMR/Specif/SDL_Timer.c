/* TMR/Specif/SDL_Timer.c: the clocks of the system. A test run has a clock of its own (app/regress.c). */
#include <SDL3/SDL.h>
#include "TMR/Specif/SDL_Timer.h"
#include "app/regress.h"

/* milliseconds since the start */
unsigned long TMR_fn_ulGetTicks(void)
{
    if (REGRESS_fn_bActive())
        return REGRESS_fn_ulClock(REGRESS_fn_bEngine());
    return (unsigned long)SDL_GetTicks();
}

/* the same for the network, whose calls do not count in a test run: a session keeps its time while a level loads */
unsigned long TMR_fn_ulGetNetTicks(void)
{
    return REGRESS_fn_bActive() ? REGRESS_fn_ulClock(0) : (unsigned long)SDL_GetTicks();
}

/* date and time of day at this place */
void TMR_fn_vGetLocalTime(TMR_tdstDateTime *_p_stTime)
{
    SDL_Time     llTime;
    SDL_DateTime stTime = { 2001, 11, 30, 12, 0, 0, 0, 5, 0 };

    if (!REGRESS_fn_bActive() && SDL_GetCurrentTime(&llTime))
        SDL_TimeToDateTime(llTime, &stTime, true);
    _p_stTime->lYear = stTime.year;
    _p_stTime->lMonth = stTime.month;
    _p_stTime->lDay = stTime.day;
    _p_stTime->lHour = stTime.hour;
    _p_stTime->lMinute = stTime.minute;
    _p_stTime->lSecond = stTime.second;
    _p_stTime->lMillisecond = stTime.nanosecond / 1000000;
}

/* 0x0053F0F0 */
unsigned long fn_ulTimerTickPerSecond(short xType)
{
    switch (xType)
    {
    case 2:
    case 1:
        return REGRESS_fn_bActive() ? 1000000 : (unsigned long)SDL_GetPerformanceFrequency();
    case 0:
        return 1000;
    }
    return 0;
}

/* 0x0053F160 */
void fn_vTimerGetCounter(short i_TypeOfCount, stTimerCount *p_stTarget)
{
    Uint64 ullCounter;

    switch (i_TypeOfCount) {
    case 2:
    case 1:
        /* a LAN session keeps its time while a level loads: there these calls must not count */
        ullCounter = REGRESS_fn_bActive() ? (Uint64)REGRESS_fn_ulClock(REGRESS_fn_bEngine() ? 2 : 0) * 1000 : SDL_GetPerformanceCounter();
        break;
    case 0:
        ullCounter = TMR_fn_ulGetTicks();
        break;
    default:
        return;
    }
    p_stTarget->m_ulLowPart = (unsigned long)(ullCounter & 0xFFFFFFFF);
    p_stTarget->m_ulHighPart = (unsigned long)(ullCounter >> 32);
}
