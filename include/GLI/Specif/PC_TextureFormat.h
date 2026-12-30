#ifndef GLI_SPECIF_PC_TEXTUREFORMAT_H
#define GLI_SPECIF_PC_TEXTUREFORMAT_H

int  GLI_lComputeTexturesSize(void);

void GLI_vUnCompressExistantTexture(void);

unsigned long GLI_lGetBigestSizeOfTexture(void);

struct GLI_tdstTexture_;
unsigned long GLI_vVerifyTextureIsRealyAlpha(struct GLI_tdstTexture_ *p_stTexture);

void GLI_vCompressTex565(struct GLI_tdstTexture_ *p_stTexture, unsigned long *pulOut);

void GLI_vCompressNZTex565(struct GLI_tdstTexture_ *p_stTexture, unsigned long *pulOut);

void GLI_vCompressTex4444(struct GLI_tdstTexture_ *p_stTexture, unsigned long *pulOut);

void GLI_vCompressTex1555(struct GLI_tdstTexture_ *p_stTexture, unsigned long *pulOut);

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
