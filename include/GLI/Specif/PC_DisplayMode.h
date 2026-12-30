#ifndef GLI_SPECIF_PC_DISPLAYMODE_H
#define GLI_SPECIF_PC_DISPLAYMODE_H

typedef struct GLI_tdstDisplayMode_
{
    unsigned char bFullScreen;
    long          lWidth;
    long          lHeight;
    long          lBitsPerPixel;
} GLI_tdstDisplayMode;

extern GLI_tdstDisplayMode GLI_g_stRequestedDisplayMode;
extern GLI_tdstDisplayMode GLI_g_stDisplayMode;

extern unsigned long GLI_gs_lNumberOfDisplayModes;

long GLI_PC_lFindDisplayMode(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBpp);

long          GLI_PC_fn_bApplyDeferredMode(void);

long          GLI_PC_bInitDisplayModes(void);

long GLI_fn_lAddDisplayMode(long lModeId, long lWidth, long lHeight, long lBpp);

long GLI_fn_lDisplayModeBPP(void);

long          GLI_lIsDisplayModeAvailable(long lSlot);
long          GLI_fn_lGetNumberOfDisplayModes(void);
long          GLI_fn_lGetCurrentDisplayMode(void);
long          GLI_fn_lGetDisplayModeDescription(long lMode, char *szName);
long          GLI_fn_iSaveCurrentDisplayMode(void);

long GLI_fn_lDisplayModeHeight(void);
long GLI_fn_lDisplayModeWidth(void);
long GLI_fn_lIsFullScreenMode(void);

void GLI_fn_vInitInstantFadeIn(unsigned long ulNumberOfFrame);
void GLI_fn_vDoInstantFadeIn(void);
void GLI_fn_vDoCompleteFadeOut(unsigned long ulNumberOfFrame);
void GLI_fn_vDoCompleteFadeIn(unsigned long ulNumberOfFrame);
long GLI_fn_lChooseDisplayMode(void);

#endif
