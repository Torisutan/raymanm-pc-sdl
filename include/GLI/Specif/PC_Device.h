#ifndef GLI_SPECIF_PC_DEVICE_H
#define GLI_SPECIF_PC_DEVICE_H

void FUN_0040E320(int bClearZBuffer, int bClearTarget, unsigned long ulColor);

struct GLD_tdstViewportAttributes_;
void FUN_0040E240(void);
void FUN_0040E390(long lParam1, long lParam2, long lParam3, long lParam4);
void FUN_0040E3A0(void);
void FUN_0040E460(void);
void FUN_0040E4A0(void);
void FUN_0040E540(char *p_szMode);
void FUN_0040E6A0(unsigned char ucValue);
void GLI_vDisplayWorldTriangle(struct GLD_tdstViewportAttributes_ *_p_stViewport, float c[3][3], float uvs[3][2], void *pVisualMaterial);
int FUN_0040E6F0(unsigned long ulWidth, unsigned long ulHeight, unsigned char *p_ucBuffer);
void FUN_0040E890(void);
void FUN_0040E8B0(void);

#endif
