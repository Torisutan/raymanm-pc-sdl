#include "AI.h"
#include "GAM.h"
#include "MEC/MECPfm.h"
#include "AI/AITools.h"
#include "AI/AICommonTools.h"
#include "AI/Function.h"
#include "Mat/MatPriv.h"

MTH3D_tdstVector vVectorZ = { 0.0f, 0.0f, 1.0f };
extern MTH3D_tdstVector g_stCollideParameterPoint;
extern MTH3D_tdstVector g_stCollideParameterVector;
extern unsigned long g_ulMode;
extern unsigned long g_ulCollideTimeCounter;
extern HIE_tdstSuperObject* g_hSuperObjectHit;
extern GMT_tdxHandleToCollideMaterial g_hColMatHit;

/* 0x00506420 */
void fn_GetPersoSighting(MTH3D_tdstVector* p_stVector, HIE_tdstSuperObject* p_SuperObjPerso)
{
    MAT_fn_vGetRotationVectorBaseJ(p_SuperObjPerso->hGlobalMatrix, p_stVector);
    MTH3D_M_vNegVector(p_stVector, p_stVector);
}

/* 0x00506460 */
void fn_GetPersoNegativeSighting(MTH3D_tdstVector* p_stDest, HIE_tdstSuperObject* hSuperObjPerso)
{
    MAT_fn_vGetRotationVectorBaseJ(hSuperObjPerso->hGlobalMatrix, p_stDest);
}

/* 0x00506480 */
void fn_GetPersoHorizon(MTH3D_tdstVector* p_stDest, HIE_tdstSuperObject* hSuperObjPerso)
{
    HIE_fn_vUpdateGlobalMatrix(hSuperObjPerso);
    MAT_fn_vGetRotationVectorBaseI(hSuperObjPerso->hGlobalMatrix, p_stDest);
}

/* 0x005064A0 */
void fn_GetPersoBanking(MTH3D_tdstVector* p_stDest, HIE_tdstSuperObject* hSuperObjPerso)
{
    struct tdstDynam_* h_Dynam;
    DNM_tdstDynamics* p_stDynamic;
    MAT_tdstTransformation* hGlobalMatrix;
    MTH3D_tdstVector stV1;
    MTH3D_tdstVector stV2;

    HIE_fn_vUpdateGlobalMatrix(hSuperObjPerso);
    hGlobalMatrix = hSuperObjPerso->hGlobalMatrix;

    h_Dynam = hSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam)
    {
        p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamic && ((p_stDynamic->m_tdstDynamicsBaseBlock.ulFlags & 8) ? 1 : 0))
        {
            p_stDest->xX = 0.0f; p_stDest->xY = 0.0f; p_stDest->xZ = 1.0f;
        }
        else
        {
            p_stDest->xX = 0.0f; p_stDest->xY = 0.0f; p_stDest->xZ = 0.0f;
        }
    }

    MAT_fn_vGetRotationVectors(hGlobalMatrix, &stV1, &stV2, p_stDest);
}

/* 0x00506510 */
int fn_bCollideWithGround(HIE_tdstSuperObject* hPerso)
{
    DNM_tdstReport* p_stDynamReport;
    p_stDynamReport = fn_pstGetDNMReport(hPerso);
    if (p_stDynamReport == 0) {
        return 0;
    }
    return (p_stDynamReport->m_ulCurrSurfaceState & 1) == 1;
}

/* 0x00506530 */
float fn_xAngleVectorXOY(MTH3D_tdstVector* stVectorU, MTH3D_tdstVector* stVectorV)
{
    MTH3D_tdstVector vUtemp;
    MTH3D_tdstVector vUtemp2;
    float xAngle;
    float xCos;

    vUtemp.xX = stVectorU->xX;
    vUtemp.xY = stVectorU->xY;
    vUtemp2.xX = stVectorV->xX;
    vUtemp2.xY = stVectorV->xY;
    vUtemp.xZ = vUtemp2.xZ = 0.0f;
    if (MTH3D_M_bIsNullVector(&vUtemp) || MTH3D_M_bIsNullVector(&vUtemp2))
        return 0.0f;

    MTH3D_M_vQuickNormalizeVector(&vUtemp, &vUtemp);
    MTH3D_M_vQuickNormalizeVector(&vUtemp2, &vUtemp2);

    xCos = MTH3D_M_xDotProductVector(&vUtemp2, &vUtemp);
    if (xCos > 1.0f)
        xCos = 1.0f;
    else if (xCos < -1.0f)
        xCos = -1.0f;
    xAngle = MTH_M_xACos(xCos);
    if (MTH_M_bLessZero((double)vUtemp.xX * vUtemp2.xY - (double)vUtemp.xY * vUtemp2.xX))
        xAngle = MTH_M_xNeg(xAngle);
    return xAngle;
}

