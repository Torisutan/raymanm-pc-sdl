#ifndef RAYMAN2_AI_WPGRAPHE_H
#define RAYMAN2_AI_WPGRAPHE_H

#include "LST/LstDef2.h"
#include "AI/WParc.h"

#include "AI/WP_Handl.h"

LST2_M_DynamicUseListOf(WP_tdhGraphNode);

typedef struct WP_tdstGraph_ {
    LST2_M_DynamicAnchorDeclaration(WP_tdhGraphNode) m_hListOfNode;
} WP_tdstGraph;

typedef struct WP_tdstGraphNode_ {
    LST2_M_DynamicElementDeclaration(WP_tdhGraphNode)
    WP_tdhWayPoint m_hWayPoint;
    int m_lTypeOfWP;
    int m_lTypeOfWPInit;
    WP_tdHandleOfListOfArc m_hListOfArc;
} WP_tdstGraphNode;

typedef struct tdstGraphChainedListNode_ {
    WP_tdHandleOfGraph GraphChainedListNodeInfo;
    struct tdstGraphChainedListNode_ *p_NextGraphChainedListNode;
} tdstGraphChainedListNode;

void WPG_fn_vReinitGraph(WP_tdHandleOfGraph hGraph);
void WPG_fn_vDestroy(WP_tdHandleOfGraph hGraph);
WP_tdhGraphNode WPG_fn_hCreateNode(WP_tdhWayPoint hWayPoint, int lTypeOfWP);
void WPG_fn_vDestroyNode(WP_tdhGraphNode hNode);
void WPG_fn_vAddArc(WP_tdhGraphNode hSrcNode, WP_tdhGraphNode hDstNode,
                            unsigned int ulCapability, int lWeight);
int WPG_fn_lAddWayPoint(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hWayPoint,
                                 int lTypeOfWP);
int WPG_fn_lAddArcToWayPoint(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hSrcWayPoint,
                                      WP_tdhWayPoint hDstWayPoint, int lWeight,
                                      unsigned int ulCapability);
int WPG_fn_lChangeLinkCapabilities (WP_tdHandleOfGraph hGraph,
                                     WP_tdhWayPoint hSrcWayPoint,
                                     WP_tdhWayPoint hDstWayPoint,
                                     unsigned int ulCapability, int lValue ) ;
int WPG_fn_lGetLinkCapabilities (WP_tdHandleOfGraph hGraph,
                                  WP_tdhWayPoint hSrcWayPoint,
                                  WP_tdhWayPoint hDstWayPoint,
                                  unsigned int* p_ulCapability ) ;
int WPG_fn_lChangeLinkWeight (WP_tdHandleOfGraph hGraph,
                               WP_tdhWayPoint hSrcWayPoint,
                               WP_tdhWayPoint hDstWayPoint,
                               int lWeight) ;
int WPG_fn_lGetLinkWeight (WP_tdHandleOfGraph hGraph,
                            WP_tdhWayPoint hSrcWayPoint,
                            WP_tdhWayPoint hDstWayPoint,
                            int *p_lWeight ) ;

WP_tdHandleOfGraph  WPG_fn_lShortestPath (WP_tdHandleOfGraph hGraph,
                                          WP_tdhWayPoint hSrcWayPoint,
                                          WP_tdhWayPoint hDstWayPoint,
                                          unsigned int ulCapability) ;
WP_tdHandleOfGraph WPG_fn_lBuildOrderedPath(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hStartWP, int bIsCircular, int bIsRandom);
WP_tdHandleOfGraph WPG_fn_lBuildRandomPath(WP_tdHandleOfGraph hGraph, WP_tdhWayPoint hStartWP, int bIsCircular);

WP_tdhWayPoint WPG_fn_hGetWaypointOfGraph (WP_tdHandleOfGraph hGraph,
                                           int iIndex, int* _plTypeOfWP) ;

WP_tdHandleOfListOfArc WPG_fn_hGetArcList (WP_tdhGraphNode hSrcNode) ;

struct WP_tdstGraph_;
int WPG_fn_lNumberOfWaypointOfGraph(struct WP_tdstGraph_ *hGraph);

struct MTH3D_tdstVector_;
void WPG_fn_vReinitAllGraphs(void);
WP_tdHandleOfGraph WPG_fn_hGetNearestGraph(struct MTH3D_tdstVector_ *_p_stPos);

#endif
