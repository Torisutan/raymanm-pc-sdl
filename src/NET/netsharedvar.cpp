#include "NET/netshared.hpp"

extern "C"
{
#include "SPO/HieExt.h"
#include "MEC/MecBase.h"
}

/* 0x004A2060 */
CSharedVar::CSharedVar(unsigned long ulVarId, CNetNumber oFlag, unsigned char ucPriority, int iUnused, int iTimeOut)
    : m_ulVarId(ulVarId), m_oFlag(oFlag), m_iPriority(ucPriority), m_iUnused(iUnused), m_iTimeOut(iTimeOut), m_iLastTime(0), m_bUpdated(false), m_bActive(true)
{
}

/* 0x004A20D0 */
CSharedVar::~CSharedVar()
{
}

void CSharedVar::fv_vUpdate(void)
{
}

/* 0x004A20E0 */
CPersoVar::CPersoVar(unsigned long ulVarId, CNetNumber oFlag, HIE_tdxHandleToSuperObject *p_hValue)
    : CSharedVar(ulVarId, oFlag, 0, 0, 0), m_p_hValue(p_hValue), m_hOld(*p_hValue)
{
}

/* 0x004A2150 */
int CPersoVar::fv_iGetNbBits(void)
{
    return 17;
}

/* 0x004A2160 */
bool CPersoVar::fv_bHasChanged(void)
{
    if (m_bActive)
        return *m_p_hValue != m_hOld;
    return false;
}

/* 0x004A2180 */
void CPersoVar::fv_vWrite(CBitWriter *po_Bits)
{
    m_hOld = *m_p_hValue;
    NET_fn_poWritePerso(po_Bits, m_hOld);
}

/* 0x004A21A0 */
void CPersoVar::fv_vRead(CBitReader *po_Bits)
{
    NET_fn_poReadPerso(po_Bits, m_p_hValue);
}

/* 0x004A21C0 */
CBooleanVar::CBooleanVar(unsigned long ulVarId, CNetNumber oFlag, char *p_cValue)
    : CSharedVar(ulVarId, oFlag, 0, 0, 0), m_p_cValue(p_cValue), m_cOld(*p_cValue)
{
}

/* 0x004A2210 */
bool CBooleanVar::fv_bHasChanged(void)
{
    if (m_bActive)
        return *m_p_cValue != m_cOld;
    return false;
}

/* 0x004A2230 */
void CBooleanVar::fv_vWrite(CBitWriter *po_Bits)
{
    m_cOld = *m_p_cValue;
    NET_fn_vWriteBit(po_Bits, m_cOld != 0);
}

/* 0x004A2260 */
void CBooleanVar::fv_vRead(CBitReader *po_Bits)
{
    *m_p_cValue = NET_fn_ulReadBits(po_Bits, 1) != 0;
}

/* folded at 0x0040E530 */
int CBooleanVar::fv_iGetNbBits(void)
{
    return 1;
}

/* 0x004A2280 */
CMatrixVar::CMatrixVar(unsigned long ulVarId, HIE_tdxHandleToSuperObject hSuperObject, int iType)
    : CSharedVar(ulVarId, 0, 0, 0, 0), m_hSuperObject(hSuperObject), m_iType(iType)
{
    m_stOld = *m_hSuperObject->hGlobalMatrix;
}

static const int gs_a3_iNbBitsOfMatrix[3] = { 48, 56, 104 };

/* 0x004A22D0 */
int CMatrixVar::fv_iGetNbBits(void)
{
    return gs_a3_iNbBitsOfMatrix[m_iType];
}

/* 0x004A22E0 */
bool CMatrixVar::fv_bHasChanged(void)
{
    if (m_bActive)
        return memcmp(m_hSuperObject->hGlobalMatrix, &m_stOld, sizeof(MAT_tdstTransformation)) != 0;
    return false;
}

/* 0x004A2310 */
void CMatrixVar::fv_vWrite(CBitWriter *po_Bits)
{
    MTH4D_tdstMatrix *p_stMatrix = &m_hSuperObject->hGlobalMatrix->stTransformMatrix;

    if (m_iType & 1)
    {
        NET_fn_vWriteReal(po_Bits, p_stMatrix->stCol_3.xX, 12, 4);
        NET_fn_vWriteReal(po_Bits, p_stMatrix->stCol_3.xY, 12, 4);
        NET_fn_vWriteReal(po_Bits, p_stMatrix->stCol_3.xZ, 12, 4);
    }
    if (m_iType & 2)
    {
        NET_fn_vWriteReal(po_Bits, p_stMatrix->stCol_0.xX, 4, 10);
        NET_fn_vWriteReal(po_Bits, p_stMatrix->stCol_0.xY, 4, 10);
        NET_fn_vWriteReal(po_Bits, p_stMatrix->stCol_1.xX, 4, 10);
        NET_fn_vWriteReal(po_Bits, p_stMatrix->stCol_1.xY, 4, 10);
    }
}