/* 0x00506790 */
float fn_xAngleVectorVertical(MTH3D_tdstVector* stVectorU, MTH3D_tdstVector* stVectorV)
{
    double xCos;
    double xAngle;
    double xInvNorm;
    MTH3D_tdstVector vU;
    MTH3D_tdstVector vV;
    MTH3D_tdstVector vN;
    MTH3D_tdstVector vW;
    MTH3D_tdstVector vTemp;

    if (stVectorU->xX == 0.0f && stVectorU->xY == 0.0f)
    {
        if (stVectorV->xX == 0.0f && stVectorV->xY == 0.0f)
            return 0.0f;
        MTH3D_M_vCopyVector(&vU, stVectorV);
        MTH3D_M_vCopyVector(&vV, stVectorU);
    }
    else
    {
        MTH3D_M_vCopyVector(&vU, stVectorU);
        MTH3D_M_vCopyVector(&vV, stVectorV);
    }

    MTH3D_M_vQuickNormalizeVector(&vU, &vU);
    MTH3D_M_vQuickNormalizeVector(&vV, &vV);

    MTH3D_M_vCrossProductVector(&vN, &vU, &vVectorZ);

    xCos = MTH3D_M_xDotProductVector(&vV, &vN);
    MTH3D_M_vMulScalarVector(&vTemp, xCos, &vN);
    MTH3D_M_vSubVector(&vW, &vV, &vTemp);

    xInvNorm = MTH3D_M_xQuickInvNormVector(&vW);    /* retail does not round the normalized vW */
    xCos = (float)(MTH_M_xMulAddMulAddMul(vW.xX * xInvNorm, vU.xX, vW.xY * xInvNorm, vU.xY, vW.xZ * xInvNorm, vU.xZ));
    if (xCos > 1.0f)
        xCos = 1.0f;
    else if (xCos < -1.0f)
        xCos = -1.0f;
    xAngle = MTH_M_xACos(xCos);
    if (stVectorU->xZ < stVectorV->xZ)
        xAngle = MTH_M_xNeg(xAngle);
    return xAngle;
}

/* 0x00506AC0 */
void fn_RotateVectorByAngle(MTH3D_tdstVector* vector1, float xAngle, MTH3D_tdstVector* vector2)
{
    MTH3D_tdstVector vTemp;
    MTH4D_tdstMatrix stMatrix;

    MTH3D_M_vCopyVector(&vTemp, vector2);
    if (!MTH_M_bEqualZero(xAngle))
    {
        xAngle = MTH_M_xMul(xAngle, MTH_M_xNeg(0.5f));
        MTH3D_M_vMulScalarVector(&vTemp, MTH_M_xSin(xAngle), &vTemp);
        MAT_fn_vQuatToMatrix(&stMatrix, vTemp.xX, vTemp.xY, vTemp.xZ, MTH_M_xCos(xAngle));
        MTH4D_fn_vMulMatrixVector(&vTemp, &stMatrix, vector1);
        MTH3D_M_vCopyVector(vector1, &vTemp);
    }
}

/* 0x00506C50 */
void fn_CollisionRayCast(HIE_tdstSuperObject* hSender, MTH3D_tdstVector* p_vPoint, MTH3D_tdstVector* p_vDirection, unsigned long ulMode)
{
    MTH3D_M_vCopyVector(&g_stCollideParameterPoint, p_vPoint);
    MTH3D_M_vCopyVector(&g_stCollideParameterVector, p_vDirection);
    g_ulMode = ulMode;
    g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    g_hSuperObjectHit = 0;
    g_hColMatHit = 0;
    fn_vComputeCollideResult(hSender);
}

int fn_bIsValidObject(HIE_tdstSuperObject *pPerso)
{
    return pPerso != 0;
}
