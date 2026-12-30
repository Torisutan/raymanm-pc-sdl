/* GAM/Edition.h -- the game whose data are loaded. */
#ifndef GAM_EDITION_H
#define GAM_EDITION_H

typedef enum GAM_tdeEdition_
{
    GAM_eRaymanM,
    GAM_eRaymanArena
} GAM_tdeEdition;

#ifdef __cplusplus
extern "C" {
#endif

extern GAM_tdeEdition GAM_g_eEdition;

void GAM_fn_vInitEdition(void);
char *GAM_fn_szGetGameName(void);   /* the section of Ubi.ini and the user's folder */
char *GAM_fn_szGetTitle(void);

#ifdef __cplusplus
}
#endif

#endif
