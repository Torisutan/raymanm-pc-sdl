/* GAM/specif/PC/Demos.h -- functions of GAM/specif/PC/Demos.c for other files. */
#ifndef GAM_SPECIF_PC_DEMOS_H
#define GAM_SPECIF_PC_DEMOS_H

#include "HIE/HieSpObj.h"
#include "LST/LstDef2.h"
#include "MTH/MTH3D.h"

typedef struct tdstDemoCompressedTransform_
{
    unsigned short uwType;
    short a_sCoef[20];
} tdstDemoCompressedTransform;

typedef struct tdstDemoSOList_ *DEMO_tdxHandleToDemoSOElement;
LST2_M_StaticUseListOf(DEMO_tdxHandleToDemoSOElement);
typedef struct tdstDemoSOList_
{
    LST2_M_StaticElementDeclaration(DEMO_tdxHandleToDemoSOElement)
    HIE_tdstSuperObject *hCharacterSupObject;
    unsigned char ucReInit;
    unsigned char ucDeltaCounter;
    MTH3D_tdstVector _stTrs;
    tdstDemoCompressedTransform stCompressedTransform;
    short wStateNumber;
    unsigned short uwCurrentFrame;
    unsigned char ucActivate;
    unsigned char ucTransparence;
} tdstDemoSOList;

void DEMO_fn_vAllocateMemory(void);
void DEMO_fn_vResetUnused(void);
void DEMO_fn_vGetACompleteCharacterPosition(struct HIE_tdstSuperObject_ *hSO);
unsigned char DEMO_fn_bUpdateDynamicHierarchy(void);

#endif
