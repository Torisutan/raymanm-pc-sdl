#include "NET/netshared.hpp"
#include "NET/netvars.h"

inline void fn_vWriteVector(CBitWriter *po_Bits, const MTH3D_tdstVector &r_stVector, int iBitsX, int iDecimalsX, int iBitsY, int iDecimalsY, int iBitsZ, int iDecimalsZ)
{
    NET_fn_vWriteReal(po_Bits, r_stVector.xX, iBitsX, iDecimalsX);
    NET_fn_vWriteReal(po_Bits, r_stVector.xY, iBitsY, iDecimalsY);
    NET_fn_vWriteReal(po_Bits, r_stVector.xZ, iBitsZ, iDecimalsZ);
}

inline void fn_vReadVector(CBitReader *po_Bits, MTH3D_tdstVector &r_stVector, int iBitsX, int iDecimalsX, int iBitsY, int iDecimalsY, int iBitsZ, int iDecimalsZ)
{
    r_stVector.xX = NET_fn_dReadReal(po_Bits, iBitsX, iDecimalsX);
    r_stVector.xY = NET_fn_dReadReal(po_Bits, iBitsY, iDecimalsY);
    r_stVector.xZ = NET_fn_dReadReal(po_Bits, iBitsZ, iDecimalsZ);
}

inline float fn_fReadReal(CBitReader *po_Bits, int iBits, int iDecimals)
{
    return NET_fn_dReadReal(po_Bits, iBits, iDecimals);
}

inline void fn_vWriteInteger(CBitWriter *po_Bits, unsigned long ulValue, unsigned int uiBits)
{
    if (uiBits > 24)
        NET_fn_vWriteLong(po_Bits, ulValue);
    else
        NET_fn_vWriteSigned(po_Bits, ulValue, uiBits);
}

