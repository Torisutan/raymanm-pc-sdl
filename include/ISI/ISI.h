#ifndef __ISI_H__
#define __ISI_H__

#include "MTH/MTH3D.h"

typedef struct ISI_tdstISILOD_
{
	short xNbVertexRLI;
	struct ISI_tdstColor_ * d_stVertexRLI;
	float *d_fLightMapU;
} ISI_tdstISILOD;

typedef struct ISI_tdstISI_
{
	short xNbISILOD;
	struct ISI_tdstISILOD_ * d_stISILOD;
} ISI_tdstISI;

struct ISI_tdstColor_;
float*ISI_fn_p_xCreateLightMapU(void* _hISI, short _xNumISILOD, short _xNbVertexRLI);
struct ISI_tdstColor_*ISI_fn_dGetVertexRLI(void* _hISI);
float *ISI_fn_dGetVertexRLILODLightMapU(void* _hISI, short _xNumISILOD);
short ISI_fn_xGetNbVertexRLI(void* _hISI);

#endif
