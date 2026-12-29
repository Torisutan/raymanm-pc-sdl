/* GAM/Specif/LoadCine.c -- the manager of the cutscenes from the image of an area; only the files of Rayman Arena have one */
#include "cpa_std.h"
#include "GAM.h"
#include "GAM/CINE.h"
#include "GAM/Specif/LoadCine.h"

static MNC_tdfnLoad fn_vLoadCineManager;

const MNC_tdstLoader GAM_g_stLoadCineManager = { "CINE_Manager", fn_vLoadCineManager, 0x64, sizeof(struct CINE_Manager_) };

/* CINE_Manager, 0x64 bytes */
static void fn_vLoadCineManager(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct CINE_Manager_ *p_stCineManager = (struct CINE_Manager_ *)_p_vObject;

    /* never in the files: the list, which is empty, and gp_stSPOHandleCamera */
    MNC_fn_vReadFloats(&p_stCineManager->gp_stFixedCameraMatrix, _xAddress + 0x0C, 21);
}
