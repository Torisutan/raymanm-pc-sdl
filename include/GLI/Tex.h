/* GLI/Tex.h -- functions of GLI/Tex.c for other files. */
#ifndef GLI_TEX_H
#define GLI_TEX_H

struct GLI_tdstTexture_;
struct GLI_tdstTexture_ *__cdecl FUN_0040EBE0(unsigned short uwHeight, unsigned short uwWidth);
void __cdecl FUN_0040EC30(struct GLI_tdstTexture_ *p_stTexture);
long FUN_0040EC40(struct GLI_tdstTexture_ *p_stTexture, char *szFileName, void *pBuffer);
void FUN_0040F560(void);
int TEX_fn_lGetTextureCaps(struct GLI_tdstTexture_ *p_stTexture);
void TEX_fn_vSetTextureCaps(struct GLI_tdstTexture_ *p_stTexture, int _lTextureCaps);

#endif
