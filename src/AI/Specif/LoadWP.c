/* AI/Specif/LoadWP.c -- way points and graphs from the image of an area */
#include "cpa_std.h"
#define _WP_D_WAYPOINT_FRIEND_
#include "AI/WPWayPt.h"
#include "AI/WParc.h"
#include "AI/WPgraphe.h"
#include "AI/Specif/LoadWP.h"
#include "HIE/Specif/LoadHie.h"
#include "IPT/Specif/LoadIPT.h"

static MNC_tdfnLoad fn_vLoadWayPoint;
static MNC_tdfnLoad fn_vLoadGraph;
static MNC_tdfnLoad fn_vLoadGraphNode;
static MNC_tdfnLoad fn_vLoadListOfArc;
static MNC_tdfnLoad fn_vLoadArc;

const MNC_tdstLoader WP_g_stLoadWayPoint = { "WP_tdstWayPoint", fn_vLoadWayPoint, 0x14, sizeof(struct WP_tdstWayPoint_) };
const MNC_tdstLoader WP_g_stLoadGraph = { "WP_tdstGraph", fn_vLoadGraph, 0xC, sizeof(struct WP_tdstGraph_) };
static const MNC_tdstLoader gs_stLoadGraphNode = { "WP_tdstGraphNode", fn_vLoadGraphNode, 0x1C, sizeof(struct WP_tdstGraphNode_) };
static const MNC_tdstLoader gs_stLoadListOfArc = { "WP_tdstListOfArc", fn_vLoadListOfArc, 0xC, sizeof(struct WP_tdstListOfArc_) };
static const MNC_tdstLoader gs_stLoadArc = { "WP_tdstArc", fn_vLoadArc, 0x20, sizeof(struct WP_tdstArc_) };

/* WP_tdstWayPoint, 0x14 bytes */
static void fn_vLoadWayPoint(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct WP_tdstWayPoint_ *p_stWayPoint = (struct WP_tdstWayPoint_ *)_p_vObject;

    MNC_fn_vReadFloats(&p_stWayPoint->m_stVertex, _xAddress + 0x00, 3);
    p_stWayPoint->m_xRadius = MNC_fn_xRead(_xAddress + 0x0C);
    MNC_fn_vLoad(&p_stWayPoint->m_hSuperObject, _xAddress + 0x10, &HIE_g_stLoadSuperObject, 1);
}

/* WP_tdstGraph, 0xC bytes */
static void fn_vLoadGraph(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct WP_tdstGraph_ *p_stGraph = (struct WP_tdstGraph_ *)_p_vObject;

    MNC_fn_vLoad(&p_stGraph->m_hListOfNode.hFirstElementDyn, _xAddress + 0x00, &gs_stLoadGraphNode, 1);
    MNC_fn_vLoad(&p_stGraph->m_hListOfNode.hLastElementDyn, _xAddress + 0x04, &gs_stLoadGraphNode, 1);
    p_stGraph->m_hListOfNode.lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x08);
}

/* WP_tdstGraphNode, 0x1C bytes */
static void fn_vLoadGraphNode(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct WP_tdstGraphNode_ *p_stGraphNode = (struct WP_tdstGraphNode_ *)_p_vObject;

    MNC_fn_vLoad(&p_stGraphNode->hNextBrotherDyn, _xAddress + 0x00, &gs_stLoadGraphNode, 1);
    MNC_fn_vLoad(&p_stGraphNode->hPrevBrotherDyn, _xAddress + 0x04, &gs_stLoadGraphNode, 1);
    MNC_fn_vLoadReference(&p_stGraphNode->hFatherDyn, _xAddress + 0x08, &WP_g_stLoadGraph);
    MNC_fn_vLoad(&p_stGraphNode->m_hWayPoint, _xAddress + 0x0C, &WP_g_stLoadWayPoint, 1);
    p_stGraphNode->m_lTypeOfWP = MNC_fn_lRead(_xAddress + 0x10);
    p_stGraphNode->m_lTypeOfWPInit = MNC_fn_lRead(_xAddress + 0x14);
    MNC_fn_vLoad(&p_stGraphNode->m_hListOfArc, _xAddress + 0x18, &gs_stLoadListOfArc, 1);
}

/* WP_tdstListOfArc, 0xC bytes */
static void fn_vLoadListOfArc(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct WP_tdstListOfArc_ *p_stListOfArc = (struct WP_tdstListOfArc_ *)_p_vObject;

    MNC_fn_vLoad(&p_stListOfArc->m_hArc.hFirstElementDyn, _xAddress + 0x00, &gs_stLoadArc, 1);
    MNC_fn_vLoad(&p_stListOfArc->m_hArc.hLastElementDyn, _xAddress + 0x04, &gs_stLoadArc, 1);
    p_stListOfArc->m_hArc.lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x08);
}

/* WP_tdstArc, 0x20 bytes */
static void fn_vLoadArc(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct WP_tdstArc_ *p_stArc = (struct WP_tdstArc_ *)_p_vObject;

    MNC_fn_vLoad(&p_stArc->hNextBrotherDyn, _xAddress + 0x00, &gs_stLoadArc, 1);
    MNC_fn_vLoad(&p_stArc->hPrevBrotherDyn, _xAddress + 0x04, &gs_stLoadArc, 1);
    MNC_fn_vLoadReference(&p_stArc->hFatherDyn, _xAddress + 0x08, &gs_stLoadListOfArc);
    MNC_fn_vLoad(&p_stArc->m_hNode, _xAddress + 0x0C, &gs_stLoadGraphNode, 1);
    p_stArc->m_ulCapability = MNC_fn_ulRead(_xAddress + 0x10);
    p_stArc->m_ulCapabilityInit = MNC_fn_ulRead(_xAddress + 0x14);
    p_stArc->m_lWeight = MNC_fn_lRead(_xAddress + 0x18);
    p_stArc->m_lWeightInit = MNC_fn_lRead(_xAddress + 0x1C);
}
