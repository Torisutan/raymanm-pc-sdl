/* MEC/Specif/LoadMec.h -- dynamics and identity cards from the image of an area */
#ifndef MEC_SPECIF_LOADMEC_H
#define MEC_SPECIF_LOADMEC_H

#include "MEC/dnmdynam.h"
#include "MNC/load/loadobj.h"

extern const MNC_tdstLoader DNM_g_stLoadParsingDatas;

void DNM_fn_vLoadDynamics(DNM_tdstDynamics **_pp_stDynamics, MNC_tdxAddress _xAddress);
void DNM_fn_vLoadIdentityCard(void **_pp_vIdentityCard, MNC_tdxAddress _xAddress);

#endif
