/* TMR/Specif/SDL_Timer.h -- the clock of the port: every module asks here (SDL). */
#ifndef TMR_SPECIF_SDL_TIMER_H
#define TMR_SPECIF_SDL_TIMER_H

#include "TMR/Timer.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct TMR_tdstDateTime_
{
    int lYear;
    int lMonth;
    int lDay;
    int lHour;
    int lMinute;
    int lSecond;
    int lMillisecond;
} TMR_tdstDateTime;

unsigned int TMR_fn_ulGetTicks(void);
unsigned int  TMR_fn_ulGetNetTicks(void);
void          TMR_fn_vGetLocalTime(TMR_tdstDateTime *_p_stTime);

/* TMR/TimerPrv.h; type 1: the finest clock there is */
void          fn_vTimerGetCounter(short, stTimerCount *);
unsigned int  fn_ulTimerTickPerSecond(short);

#ifdef __cplusplus
}
#endif

#endif
