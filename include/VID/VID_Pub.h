#ifndef __VID_PUB_H__
#define __VID_PUB_H__

#include "MTH/MTH3D.h"

typedef struct VID_tdstVideoDescription_
{
	char *p_szVideoName;
	char *p_szVideoFileName;
} VID_tdstVideoDescription;

typedef struct VID_tdstNextVideoToPlay_
{
	unsigned char ucVideoNumber;
	unsigned char bCanBeInterrupt;
	unsigned char bLoop;
	unsigned char bPlayAfterLevel;
} VID_tdstNextVideoToPlay;

typedef struct VID_tdstGeneral_
{
	unsigned long ulTrueNumberOfVideos;
	unsigned long ulNumberOfVideos;
	unsigned long ulNumberOfLanguages;
	struct VID_tdstVideoDescription_ * p_stVideos;
	struct VID_tdstVideoLanguageDescription_ * a_stVideoLanguages;
	struct VID_tdstNextVideoToPlay_ stNextVideoToPlay;
} VID_tdstGeneral;

void VID_fn_vFirstInit(void);
void VID_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume);
void VID_fn_vNextVideoToPlay(char* p_szVideoName, unsigned char bCanBeInterrupt, unsigned char bLoop);
void VID_fn_vPlayVideoAfterLevel(void);
void VID_fn_vPlayVideoIfAskedAfterLevel(void);
void VID_fn_vPlayVideoNow(void);
void VID_fn_vPlayVideoFile(char *p_szFileName, unsigned char bCanBeInterrupt, unsigned char bLoop, unsigned char bStopSound, long lVolume);

#endif
