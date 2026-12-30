#include "FIL/Specif/PC_Path.h"
#include "GAM/Edition.h"
#include <stdio.h>

GAM_tdeEdition GAM_g_eEdition = GAM_eRaymanM;

static char *gs_a_szGameName[] = { "RaymanM", "Rayman Arena" };
static char *gs_a_szTitle[] = { "Rayman M", "Rayman Arena" };

/* Rayman Arena keeps its sounds in one file, Rayman M has them loose */
void GAM_fn_vInitEdition(void)
{
    FILE *p_stFile = FIL_fn_p_stOpenFile("FishBin/Sound.cnt", "rb");

    if (p_stFile == NULL)
        return;
    fclose(p_stFile);
    GAM_g_eEdition = GAM_eRaymanArena;
}

char *GAM_fn_szGetGameName(void)
{
    return gs_a_szGameName[GAM_g_eEdition];
}

char *GAM_fn_szGetTitle(void)
{
    return gs_a_szTitle[GAM_g_eEdition];
}
