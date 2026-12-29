/* GAM/specif/PC/LoadGame.h -- functions of GAM/specif/PC/LoadGame.c for other files. */
#ifndef GAM_SPECIF_PC_LOADGAME_H
#define GAM_SPECIF_PC_LOADGAME_H

void FUN_0042DA30(char *szSection, char *szKey, long lSize, char *szValue);
long GAM_fn_lReadIntInUbiIniFile(char *szKey, long lDefault);
void GAM_fn_vWriteStringInUbiIniFile(char *szSection, char *szKey, char *szValue);
char *FUN_0042DB40(void);
char *FUN_0042DBE0(void);

#endif
