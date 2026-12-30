#ifndef SCT_SECTDRAW_H
#define SCT_SECTDRAW_H

struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;
void SECT_fn_vAddSectorInList(struct HIE_tdstSuperObject_ *_hSectorSO);
void SECT_fn_vSendFogToViewport(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct HIE_tdstSuperObject_ *_hSprObjSector);

void SCT_fn_vShowLights(void);

#endif
