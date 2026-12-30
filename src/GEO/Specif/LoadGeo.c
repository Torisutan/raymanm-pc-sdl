/* GEO/Specif/LoadGeo.c -- geometric objects from the image of an area */
#include "GEO.h"
#include "GEO/GeoSprit.h"
#include "GEO/Specif/LoadGeo.h"
#include "GAM/Edition.h"
#include "GLI/Specif/LoadGli.h"
#include "GMT/Specif/LoadGmt.h"

static MNC_tdfnLoad fn_vLoadElementIndexedTriangles;
static MNC_tdfnLoad fn_vLoadSprite;
static MNC_tdfnLoad fn_vLoadIndexedSprite;
static MNC_tdfnLoad fn_vLoadElementSprite;
static MNC_tdfnLoad fn_vLoadIndexedSphere;
static MNC_tdfnLoad fn_vLoadElementSpheres;
static MNC_tdfnLoad fn_vLoadIndexedAlignedBox;
static MNC_tdfnLoad fn_vLoadElementAlignedBoxes;
static MNC_tdfnLoad fn_vLoadDeformationInfluence;
static MNC_tdfnLoad fn_vLoadDeformationVertex;
static MNC_tdfnLoad fn_vLoadDeformationBorder;
static MNC_tdfnLoad fn_vLoadElementDeformationSetInfo;
static MNC_tdfnLoad fn_vLoadGeometricObject;

/* two: of Rayman M and of Rayman Arena */
const MNC_tdstLoader GEO_g_a_stLoadElementIndexedTriangles[2] =
{
    { "GEO_tdstElementIndexedTriangles", fn_vLoadElementIndexedTriangles, 0x4C, sizeof(struct GEO_tdstElementIndexedTriangles_) },
    { "GEO_tdstElementIndexedTriangles", fn_vLoadElementIndexedTriangles, 0x48, sizeof(struct GEO_tdstElementIndexedTriangles_) }
};
static const MNC_tdstLoader gs_stLoadSprite = { "GEO_tdstSprite", fn_vLoadSprite, 0x18, sizeof(struct GEO_tdstSprite_) };
static const MNC_tdstLoader gs_stLoadIndexedSprite = { "GEO_tdstIndexedSprite", fn_vLoadIndexedSprite, 0x2C, sizeof(struct GEO_tdstIndexedSprite_) };
static const MNC_tdstLoader gs_stLoadElementSprite = { "GEO_tdstElementSprite", fn_vLoadElementSprite, 0x10, sizeof(struct GEO_tdstElementSprite_) };
static const MNC_tdstLoader gs_stLoadIndexedSphere = { "GEO_tdstIndexedSphere", fn_vLoadIndexedSphere, 0xC, sizeof(struct GEO_tdstIndexedSphere_) };
static const MNC_tdstLoader gs_stLoadElementSpheres = { "GEO_tdstElementSpheres", fn_vLoadElementSpheres, 0x8, sizeof(struct GEO_tdstElementSpheres_) };
static const MNC_tdstLoader gs_stLoadIndexedAlignedBox = { "GEO_tdstIndexedAlignedBox", fn_vLoadIndexedAlignedBox, 0x8, sizeof(struct GEO_tdstIndexedAlignedBox_) };
static const MNC_tdstLoader gs_stLoadElementAlignedBoxes = { "GEO_tdstElementAlignedBoxes", fn_vLoadElementAlignedBoxes, 0x8, sizeof(struct GEO_tdstElementAlignedBoxes_) };
static const MNC_tdstLoader gs_stLoadDeformationInfluence = { "GEO_tdstDeformationInfluence", fn_vLoadDeformationInfluence, 0x4, sizeof(struct GEO_tdstDeformationInfluence_) };
static const MNC_tdstLoader gs_stLoadDeformationVertex = { "GEO_tdstDeformationVertex", fn_vLoadDeformationVertex, 0x8, sizeof(struct GEO_tdstDeformationVertex_) };
static const MNC_tdstLoader gs_stLoadDeformationBorder = { "GEO_tdstDeformationBorder", fn_vLoadDeformationBorder, 0x38, sizeof(struct GEO_tdstDeformationBorder_) };
static const MNC_tdstLoader gs_stLoadElementDeformationSetInfo = { "GEO_tdstElementDeformationSetInfo", fn_vLoadElementDeformationSetInfo, 0xC, sizeof(struct GEO_tdstElementDeformationSetInfo_) };
const MNC_tdstLoader GEO_g_a_stLoadGeometricObject[2] =
{
    { "GEO_tdstGeometricObject", fn_vLoadGeometricObject, 0x54, sizeof(struct GEO_tdstGeometricObject_) },
    { "GEO_tdstGeometricObject", fn_vLoadGeometricObject, 0x58, sizeof(struct GEO_tdstGeometricObject_) }
};

