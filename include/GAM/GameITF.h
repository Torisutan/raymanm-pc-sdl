/* GAM/GameITF.h -- functions of GAM/GameITF.c for other files. */
#ifndef GAM_GAMEITF_H
#define GAM_GAMEITF_H
#include "GLD/GLD_Pub.h"

int GAM_fn_iMain(int argc, char **argv);
int GAM_PC_fn_bExitEventOrEndOfGame(void);
void fn_vPumpWindowEvents(void);
void FUN_00401400(void);
void FUN_004013F0(void);
void *FUN_004013E0(void);
struct SDL_Window *GAM_fn_p_stGetWindow(void);
GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);
char *GAM_PC_fn_szGetCmdLine(void);
void GLI_FatalExitOrSleep(void);
void fn_vFileNotFound(char *_szFileName);
struct _SND_tdstInitStruct;
void fn_vInitSoundStruct(struct _SND_tdstInitStruct *p_stInit);

#endif
