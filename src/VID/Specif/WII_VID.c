/* VID/Specif/WII_VID.c -- no videos on the Wii yet: each one is left out, as one that is missing (the others: VID_Specif.c) */
#ifdef GEKKO

#include "VID/VID_Pub.h"
#include "VID/Specif/VID_Specif.h"
#include "SND/sndactor.h"

void VIDSPE_fn_vSetVideoSoundVolume(unsigned int ulVideoSoundVolume)
{
}

void VIDSPE_fn_vPlayVideoNow(char *p_szDirectFileName, unsigned char bStopSound, int lVolume)
{
    if (bStopSound)
        SND_fn_vKillAllObjectSound();
}

void VIDSPE_fn_vPause(unsigned char bPause)
{
}

void VIDSPE_fn_vLoseTexture(void)
{
}

void VIDSPE_fn_vRestoreTexture(void)
{
}

#endif
