/* FIL/Specif/PC_PicBMP.h -- functions of FIL/Specif/PC_PicBMP.c for other files. */
#ifndef FIL_SPECIF_PC_PICBMP_H
#define FIL_SPECIF_PC_PICBMP_H

struct FIL_tdstGF_;
void FIL_fn_vSaveBMP(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadBMPWithoutInvertPicture(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);

#endif
