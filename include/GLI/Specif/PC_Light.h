#ifndef GLI_SPECIF_PC_LIGHT_H
#define GLI_SPECIF_PC_LIGHT_H

extern unsigned char g_ucTableOfActiveLightsForChar[];

typedef struct GLI_tdstZBufferForLight_
{
	long lSizeX;
	long lSizeY;

	MTH_tdxReal xCoefX;
	MTH_tdxReal xCoefY;
	MTH_tdxReal *p_xZBufferMap;
	MTH_tdxReal *p_xMiddleZBufferMap;
}
GLI_tdstZBufferForLight;

#endif
