/* GAM/GameITF.h -- functions of GAM/GameITF.c for other files. */
#ifndef GAM_GAMEITF_H
#define GAM_GAMEITF_H
#include "GLD/GLD_Pub.h"

int GAM_fn_iMain(int argc, char **argv);
int GAM_PC_fn_bExitEventOrEndOfGame(void);
void fn_vPumpWindowEvents(void);
void GAM_fn_vCaptureMouse(void);
void GAM_fn_vGiveMouseToGame(void);
void *GAM_fn_p_vGetWindowHandle(void);
void *GAM_fn_p_vGetWindow(void);         /* as the system knows it */
GLD_tdhDevice fn_hGetGLDDevice(unsigned long _ulValue);
char *GAM_PC_fn_szGetCmdLine(void);
void GLI_FatalExitOrSleep(void);
void fn_vFileNotFound(char *_szFileName);
void GAM_fn_vOpenURL(const char *_szAddress);
struct _SND_tdstInitStruct;
void fn_vInitSoundStruct(struct _SND_tdstInitStruct *p_stInit);

#endif
