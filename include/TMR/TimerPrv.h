#ifndef __U_TIMER_H__
#define __U_TIMER_H__

#include "TMR/Struct.h"

#define  fn_wTimerReleaseEvents()

void            fn_vTimerGetCounter( short, stTimerCount *);
unsigned int    fn_ulTimerTickPerSecond(short);

unsigned int fn_ulTimerEventTickPerSecond(short);

void fn_vTimerWait(unsigned int);

#endif
