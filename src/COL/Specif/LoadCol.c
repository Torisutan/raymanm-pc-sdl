/* COL/Specif/LoadCol.c -- collide objects from the image of an area */
#include "cpa_std.h"
#include "GEO.h"
#include "COL/CollObj.h"
#include "COL/OctreeGO.h"
#include "COL/Specif/LoadCol.h"
#include "GAM/Edition.h"
#include "GEO/Specif/LoadGeo.h"
#include "GMT/Specif/LoadGmt.h"

static MNC_tdfnLoad fn_vLoadIndexedSphere;
static MNC_tdfnLoad fn_vLoadElementSpheres;
static MNC_tdfnLoad fn_vLoadIndexedAlignedBox;
static MNC_tdfnLoad fn_vLoadElementAlignedBoxes;
static MNC_tdfnLoad fn_vLoadElementIndexedTriangles;
static MNC_tdfnLoad fn_vLoadOctreeNode;
static MNC_tdfnLoad fn_vLoadOctree;
static MNC_tdfnLoad fn_vLoadCollideObject;

static const MNC_tdstLoader gs_stLoadIndexedSphere = { "COL_tdstIndexedSphere", fn_vLoadIndexedSphere, 0xC, sizeof(struct COL_tdstIndexedSphere_) };
static const MNC_tdstLoader gs_stLoadElementSpheres = { "COL_tdstElementSpheres", fn_vLoadElementSpheres, 0x8, sizeof(struct COL_tdstElementSpheres_) };
static const MNC_tdstLoader gs_stLoadIndexedAlignedBox = { "COL_tdstIndexedAlignedBox", fn_vLoadIndexedAlignedBox, 0x8, sizeof(struct COL_tdstIndexedAlignedBox_) };
static const MNC_tdstLoader gs_stLoadElementAlignedBoxes = { "COL_tdstElementAlignedBoxes", fn_vLoadElementAlignedBoxes, 0x8, sizeof(struct COL_tdstElementAlignedBoxes_) };
static const MNC_tdstLoader gs_stLoadElementIndexedTriangles = { "COL_tdstElementIndexedTriangles", fn_vLoadElementIndexedTriangles, 0x24, sizeof(struct COL_tdstElementIndexedTriangles_) };
static const MNC_tdstLoader gs_stLoadOctreeNode = { "COL_tdstOctreeNode", fn_vLoadOctreeNode, 0x20, sizeof(struct COL_tdstOctreeNode_) };
static const MNC_tdstLoader gs_stLoadOctree = { "COL_tdstOctree", fn_vLoadOctree, 0x24, sizeof(struct COL_tdstOctree_) };
const MNC_tdstLoader COL_g_stLoadCollideObject = { "COL_tdstCollideObject", fn_vLoadCollideObject, 0x2C, sizeof(struct COL_tdstCollideObject_) };

/* COL_tdstIndexedSphere, 0xC bytes */
static void fn_vLoadIndexedSphere(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct COL_tdstIndexedSphere_ *p_stIndexedSphere = (struct COL_tdstIndexedSphere_ *)_p_vObject;

    p_stIndexedSphere->xRadius = MNC_fn_xRead(_xAddress + 0x00);
    MNC_fn_vLoad(&p_stIndexedSphere->hMaterial, _xAddress + 0x04, &GMT_g_stLoadGameMaterial, 1);
    p_stIndexedSphere->xCenterPoint = (short)MNC_fn_uwRead(_xAddress + 0x08);
}

/* COL_tdstElementSpheres, 0x8 bytes */
static void fn_vLoadElementSpheres(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct COL_tdstElementSpheres_ *p_stElementSpheres = (struct COL_tdstElementSpheres_ *)_p_vObject;

    p_stElementSpheres->xNbSpheres = (short)MNC_fn_uwRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stElementSpheres->d_stListOfSpheres, _xAddress + 0x00, &gs_stLoadIndexedSphere, p_stElementSpheres->xNbSpheres);
    p_stElementSpheres->xIndexOfParallelBox = (short)MNC_fn_uwRead(_xAddress + 0x06);
}

