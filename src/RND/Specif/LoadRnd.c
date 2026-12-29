/* RND/Specif/LoadRnd.c -- the table of random numbers from the image of an area */
#include "cpa_std.h"
#define D_RND_Input_StructureDefine
#include "RND/RND.h"
#include "RND/Specif/LoadRnd.h"

static MNC_tdfnLoad fn_vLoadRandom;

const MNC_tdstLoader RND_g_stLoadRandom = { "RND_tdstRandom", fn_vLoadRandom, 0xDC, sizeof(struct RND_tdstRandom_) };

/* RND_tdstRandom, 0xDC bytes */
static void fn_vLoadRandom(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct RND_tdstRandom_ *p_stRandom = (struct RND_tdstRandom_ *)_p_vObject;
    long i;

    p_stRandom->ulSizeOfTable = MNC_fn_ulRead(_xAddress + 0x00);
    for (i = 0; i < 50; i++)
        p_stRandom->a_ulIndex[i] = MNC_fn_ulRead(_xAddress + i * 0x04 + 0x04);
    p_stRandom->hLastUsedIndex = MNC_fn_ulRead(_xAddress + 0xCC);
    p_stRandom->ulMaxValueInTable = MNC_fn_ulRead(_xAddress + 0xD0);
    p_stRandom->xInverseMaxValueInTable = MNC_fn_xRead(_xAddress + 0xD4);
    MNC_fn_vLoad(&p_stRandom->p_ulTable, _xAddress + 0xD8, &MNC_g_stLoadFloats, p_stRandom->ulSizeOfTable);
}
