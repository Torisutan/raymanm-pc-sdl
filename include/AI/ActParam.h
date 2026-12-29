#pragma once

#include "AI.h"
#include "MTH/MTH3D.h"
#include "AI/ConvCst.h"
#include "AI/GSParam.h"

typedef struct tdstActionParam_
{
  tduGetSetParam a_uParam[C_MAX_NB_PARAM];
} tdstActionParam;

long fn_lGetActionParamlValue(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso);

MTH3D_tdstVector *fn_p_stGetActionParamp_stVertex(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso);

void fn_vSetActionParamlValue(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso, long lValue);

void fn_vSetActionParamxValue(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso, float xValue);

void fn_vSetActionParamp_stVertex(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso,
                                          MTH3D_tdstVector *p_stVertex);

MTH_tdxReal fn_xGetActionParamxValue(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso);

void fn_vSetActionParamStateValue(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso,
                                          struct tdstState_ *hState);

struct tdstState_ *fn_xGetActionParamStateValue(unsigned char ucN, HIE_tdstSuperObject *p_SuperObjPerso);

struct HIE_tdstSuperObject_;
struct tdstLipsSynchroTable_;
struct tdstLipsSynchroTable_ *fn_p_stGetActionParamhLipsSynchro(unsigned char ucN, struct HIE_tdstSuperObject_ *p_SuperObjPerso);

