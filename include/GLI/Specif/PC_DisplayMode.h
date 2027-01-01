#ifndef GLI_SPECIF_PC_DISPLAYMODE_H
#define GLI_SPECIF_PC_DISPLAYMODE_H

typedef struct GLI_tdstDisplayMode_
{
    unsigned char bFullScreen;
    int           lWidth;
    int           lHeight;
    int           lBitsPerPixel;
} GLI_tdstDisplayMode;

extern GLI_tdstDisplayMode GLI_g_stRequestedDisplayMode;
extern GLI_tdstDisplayMode GLI_g_stDisplayMode;

extern unsigned int GLI_gs_lNumberOfDisplayModes;

int GLI_fn_lDisplayModeBPP(void);

int           GLI_lIsDisplayModeAvailable(int lSlot);
int           GLI_fn_lGetNumberOfDisplayModes(void);
int           GLI_fn_lGetDisplayModeDescription(int lMode, char *szName);

int GLI_fn_lDisplayModeHeight(void);
int GLI_fn_lDisplayModeWidth(void);
int GLI_fn_lIsFullScreenMode(void);
extern unsigned char GLI_g_ucWidescreen;             /* 0: no picture wider than 4:3 */
void GLI_fn_vSetWidescreen(unsigned char bWidescreen);

void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame);
void GLI_fn_vDoInstantFadeIn(void);
void GLI_fn_vDoCompleteFadeOut(unsigned int ulNumberOfFrame);
void GLI_fn_vDoCompleteFadeIn(unsigned int ulNumberOfFrame);

#endif
