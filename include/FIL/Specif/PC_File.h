#ifndef FIL_SPECIF_PC_FILE_H
#define FIL_SPECIF_PC_FILE_H
#include "FIL/FIL_Pub.h"

#define FIL_PATH_BUFFER_SIZE  0x104

#define FIL_PATH_BUFFER_COUNT 14

extern char FIL_g_aaszPathRegistry[FIL_PATH_BUFFER_COUNT][FIL_PATH_BUFFER_SIZE];

#define FIL_PATH_BUFFER(i) (FIL_g_aaszPathRegistry[i])


void  fn_vSetOptionsDataPath(char *szDirectory);

 char *fn_szGetVignettesDataPath(void);

void  fn_vSetVignettesDataPath(char *szDirectory);

void  fn_vSetGraphicsClassesDataPath(char *szDirectory);

void  fn_vSetSoundDataPath(char *szDirectory);

    char *fn_szGetLevelsDataPath(void);

void  fn_vSetLevelsDataPath(char *szDirectory);

void  fn_vSetWorldDataPath(char *szDirectory);

char *fn_szGetGameDataPath(void);

void  fn_vSetGameDataPath(char *szDirectory);

char *fn_szGetEngineDLLPath(void);

void  fn_vSetEngineDLLPath(char *szDirectory);

extern unsigned char g_ucFILModuleId;

char *FUN_0050cab0(void);
void fn_vSetVideosDataPath(char *p_szPath);
char *fn_szGetVideosDataPath(void);

#endif
