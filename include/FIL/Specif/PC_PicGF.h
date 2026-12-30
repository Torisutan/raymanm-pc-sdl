/* FIL/Specif/PC_PicGF.h -- functions of FIL/Specif/PC_PicGF.c for other files. */
#ifndef FIL_SPECIF_PC_PICGF_H
#define FIL_SPECIF_PC_PICGF_H
#include "FIL/FIL_Pub.h"

struct FIL_tdstGF_;
void FIL_fn_vSaveGF(char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadGFWithoutInvertPicture(char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);
void FIL_fn_vLoadGFFromConcatFile(FIL_tdxHandleToConcatFile hConcatFile, char *p_szPath, char *p_szFileName, struct FIL_tdstGF_ *p_stGF);

#endif
