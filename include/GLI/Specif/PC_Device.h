#ifndef GLI_SPECIF_PC_DEVICE_H
#define GLI_SPECIF_PC_DEVICE_H

void GLI_DRV_vClearDevice(int bClearZBuffer, int bClearTarget, unsigned int ulColor);

struct GLD_tdstViewportAttributes_;
void GLI_fn_vCloseDevice(void);
void GLI_DRV_vClearZBufferRegion(int lParam1, int lParam2, int lParam3, int lParam4);
void GLI_DRV_vFlipDevice(void);
void GLI_fn_vCreateBuffersOfGeometricObjects(void);
void GLI_fn_vFreeBuffersOfGeometricObjects(void);
void GLI_fn_vParseDisplayModeIni(char *p_szMode);
void GLI_fn_vSetTrilinear(unsigned char ucValue);
void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial);
int GLI_fn_bGetPictureOfScreen(unsigned int ulWidth, unsigned int ulHeight, unsigned char *p_ucBuffer);
void GLI_fn_vDisableMipMapping(void);
void GLI_fn_vEnableMipMapping(void);

#endif