/* GEO_tdstElementIndexedTriangles, 0x4C bytes */
static void fn_vLoadElementIndexedTriangles(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstElementIndexedTriangles_ *p_stElementIndexedTriangles = (struct GEO_tdstElementIndexedTriangles_ *)_p_vObject;

    MNC_fn_vLoad(&p_stElementIndexedTriangles->hVisualMaterial, _xAddress + 0x00, &GLI_g_stLoadMaterial, 1);
    p_stElementIndexedTriangles->xNbFaces = (short)MNC_fn_uwRead(_xAddress + 0x04);
    p_stElementIndexedTriangles->xNbElementUV = (short)MNC_fn_uwRead(_xAddress + 0x06);
    p_stElementIndexedTriangles->xNbUVStages = (short)MNC_fn_uwRead(_xAddress + 0x08);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfFacesTripled, _xAddress + 0x0C, &MNC_g_stLoadWords, 3 * p_stElementIndexedTriangles->xNbFaces);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfFacesTripledIndexUV, _xAddress + 0x10, &MNC_g_stLoadWords, 3 * p_stElementIndexedTriangles->xNbFaces * p_stElementIndexedTriangles->xNbUVStages);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfFacesNormals, _xAddress + 0x14, &MNC_g_stLoadFloats, 3 * p_stElementIndexedTriangles->xNbFaces);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfElementUV, _xAddress + 0x18, &MNC_g_stLoadFloats, 2 * p_stElementIndexedTriangles->xNbElementUV);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfFacesEdges, _xAddress + 0x1C, &MNC_g_stLoadWords, 3 * p_stElementIndexedTriangles->xNbFaces);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfFacesAdjacent, _xAddress + 0x20, &MNC_g_stLoadWords, 3 * p_stElementIndexedTriangles->xNbFaces);
    p_stElementIndexedTriangles->xNumberOfIndexsUsed = (short)MNC_fn_uwRead(_xAddress + 0x28);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->d_stListOfIndexUsedByThisElement, _xAddress + 0x24, &MNC_g_stLoadWords, p_stElementIndexedTriangles->xNumberOfIndexsUsed);
    p_stElementIndexedTriangles->xIndexOfParallelBox = (short)MNC_fn_uwRead(_xAddress + 0x2A);
    p_stElementIndexedTriangles->p_vBuffers = MNC_fn_ulRead(_xAddress + 0x2C);
    p_stElementIndexedTriangles->bVisibleInPortal = MNC_fn_ucRead(_xAddress + 0x30);
    p_stElementIndexedTriangles->ucIsOpaque = MNC_fn_ucRead(_xAddress + 0x31);
    p_stElementIndexedTriangles->xNbOptimizedVertices = (short)MNC_fn_uwRead(_xAddress + 0x32);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->a2_d_xOptimizedVertexIndex[0], _xAddress + 0x34, &MNC_g_stLoadWords, p_stElementIndexedTriangles->xNbOptimizedVertices);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->a2_d_xOptimizedVertexIndex[1], _xAddress + 0x38, &MNC_g_stLoadWords, p_stElementIndexedTriangles->xNbOptimizedVertices * p_stElementIndexedTriangles->xNbUVStages);
    p_stElementIndexedTriangles->xNbStripIndices = (short)MNC_fn_uwRead(_xAddress + 0x3C);
    p_stElementIndexedTriangles->xNbListIndices = (short)MNC_fn_uwRead(_xAddress + 0x3E);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->a2_d_xOptimizedFaceIndex[0], _xAddress + 0x40, &MNC_g_stLoadWords, p_stElementIndexedTriangles->xNbStripIndices);
    MNC_fn_vLoad(&p_stElementIndexedTriangles->a2_d_xOptimizedFaceIndex[1], _xAddress + 0x44, &MNC_g_stLoadWords, 3 * p_stElementIndexedTriangles->xNbListIndices);
    if (GAM_g_eEdition == GAM_eRaymanM)
        p_stElementIndexedTriangles->ulLayerMode = MNC_fn_ulRead(_xAddress + 0x48);
}

