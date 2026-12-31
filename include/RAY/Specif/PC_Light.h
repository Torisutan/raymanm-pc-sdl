#ifndef RAY_SPECIF_PC_LIGHT_H
#define RAY_SPECIF_PC_LIGHT_H

void RAY_vComputeAllIPOInSector(HIE_tdstSuperObject *p_stNode, int bShadows);

void RAY_vComputeAllSectorRec(HIE_tdstSuperObject *p_stSuperObj, int bShadows);

void RAY_vComputeAllSector(HIE_tdstSuperObject *p_stSuperObj, int bShadows);

struct GEO_tdstColor_;
void RAY_fn_vComputeLightMapU(struct GEO_tdstColor_ *p_stColor, float *p_fLightMap, short xNbVertex);

#endif
