#include <stdio.h>

#include "FIL/Specif/PC_Path.h"
#include "GAM/Edition.h"

GAM_tdeEdition GAM_g_eEdition = GAM_eRaymanM;

/* Rayman Arena keeps its sounds in one file, Rayman M has them loose */
void GAM_fn_vInitEdition(void)
{
    FILE *p_stFile = FIL_fn_p_stOpenFile("FishBin/Sound.cnt", "rb");

    if (p_stFile == NULL)
        return;
    fclose(p_stFile);
    GAM_g_eEdition = GAM_eRaymanArena;
}
