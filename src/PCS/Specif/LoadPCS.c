/* PCS/Specif/LoadPCS.c -- physical collision sets from the image of an area */
#include "cpa_std.h"
#define PCS_MAIN
#include "PCS/PCS_Str.h"
#include "COL/Specif/LoadCol.h"
#include "PCS/Specif/LoadPCS.h"

static MNC_tdfnLoad fn_vLoadPhysicalCollSet;

const MNC_tdstLoader PCS_g_stLoadPhysicalCollSet = { "tdstPhysicalCollSet", fn_vLoadPhysicalCollSet, 0x10, sizeof(struct tdstPhysicalCollSet_) };

/* tdstPhysicalCollSet, 0x10 bytes */
static void fn_vLoadPhysicalCollSet(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstPhysicalCollSet_ *p_stPhysicalCollSet = (struct tdstPhysicalCollSet_ *)_p_vObject;

    MNC_fn_vLoad(&p_stPhysicalCollSet->hZdm, _xAddress + 0x00, &COL_g_stLoadCollideObject, 1);
    MNC_fn_vLoad(&p_stPhysicalCollSet->hZdd, _xAddress + 0x04, &COL_g_stLoadCollideObject, 1);
    MNC_fn_vLoad(&p_stPhysicalCollSet->hZde, _xAddress + 0x08, &COL_g_stLoadCollideObject, 1);
    MNC_fn_vLoad(&p_stPhysicalCollSet->hZdr, _xAddress + 0x0C, &COL_g_stLoadCollideObject, 1);
}
