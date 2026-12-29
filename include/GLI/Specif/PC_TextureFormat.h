#ifndef GLI_SPECIF_PC_TEXTUREFORMAT_H
#define GLI_SPECIF_PC_TEXTUREFORMAT_H

int  __cdecl GLI_lComputeTexturesSize(void);

void __cdecl GLI_vUnCompressExistantTexture(void);

unsigned long __cdecl GLI_lGetBigestSizeOfTexture(void);

unsigned long __cdecl GLI_vVerifyTextureIsRealyAlpha(struct GLI_tdstTexture_ *p_stTexture);

void __cdecl GLI_vCompressTex565(struct GLI_tdstTexture_ *p_stTexture, unsigned long *pulOut);

void __cdecl GLI_vCompressNZTex565(struct GLI_tdstTexture_ *p_stTexture, unsigned long *pulOut);

void __cdecl GLI_vCompressTex4444(struct GLI_tdstTexture_ *p_stTexture, unsigned long *pulOut);

void __cdecl GLI_vCompressTex1555(struct GLI_tdstTexture_ *p_stTexture, unsigned long *pulOut);

struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
long __cdecl TEX_fn_lGetTextureRealHeight(struct GLI_tdstTexture_ *p_stTexture);
long __cdecl TEX_fn_lGetTextureRealWidth(struct GLI_tdstTexture_ *p_stTexture);
void __cdecl FUN_00424CC0(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);
void __cdecl FUN_00424CD0(struct GLI_tdstTexture_ *p_stTexture, unsigned char ucValue);
char *FUN_00424CE0(void);
struct GLI_tdstMaterial_ *fn_hGetVisualMaterialFromIndex(unsigned short uwIndex);

#endif
