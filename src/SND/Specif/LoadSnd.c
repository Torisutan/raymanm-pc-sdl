/* SND/Specif/LoadSnd.c -- sound events in the image of an area */
#include <stdint.h>
#include "SND/Specif/LoadSnd.h"
#include "SND/sndbank.h"

static MNC_tdfnLoad fn_vLoadBlockEvent;

const MNC_tdstLoader SND_g_stLoadBlockEvent = { "SND_tdstBlockEvent *", fn_vLoadBlockEvent, 4, sizeof(void *) };

static void fn_vLoadBlockEvent(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    *(void **)_p_vObject = (void *)(uintptr_t)MNC_fn_ulRead(_xAddress);
}

static void fn_vFindBlockEvent(void *p_vObject)
{
    *(void **)p_vObject = SND_fn_pstGetBlockEventFromId((unsigned int)(uintptr_t)*(void **)p_vObject);
}

void SND_fn_vFindBlockEvents(int _lAreaId)
{
    MNC_fn_vForEachObject(_lAreaId, &SND_g_stLoadBlockEvent, fn_vFindBlockEvent);
}
