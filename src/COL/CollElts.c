#include "COL/CollObj.h"
#include "COL/CollElts.h"

/* 0x0050A410 */
void COL_vCreateElementSpheres(
    COL_tdstCollideObject *hObject,
    ACP_tdxIndex          *p_hElement,
    ACP_tdxIndex           xNbSpheres)
{
    ACP_tdxIndex xElementToBuild;

    for (xElementToBuild = 0;
         xElementToBuild < hObject->xNbElements;
         xElementToBuild++)
        if (hObject->d_xListOfElementsTypes[xElementToBuild] == GEO_C_xElementNULL)
            break;
    if (xElementToBuild == hObject->xNbElements)
        return;
    hObject->d_xListOfElementsTypes[xElementToBuild] = GEO_C_xElementSpheres;
    *p_hElement = xElementToBuild;
    hObject->d_stListOfElements[xElementToBuild] = GEO_p_stAllocElementSpheres(xNbSpheres);
}

/* 0x0050A470 */
GMT_tdxHandleToGameMaterial COL_hGetGameMaterialOfIndexedSphere(
    COL_tdstCollideObject *hObject,
    ACP_tdxIndex           hElement,
    ACP_tdxIndex           xNumberOfSphere)
{
    return ((COL_tdstElementSpheres *)hObject->d_stListOfElements[hElement])
        ->d_stListOfSpheres[xNumberOfSphere].hMaterial;
}

/* 0x0050A490 */
ACP_tdxIndex COL_lGetIndexedSphereNbSpheres(COL_tdstCollideObject *hObject, ACP_tdxIndex hElement)
{
    return ((COL_tdstElementSpheres *)hObject->d_stListOfElements[hElement])->xNbSpheres;
}

/* 0x0050A4B0 */
void COL_vSetRadiusOfIndexedSphere(
    COL_tdstCollideObject *hObject,
    ACP_tdxIndex           hElement,
    ACP_tdxIndex           xNumberOfSphere,
    MTH_tdxReal            xRadius)
{
    ((COL_tdstElementSpheres *)hObject->d_stListOfElements[hElement])
        ->d_stListOfSpheres[xNumberOfSphere].xRadius = xRadius;
}

/* 0x0050A520 */
void COL_vCreateElementAlignedBoxes(
    COL_tdstCollideObject *hObject,
    ACP_tdxIndex          *p_hElement,
    ACP_tdxIndex           xNbAlignedBoxes)
{
    ACP_tdxIndex xElementToBuild;

    for (xElementToBuild = 0;
         xElementToBuild < hObject->xNbElements;
         xElementToBuild++)
        if (hObject->d_xListOfElementsTypes[xElementToBuild] == GEO_C_xElementNULL)
            break;
    if (xElementToBuild == hObject->xNbElements)
        return;
    hObject->d_xListOfElementsTypes[xElementToBuild] = GEO_C_xElementAlignedBoxes;
    *p_hElement = xElementToBuild;
    hObject->d_stListOfElements[xElementToBuild] = GEO_p_stAllocElementAlignedBoxes(xNbAlignedBoxes);
}

/* 0x0050A580 */
void COL_vGetMinMaxPointOfIndexedAlignedBox(
    COL_tdstCollideObject *hObject,
    ACP_tdxIndex           hElement,
    ACP_tdxIndex           xNumberOfAlignedBox,
    ACP_tdxIndex          *p_xMinPoint,
    ACP_tdxIndex          *p_xMaxPoint)
{
    *p_xMinPoint = ((COL_tdstElementAlignedBoxes *)hObject->d_stListOfElements[hElement])
                       ->d_stListOfAlignedBoxes[xNumberOfAlignedBox].xMinPoint;
    *p_xMaxPoint = ((COL_tdstElementAlignedBoxes *)hObject->d_stListOfElements[hElement])
                       ->d_stListOfAlignedBoxes[xNumberOfAlignedBox].xMaxPoint;
}

/* 0x0050A5C0 */
GMT_tdxHandleToGameMaterial COL_hGetGameMaterialOfIndexedAlignedBox(
    COL_tdstCollideObject *hObject,
    ACP_tdxIndex           hElement,
    ACP_tdxIndex           xNumberOfAlignedBox)
{
    return ((COL_tdstElementAlignedBoxes *)hObject->d_stListOfElements[hElement])
        ->d_stListOfAlignedBoxes[xNumberOfAlignedBox].hMaterial;
}

short COL_lGetAlignedBoxNbBoxes(COL_tdstCollideObject *hObject, short hElement)
{
    return ((COL_tdstElementAlignedBoxes *)hObject->d_stListOfElements[hElement])->xNbAlignedBoxes;
}

void COL_vGetGameMaterialOfIndexedTriangles(COL_tdstCollideObject *hObject, short hElement, GMT_tdxHandleToGameMaterial *p_hMaterial)
{
    *p_hMaterial = ((COL_tdstElementIndexedTriangles *)hObject->d_stListOfElements[hElement])->hMaterial;
}
