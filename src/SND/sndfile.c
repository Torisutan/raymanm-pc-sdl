#include <SDL3/SDL.h>
#include "cpa_std.h"
#include "SND/SND.h"
#include "SND/snderr.h"
#include "SND/sndfile.h"

/* 0x00462A00 */
SndBool SND_fn_bGetCurrentDirectory(char *czDir, int iMaxChar)
{
    char *szDirectory = SDL_GetCurrentDirectory();

    SDL_strlcpy(czDir, szDirectory ? szDirectory : "", iMaxChar);
    SDL_free(szDirectory);
    return czDir[0] != 0;
}

