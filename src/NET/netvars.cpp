#include "NET/netshared.hpp"
#include "NET/netvars.h"

/* a variable that is sent when it changes (flag 1), or else each time its period is over */
static void *fn_p_vNewVar(CVarValue *po_Value, unsigned long ulVarId, unsigned long ulFlag, unsigned long ulPriority, long lTimeOut)
{
    if (lTimeOut == 0)
        lTimeOut = 50;
    if (ulFlag & 1)
        return new CChangedVar(po_Value, ulVarId, ulFlag, 0, lTimeOut);
    return new CPermanentVar(po_Value, ulVarId, ulFlag, (unsigned char)ulPriority, lTimeOut);
}

/* 0x0049B880 */
extern "C" void *NET_fn_p_vNewVectorVar(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulNumber, unsigned long ulMode, long l1, long lTimeOut, MTH3D_tdstVector *p_stVariable)
{
    switch (ulNumber)
    {
    case 1:
        return fn_p_vNewVar(new CVectorValue(14, 6, 14, 6, 14, 6, p_stVariable), ulVarId, ulFlag, 0, lTimeOut);
    case 2:
        return fn_p_vNewVar(new CVectorValue(4, 10, 4, 10, 4, 10, p_stVariable), ulVarId, ulFlag, 0, lTimeOut);
    default:
        return fn_p_vNewVar(new CVectorValue(8, 8, 8, 8, 8, 8, p_stVariable), ulVarId, ulFlag, 0, lTimeOut);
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
CPermanentVar::CPermanentVar(CVarValue *po_Value, unsigned long ulVarId, CNetNumber oFlag, unsigned char ucPriority, int iTimeOut)
    : CSharedVar(ulVarId, oFlag, ucPriority, iTimeOut), m_poValue(po_Value)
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
    delete m_poValue;
}

/* 0x0049BC00 */
CChangedVar::CChangedVar(CVarValue *po_Value, unsigned long ulVarId, CNetNumber oFlag, unsigned char ucPriority, int iTimeOut)
    : CSharedVar(ulVarId, oFlag, ucPriority, iTimeOut), m_poValue(po_Value)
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
    NET_fn_vWriteReal(po_Bits, m_p_stVector->xX, m_iBitsX, m_iDecimalsX);
    NET_fn_vWriteReal(po_Bits, m_p_stVector->xY, m_iBitsY, m_iDecimalsY);
    NET_fn_vWriteReal(po_Bits, m_p_stVector->xZ, m_iBitsZ, m_iDecimalsZ);
}

/* 0x0049BDB0 */
void CVectorValue::fv_vRead(CBitReader *po_Bits)
{
    m_p_stVector->xX = NET_fn_dReadReal(po_Bits, m_iBitsX, m_iDecimalsX);
    m_p_stVector->xY = NET_fn_dReadReal(po_Bits, m_iBitsY, m_iDecimalsY);
    m_p_stVector->xZ = NET_fn_dReadReal(po_Bits, m_iBitsZ, m_iDecimalsZ);
}

/* 0x0049BE10 */
extern "C" void *NET_fn_p_vNewVectorVarWithSize(unsigned long ulVarId, unsigned long ulFlag, long l1a, long l1b, long l2a, long l2b, long l3a, long l3b, unsigned long ulMode, long l4, long lTimeOut, MTH3D_tdstVector *p_stVariable)
{
    return fn_p_vNewVar(new CVectorValue(l1a, l1b, l2a, l2b, l3a, l3b, p_stVariable), ulVarId, ulFlag, ulMode, lTimeOut);
}

/* 0x0049BF80 */
extern "C" void *NET_fn_p_vNewRealVar(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulNumber, unsigned long ulMode, long l1, long lTimeOut, float *p_fVariable)
{
    switch (ulNumber)
    {
    case 1:
        return fn_p_vNewVar(new CRealValue(14, 6, p_fVariable), ulVarId, ulFlag, 0, lTimeOut);
    case 2:
        return fn_p_vNewVar(new CRealValue(4, 10, p_fVariable), ulVarId, ulFlag, 0, lTimeOut);
    default:
        return fn_p_vNewVar(new CRealValue(8, 8, p_fVariable), ulVarId, ulFlag, 0, lTimeOut);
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
    *m_p_fValue = NET_fn_dReadReal(po_Bits, m_iBits, m_iDecimals);
}

/* 0x0049C270 */
extern "C" void *NET_fn_p_vNewRealVarWithSize(unsigned long ulVarId, unsigned long ulFlag, long l1, long l2, unsigned long ulMode, long l3, long lTimeOut, float *p_fVariable)
{
    return fn_p_vNewVar(new CRealValue(l1, l2, p_fVariable), ulVarId, ulFlag, 0, lTimeOut);
}

/* 0x0049C380 */
extern "C" void *NET_fn_p_vNewIntegerVar(unsigned long ulVarId, unsigned long ulFlag, unsigned long ulMode, long l1, long lTimeOut, long lNbBits, long *p_lVariable)
{
    switch (lNbBits)
    {
    case 8:
        return fn_p_vNewVar(new CIntegerValue(8, p_lVariable), ulVarId, ulFlag, 0, lTimeOut);
    case 16:
        return fn_p_vNewVar(new CIntegerValue(16, p_lVariable), ulVarId, ulFlag, 0, lTimeOut);
    default:
        return fn_p_vNewVar(new CIntegerValue(32, p_lVariable), ulVarId, ulFlag, 0, lTimeOut);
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
    if (m_uiBits > 24)
        NET_fn_vWriteLong(po_Bits, *m_p_lValue);
    else
        NET_fn_vWriteSigned(po_Bits, *m_p_lValue, m_uiBits);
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
    return fn_p_vNewVar(new CIntegerValue(lNbBits, p_lVariable), ulVarId, ulFlag, 0, lTimeOut);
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
    return fn_p_vNewVar(new CUnsignedValue(lNbBits, p_lVariable), ulVarId, ulFlag, 0, lTimeOut);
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
