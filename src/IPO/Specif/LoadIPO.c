/* IPO/Specif/LoadIPO.c -- instances of physical objects from the image of an area */
#include "cpa_std.h"
#include "IPO/IPOStruc.h"
#include "HIE/Specif/LoadHie.h"
#include "IPO/Specif/LoadIPO.h"
#include "ISI/Specif/LoadISI.h"
#include "PO/Specif/LoadPO.h"

extern unsigned char IPO_g_ucNumberOfRLITables;

static MNC_tdfnLoad fn_vLoadIPO;

const MNC_tdstLoader IPO_g_stLoadInstanciatedPhysicalObject = { "IPO_tdstInstanciatedPhysicalObject", fn_vLoadIPO, 0x18, sizeof(struct IPO_tdstInstanciatedPhysicalObject_) };

/* IPO_tdstInstanciatedPhysicalObject, 0x18 bytes */
static void fn_vLoadIPO(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct IPO_tdstInstanciatedPhysicalObject_ *p_stIPO = (struct IPO_tdstInstanciatedPhysicalObject_ *)_p_vObject;
    MNC_tdxAddress xList;
    long i;

    MNC_fn_vLoad(&p_stIPO->hPhysicalObject, _xAddress + 0x00, &PO_g_stLoadPhysicalObject, 1);
    MNC_fn_vLoad(&p_stIPO->hReceivedLightIntensity, _xAddress + 0x04, &ISI_g_stLoadISI, 1);
    xList = MNC_fn_xLoadPointers(&p_stIPO->a_hRadiosity, _xAddress + 0x08, IPO_g_ucNumberOfRLITables);
    for (i = 0; xList != 0 && i < IPO_g_ucNumberOfRLITables; i++)
        MNC_fn_vLoad(&p_stIPO->a_hRadiosity[i], xList + 4 * i, &ISI_g_stLoadISI, 1);
    MNC_fn_vLoad(&p_stIPO->hPortalCamera, _xAddress + 0x0C, &HIE_g_stLoadSuperObject, 1);
    p_stIPO->ulLastTransitionID = MNC_fn_ulRead(_xAddress + 0x10);
    p_stIPO->fLastRatioUsed = MNC_fn_xRead(_xAddress + 0x14);
}
