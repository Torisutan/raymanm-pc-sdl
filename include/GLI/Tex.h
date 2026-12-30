/* GLI/Tex.h -- functions of GLI/Tex.c for other files. */
#ifndef GLI_TEX_H
#define GLI_TEX_H

struct GLI_tdstTexture_;
struct GLI_tdstTexture_ *GLI_fn_p_stCreateRenderingTexture(unsigned short uwHeight, unsigned short uwWidth);
void GLI_fn_vFreeRenderingTexture(struct GLI_tdstTexture_ *p_stTexture);
long GLI_fn_lReadTextureFile(struct GLI_tdstTexture_ *p_stTexture, char *szFileName, void *pBuffer);
void GLI_DRV_vUnLoadTextures(void);
struct GLI_tdstTexture_ *GLI_fn_p_stFindTexture(const char *szFileName); /* among those of the level; NULL: none */
int TEX_fn_lGetTextureCaps(struct GLI_tdstTexture_ *p_stTexture);
void TEX_fn_vSetTextureCaps(struct GLI_tdstTexture_ *p_stTexture, int _lTextureCaps);

#endif
