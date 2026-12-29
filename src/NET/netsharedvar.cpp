#include "NET/netshared.hpp"

extern "C"
{
#include "SPO/HieExt.h"
#include "MEC/MecBase.h"
}

/* 0x004A2060 */
CUnknown004A2060::CUnknown004A2060(unsigned long ulVarId, CUnknown005480F0 oFlag, unsigned char ucNumber, int iUnknown14, int iTimeOut)
    : m_ulVarId(ulVarId), m_oFlag(oFlag), m_iNumber(ucNumber), m_iUnknown14(iUnknown14), m_iTimeOut(iTimeOut), m_iUnknown1C(0), m_bUnknown20(false), m_bUnknown21(true)
{
}

/* 0x004A20D0 */
CUnknown004A2060::~CUnknown004A2060()
{
}

void CUnknown004A2060::fv_vUnknown14(void)
{
}

/* 0x004A20E0 */
CUnknown004A20E0::CUnknown004A20E0(unsigned long ulVarId, CUnknown005480F0 oFlag, HIE_tdxHandleToSuperObject *p_hValue)
    : CUnknown004A2060(ulVarId, oFlag, 0, 0, 0), m_p_hValue(p_hValue), m_hOld(*p_hValue)
{
}

/* 0x004A2150 */
int CUnknown004A20E0::fv_iUnknown10(void)
{
    return 17;
}

/* 0x004A2160 */
bool CUnknown004A20E0::fv_bHasChanged(void)
{
    if (m_bUnknown21)
        return *m_p_hValue != m_hOld;
    return false;
}

/* 0x004A2180 */
void CUnknown004A20E0::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    m_hOld = *m_p_hValue;
    FUN_004A2A70(po_Bits, m_hOld);
}

/* 0x004A21A0 */
void CUnknown004A20E0::fv_vUnknown8(CUnknown00544800 *po_Bits)
{
    FUN_004A2BB0(po_Bits, m_p_hValue);
}

/* 0x004A21C0 */
CUnknown004A21C0::CUnknown004A21C0(unsigned long ulVarId, CUnknown005480F0 oFlag, char *p_cValue)
    : CUnknown004A2060(ulVarId, oFlag, 0, 0, 0), m_p_cValue(p_cValue), m_cOld(*p_cValue)
{
}

/* 0x004A2210 */
bool CUnknown004A21C0::fv_bHasChanged(void)
{
    if (m_bUnknown21)
        return *m_p_cValue != m_cOld;
    return false;
}

/* 0x004A2230 */
void CUnknown004A21C0::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    m_cOld = *m_p_cValue;
    fn_vUnknownInlinedBit(po_Bits, m_cOld != 0);
}

/* 0x004A2260 */
void CUnknown004A21C0::fv_vUnknown8(CUnknown00544800 *po_Bits)
{
    *m_p_cValue = FUN_005448A0(po_Bits, 1) != 0;
}

/* folded at 0x0040E530 */
int CUnknown004A21C0::fv_iUnknown10(void)
{
    return 1;
}

/* 0x004A2280 */
CUnknown004A2280::CUnknown004A2280(unsigned long ulVarId, HIE_tdxHandleToSuperObject hSuperObject, int iType)
    : CUnknown004A2060(ulVarId, 0, 0, 0, 0), m_hSuperObject(hSuperObject), m_iType(iType)
{
    m_stOld = *m_hSuperObject->hGlobalMatrix;
}

static const int gs_a_iUnknown005B50DC[3] = { 48, 56, 104 };

/* 0x004A22D0 */
int CUnknown004A2280::fv_iUnknown10(void)
{
    return gs_a_iUnknown005B50DC[m_iType];
}

/* 0x004A22E0 */
bool CUnknown004A2280::fv_bHasChanged(void)
{
    if (m_bUnknown21)
        return memcmp(m_hSuperObject->hGlobalMatrix, &m_stOld, sizeof(MAT_tdstTransformation)) != 0;
    return false;
}

/* 0x004A2310 */
void CUnknown004A2280::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    MTH4D_tdstMatrix *p_stMatrix = &m_hSuperObject->hGlobalMatrix->stTransformMatrix;

    if (m_iType & 1)
    {
        fn_vUnknownInlined(po_Bits, p_stMatrix->stCol_3.xX, 12, 4);
        fn_vUnknownInlined(po_Bits, p_stMatrix->stCol_3.xY, 12, 4);
        fn_vUnknownInlined(po_Bits, p_stMatrix->stCol_3.xZ, 12, 4);
    }
    if (m_iType & 2)
    {
        fn_vUnknownInlined(po_Bits, p_stMatrix->stCol_0.xX, 4, 10);
        fn_vUnknownInlined(po_Bits, p_stMatrix->stCol_0.xY, 4, 10);
        fn_vUnknownInlined(po_Bits, p_stMatrix->stCol_1.xX, 4, 10);
        fn_vUnknownInlined(po_Bits, p_stMatrix->stCol_1.xY, 4, 10);
    }
}

