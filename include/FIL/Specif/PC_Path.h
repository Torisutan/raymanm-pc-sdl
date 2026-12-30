/* PC_Path.h - names of files and folders, the user's folder and settings files (no retail counterpart). Every file of the
 * game is opened with FIL_fn_p_stOpenFile. Names are UTF-8, folders end at '\\' or '/'. */
#ifndef FIL_SPECIF_PC_PATH_H
#define FIL_SPECIF_PC_PATH_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* writes the name as the disk has it: '/' between folders, the spelling of what exists */
void FIL_fn_vFindPath(char *szPath);
int FIL_fn_bRemoveFile(const char *szPath);
unsigned char FIL_fn_bIsPathExist(const char *szPath);
FILE *FIL_fn_p_stOpenFile(const char *szName, const char *szMode);

/* the folder of Ubi.ini, saves and pictures, with '/' at its end; it exists after FIL_fn_vInitUserFolder */
void FIL_fn_vInitUserFolder(const char *szGame);
char *FIL_fn_szGetUserFolder(void);

/* a value of a settings file ("[section]", "key=value"); without the key szValue stays as it is */
void FIL_fn_vReadIniString(const char *szFile, const char *szSection, const char *szKey, char *szValue, long lSize);
void FIL_fn_vWriteIniString(const char *szFile, const char *szSection, const char *szKey, const char *szValue);

#ifdef __cplusplus
}
#endif

#endif /* FIL_SPECIF_PC_PATH_H */
