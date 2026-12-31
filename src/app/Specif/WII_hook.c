/* app/Specif/WII_hook.c -- test only: the system's side of the harness (app/regress.c) on the Wii, for runs without a LAN. The linker
 * sends the game's calls of time here (--wrap in CMakeLists.txt) */
#ifdef GEKKO

#include <SDL3/SDL_init.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "app/regress.h"
#include "app/Specif/turns.h"

time_t __real_time(time_t *p);

int REGRESS_fn_bEngine(void)
{
    return SDL_IsMainThread();
}

/* SDL asks for the time before main has read the environment: too early to ask whether a test runs */
time_t __wrap_time(time_t *p)
{
    time_t t = getenv("RM_REGRESS_OUT") != NULL && REGRESS_fn_bActive() ? (time_t)(1007121600 + REGRESS_fn_ulClock(0) / 1000) : __real_time(NULL);

    if (p != NULL)
        *p = t;
    return t;
}

void REGRESS_fn_vResetSockets(void)
{
}

SDL_AtomicInt *REGRESS_fn_p_stOpenTurns(unsigned int ulGroup, int iNbNet)
{
    return NULL;
}

void REGRESS_fn_vGiveTurn(int iNet)
{
}

int REGRESS_fn_bWaitTurn(int iNet, unsigned int ulMilliseconds)
{
    return 0;
}

void REGRESS_fn_vDie(void)
{
    _exit(0);
}

#endif
