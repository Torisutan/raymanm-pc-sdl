#ifndef FIL_SPECIF_PC_FILE_H
#define FIL_SPECIF_PC_FILE_H
#include "FIL/FIL_Pub.h"

#define FIL_PATH_BUFFER_SIZE  0x104

#define FIL_PATH_BUFFER_COUNT 14

extern char FIL_g_aaszPathRegistry[FIL_PATH_BUFFER_COUNT][FIL_PATH_BUFFER_SIZE];

#define FIL_PATH_BUFFER(i) (FIL_g_aaszPathRegistry[i])


void  __cdecl fn_vSetOptionsDataPath(char *szDirectory);

 char *__cdecl fn_szGetVignettesDataPath(void);

void  __cdecl fn_vSetVignettesDataPath(char *szDirectory);

void  __cdecl fn_vSetGraphicsClassesDataPath(char *szDirectory);

void  __cdecl fn_vSetSoundDataPath(char *szDirectory);

    char *__cdecl fn_szGetLevelsDataPath(void);

void  __cdecl fn_vSetLevelsDataPath(char *szDirectory);

void  __cdecl fn_vSetWorldDataPath(char *szDirectory);

char *__cdecl fn_szGetGameDataPath(void);

void  __cdecl fn_vSetGameDataPath(char *szDirectory);

char *__cdecl fn_szGetEngineDLLPath(void);

void  __cdecl fn_vSetEngineDLLPath(char *szDirectory);

extern unsigned char g_ucFILModuleId;

char *FUN_0050cab0(void);
void FUN_0050CB60(char *p_szPath);
char *FUN_0050CB80(void);

#endif