/* GEO_tdstSprite, 0x18 bytes */
static void fn_vLoadSprite(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstSprite_ *p_stSprite = (struct GEO_tdstSprite_ *)_p_vObject;
    MNC_tdxAddress xList;
    long i;

    p_stSprite->xNbSprites = (short)MNC_fn_uwRead(_xAddress + 0x00);
    MNC_fn_vLoad(&p_stSprite->d_xSpriteDrawMode, _xAddress + 0x04, &MNC_g_stLoadWords, p_stSprite->xNbSprites);
    MNC_fn_vLoad(&p_stSprite->d_xThresholds, _xAddress + 0x08, &MNC_g_stLoadFloats, p_stSprite->xNbSprites);
    MNC_fn_vLoad(&p_stSprite->d_xSizeOfSprite, _xAddress + 0x0C, &MNC_g_stLoadFloats, 2 * p_stSprite->xNbSprites);
    MNC_fn_vLoad(&p_stSprite->d_xDisplacementOfSprite, _xAddress + 0x10, &MNC_g_stLoadFloats, 2 * p_stSprite->xNbSprites);
    xList = MNC_fn_xLoadPointers(&p_stSprite->d_hMaterial, _xAddress + 0x14, p_stSprite->xNbSprites);
    for (i = 0; xList != 0 && i < p_stSprite->xNbSprites; i++)
        MNC_fn_vLoad(&p_stSprite->d_hMaterial[i], xList + 4 * i, &GLI_g_stLoadMaterial, 1);
}

/* GEO_tdstIndexedSprite, 0x2C bytes */
static void fn_vLoadIndexedSprite(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstIndexedSprite_ *p_stIndexedSprite = (struct GEO_tdstIndexedSprite_ *)_p_vObject;

    MNC_fn_vLoad(&p_stIndexedSprite->hSprite, _xAddress + 0x00, &gs_stLoadSprite, 1);
    MNC_fn_vReadFloats(&p_stIndexedSprite->stSize, _xAddress + 0x04, 2);
    MNC_fn_vReadFloats(&p_stIndexedSprite->stAxe, _xAddress + 0x0C, 3);
    MNC_fn_vReadFloats(&p_stIndexedSprite->stUVpos, _xAddress + 0x18, 2);
    MNC_fn_vReadFloats(&p_stIndexedSprite->stUVsize, _xAddress + 0x20, 2);
    p_stIndexedSprite->xCenterPoint = (short)MNC_fn_uwRead(_xAddress + 0x28);
}

/* GEO_tdstElementSprite, 0x10 bytes */
static void fn_vLoadElementSprite(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstElementSprite_ *p_stElementSprite = (struct GEO_tdstElementSprite_ *)_p_vObject;

    p_stElementSprite->xNbSprites = (short)MNC_fn_uwRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stElementSprite->d_stListOfSprites, _xAddress + 0x00, &gs_stLoadIndexedSprite, p_stElementSprite->xNbSprites);
    p_stElementSprite->xIndexOfParallelBox = (short)MNC_fn_uwRead(_xAddress + 0x06);
    p_stElementSprite->cFastDraw = (char)MNC_fn_ucRead(_xAddress + 0x08);
    MNC_fn_vLoad(&p_stElementSprite->p_stOwnerObject, _xAddress + 0x0C, &GEO_g_a_stLoadGeometricObject[GAM_g_eEdition], 1);
}

