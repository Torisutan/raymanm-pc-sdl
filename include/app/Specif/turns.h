/* app/Specif/turns.h -- the system's side of LAN runs (app/regress.c): the instances are programs that take turns */
#ifndef APP_SPECIF_TURNS_H
#define APP_SPECIF_TURNS_H

#include <SDL3/SDL_atomic.h>

#define REGRESS_C_iMaxNet   4

/* a turn for each instance of the group, and a number all of them share, 0 at first. NULL: failed */
SDL_AtomicInt *REGRESS_fn_p_stOpenTurns(unsigned long ulGroup, int iNbNet);
void REGRESS_fn_vGiveTurn(int iNet);
int  REGRESS_fn_bWaitTurn(int iNet, unsigned long ulMilliseconds);
/* the program ends at once, without a goodbye to the other instances */
void REGRESS_fn_vDie(void);

#endif
