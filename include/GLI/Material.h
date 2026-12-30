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

void GLI_xRefreshAnimatedTexture( ACP_tdxHandleOfMaterial hMaterial );

struct GLI_tdstMaterial_;
long GLI_Material_fn_lSetTextureOp(struct GLI_tdstMaterial_ *_hVisualMat, long _lIndex, long _lTextureOp);

struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct tdstEngineObject_;
void GLI_fn_vDoNotLoadMaterialTextures(struct GLI_tdstMaterial_ *p_stMaterial);
void fn_vSetUnusedTextures(struct tdstEngineObject_ *hPerso);
void FUN_004158A0(ACP_tdxHandleOfObject hObject);
void FUN_00415150(ACP_tdxHandleOfMaterial hMaterial);
struct GLI_tdstTexture_ *FUN_00415490(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);
long FUN_004154D0(ACP_tdxHandleOfMaterial _hMaterial);
long FUN_00415500(ACP_tdxHandleOfMaterial _hMaterial);
long FUN_00415530(ACP_tdxHandleOfMaterial _hMaterial);
unsigned long FUN_00415550(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);
void FUN_00415570(struct GLI_tdstMaterial_ *p_stMaterial);
