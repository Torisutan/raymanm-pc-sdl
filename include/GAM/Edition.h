/* GAM/Edition.h -- the game whose data are loaded. */
#ifndef GAM_EDITION_H
#define GAM_EDITION_H

typedef enum GAM_tdeEdition_
{
    GAM_eRaymanM,
    GAM_eRaymanArena
} GAM_tdeEdition;

extern GAM_tdeEdition GAM_g_eEdition;

void GAM_fn_vInitEdition(void);

#endif
