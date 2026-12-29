#ifndef GLI_SPECIF_PC_TEXTURECOMPRESSION_H
#define GLI_SPECIF_PC_TEXTURECOMPRESSION_H

int           GLI_lCompressTexturesSizeInX(struct GLI_tdstTexture_ *hTexture);

int           GLI_lCompressTexturesSizeInY(struct GLI_tdstTexture_ *hTexture);

int           GLI_lCompressTextureSize(struct GLI_tdstTexture_ *hTexture);

long TEX_lComputeCompression(void);

#endif
