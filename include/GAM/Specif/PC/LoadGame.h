/* GAM/specif/PC/LoadGame.h -- functions of GAM/specif/PC/LoadGame.c for other files. */
#ifndef GAM_SPECIF_PC_LOADGAME_H
#define GAM_SPECIF_PC_LOADGAME_H

void GAM_fn_vReadStringInUbiIniFile(char *szSection, char *szKey, long lSize, char *szValue);
long GAM_fn_lReadIntInUbiIniFile(char *szKey, long lDefault);
void GAM_fn_vWriteStringInUbiIniFile(char *szSection, char *szKey, char *szValue);
char *GAM_fn_szGetTexturesFileName(void);
char *GAM_fn_szGetVignettesFileName(void);

#endif
