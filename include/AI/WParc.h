#ifndef RAYMAN2_AI_WPARC_H
#define RAYMAN2_AI_WPARC_H

#include "LST/LstDef2.h"
#include "AI/WP_Handl.h"

LST2_M_DynamicUseListOf(WP_tdHandleOfArc);

typedef struct WP_tdstListOfArc_ {
    LST2_M_DynamicAnchorDeclaration(WP_tdHandleOfArc) m_hArc;
} WP_tdstListOfArc;

typedef struct WP_tdstArc_ {
    LST2_M_DynamicElementDeclaration(WP_tdHandleOfArc)
    WP_tdhGraphNode m_hNode;
    unsigned int m_ulCapability;
    unsigned int m_ulCapabilityInit;
    int m_lWeight;
    int m_lWeightInit;
} WP_tdstWayArc;

WP_tdHandleOfListOfArc WPARCLST_fn_hInit(void);
void WPARCLST_fn_vAdd(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode,
                              int lWeight, unsigned int ulCapability);
int WPARCLST_fn_lChangeCapabilities(WP_tdHandleOfListOfArc hListOfArc,
                                             WP_tdhGraphNode hNode,
                                             unsigned int ulCapability, int lValue);
int WPARCLST_fn_lGetCapabilities(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode,
                                          unsigned int *p_ulCapability);
int WPARCLST_fn_lChangeWeight(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode,
                                       int lWeight);
int WPARCLST_fn_lGetWeight(WP_tdHandleOfListOfArc hListOfArc, WP_tdhGraphNode hNode,
                                    int *p_lWeight);
WP_tdHandleOfArc WPARC_CreateArc(WP_tdhGraphNode hNode, int lWeight,
                                         unsigned int ulCapability);
void WPARCLST_fn_vDestroy(WP_tdHandleOfListOfArc hList);
void WPARC_fn_vDestroyArc(WP_tdHandleOfArc hArc);

#endif
