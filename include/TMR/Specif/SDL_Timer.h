/* TMR/Specif/SDL_Timer.h -- the clock of the port: every module asks here (SDL). */
#ifndef TMR_SPECIF_SDL_TIMER_H
#define TMR_SPECIF_SDL_TIMER_H

#include <SDL3/SDL.h>
#include "TMR/Timer.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned long TMR_fn_ulGetTicks(void);
unsigned long TMR_fn_ulGetNetTicks(void);
void          TMR_fn_vGetLocalTime(SDL_DateTime *_p_stTime);

/* TMR/TimerPrv.h; type 1: the finest clock there is */
void          fn_vTimerGetCounter(short, stTimerCount *);
unsigned long fn_ulTimerTickPerSecond(short);

#ifdef __cplusplus
}
#endif

#endif
