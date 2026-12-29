/* GMT/Specif/LoadGmt.c -- game materials from the image of an area */
#include "cpa_std.h"
#include "GMT/GmtProto.h"
#include "GMT/Specif/LoadGmt.h"

static MNC_tdfnLoad fn_vLoadCollideMaterial;
static MNC_tdfnLoad fn_vLoadGameMaterial;

static const MNC_tdstLoader gs_stLoadCollideMaterial = { "GMT_tdstCollideMaterial", fn_vLoadCollideMaterial, 0x18, sizeof(struct GMT_tdstCollideMaterial_) };
const MNC_tdstLoader GMT_g_stLoadGameMaterial = { "GMT_tdstGameMaterial", fn_vLoadGameMaterial, 0x8, sizeof(struct GMT_tdstGameMaterial_) };

/* GMT_tdstCollideMaterial, 0x18 bytes */
static void fn_vLoadCollideMaterial(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GMT_tdstCollideMaterial_ *p_stCollideMaterial = (struct GMT_tdstCollideMaterial_ *)_p_vObject;

    p_stCollideMaterial->wTypeOfZone = (short)MNC_fn_uwRead(_xAddress + 0x00);
    p_stCollideMaterial->xIdentifier = MNC_fn_uwRead(_xAddress + 0x02);
    MNC_fn_vReadFloats(&p_stCollideMaterial->stDirection, _xAddress + 0x04, 3);
    p_stCollideMaterial->xCoeff = MNC_fn_xRead(_xAddress + 0x10);
    p_stCollideMaterial->wTypeForAi = MNC_fn_uwRead(_xAddress + 0x14);
}

/* GMT_tdstGameMaterial, 0x8 bytes */
static void fn_vLoadGameMaterial(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GMT_tdstGameMaterial_ *p_stGameMaterial = (struct GMT_tdstGameMaterial_ *)_p_vObject;

    p_stGameMaterial->hSoundMaterial = MNC_fn_lRead(_xAddress + 0x00);
    if (MNC_fn_lRead(_xAddress + 0x04) == -1)
        p_stGameMaterial->hCollideMaterial = GMT_C_InvalidCollideMaterial;
    else
        MNC_fn_vLoad(&p_stGameMaterial->hCollideMaterial, _xAddress + 0x04, &gs_stLoadCollideMaterial, 1);
}
