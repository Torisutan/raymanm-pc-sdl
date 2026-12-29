#ifndef __GLI_SPECIF_PC_DLLINTERFACE_H__
#define __GLI_SPECIF_PC_DLLINTERFACE_H__




void          GLI_fn_vDrawMirror(int bDetected);


void GLI_vWrite16bBitmapToBackBuffer(void *p_vBuffer, long lPitch, long lHeight,
                                                   long lArg4, long lArg5, long lArg6, long lArg7);

#define GLI_PC_C_ulDrvCapsRefreshRateDefaulted  0x40

#endif