/* 0x0049B880 */
extern "C" void *NET_fn_p_vNewVectorVar(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulNumber, unsigned long ulMode, long l1, long lTimeOut, MTH3D_tdstVector *p_stVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
    {
        switch (ulNumber)
        {
        case 1:
            return new CChangedVar(new CVectorValue(14, 6, 14, 6, 14, 6, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        case 2:
            return new CChangedVar(new CVectorValue(4, 10, 4, 10, 4, 10, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        default:
            return new CChangedVar(new CVectorValue(8, 8, 8, 8, 8, 8, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        }
    }
    switch (ulNumber)
    {
    case 1:
        return new CPermanentVar(new CVectorValue(14, 6, 14, 6, 14, 6, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    case 2:
        return new CPermanentVar(new CVectorValue(4, 10, 4, 10, 4, 10, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    default:
        return new CPermanentVar(new CVectorValue(8, 8, 8, 8, 8, 8, p_stVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    }
}

/* 0x0049BB10 */
int CVarValue::fv_iGetNbBits(void)
{
    return 0;
}

/* 0x0049BB20 */
bool CVarValue::fv_bHasChanged(void)
{
    return false;
}

void CVarValue::fv_vWrite(CBitWriter *po_Bits)
{
}

void CVarValue::fv_vRead(CBitReader *po_Bits)
{
}

/* 0x0049BB30 */
CPermanentVar::CPermanentVar(CVarValue *po_Value, unsigned long ulVarId, CNetNumber oFlag, unsigned char ucPriority, int iUnused, int iTimeOut)
    : CSharedVar(ulVarId, oFlag, ucPriority, iUnused, iTimeOut), m_poValue(po_Value)
{
}

/* 0x0049BB70 */
int CPermanentVar::fv_iGetNbBits(void)
{
    return m_poValue->fv_iGetNbBits();
}

/* 0x0049BB80 */
bool CPermanentVar::fv_bHasChanged(void)
{
    return m_bActive;
}

/* 0x0049BB90 */
void CPermanentVar::fv_vWrite(CBitWriter *po_Bits)
{
    m_poValue->fv_vWrite(po_Bits);
}

void CPermanentVar::fv_vRead(CBitReader *po_Bits)
{
    m_poValue->fv_vRead(po_Bits);
}

/* 0x0049BBD0 */
CPermanentVar::~CPermanentVar()
{
    if (m_poValue)
        delete m_poValue;
}

/* 0x0049BC00 */
CChangedVar::CChangedVar(CVarValue *po_Value, unsigned long ulVarId, CNetNumber oFlag, unsigned char ucPriority, int iUnused, int iTimeOut)
    : CSharedVar(ulVarId, oFlag, ucPriority, iUnused, iTimeOut), m_poValue(po_Value)
{
}

int CChangedVar::fv_iGetNbBits(void)
{
    return m_poValue->fv_iGetNbBits();
}

/* 0x0049BC40 */
bool CChangedVar::fv_bHasChanged(void)
{
    if (m_bActive)
        return m_poValue->fv_bHasChanged();
    return false;
}

void CChangedVar::fv_vWrite(CBitWriter *po_Bits)
{
    m_poValue->fv_vWrite(po_Bits);
}

/* 0x0049BC60 */
void CChangedVar::fv_vRead(CBitReader *po_Bits)
{
    m_poValue->fv_vRead(po_Bits);
}

/* 0x0049BCA0 */
CChangedVar::~CChangedVar()
{
    if (m_poValue)
        delete m_poValue;
}

/* 0x0049BCD0 */
int CVectorValue::fv_iGetNbBits(void)
{
    return m_iBitsX + m_iDecimalsX + m_iBitsY + m_iDecimalsY + m_iBitsZ + m_iDecimalsZ;
}

/* 0x0049BCF0 */
bool CVectorValue::fv_bHasChanged(void)
{
    return !(m_p_stVector->xX == m_stOld.xX && m_p_stVector->xY == m_stOld.xY && m_p_stVector->xZ == m_stOld.xZ);
}

/* 0x0049BD30 */
void CVectorValue::fv_vWrite(CBitWriter *po_Bits)
{
    m_stOld = *m_p_stVector;
    fn_vWriteVector(po_Bits, *m_p_stVector, m_iBitsX, m_iDecimalsX, m_iBitsY, m_iDecimalsY, m_iBitsZ, m_iDecimalsZ);
}

/* 0x0049BDB0 */
void CVectorValue::fv_vRead(CBitReader *po_Bits)
{
    fn_vReadVector(po_Bits, *m_p_stVector, m_iBitsX, m_iDecimalsX, m_iBitsY, m_iDecimalsY, m_iBitsZ, m_iDecimalsZ);
}

/* 0x0049BE10 */
extern "C" void *NET_fn_p_vNewVectorVarWithSize(unsigned long ulVarId, unsigned long ulFlag, long l1a, long l1b, long l2a, long l2b, long l3a, long l3b, unsigned long ulMode, long l4, long lTimeOut, MTH3D_tdstVector *p_stVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
        return new CChangedVar(new CVectorValue(l1a, l1b, l2a, l2b, l3a, l3b, p_stVariable), ulVarId, ulFlag, 0, l4, lTimeOut);
    return new CPermanentVar(new CVectorValue(l1a, l1b, l2a, l2b, l3a, l3b, p_stVariable), ulVarId, ulFlag, ulMode, l4, lTimeOut);
}

/* 0x0049BF80 */
extern "C" void *NET_fn_p_vNewRealVar(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulNumber, unsigned long ulMode, long l1, long lTimeOut, float *p_fVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
    {
        switch (ulNumber)
        {
        case 1:
            return new CChangedVar(new CRealValue(14, 6, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        case 2:
            return new CChangedVar(new CRealValue(4, 10, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        default:
            return new CChangedVar(new CRealValue(8, 8, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        }
    }
    switch (ulNumber)
    {
    case 1:
        return new CPermanentVar(new CRealValue(14, 6, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    case 2:
        return new CPermanentVar(new CRealValue(4, 10, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    default:
        return new CPermanentVar(new CRealValue(8, 8, p_fVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    }
}

/* 0x0049C1E0 */
int CRealValue::fv_iGetNbBits(void)
{
    return m_iBits + m_iDecimals;
}

/* 0x0049C1F0 */
bool CRealValue::fv_bHasChanged(void)
{
    return *m_p_fValue != m_fOld;
}

/* 0x0049C210 */
void CRealValue::fv_vWrite(CBitWriter *po_Bits)
{
    m_fOld = *m_p_fValue;
    NET_fn_vWriteReal(po_Bits, *m_p_fValue, m_iBits, m_iDecimals);
}

/* 0x0049C240 */
void CRealValue::fv_vRead(CBitReader *po_Bits)
{
    *m_p_fValue = fn_fReadReal(po_Bits, m_iBits, m_iDecimals);
}

/* 0x0049C270 */
extern "C" void *NET_fn_p_vNewRealVarWithSize(unsigned long ulVarId, unsigned long ulFlag, long l1, long l2, unsigned long ulMode, long l3, long lTimeOut, float *p_fVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
        return new CChangedVar(new CRealValue(l1, l2, p_fVariable), ulVarId, ulFlag, 0, l3, lTimeOut);
    return new CPermanentVar(new CRealValue(l1, l2, p_fVariable), ulVarId, ulFlag, 0, l3, lTimeOut);
}

/* 0x0049C380 */
extern "C" void *NET_fn_p_vNewIntegerVar(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulMode, long l1, long lTimeOut, long lNbBits, long *p_lVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
    {
        switch (lNbBits)
        {
        case 8:
            return new CChangedVar(new CIntegerValue(8, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        case 16:
            return new CChangedVar(new CIntegerValue(16, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        default:
            return new CChangedVar(new CIntegerValue(32, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
        }
    }
    switch (lNbBits)
    {
    case 8:
        return new CPermanentVar(new CIntegerValue(8, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    case 16:
        return new CPermanentVar(new CIntegerValue(16, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    default:
        return new CPermanentVar(new CIntegerValue(32, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    }
}

/* 0x004A2030 */
int CIntegerValue::fv_iGetNbBits(void)
{
    return m_uiBits;
}

/* 0x0049C5D0 */
bool CIntegerValue::fv_bHasChanged(void)
{
    return *m_p_lValue != m_lOld;
}

/* 0x0049C5F0 */
void CIntegerValue::fv_vWrite(CBitWriter *po_Bits)
{
    m_lOld = *m_p_lValue;
    fn_vWriteInteger(po_Bits, *m_p_lValue, m_uiBits);
}

/* 0x0049C630 */
void CIntegerValue::fv_vRead(CBitReader *po_Bits)
{
    if (m_uiBits > 24)
        *m_p_lValue = NET_fn_lReadLong(po_Bits);
    else
        *m_p_lValue = NET_fn_lReadSigned(po_Bits, m_uiBits);
}

/* 0x0049C670 */
extern "C" void *NET_fn_p_vNewIntegerVarWithSize(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulMode, long l1, long lTimeOut, long lNbBits, long *p_lVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
        return new CChangedVar(new CIntegerValue(lNbBits, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    return new CPermanentVar(new CIntegerValue(lNbBits, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
}

/* Rayman Arena, 0x004B3BF0 */
void CUnsignedValue::fv_vWrite(CBitWriter *po_Bits)
{
    m_lOld = *m_p_lValue;
    if (m_uiBits > 24)
        NET_fn_vWriteLong(po_Bits, *m_p_lValue);
    else
        NET_fn_vWriteBits(po_Bits, *m_p_lValue, m_uiBits);
}

/* Rayman Arena, 0x004B3C50 */
void CUnsignedValue::fv_vRead(CBitReader *po_Bits)
{
    if (m_uiBits > 24)
        *m_p_lValue = NET_fn_lReadLong(po_Bits);
    else
        *m_p_lValue = NET_fn_ulReadBits(po_Bits, m_uiBits);
}

/* Rayman Arena, 0x004B3A20 */
extern "C" void *NET_fn_p_vNewUnsignedVar(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulMode, long l1, long lTimeOut, long lNbBits, long *p_lVariable)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
        return new CChangedVar(new CUnsignedValue(lNbBits, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
    return new CPermanentVar(new CUnsignedValue(lNbBits, p_lVariable), ulVarId, ulFlag, 0, l1, lTimeOut);
}

/* 0x0049C770 */
extern "C" void *NET_fn_p_vNewPersoVar(unsigned long ulVarId, unsigned long ulFlag, long *p_lVariable)
{
    return new CPersoVar(ulVarId, ulFlag, (HIE_tdxHandleToSuperObject *)p_lVariable);
}

/* 0x0049C7B0 */
extern "C" void *NET_fn_p_vNewBooleanVar(unsigned long ulVarId, unsigned long ulFlag, char *p_cVariable)
{
    return new CBooleanVar(ulVarId, ulFlag, p_cVariable);
}
