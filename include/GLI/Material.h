#pragma once

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"

struct GEO_tdstColor_;
struct GLI_tdstTexture_;

void __cdecl GLI_xCreateMaterial( ACP_tdxHandleOfMaterial *p_hMaterial ) ;
void __cdecl GLI_xDuplicateMaterial( ACP_tdxHandleOfMaterial *p_hDest, ACP_tdxHandleOfMaterial p_hSource ) ;

void __cdecl GLI_xSetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;
void __cdecl GLI_xGetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;

void __cdecl GLI_xSetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;
void __cdecl GLI_xGetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor ) ;

void __cdecl GLI_xSetMaterialSpecularCoef( ACP_tdxHandleOfMaterial hMaterial, long lSpecularExponent, struct GEO_tdstColor_ *p_stColor ) ;
void __cdecl GLI_xGetMaterialSpecularCoef( ACP_tdxHandleOfMaterial hMaterial, long *p_lSpecularExponent, struct GEO_tdstColor_ *p_stColor ) ;

void __cdecl GLI_xGetMaterialType( ACP_tdxHandleOfMaterial  hMaterial, unsigned long *xMType );
void __cdecl GLI_xSetMaterialType( ACP_tdxHandleOfMaterial  hMaterial, unsigned long xMType );

void __cdecl GLI_xSetMaterialTexture( ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_ *p_stTexture );
void __cdecl GLI_xGetMaterialTexture( ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_ **p_stTexture );

void __cdecl GLI_xSetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor );
void __cdecl GLI_xGetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor );

void __cdecl GLI_vSetMaterialAsChromed ( ACP_tdxHandleOfMaterial hMaterial , long bChromed );

void __cdecl GLI_xSetMaterialTextureScrollingOnOff( ACP_tdxHandleOfMaterial hMaterial,long bSwitch);
void __cdecl GLI_xSetMaterialTextureScrollingCoef( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed ) ;
void __cdecl GLI_xSetMaterialTextureDecalage( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed ) ;
void __cdecl GLI_xGetMaterialTextureScrollingCoef( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long *p_bSwitch , MTH_tdxReal *p_fUSpeed , MTH_tdxReal *p_fVSpeed );

long __cdecl GLI_lGetMaterialNumberOfAnimatedTexture( ACP_tdxHandleOfMaterial hMaterial );

void __cdecl GLI_vLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void __cdecl GLI_vUnLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial);
void __cdecl GLI_vSetCurrentAnimatedTextureNumber( ACP_tdxHandleOfMaterial hMaterial, long lTextureNumber );
long __cdecl GLI_lGetCurrentAnimatedTextureNumber( ACP_tdxHandleOfMaterial hMaterial );

void *__cdecl GLI_pGetVisualMaterialForLetter(int c);

void __cdecl GLI_xRefreshAnimatedTexture( ACP_tdxHandleOfMaterial hMaterial );

struct GLI_tdstMaterial_;
long GLI_Material_fn_lSetTextureOp(struct GLI_tdstMaterial_ *_hVisualMat, long _lIndex, long _lTextureOp);

struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;
struct tdstEngineObject_;
void FUN_00415740(struct GLI_tdstMaterial_ *p_stMaterial);
void fn_vSetUnusedTextures(struct tdstEngineObject_ *hPerso);
void FUN_004158A0(ACP_tdxHandleOfObject hObject);
void FUN_00415150(ACP_tdxHandleOfMaterial hMaterial);
struct GLI_tdstTexture_ *__cdecl FUN_00415490(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);
long __cdecl FUN_004154D0(ACP_tdxHandleOfMaterial _hMaterial);
long __cdecl FUN_00415500(ACP_tdxHandleOfMaterial _hMaterial);
long __cdecl FUN_00415530(ACP_tdxHandleOfMaterial _hMaterial);
unsigned long __cdecl FUN_00415550(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);
void FUN_00415570(struct GLI_tdstMaterial_ *p_stMaterial);
