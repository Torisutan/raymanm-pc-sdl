#ifndef GLI_SPECIF_PC_DISPLAYMODE_H
#define GLI_SPECIF_PC_DISPLAYMODE_H

typedef struct GLI_tdstDisplayMode_
{
    unsigned char bFullScreen;
    long          lWidth;
    long          lHeight;
    long          lBitsPerPixel;
} GLI_tdstDisplayMode;

extern GLI_tdstDisplayMode DAT_0084B680;
extern GLI_tdstDisplayMode DAT_0084B690;

extern unsigned long GLI_gs_lNumberOfDisplayModes;

long __cdecl GLI_PC_lFindDisplayMode(unsigned long ulWidth, unsigned long ulHeight, unsigned long ulBpp);

long          __cdecl GLI_PC_fn_bApplyDeferredMode(void);

long          __cdecl GLI_PC_bInitDisplayModes(void);

long __cdecl GLI_fn_lAddDisplayMode(long lModeId, long lWidth, long lHeight, long lBpp);

long GLI_fn_lDisplayModeBPP(void);

long          __cdecl GLI_lIsDisplayModeAvailable(long lSlot);
long          __cdecl GLI_fn_lGetNumberOfDisplayModes(void);
long          __cdecl GLI_fn_lGetCurrentDisplayMode(void);
long          __cdecl GLI_fn_lGetDisplayModeDescription(long lMode, char *szName);
long          __cdecl GLI_fn_iSaveCurrentDisplayMode(void);

long GLI_fn_lDisplayModeHeight(void);
long GLI_fn_lDisplayModeWidth(void);
long GLI_fn_lIsFullScreenMode(void);

void GLI_fn_vInitInstantFadeIn(unsigned long ulNumberOfFrame);
void FUN_0040FAA0(void);
void GLI_fn_vDoCompleteFadeOut(unsigned long ulNumberOfFrame);
void FUN_0040F930(unsigned long ulNumberOfFrame);
long __cdecl GLI_fn_lChooseDisplayMode(void);

#endif
