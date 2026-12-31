#ifndef GLI_SPECIF_PC_DEVVPT_H
#define GLI_SPECIF_PC_DEVVPT_H
#include "GLD/Specif/DevVpt.h"

extern unsigned int GLI_g_ulFrameLength;

int GLD_PC_lFindFreeDeviceHandle(short *p_hDev);

void GLD_PC_fn_vRestartFrameTimer(void);

#endif