/* COL_tdstIndexedAlignedBox, 0x8 bytes */
static void fn_vLoadIndexedAlignedBox(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct COL_tdstIndexedAlignedBox_ *p_stIndexedAlignedBox = (struct COL_tdstIndexedAlignedBox_ *)_p_vObject;

    p_stIndexedAlignedBox->xMinPoint = (short)MNC_fn_uwRead(_xAddress + 0x00);
    p_stIndexedAlignedBox->xMaxPoint = (short)MNC_fn_uwRead(_xAddress + 0x02);
    MNC_fn_vLoad(&p_stIndexedAlignedBox->hMaterial, _xAddress + 0x04, &GMT_g_stLoadGameMaterial, 1);
}

/* COL_tdstElementAlignedBoxes, 0x8 bytes */
static void fn_vLoadElementAlignedBoxes(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct COL_tdstElementAlignedBoxes_ *p_stElementAlignedBoxes = (struct COL_tdstElementAlignedBoxes_ *)_p_vObject;

    p_stElementAlignedBoxes->xNbAlignedBoxes = (short)MNC_fn_uwRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stElementAlignedBoxes->d_stListOfAlignedBoxes, _xAddress + 0x00, &gs_stLoadIndexedAlignedBox, p_stElementAlignedBoxes->xNbAlignedBoxes);
    p_stElementAlignedBoxes->xIndexOfParallelBox = (short)MNC_fn_uwRead(_xAddress + 0x06);
}

/* COL_tdstElementIndexedTriangles, 0x24 bytes */
static void fn_vLoadElementIndexedTriangles(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct COL_tdstElementIndexedTriangles_ *p_stElementIndexedTriangles = (struct COL_tdstElementIndexedTriangles_ *)_p_vObject;

    MNC_fn_vLoad(&p_stElementIndexedTriangles->hMaterial, _xAddress + 0x00, &GMT_g_stLoadGameMaterial, 1);
    p_stElementIndexedTriangles->xNbFaces = (short)MNC_fn_uwRead(_xAddress + 0x0C);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfFacesTripled, _xAddress + 0x04, &MNC_g_stLoadWords, 3 * p_stElementIndexedTriangles->xNbFaces);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfFacesNormals, _xAddress + 0x08, &MNC_g_stLoadFloats, 3 * p_stElementIndexedTriangles->xNbFaces);
    p_stElementIndexedTriangles->xIndexOfParallelBox = (short)MNC_fn_uwRead(_xAddress + 0x0E);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->p_stGeometricElementForVisualisation, _xAddress + 0x10, &GEO_g_a_stLoadElementIndexedTriangles[GAM_g_eEdition], 1);
    /* the files hold one for each edge, not for each face: too few where a mesh has more faces */
    p_stElementIndexedTriangles->xNbEdges = (short)MNC_fn_uwRead(_xAddress + 0x20);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfFacesEdges, _xAddress + 0x14, &MNC_g_stLoadWords, 3 * p_stElementIndexedTriangles->xNbEdges);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfEdgesNormals, _xAddress + 0x18, &MNC_g_stLoadFloats, 3 * p_stElementIndexedTriangles->xNbEdges);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_xListOfEdgesCoeff, _xAddress + 0x1C, &MNC_g_stLoadFloats, p_stElementIndexedTriangles->xNbEdges);
}

/* a list of faces is their number, then for each the index of its element and its own, one byte below 0x80, else two */
static long fn_lSizeOfFaceIndexList(MNC_tdxAddress xList)
{
    long lNbIndices = 2 * MNC_fn_uwRead(xList);
    long lSize = 2;

    for (; lNbIndices > 0; lNbIndices--)
        lSize += MNC_fn_ucRead(xList + lSize) & 0x80 ? 2 : 1;
    return lSize;
}


/* COL_tdstOctreeNode, 0x20 bytes */
static void fn_vLoadOctreeNode(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct COL_tdstOctreeNode_ *p_stOctreeNode = (struct COL_tdstOctreeNode_ *)_p_vObject;
    MNC_tdxAddress xList;
    long i;

    MNC_fn_vReadFloats(&p_stOctreeNode->stMinPart, _xAddress + 0x00, 3);
    MNC_fn_vReadFloats(&p_stOctreeNode->stMaxPart, _xAddress + 0x0C, 3);
    xList = MNC_fn_xLoadPointers(&p_stOctreeNode->p_pstChildList, _xAddress + 0x18, 8);
    for (i = 0; xList != 0 && i < 8; i++)
        MNC_fn_vLoad(&p_stOctreeNode->p_pstChildList[i], xList + 4 * i, &gs_stLoadOctreeNode, 1);
    xList = MNC_fn_xReadPointer(_xAddress + 0x1C);
    if (xList != 0)
        MNC_fn_vLoad(&p_stOctreeNode->d_xFaceIndexList, _xAddress + 0x1C, &MNC_g_stLoadBytes, fn_lSizeOfFaceIndexList(xList));
}

