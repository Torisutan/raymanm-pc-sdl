#ifndef __DSPFIX_H__
#define __DSPFIX_H__

#include "MTH/MTH3D.h"

typedef struct tdstDisplayVignetteDuringPlaying_
{
	unsigned char bAskToDisplayVignette;
	char szName[256];
} tdstDisplayVignetteDuringPlaying;

struct GLD_tdstViewportAttributes_;
void GAM_fn_vSetFixClippingCoordinates(int _lTop, int _lLeft, int _lBottom, int _lRight);
void GAM_fn_vClipFixObject(struct GLD_tdstViewportAttributes_* _p_stFixViewportAttr);
void GAM_fn_vResetClipFixObject(struct GLD_tdstViewportAttributes_* _p_stFixViewportAttr);

#endif
