#ifndef SCT_SECTLIST_H
#define SCT_SECTLIST_H

struct HIE_tdstSuperObject_;
struct HIE_tdstSuperObject_ *SECT_fn_hGetActiveSectorListNext(struct HIE_tdstSuperObject_ *_hCurrentSO);
void SECT_fn_vActivateSector(struct HIE_tdstSuperObject_ *_hSectorSO);
void SECT_fn_vDesactivateSector(struct HIE_tdstSuperObject_ *_hSectorSO);
void SECT_fn_vRemoveSectorFromList(struct HIE_tdstSuperObject_ *_hSectorSO);
void SECT_fnvInitGlobalsForActivity(void);

struct HIE_tdstSuperObject_;
struct HIE_tdstSuperObject_*SECT_fn_hGetActiveSectorListHead(void);

#endif
