#pragma once

#define GLI_C_lMaxTimeForLensFlare    8
#define GLI_C_MaxLensFlare            10

typedef struct stLensFlareTab_ tdstLensFlareTab ;
struct stLensFlareTab_ {
  void *p_vReference[GLI_C_MaxLensFlare] ;
  long lApparitionTrame[GLI_C_MaxLensFlare] ;
  long lCounter[GLI_C_MaxLensFlare] ;
  char bIntersect[GLI_C_MaxLensFlare] ;
  long lNumberOfLensFlare ;
} ;

extern tdstLensFlareTab g_stLensFlare;

void GLI_vSetLensFlareRef ( void *p_vRef ) ;
char GLI_cRegisterLensFlare (void *p_vRef) ;
void GLI_vUnregisterLensFlare(void *p_vRef) ;
long GLI_lLensFlareExist(void *p_vRef) ;
void GLI_vInitLensFlare (void) ;

struct GEO_tdstIndexedSprite_;
void
GLI_vDrawIndexedSprite ( struct GLD_tdstViewportAttributes_ *p_stVpt ,
                         struct GEO_tdstGeometricObject_ *p_stObj ,
                         struct GEO_tdstIndexedSprite_ *p_stISpr ,
						 struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobaleMT);