/* GEO_tdstIndexedSphere, 0xC bytes */
static void fn_vLoadIndexedSphere(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstIndexedSphere_ *p_stIndexedSphere = (struct GEO_tdstIndexedSphere_ *)_p_vObject;

    p_stIndexedSphere->xRadius = MNC_fn_xRead(_xAddress + 0x00);
    /* only the picture of a light has spheres, its material is a visual one */
    MNC_fn_vLoad(&p_stIndexedSphere->hMaterial, _xAddress + 0x04, &GLI_g_stLoadMaterial, 1);
    p_stIndexedSphere->xCenterPoint = (short)MNC_fn_uwRead(_xAddress + 0x08);
}

/* GEO_tdstElementSpheres, 0x8 bytes */
static void fn_vLoadElementSpheres(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstElementSpheres_ *p_stElementSpheres = (struct GEO_tdstElementSpheres_ *)_p_vObject;

    p_stElementSpheres->xNbSpheres = (short)MNC_fn_uwRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stElementSpheres->d_stListOfSpheres, _xAddress + 0x00, &gs_stLoadIndexedSphere, p_stElementSpheres->xNbSpheres);
    p_stElementSpheres->xIndexOfParallelBox = (short)MNC_fn_uwRead(_xAddress + 0x06);
}

/* GEO_tdstIndexedAlignedBox, 0x8 bytes */
static void fn_vLoadIndexedAlignedBox(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstIndexedAlignedBox_ *p_stIndexedAlignedBox = (struct GEO_tdstIndexedAlignedBox_ *)_p_vObject;

    p_stIndexedAlignedBox->xMinPoint = (short)MNC_fn_uwRead(_xAddress + 0x00);
    p_stIndexedAlignedBox->xMaxPoint = (short)MNC_fn_uwRead(_xAddress + 0x02);
    MNC_fn_vLoad(&p_stIndexedAlignedBox->hMaterial, _xAddress + 0x04, &GMT_g_stLoadGameMaterial, 1);
}

/* GEO_tdstElementAlignedBoxes, 0x8 bytes */
static void fn_vLoadElementAlignedBoxes(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstElementAlignedBoxes_ *p_stElementAlignedBoxes = (struct GEO_tdstElementAlignedBoxes_ *)_p_vObject;

    p_stElementAlignedBoxes->xNbAlignedBoxes = (short)MNC_fn_uwRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stElementAlignedBoxes->d_stListOfAlignedBoxes, _xAddress + 0x00, &gs_stLoadIndexedAlignedBox, p_stElementAlignedBoxes->xNbAlignedBoxes);
    p_stElementAlignedBoxes->xIndexOfParallelBox = (short)MNC_fn_uwRead(_xAddress + 0x06);
}

/* GEO_tdstDeformationInfluence, 0x4 bytes */
static void fn_vLoadDeformationInfluence(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstDeformationInfluence_ *p_stDeformationInfluence = (struct GEO_tdstDeformationInfluence_ *)_p_vObject;

    p_stDeformationInfluence->uwInfluence = MNC_fn_uwRead(_xAddress + 0x00);
    p_stDeformationInfluence->ucLinkNumber = MNC_fn_ucRead(_xAddress + 0x02);
    p_stDeformationInfluence->Align = MNC_fn_ucRead(_xAddress + 0x03);
}

