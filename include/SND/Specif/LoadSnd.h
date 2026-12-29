/* SND/Specif/LoadSnd.h -- sound events in the image of an area */
#ifndef SND_SPECIF_LOADSND_H
#define SND_SPECIF_LOADSND_H

#include "MNC/load/loadobj.h"

/* a field that holds a sound event: the number of the event until its bank is loaded */
extern const MNC_tdstLoader SND_g_stLoadBlockEvent;

/* the events in the places of their numbers, when the banks of the area are loaded */
void SND_fn_vFindBlockEvents(long _lAreaId);

#endif
