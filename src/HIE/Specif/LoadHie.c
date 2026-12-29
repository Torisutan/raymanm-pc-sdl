/* HIE/Specif/LoadHie.c -- super objects from the image of an area */
#include "cpa_std.h"
#include "HIE/HieSpObj.h"
#include "SPO/HieConst.h"
#include "GAM/Specif/LoadObj.h"
#include "HIE/Specif/LoadHie.h"
#include "IPO/Specif/LoadIPO.h"
#include "SCT/Specif/LoadSct.h"

static MNC_tdfnLoad fn_vLoadSuperObject;

const MNC_tdstLoader HIE_g_stLoadSuperObject = { "HIE_tdstSuperObject", fn_vLoadSuperObject, 0x80, sizeof(struct HIE_tdstSuperObject_) };

/* HIE_tdstSuperObject, 0x80 bytes */
static void fn_vLoadSuperObject(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct HIE_tdstSuperObject_ *p_stSuperObject = (struct HIE_tdstSuperObject_ *)_p_vObject;
    long lNbReals;

    p_stSuperObject->ulTypeOfLinkedObject = MNC_fn_ulRead(_xAddress + 0x00);
    switch (p_stSuperObject->ulTypeOfLinkedObject)
    {
    case HIE_C_ulActor:
        MNC_fn_vLoad(&p_stSuperObject->hLinkedObject, _xAddress + 0x04, &GAM_g_stLoadEngineObject, 1);
        break;
    case HIE_C_ulSector:
        MNC_fn_vLoad(&p_stSuperObject->hLinkedObject, _xAddress + 0x04, &SECT_g_stLoadSector, 1);
        break;
    case HIE_C_ulIPO:
    case HIE_C_ulIPO_Mirror:
        MNC_fn_vLoad(&p_stSuperObject->hLinkedObject, _xAddress + 0x04, &IPO_g_stLoadInstanciatedPhysicalObject, 1);
        break;
    }
    MNC_fn_vLoad(&p_stSuperObject->hFirstElementDyn, _xAddress + 0x08, &HIE_g_stLoadSuperObject, 1);
    MNC_fn_vLoad(&p_stSuperObject->hLastElementDyn, _xAddress + 0x0C, &HIE_g_stLoadSuperObject, 1);
    p_stSuperObject->lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x10);
    MNC_fn_vLoad(&p_stSuperObject->hNextBrotherDyn, _xAddress + 0x14, &HIE_g_stLoadSuperObject, 1);
    MNC_fn_vLoad(&p_stSuperObject->hPrevBrotherDyn, _xAddress + 0x18, &HIE_g_stLoadSuperObject, 1);
    MNC_fn_vLoad(&p_stSuperObject->hFatherDyn, _xAddress + 0x1C, &HIE_g_stLoadSuperObject, 1);
    /* the matrix of an actor stands in its 3D data */
    if (p_stSuperObject->ulTypeOfLinkedObject == HIE_C_ulActor)
        MNC_fn_vLoadReference(&p_stSuperObject->hLocalMatrix, _xAddress + 0x20, &MNC_g_stLoadFloats);
    else
        MNC_fn_vLoad(&p_stSuperObject->hLocalMatrix, _xAddress + 0x20, &MNC_g_stLoadFloats, 21);
    MNC_fn_vLoad(&p_stSuperObject->hGlobalMatrix, _xAddress + 0x24, &MNC_g_stLoadFloats, 21);
    p_stSuperObject->lLastComputeFrame = MNC_fn_lRead(_xAddress + 0x28);
    p_stSuperObject->lDrawModeMask = MNC_fn_lRead(_xAddress + 0x2C);
    p_stSuperObject->ulFlags = MNC_fn_ulRead(_xAddress + 0x30);
    /* two corners of a box, or the radius and the centre of a sphere */
    lNbReals = HIE_fn_SO_bHasABoxBoundingVolume(p_stSuperObject) ? 6 : 4;
    MNC_fn_vLoad(&p_stSuperObject->hVisualBoundingVolume, _xAddress + 0x34, &MNC_g_stLoadFloats, lNbReals);
    MNC_fn_vLoad(&p_stSuperObject->hCollideBoundingVolume, _xAddress + 0x38, &MNC_g_stLoadFloats, lNbReals);
    MNC_fn_vReadFloats(&p_stSuperObject->stSemiLookAtVector, _xAddress + 0x3C, 3);
    p_stSuperObject->fTransparenceLevel = MNC_fn_xRead(_xAddress + 0x48);
    p_stSuperObject->ulOutlineColor = (unsigned int)MNC_fn_lRead(_xAddress + 0x4C);
    p_stSuperObject->lDisplayPrioriry = (int)MNC_fn_lRead(_xAddress + 0x50);
    p_stSuperObject->lIL_Status = (int)MNC_fn_lRead(_xAddress + 0x54);
    MNC_fn_vReadFloats(&p_stSuperObject->stIL_AmbientColor, _xAddress + 0x58, 3);
    MNC_fn_vReadFloats(&p_stSuperObject->stIL_ParallelDirection, _xAddress + 0x64, 3);
    MNC_fn_vReadFloats(&p_stSuperObject->stIL_ParallelColor, _xAddress + 0x70, 3);
    p_stSuperObject->ucSuperImposedOnWhichViewport = MNC_fn_ucRead(_xAddress + 0x7C);
    p_stSuperObject->bIsSPO = MNC_fn_ucRead(_xAddress + 0x7D);
    p_stSuperObject->xTransition = MNC_fn_ucRead(_xAddress + 0x7E);
}
