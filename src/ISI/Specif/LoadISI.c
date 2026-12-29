/* ISI/Specif/LoadISI.c -- light of the vertices from the image of an area */
#include "cpa_std.h"
#include "ISI/ISI.h"
#include "ISI/Specif/LoadISI.h"

static MNC_tdfnLoad fn_vLoadISILOD;
static MNC_tdfnLoad fn_vLoadISI;

static const MNC_tdstLoader gs_stLoadISILOD = { "ISI_tdstISILOD", fn_vLoadISILOD, 0xC, sizeof(struct ISI_tdstISILOD_) };
const MNC_tdstLoader ISI_g_stLoadISI = { "ISI_tdstISI", fn_vLoadISI, 0x8, sizeof(struct ISI_tdstISI_) };

/* ISI_tdstISILOD, 0xC bytes */
static void fn_vLoadISILOD(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct ISI_tdstISILOD_ *p_stISILOD = (struct ISI_tdstISILOD_ *)_p_vObject;

    p_stISILOD->xNbVertexRLI = (short)MNC_fn_uwRead(_xAddress + 0x00);
    MNC_fn_vLoad(&p_stISILOD->d_stVertexRLI, _xAddress + 0x04, &MNC_g_stLoadWords, 4 * p_stISILOD->xNbVertexRLI);
    MNC_fn_vLoad(&p_stISILOD->d_fLightMapU, _xAddress + 0x08, &MNC_g_stLoadFloats, p_stISILOD->xNbVertexRLI);
}

/* ISI_tdstISI, 0x8 bytes */
static void fn_vLoadISI(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct ISI_tdstISI_ *p_stISI = (struct ISI_tdstISI_ *)_p_vObject;

    p_stISI->xNbISILOD = (short)MNC_fn_uwRead(_xAddress + 0x00);
    MNC_fn_vLoad(&p_stISI->d_stISILOD, _xAddress + 0x04, &gs_stLoadISILOD, p_stISI->xNbISILOD);
}
