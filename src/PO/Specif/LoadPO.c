/* PO/Specif/LoadPO.c -- physical objects from the image of an area */
#include "cpa_std.h"
#include "PO/POStruc.h"
#include "GLI/Specif/LoadGli.h"
#include "PCS/Specif/LoadPCS.h"
#include "PO/Specif/LoadPO.h"

static MNC_tdfnLoad fn_vLoadPhysicalObject;

const MNC_tdstLoader PO_g_stLoadPhysicalObject = { "PO_tdstPhysicalObject", fn_vLoadPhysicalObject, 0x10, sizeof(struct PO_tdstPhysicalObject_) };

/* PO_tdstPhysicalObject, 0x10 bytes */
static void fn_vLoadPhysicalObject(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct PO_tdstPhysicalObject_ *p_stPhysicalObject = (struct PO_tdstPhysicalObject_ *)_p_vObject;

    MNC_fn_vLoad(&p_stPhysicalObject->_hVisualSet, _xAddress + 0x00, &GLI_g_stLoadVisualSet, 1);
    MNC_fn_vLoad(&p_stPhysicalObject->_hCollideSet, _xAddress + 0x04, &PCS_g_stLoadPhysicalCollSet, 1);
    MNC_fn_vLoad(&p_stPhysicalObject->_hBoundingVolume, _xAddress + 0x08, &MNC_g_stLoadFloats, 4);
    MNC_fn_vLoad(&p_stPhysicalObject->_hCollideBoundingVolume, _xAddress + 0x0C, &MNC_g_stLoadFloats, 4);
}
