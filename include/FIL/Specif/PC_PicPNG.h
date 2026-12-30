/* FIL/Specif/PC_PicPNG.h -- functions of FIL/Specif/PC_PicPNG.c for other files. */
#ifndef FIL_SPECIF_PC_PICPNG_H
#define FIL_SPECIF_PC_PICPNG_H

struct FIL_tdstGF_;
void FIL_fn_vSavePNG(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadPNG(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);

#endif
