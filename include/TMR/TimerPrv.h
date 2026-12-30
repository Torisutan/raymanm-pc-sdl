#ifndef __U_TIMER_H__
#define __U_TIMER_H__

#include "TMR/Struct.h"

#define  fn_wTimerReleaseEvents()

void            fn_vTimerGetCounter( short, stTimerCount *);
unsigned long   fn_ulTimerTickPerSecond(short);

unsigned long fn_ulTimerEventTickPerSecond(short);

void fn_vTimerWait(unsigned long);

#endif
