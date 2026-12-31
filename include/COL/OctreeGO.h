#ifndef _COL_OCTREEGO_H_
#define _COL_OCTREEGO_H_

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"

#define COL_C_xMaxSelectedNodes 100

#define COL_C_MaxIndex 0x0080
#define COL_C_OverflowIndex 0x8000

typedef unsigned char COL_tdxFaceIndex;
typedef unsigned short COL_tdxFaceIndexDouble;

/* a list of indices is as in the files on every machine: bytes, first the number of indices, low byte first */
#define COL_M_xGetNbFaceIndex(d_xList) ((COL_tdxFaceIndexDouble)((d_xList)[0] | (d_xList)[1] << 8))
#define COL_M_p_xGetFirstFaceIndex(d_xList) ((d_xList) + sizeof(COL_tdxFaceIndexDouble))

typedef struct COL_tdstOctreeNode_
{
	MTH3D_tdstVector stMinPart;
	MTH3D_tdstVector stMaxPart;

	struct COL_tdstOctreeNode_ **p_pstChildList;
	COL_tdxFaceIndex *d_xFaceIndexList;
}
COL_tdstOctreeNode, *COL_tdpstOctreeNode;

typedef struct COL_tdstOctree_
{
	COL_tdpstOctreeNode p_stOctreeRoot;
	ACP_tdxIndex xNbFaces;
	COL_tdxFaceIndexDouble *d_xElementBasesTable;
	MTH3D_tdstVector stMinBoundingBox;
	MTH3D_tdstVector stMaxBoundingBox;
}
COL_tdstOctree, *COL_tdpstOctree;

extern int COL_g_lFacesTagCounter;

extern int *COL_g_d_lTaggedFacesTable;

void COL_fn_vExploreRecursiveOctreeWithBox(COL_tdpstOctreeNode  p_stNodeToBeExplored,
                                                   MTH3D_tdstVector    *p_stMinSituation,
                                                   MTH3D_tdstVector    *p_stMaxSituation,
                                                   COL_tdpstOctreeNode *d_pstSelectedNode,
                                                   ACP_tdxIndex        *p_xNumberOfSelectedNodes);

void COL_fn_vExploreRecursiveOctreeWithSegment(COL_tdpstOctreeNode  p_stNodeToBeExplored,
                                                       MTH3D_tdstVector    *p_stVertexA,
                                                       MTH3D_tdstVector    *p_stVectAB,
                                                       COL_tdpstOctreeNode *d_pstSelectedNode,
                                                       MTH_tdxReal         *d_xSelectedT,
                                                       ACP_tdxIndex        *p_xNumberOfSelectedNodes);

void COL_fn_vExploreOctreeWithBox(COL_tdpstOctree      p_stOctree,
                                          MTH3D_tdstVector    *p_stMinPoint,
                                          MTH3D_tdstVector    *p_stMaxPoint,
                                          COL_tdpstOctreeNode *d_pstSelectedNode,
                                          ACP_tdxIndex        *p_xNumberOfSelectedNodes);

void COL_fn_vExploreOctreeWithSegment ( COL_tdpstOctree p_stOctree,
                                        MTH3D_tdstVector *p_stVertexA,
                                        MTH3D_tdstVector *p_stVectAB,
                                        COL_tdpstOctreeNode *d_pstSelectedNode,
                                        MTH_tdxReal *d_xSelectedT,
                                        ACP_tdxIndex *p_xNumberOfSelectedNodes );

#endif
