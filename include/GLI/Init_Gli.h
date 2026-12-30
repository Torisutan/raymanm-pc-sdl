#pragma once

long GLI_xIsGliInit(void);

void GLI_vCloseGli(void);

void GLI_vEndofGeometricLoad(void);
void GLI_vSignalCurrentMemoryChannel(unsigned char CurrentChannel);
void GLI_vKillMemoryChannel(unsigned char CurrentChannel);

extern int GLI_fn_cWindowedModeIsOptimized(void);
extern void GLI_fn_vOptimizedWindowedMode(void);
extern void GLI_fn_vNonOptimizedWindowedMode(void);

void GLI_xInitGli(void);

long GLI_fn_lGetBrightness(void);

extern float GLI_g_xBrightness;

struct GLI_tdstTexture_;
void GLI_fn_vInitLightMapTable(struct GLI_tdstTexture_ *p_stTexture);