/* GEO_tdstDeformationVertex, 0x8 bytes */
static void fn_vLoadDeformationVertex(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstDeformationVertex_ *p_stDeformationVertex = (struct GEO_tdstDeformationVertex_ *)_p_vObject;

    p_stDeformationVertex->ucNumberOfInfluences = MNC_fn_ucRead(_xAddress + 0x06);
    MNC_fn_vLoad(&p_stDeformationVertex->p_stInfluenceTable, _xAddress + 0x00, &gs_stLoadDeformationInfluence, p_stDeformationVertex->ucNumberOfInfluences);
    p_stDeformationVertex->xVertexIndex = (short)MNC_fn_uwRead(_xAddress + 0x04);
    p_stDeformationVertex->Align = MNC_fn_ucRead(_xAddress + 0x07);
}

/* GEO_tdstDeformationBorder, 0x38 bytes */
static void fn_vLoadDeformationBorder(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstDeformationBorder_ *p_stDeformationBorder = (struct GEO_tdstDeformationBorder_ *)_p_vObject;

    MNC_fn_vReadFloats(&p_stDeformationBorder->stLinkNeutralPosition, _xAddress + 0x00, 3);
    MNC_fn_vReadFloats(&p_stDeformationBorder->stLinkNeutralOrientation, _xAddress + 0x0C, 9);
    p_stDeformationBorder->p_xVertexTable = (int)MNC_fn_lRead(_xAddress + 0x30);
    p_stDeformationBorder->uwNumberOfVertices = MNC_fn_uwRead(_xAddress + 0x34);
    p_stDeformationBorder->ucLinkIndex = MNC_fn_ucRead(_xAddress + 0x36);
    p_stDeformationBorder->Align = MNC_fn_ucRead(_xAddress + 0x37);
}

/* GEO_tdstElementDeformationSetInfo, 0xC bytes */
static void fn_vLoadElementDeformationSetInfo(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstElementDeformationSetInfo_ *p_stElementDeformationSetInfo = (struct GEO_tdstElementDeformationSetInfo_ *)_p_vObject;

    p_stElementDeformationSetInfo->xNumberOfDeformationVertex = (short)MNC_fn_uwRead(_xAddress + 0x08);
    MNC_fn_vLoad(&p_stElementDeformationSetInfo->p_stDeformationVertexTable, _xAddress + 0x00, &gs_stLoadDeformationVertex, p_stElementDeformationSetInfo->xNumberOfDeformationVertex);
    p_stElementDeformationSetInfo->ucNumberOfLinks = MNC_fn_ucRead(_xAddress + 0x0A);
    MNC_fn_vLoad(&p_stElementDeformationSetInfo->p_stBorderTable, _xAddress + 0x04, &gs_stLoadDeformationBorder, p_stElementDeformationSetInfo->ucNumberOfLinks);
    p_stElementDeformationSetInfo->Align = MNC_fn_ucRead(_xAddress + 0x0B);
}