/* 0x004A23C0 */
void CMatrixVar::fv_vRead(CBitReader *po_Bits)
{
    switch (m_hSuperObject->hGlobalMatrix->eType)
    {
    case MAT_eTransform_Translation:
        m_hSuperObject->hGlobalMatrix->eType = MAT_eTransform_Rotation;
        break;
    }

    MTH4D_tdstMatrix *p_stMatrix = &m_hSuperObject->hGlobalMatrix->stTransformMatrix;

    if (m_iType & 1)
    {
        p_stMatrix->stCol_3.xX = NET_fn_dReadReal(po_Bits, 12, 4);
        p_stMatrix->stCol_3.xY = NET_fn_dReadReal(po_Bits, 12, 4);
        p_stMatrix->stCol_3.xZ = NET_fn_dReadReal(po_Bits, 12, 4);
    }
    if (m_iType & 2)
    {
        p_stMatrix->stCol_0.xX = NET_fn_dReadReal(po_Bits, 4, 10);
        p_stMatrix->stCol_0.xY = NET_fn_dReadReal(po_Bits, 4, 10);
        p_stMatrix->stCol_1.xX = NET_fn_dReadReal(po_Bits, 4, 10);
        p_stMatrix->stCol_1.xY = NET_fn_dReadReal(po_Bits, 4, 10);
    }

    HIE_tdxHandleToSuperObject hFather = LST2_M_DynamicGetFather(m_hSuperObject);

    if (hFather)
    {
        HIE_fn_vUpdateGlobalMatrix(hFather);
        HIE_fn_vComputeNewRelativeMatrix(hFather);
    }

    HIE_tdxHandleToSuperObject hChild = LST2_M_DynamicGetFirstElement(m_hSuperObject);

    while (hChild)
    {
        HIE_fn_vInvalidateHierarchy(hChild);
        hChild = LST2_M_DynamicGetNextElement(hChild);
    }
    HIE_fn_vRefreshHierarchy(m_hSuperObject);

    MS_tdxHandleToDynam h_Dynam = m_hSuperObject->hLinkedObject.p_stCharacter->h_Dynam;

    if (h_Dynam)
        MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(h_Dynam), m_hSuperObject->hGlobalMatrix);
    m_stOld = *m_hSuperObject->hGlobalMatrix;
}

/* 0x004A24D0 */
CDeadReckoningVar::CDeadReckoningVar(unsigned char ucVarId, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stSpeed, MTH3D_tdstVector *p_stDirection)
    : CSharedVar(ucVarId, 0, 0, 0, 0), m_oPosition(p_stPosition), m_oSpeed(p_stSpeed), m_oDirection(p_stDirection)
{
}

/* 0x004A2570 */
bool CDeadReckoningVar::fv_bHasChanged(void)
{
    return true;
}

/* 0x004A2580 */
void CDeadReckoningVar::fn_vSetType(unsigned char ucMode)
{
    m_oReckoning.fn_vSetType(ucMode);
}

/* 0x004A2590 */
int CDeadReckoningVar::fv_iGetNbBits(void)
{
    return 200;
}

/* 0x004A25A0 */
void CDeadReckoningVar::fv_vWrite(CBitWriter *po_Bits)
{
    unsigned long     ulTime = NET_g_poClientSession->fv_lGetTime();
    MTH3D_tdstVector *p_stVector = m_oPosition.m_p_stVector;

    NET_fn_vWriteReal(po_Bits, p_stVector->xX, 14, 6);
    NET_fn_vWriteReal(po_Bits, p_stVector->xY, 14, 6);
    NET_fn_vWriteReal(po_Bits, p_stVector->xZ, 14, 6);
    p_stVector = m_oSpeed.m_p_stVector;
    NET_fn_vWriteReal(po_Bits, p_stVector->xX, 8, 10);
    NET_fn_vWriteReal(po_Bits, p_stVector->xY, 8, 10);
    NET_fn_vWriteReal(po_Bits, p_stVector->xZ, 8, 10);
    p_stVector = m_oDirection.m_p_stVector;
    NET_fn_vWriteReal(po_Bits, p_stVector->xX, 8, 10);
    NET_fn_vWriteReal(po_Bits, p_stVector->xY, 8, 10);
    NET_fn_vWriteReal(po_Bits, p_stVector->xZ, 8, 10);
    NET_fn_vWriteLong(po_Bits, ulTime);
}

/* 0x004A2660 */
void CDeadReckoningVar::fv_vUpdate(void)
{
    m_oReckoning.fn_vUpdate(NET_g_poClientSession->fv_lGetTime());
    m_oReckoning.fn_vGet(m_oPosition, m_oDirection);
}

/* 0x004A2690 */
void CDeadReckoningVar::fv_vRead(CBitReader *po_Bits)
{
    MTH3D_tdstVector *p_stVector = m_oPosition.m_p_stVector;

    p_stVector->xX = NET_fn_dReadReal(po_Bits, 14, 6);
    p_stVector->xY = NET_fn_dReadReal(po_Bits, 14, 6);
    p_stVector->xZ = NET_fn_dReadReal(po_Bits, 14, 6);
    p_stVector = m_oSpeed.m_p_stVector;
    p_stVector->xX = NET_fn_dReadReal(po_Bits, 8, 10);
    p_stVector->xY = NET_fn_dReadReal(po_Bits, 8, 10);
    p_stVector->xZ = NET_fn_dReadReal(po_Bits, 8, 10);
    p_stVector = m_oDirection.m_p_stVector;
    p_stVector->xX = NET_fn_dReadReal(po_Bits, 8, 10);
    p_stVector->xY = NET_fn_dReadReal(po_Bits, 8, 10);
    p_stVector->xZ = NET_fn_dReadReal(po_Bits, 8, 10);

    unsigned long ulTime = NET_fn_lReadLong(po_Bits);

    m_oReckoning.fn_vReceive(m_oPosition, m_oSpeed, m_oDirection, ulTime, NET_g_poClientSession->fv_lGetTime());
    m_oReckoning.fn_vGet(m_oPosition, m_oDirection);
}

/* 0x004A2030 */
unsigned long CSharedVar::fn_ulGetSection(void)
{
    return m_iSection;
}
