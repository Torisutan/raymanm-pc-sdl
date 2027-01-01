/* GAM/MenuHidden.h -- what the game has but never shows, with UnusedContent=1 in Ubi.ini. */
#ifndef GAM_MENUHIDDEN_H
#define GAM_MENUHIDDEN_H

extern unsigned char GAM_g_ucUnusedContent;

void GAM_fn_vAddHiddenButtons(void);
void GAM_fn_vUpdateHiddenPages(void);
void GAM_fn_vOpenPausePages(void);
void GAM_fn_vSetWidescreen(unsigned char bWidescreen);

#endif