/* GEO_tdstGeometricObject, 0x54 bytes */
static void fn_vLoadGeometricObject(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct GEO_tdstGeometricObject_ *p_stGeometricObject = (struct GEO_tdstGeometricObject_ *)_p_vObject;
    MNC_tdxAddress xTypes, xList;
    long i;

    p_stGeometricObject->xNbPoints = (short)MNC_fn_uwRead(_xAddress + (GAM_g_eEdition == GAM_eRaymanArena ? 0x24 : 0x20));
    MNC_fn_vLoad(&p_stGeometricObject->d_stListOfPoints, _xAddress + 0x00, &MNC_g_stLoadFloats, 3 * p_stGeometricObject->xNbPoints);
    MNC_fn_vLoad(&p_stGeometricObject->d_stListOfPointsNormals, _xAddress + 0x04, &MNC_g_stLoadFloats, 3 * p_stGeometricObject->xNbPoints);
    xList = MNC_fn_xLoadPointers(&p_stGeometricObject->d_dfVertexTransparency, _xAddress + 0x08, 8);
    for (i = 0; xList != 0 && i < 8; i++)
        MNC_fn_vLoad(&p_stGeometricObject->d_dfVertexTransparency[i], xList + 4 * i, &MNC_g_stLoadFloats, p_stGeometricObject->xNbPoints);
    /* Rayman Arena has a byte more at 0x0C */
    if (GAM_g_eEdition == GAM_eRaymanArena)
        _xAddress += 4;
    p_stGeometricObject->xNbElements = (short)MNC_fn_uwRead(_xAddress + 0x22);
    MNC_fn_vLoad(&p_stGeometricObject->d_xListOfElementsTypes, _xAddress + 0x0C, &MNC_g_stLoadWords, p_stGeometricObject->xNbElements);
    xTypes = MNC_fn_xReadPointer(_xAddress + 0x0C);
    xList = MNC_fn_xLoadPointers(&p_stGeometricObject->d_stListOfElements, _xAddress + 0x10, p_stGeometricObject->xNbElements);
    for (i = 0; xList != 0 && i < p_stGeometricObject->xNbElements; i++)
    {
        switch (MNC_fn_uwRead(xTypes + 2 * i))
        {
        case GEO_C_xElementIndexedTriangles:
            MNC_fn_vLoad(&p_stGeometricObject->d_stListOfElements[i], xList + 4 * i, &GEO_g_a_stLoadElementIndexedTriangles[GAM_g_eEdition], 1);
            break;
        case GEO_C_xElementSprites:
            MNC_fn_vLoad(&p_stGeometricObject->d_stListOfElements[i], xList + 4 * i, &gs_stLoadElementSprite, 1);
            break;
        case GEO_C_xElementSpheres:
            MNC_fn_vLoad(&p_stGeometricObject->d_stListOfElements[i], xList + 4 * i, &gs_stLoadElementSpheres, 1);
            break;
        case GEO_C_xElementAlignedBoxes:
            MNC_fn_vLoad(&p_stGeometricObject->d_stListOfElements[i], xList + 4 * i, &gs_stLoadElementAlignedBoxes, 1);
            break;
        case 13:
            MNC_fn_vLoad(&p_stGeometricObject->d_stListOfElements[i], xList + 4 * i, &gs_stLoadElementDeformationSetInfo, 1);
            break;
        }
    }
    /* 0x14: d_stListOfEdges, never in the files */
    p_stGeometricObject->xNbParallelBoxes = (short)MNC_fn_uwRead(_xAddress + 0x26);
    MNC_fn_vLoad(&p_stGeometricObject->d_stListOfParallelBoxes, _xAddress + 0x18, &MNC_g_stLoadFloats, 6 * p_stGeometricObject->xNbParallelBoxes);
    p_stGeometricObject->ulType = MNC_fn_ulRead(_xAddress + 0x1C);
    p_stGeometricObject->xNbEdges = (short)MNC_fn_uwRead(_xAddress + 0x24);
    p_stGeometricObject->xBoudingSphereRadius = MNC_fn_xRead(_xAddress + 0x28);
    MNC_fn_vReadFloats(&p_stGeometricObject->xBoudingSphereCenter, _xAddress + 0x2C, 3);
    p_stGeometricObject->xNbEdgesDI = (short)MNC_fn_uwRead(_xAddress + 0x3C);
    MNC_fn_vLoad(&p_stGeometricObject->d_stListOfEdgesDI, _xAddress + 0x38, &MNC_g_stLoadWords, 2 * p_stGeometricObject->xNbEdgesDI);
    p_stGeometricObject->ucDrawnWithEdges = MNC_fn_ucRead(_xAddress + 0x3E);
    p_stGeometricObject->ucNotUsed3F = MNC_fn_ucRead(_xAddress + 0x3F);
    p_stGeometricObject->ulNotUsed40 = MNC_fn_ulRead(_xAddress + 0x40);
    p_stGeometricObject->bUsedForShadowDrawing = MNC_fn_lRead(_xAddress + 0x44);
    p_stGeometricObject->bUsedForShadowCreating = MNC_fn_lRead(_xAddress + 0x48);
    p_stGeometricObject->bIsStatic = MNC_fn_ulRead(_xAddress + 0x4C);
    p_stGeometricObject->ulNotUsed50 = MNC_fn_ulRead(_xAddress + 0x50);
}