/* COL_tdstOctree, 0x24 bytes */
static void fn_vLoadOctree(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct COL_tdstOctree_ *p_stOctree = (struct COL_tdstOctree_ *)_p_vObject;

    MNC_fn_vLoad(&p_stOctree->p_stOctreeRoot, _xAddress + 0x00, &gs_stLoadOctreeNode, 1);
    p_stOctree->xNbFaces = (short)MNC_fn_uwRead(_xAddress + 0x04);
    /* 0x08: d_xElementBasesTable, by the collide object, which has the number of elements */
    MNC_fn_vReadFloats(&p_stOctree->stMinBoundingBox, _xAddress + 0x0C, 3);
    MNC_fn_vReadFloats(&p_stOctree->stMaxBoundingBox, _xAddress + 0x18, 3);
}

/* COL_tdstCollideObject, 0x2C bytes */
static void fn_vLoadCollideObject(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct COL_tdstCollideObject_ *p_stCollideObject = (struct COL_tdstCollideObject_ *)_p_vObject;
    MNC_tdxAddress xTypes, xList;
    long i;

    p_stCollideObject->xNbPoints = (short)MNC_fn_uwRead(_xAddress + 0x00);
    p_stCollideObject->xNbElements = (short)MNC_fn_uwRead(_xAddress + 0x02);
    p_stCollideObject->xNbParallelBoxes = (short)MNC_fn_uwRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stCollideObject->d_stListOfPoints, _xAddress + 0x08, &MNC_g_stLoadFloats, 3 * p_stCollideObject->xNbPoints);
    MNC_fn_vLoad(&p_stCollideObject->d_xListOfElementsTypes, _xAddress + 0x0C, &MNC_g_stLoadWords, p_stCollideObject->xNbElements);
    xTypes = MNC_fn_xReadPointer(_xAddress + 0x0C);
    xList = MNC_fn_xLoadPointers(&p_stCollideObject->d_stListOfElements, _xAddress + 0x10, p_stCollideObject->xNbElements);
    for (i = 0; xList != 0 && i < p_stCollideObject->xNbElements; i++)
    {
        switch (MNC_fn_uwRead(xTypes + 2 * i))
        {
        case GEO_C_xElementIndexedTriangles:
            MNC_fn_vLoad(&p_stCollideObject->d_stListOfElements[i], xList + 4 * i, &gs_stLoadElementIndexedTriangles, 1);
            break;
        case GEO_C_xElementSpheres:
            MNC_fn_vLoad(&p_stCollideObject->d_stListOfElements[i], xList + 4 * i, &gs_stLoadElementSpheres, 1);
            break;
        case GEO_C_xElementAlignedBoxes:
            MNC_fn_vLoad(&p_stCollideObject->d_stListOfElements[i], xList + 4 * i, &gs_stLoadElementAlignedBoxes, 1);
            break;
        }
    }
    MNC_fn_vLoad(&p_stCollideObject->p_stOctree, _xAddress + 0x14, &gs_stLoadOctree, 1);
    if (p_stCollideObject->p_stOctree != NULL)
        MNC_fn_vLoad(&p_stCollideObject->p_stOctree->d_xElementBasesTable, MNC_fn_xReadPointer(_xAddress + 0x14) + 0x08, &MNC_g_stLoadWords, p_stCollideObject->xNbElements);
    MNC_fn_vLoad(&p_stCollideObject->d_stListOfParallelBoxes, _xAddress + 0x18, &MNC_g_stLoadFloats, 6 * p_stCollideObject->xNbParallelBoxes);
    p_stCollideObject->xBoudingSphereRadius = MNC_fn_xRead(_xAddress + 0x1C);
    MNC_fn_vReadFloats(&p_stCollideObject->xBoudingSphereCenter, _xAddress + 0x20, 3);
}
