/* GAM/specif/PC/LoadGame.h -- functions of GAM/specif/PC/LoadGame.c for other files. */
#ifndef GAM_SPECIF_PC_LOADGAME_H
#define GAM_SPECIF_PC_LOADGAME_H

void GAM_fn_vReadStringInUbiIniFile(char *szKey, int lSize, char *szValue);
int GAM_fn_lReadIntInUbiIniFile(char *szKey, int lDefault);
void GAM_fn_vWriteStringInUbiIniFile(char *szKey, char *szValue);
void GAM_fn_vWriteDisplayMode(void);
char *GAM_fn_szGetTexturesFileName(void);
char *GAM_fn_szGetVignettesFileName(void);

#endif
