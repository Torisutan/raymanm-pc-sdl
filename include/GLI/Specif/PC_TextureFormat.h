#ifndef GLI_SPECIF_PC_TEXTUREFORMAT_H
#define GLI_SPECIF_PC_TEXTUREFORMAT_H

unsigned long GLI_lGetBigestSizeOfTexture(void);

struct GLI_tdstTexture_;

struct GLI_tdstMaterial_;
long TEX_fn_lGetTextureRealHeight(struct GLI_tdstTexture_ *p_stTexture);
long TEX_fn_lGetTextureRealWidth(struct GLI_tdstTexture_ *p_stTexture);
void TEX_vSetTextureLoadPriority(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);
void TEX_vSetTextureIsLightMap(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);
char *GLI_fn_szGetTexturesPath(void);
struct GLI_tdstMaterial_ *fn_hGetVisualMaterialFromIndex(unsigned short uwIndex);

extern struct GLI_tdstMaterial_ **GLI_g_pArrayOfVisualMaterial;
extern unsigned long GLI_g_ulNumberOfVisualMaterials;

#endif
