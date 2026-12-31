#ifndef GLI_SPECIF_PC_DEVINFO_H
#define GLI_SPECIF_PC_DEVINFO_H

typedef enum tdeDriverCaps
{
	E_DRV_IsHardware = 1 << 0,
	E_DRV_CanUseAGP = 1 << 1,
	E_DRV_CanUseSystemMemory = 1 << 2,
	E_DRV_CanBeWindowed = 1 << 3,
	E_DRV_SupportAlphaTest = 1 << 4,
	E_DRV_ReadjustViewport = 1 << 5
}
tdeDriverCaps;

typedef enum tdeTextureCaps
{
	E_TEX_Support8P = 1 << 0,
	E_TEX_SupportNonSquare = 1 << 1,
	E_TEX_SupportMipMap = 1 << 2,
	E_TEX_SupportMirror = 1 << 3
}
tdeTextureCaps;

typedef struct tdstGliCaps
{
	unsigned int ulSize;
	unsigned int ulDriverCaps;
	unsigned int ulTextureCaps;
	unsigned int ulSurfaceCaps;
	unsigned int ulMemoryCaps;
	unsigned int ulTextureMaxSize;
	unsigned int ulTotalTextureMemory;
	unsigned int ulTotalVideoMemory;
	unsigned int ulTotalAGPMemory;
	unsigned char ucPrimarySurfacePixelFormat;
	float xRefreshRate;
}
tdstGliCaps;

#define GLI_PC_C_ulDrvCapsReserveTextureMemory  0x80

extern tdstGliCaps GLI_g_stCaps;

#endif
