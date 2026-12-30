#pragma once

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"

struct GEO_tdstColor_;
struct GLI_tdstTexture_;

void GLI_xCreateMaterial( ACP_tdxHandleOfMaterial *p_hMaterial ) ;
void GLI_xDuplicateMaterial( ACP_tdxHandleOfMaterial *p_hDest, ACP_tdxHandleOfMaterial p_hSource ) ;

void GLI_xSetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;
void GLI_xGetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;

void GLI_xSetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;
void GLI_xGetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;

void GLI_xSetMaterialSpecularCoef( ACP_tdxHandleOfMaterial hMaterial, long lSpecularExponent, struct GEO_tdstColor_ *p_stColor ) ;
void GLI_xGetMaterialSpecularCoef( ACP_tdxHandleOfMaterial hMaterial, long *p_lSpecularExponent, struct GEO_tdstColor_ *p_stColor ) ;

void GLI_xGetMaterialType( ACP_tdxHandleOfMaterial  hMaterial, unsigned long *xMType );
void GLI_xSetMaterialType( ACP_tdxHandleOfMaterial  hMaterial, unsigned long xMType );

void GLI_xSetMaterialTexture( ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_ *p_stTexture );
void GLI_xGetMaterialTexture( ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_ **p_stTexture );

void GLI_xSetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor );
void GLI_xGetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor );

void GLI_vSetMaterialAsChromed ( ACP_tdxHandleOfMaterial hMaterial , long bChromed );

void GLI_xSetMaterialTextureScrollingOnOff( ACP_tdxHandleOfMaterial hMaterial,long bSwitch);
void GLI_xSetMaterialTextureScrollingCoef( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed ) ;
void GLI_xSetMaterialTextureDecalage( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed ) ;
void GLI_xGetMaterialTextureScrollingCoef( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long *p_bSwitch , MTH_tdxReal *p_fUSpeed , MTH_tdxReal *p_fVSpeed );

long GLI_lGetMaterialNumberOfAnimatedTexture( ACP_tdxHandleOfMaterial hMaterial );

void GLI_vLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void GLI_vUnLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void GLI_vSetCurrentAnimatedTextureNumber( ACP_tdxHandleOfMaterial hMaterial, long lTextureNumber );
long GLI_lGetCurrentAnimatedTextureNumber( ACP_tdxHandleOfMaterial hMaterial );

void *GLI_pGetVisualMaterialForLetter(int c);

struct GLI_tdstMaterial_;
long GLI_Material_fn_lSetTextureOp(struct GLI_tdstMaterial_ *_hVisualMat, long _lIndex, long _lTextureOp);

struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct tdstEngineObject_;
void GLI_fn_vDoNotLoadMaterialTextures(struct GLI_tdstMaterial_ *p_stMaterial);
void fn_vSetUnusedTextures(struct tdstEngineObject_ *hPerso);
void GLI_fn_vFindOpaqueElements(ACP_tdxHandleOfObject hObject);
void GLI_xRefreshAnimatedTexture(ACP_tdxHandleOfMaterial hMaterial);
struct GLI_tdstTexture_ *GLI_Material_fn_p_stGetTexture(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);
long GLI_fn_lIsAnimatedParticleMaterial(ACP_tdxHandleOfMaterial _hMaterial);
long GLI_fn_lIsOrientedParticleMaterial(ACP_tdxHandleOfMaterial _hMaterial);
long GLI_fn_lIsParticleMaterial(ACP_tdxHandleOfMaterial _hMaterial);
unsigned long GLI_Material_fn_ulGetTextureOp(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);
void GLI_fn_vInitTextureSpeeds(struct GLI_tdstMaterial_ *p_stMaterial);
