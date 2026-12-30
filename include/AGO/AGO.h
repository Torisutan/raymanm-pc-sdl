#ifndef __AGO_H
#define __AGO_H

#include "AGO/AGO_pub.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_Real.h"

typedef struct AGO_Bitmap_
{
	float a_fCoords[4];
	unsigned long ulWidth;
	unsigned long ulHeight;
	void *p_vBitmapSurface;
	unsigned char ucDestinationViewport;
} AGO_Bitmap;

typedef struct AGO_Part_
{
	unsigned long ulType;
	unsigned long AnimTime;
	MTH_tdxReal fCreationTime;
	MTH_tdxReal a3_fInitialPosition[4];
	MTH_tdxReal a3_fPosition[4];
	MTH_tdxReal a3_fDirection[4];
	MTH_tdxReal a3_fAdditionnalVector[4];
	void *AdditionnalMaterial;
	MTH_tdxReal fScale[2];
	MTH_tdxReal fAnimTimeScale;
	MTH_tdxReal a2_fScaleSpeed[2];
	MTH_tdxReal fShadeSpeed;
	union
	{	MTH_tdxReal f_ZLimit;
		MTH_tdxReal fTimeLimit;
	} LimitParam;
	void *VisualMaterial;
	MTH_tdxReal Transparency;
	unsigned long CreationFrame;
	void *pTempTexture;
	unsigned long Displayed;
	unsigned long Channel;
} AGO_Part;

struct GLD_tdstViewportAttributes_;
void AGO_Define_OrthogonalVectors(MTH3D_tdstVector *p_stDirection, MTH3D_tdstVector *p_stV1, MTH3D_tdstVector *p_stV2);
void AGO_vCreateTriangle(float c1[3], float c2[3], float c3[3], void *VisualMat, float U1, float V1, float U2, float V2, float U3, float V3, float DelayTime, unsigned long Parameter);
void AGO_vSetGauge(int NumeroVp, int NumeroGauge, float* V1, float* V2, float xNiveau, float xTransparency, void* hVisualMaterial1, void* hVisualMaterial2);
void AGO_vSetIcon(int NumeroVp, int Num, float* V1, float* V2, float xTransparency, void* Mat);
void AGO_fn_vSetBitmap(int NumeroVp, int Num, MTH_tdxReal *V1, MTH_tdxReal *V2, void *p_vSurface, unsigned long ulWidth, unsigned long ulHeight);
void AGO_fn_vDisplayBitmaps(struct GLD_tdstViewportAttributes_ *p_stVpt);
void AGO_vClearUnwanted110AGOsForDemos(void);
unsigned long LUM_GetNumberOfActiveLums(void);

#endif