/* 0x004A23C0 */
void CUnknown004A2280::fv_vUnknown8(CUnknown00544800 *po_Bits)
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
        p_stMatrix->stCol_3.xX = FUN_00544EC0(po_Bits, 12, 4);
        p_stMatrix->stCol_3.xY = FUN_00544EC0(po_Bits, 12, 4);
        p_stMatrix->stCol_3.xZ = FUN_00544EC0(po_Bits, 12, 4);
    }
    if (m_iType & 2)
    {
        p_stMatrix->stCol_0.xX = FUN_00544EC0(po_Bits, 4, 10);
        p_stMatrix->stCol_0.xY = FUN_00544EC0(po_Bits, 4, 10);
        p_stMatrix->stCol_1.xX = FUN_00544EC0(po_Bits, 4, 10);
        p_stMatrix->stCol_1.xY = FUN_00544EC0(po_Bits, 4, 10);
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
CUnknown004A24D0::CUnknown004A24D0(unsigned char ucVarId, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stSpeed, MTH3D_tdstVector *p_stUnknown)
    : CUnknown004A2060(ucVarId, 0, 0, 0, 0), m_oPosition(p_stPosition), m_oSpeed(p_stSpeed), m_oUnknown(p_stUnknown)
{
}

/* 0x004A2570 */
bool CUnknown004A24D0::fv_bHasChanged(void)
{
    return true;
}

/* 0x004A2580 */
void CUnknown004A24D0::FUN_004A2580(unsigned char ucMode)
{
    m_oUnknown24.FUN_004A3740(ucMode);
}

/* 0x004A2590 */
int CUnknown004A24D0::fv_iUnknown10(void)
{
    return 200;
}

/* 0x004A25A0 */
void CUnknown004A24D0::fv_vUnknown4(CUnknown00544A40 *po_Bits)
{
    unsigned long     ulTime = DAT_007661E4->fv_lUnknown38();
    MTH3D_tdstVector *p_stVector = m_oPosition.m_p_stVector;

    FUN_00544F10(po_Bits, p_stVector->xX, 14, 6);
    FUN_00544F10(po_Bits, p_stVector->xY, 14, 6);
    FUN_00544F10(po_Bits, p_stVector->xZ, 14, 6);
    p_stVector = m_oSpeed.m_p_stVector;
    FUN_00544F10(po_Bits, p_stVector->xX, 8, 10);
    FUN_00544F10(po_Bits, p_stVector->xY, 8, 10);
    FUN_00544F10(po_Bits, p_stVector->xZ, 8, 10);
    p_stVector = m_oUnknown.m_p_stVector;
    FUN_00544F10(po_Bits, p_stVector->xX, 8, 10);
    FUN_00544F10(po_Bits, p_stVector->xY, 8, 10);
    FUN_00544F10(po_Bits, p_stVector->xZ, 8, 10);
    FUN_00544B00(po_Bits, ulTime);
}

/* 0x004A2660 */
void CUnknown004A24D0::fv_vUnknown14(void)
{
    m_oUnknown24.FUN_004A3770(DAT_007661E4->fv_lUnknown38());
    m_oUnknown24.FUN_004A3660(m_oPosition, m_oUnknown);
}

/* 0x004A2690 */
void CUnknown004A24D0::fv_vUnknown8(CUnknown00544800 *po_Bits)
{
    MTH3D_tdstVector *p_stVector = m_oPosition.m_p_stVector;

    p_stVector->xX = FUN_00544EC0(po_Bits, 14, 6);
    p_stVector->xY = FUN_00544EC0(po_Bits, 14, 6);
    p_stVector->xZ = FUN_00544EC0(po_Bits, 14, 6);
    p_stVector = m_oSpeed.m_p_stVector;
    p_stVector->xX = FUN_00544EC0(po_Bits, 8, 10);
    p_stVector->xY = FUN_00544EC0(po_Bits, 8, 10);
    p_stVector->xZ = FUN_00544EC0(po_Bits, 8, 10);
    p_stVector = m_oUnknown.m_p_stVector;
    p_stVector->xX = FUN_00544EC0(po_Bits, 8, 10);
    p_stVector->xY = FUN_00544EC0(po_Bits, 8, 10);
    p_stVector->xZ = FUN_00544EC0(po_Bits, 8, 10);

    unsigned long ulTime = FUN_00544830(po_Bits);

    m_oUnknown24.FUN_004A36E0(m_oPosition, m_oSpeed, m_oUnknown, ulTime, DAT_007661E4->fv_lUnknown38());
    m_oUnknown24.FUN_004A3660(m_oPosition, m_oUnknown);
}

unsigned long CUnknown004A2060::FUN_004A2030(void)
{
    return m_iUnknown4;
}
