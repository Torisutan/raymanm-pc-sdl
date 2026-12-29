#ifndef GAM_CINEDEF_H
#define GAM_CINEDEF_H

struct CINE_tdstCine_;
struct CINE_tdstCine_ *CINE_fn_pFindCine(char *szName);

struct CINE_tdstCineActor_;
struct CINE_tdstCine_;
unsigned char CINE_fn_bIsCinePlaying(struct CINE_tdstCine_ *hCine);
void CINE_fn_pResetCineList(void);
void CINE_CheckEndCineActor(struct CINE_tdstCineActor_ *hCineActor);

#endif
