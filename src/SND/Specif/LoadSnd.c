/* SND/Specif/LoadSnd.c -- sound events in the image of an area */
#include "cpa_std.h"
#include "SND/Specif/LoadSnd.h"
#include "SND/sndunknown00460430.h"

static MNC_tdfnLoad fn_vLoadBlockEvent;

const MNC_tdstLoader SND_g_stLoadBlockEvent = { "SND_tdstBlockEvent *", fn_vLoadBlockEvent, 4, sizeof(void *) };

static void fn_vLoadBlockEvent(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    *(void **)_p_vObject = (void *)MNC_fn_ulRead(_xAddress);
}

static void fn_vFindBlockEvent(void *p_vObject)
{
    *(void **)p_vObject = SND_fn_pstGetBlockEventFromId((unsigned int)(unsigned long)*(void **)p_vObject);
}

void SND_fn_vFindBlockEvents(long _lAreaId)
{
    MNC_fn_vForEachObject(_lAreaId, &SND_g_stLoadBlockEvent, fn_vFindBlockEvent);
}
