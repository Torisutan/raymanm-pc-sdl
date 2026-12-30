#ifndef GLI_SPECIF_PC_TEXTURE_H
#define GLI_SPECIF_PC_TEXTURE_H

#include "FIL/FIL_Pub.h"
#include "GLI/Specif/PC_Globals.h"

extern struct FIL_tdstConcatFile_ *GLI_g_hConcatTexturesFile;

void GLI_vDownLoadTexture(int bReload);

void GLI_PC_fn_vParseTexturesMemIni(char *szValue);

extern long g_lTextureMode;

long GLI_lGetLog2n(long lSize);

void GLI_vReloadTextures(void);

void VIG_fn_vAddToProgressBar(long lIncrement);

#endif
