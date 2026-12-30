/* FIL/Specif/PC_PicJPG.h -- functions of FIL/Specif/PC_PicJPG.c for other files. */
#ifndef FIL_SPECIF_PC_PICJPG_H
#define FIL_SPECIF_PC_PICJPG_H

struct FIL_tdstGF_;
void FIL_fn_vSaveJPG(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadJPG(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);

#endif
