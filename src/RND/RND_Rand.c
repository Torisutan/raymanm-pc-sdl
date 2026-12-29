/* RND/RND_Rand.c -- rand() of Microsoft's C library, which the original used. Engine thread only. */
#include "RND/RND_Rand.h"
#include "app/regress.h"

static unsigned int gs_uiSeed = 1;

void RND_fn_vSetRandSeed(unsigned int _uiSeed)
{
    gs_uiSeed = _uiSeed;
}

int RND_fn_iRand(void)
{
    if (REGRESS_fn_bActive())
        return REGRESS_fn_iRand();
    gs_uiSeed = gs_uiSeed * 214013 + 2531011;
    return (gs_uiSeed >> 16) & RND_C_iMaxRand;
}
