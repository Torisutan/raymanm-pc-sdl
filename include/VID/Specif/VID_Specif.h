/* VID/Specif/VID_Specif.h -- plays the Bink files of the game with FFmpeg's decoders */
#ifndef __VID_SPECIF_H__
#define __VID_SPECIF_H__

void VIDSPE_fn_vSetVideoSoundVolume(unsigned long ulVideoSoundVolume);
void VIDSPE_fn_vPlayVideoNow(char *p_szDirectFileName, unsigned char bStopSound, long lVolume);
void VIDSPE_fn_vPause(unsigned char bPause);

void FUN_0040BFA0(void);
void FUN_0040BFD0(void);

#endif
