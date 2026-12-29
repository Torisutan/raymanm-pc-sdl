#ifndef GLI_SPECIF_PC_DEVVPT_H
#define GLI_SPECIF_PC_DEVVPT_H
#include "GLD/Specif/DevVpt.h"

extern unsigned long GLI_g_ulFrameLength;


void          GLI_PC_fn_vBeginScene(unsigned short hDevice);

void          GLI_PC_fn_vEndScene(unsigned short hDevice);


long GLD_PC_lFindFreeDeviceHandle(short *p_hDev);


void GLD_PC_fn_vRestartFrameTimer(void);

extern    int GLD_fn_bChangeDeviceDisplayMode( GLD_tdhDevice );

#endif
