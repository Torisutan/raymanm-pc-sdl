#ifndef NET_NETSHARED_HPP
#define NET_NETSHARED_HPP

#include "NET/netsession.hpp"
#include "NET/netbits.hpp"

class CVarValue
{
public:
    NET_M_NewDelete
    virtual ~CVarValue() {}
    virtual int  fv_iGetNbBits(void);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
};

class CVectorValue : public CVarValue
{
public:
    CVectorValue(int iBitsX, int iDecimalsX, int iBitsY, int iDecimalsY, int iBitsZ, int iDecimalsZ, MTH3D_tdstVector *p_stVector)
        : m_iBitsX(iBitsX), m_iDecimalsX(iDecimalsX), m_iBitsY(iBitsY), m_iDecimalsY(iDecimalsY), m_iBitsZ(iBitsZ), m_iDecimalsZ(iDecimalsZ),
          m_p_stVector(p_stVector), m_stOld(*p_stVector)
    {
    }
    virtual int  fv_iGetNbBits(void);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
    int               m_iBitsX;
    int               m_iDecimalsX;
    int               m_iBitsY;
    int               m_iDecimalsY;
    int               m_iBitsZ;
    int               m_iDecimalsZ;
    MTH3D_tdstVector *m_p_stVector;
    MTH3D_tdstVector  m_stOld;
};

class CRealValue : public CVarValue
{
public:
    CRealValue(int iBits, int iDecimals, float *p_fValue) : m_iBits(iBits), m_iDecimals(iDecimals), m_p_fValue(p_fValue), m_fOld(*p_fValue) {}
    virtual int  fv_iGetNbBits(void);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
    int    m_iBits;
    int    m_iDecimals;
    float *m_p_fValue;
    float  m_fOld;
};

class CIntegerValue : public CVarValue
{
public:
    CIntegerValue(unsigned int uiBits, long *p_lValue) : m_uiBits(uiBits), m_p_lValue(p_lValue), m_lOld(*p_lValue) {}
    virtual int  fv_iGetNbBits(void);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
    unsigned int m_uiBits;
    long        *m_p_lValue;
    long         m_lOld;
};

/* Rayman Arena, 0x005C19E8: the same without sign */
class CUnsignedValue : public CIntegerValue
{
public:
    CUnsignedValue(unsigned int uiBits, long *p_lValue) : CIntegerValue(uiBits, p_lValue) {}
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
};

CBitReader *NET_fn_poReadGroups(CBitReader *po_Bits, CNetGroups &r_oFlags);
CBitWriter *NET_fn_poWriteGroups(CBitWriter *po_Bits, CNetGroups &r_oFlags);

class CSharedVar
{
public:
    NET_M_NewDelete
    CSharedVar(unsigned long ulVarId, CNetNumber oFlag, unsigned char ucPriority, int iUnused, int iTimeOut);
    virtual bool fv_bHasChanged(void) { return true; }
    virtual void fv_vWrite(CBitWriter *po_Bits) = 0;
    virtual void fv_vRead(CBitReader *po_Bits) = 0;
    virtual ~CSharedVar();
    virtual int  fv_iGetNbBits(void) = 0;
    virtual void fv_vUpdate(void);
    unsigned long fn_ulGetSection(void);
    bool          fn_bWasUpdated(void)
    {
        bool bWasUpdated = m_bUpdated;

        m_bUpdated = false;
        return bWasUpdated;
    }
    int              m_iSection;
    unsigned long    m_ulVarId;
    CNetNumber m_oFlag;
    int              m_iPriority;
    int              m_iUnused;
    int              m_iTimeOut;
    int              m_iLastTime;
    bool             m_bUpdated;
    bool             m_bActive;
};

class CPermanentVar : public CSharedVar
{
public:
    CPermanentVar(CVarValue *po_Value, unsigned long ulVarId, CNetNumber oFlag, unsigned char ucPriority, int iUnused, int iTimeOut);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
    virtual ~CPermanentVar();
    virtual int  fv_iGetNbBits(void);
    CVarValue *m_poValue;
};

class CChangedVar : public CSharedVar
{
public:
    CChangedVar(CVarValue *po_Value, unsigned long ulVarId, CNetNumber oFlag, unsigned char ucPriority, int iUnused, int iTimeOut);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
    virtual ~CChangedVar();
    virtual int  fv_iGetNbBits(void);
    CVarValue *m_poValue;
};

class CPersoVar : public CSharedVar
{
public:
    CPersoVar(unsigned long ulVarId, CNetNumber oFlag, HIE_tdxHandleToSuperObject *p_hValue);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
    virtual int  fv_iGetNbBits(void);
    HIE_tdxHandleToSuperObject *m_p_hValue;
    HIE_tdxHandleToSuperObject  m_hOld;
};

class CBooleanVar : public CSharedVar
{
public:
    CBooleanVar(unsigned long ulVarId, CNetNumber oFlag, char *p_cValue);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
    virtual int  fv_iGetNbBits(void);
    char *m_p_cValue;
    char  m_cOld;
};

class CVectorPointer
{
public:
    CVectorPointer(MTH3D_tdstVector *p_stVector) : m_p_stVector(p_stVector) {}
    ~CVectorPointer() {}
    MTH3D_tdstVector *m_p_stVector;
};

class CReckonedVector
{
public:
    CReckonedVector(void) : m_fX(0), m_fY(0), m_fZ(0) {}
    void fn_vCopy(CReckonedVector oVector);
    operator MTH3D_tdstVector *(void);
    float m_fX;
    float m_fY;
    float m_fZ;
};

class CReceivedMovement
{
public:
    CReceivedMovement(void);
    int  fn_iIsNew(void);
    void fn_vSetUsed(void);
    void fn_vSet(CVectorPointer oPosition, CVectorPointer oSpeed, CVectorPointer oDirection, unsigned long ulTimeSent, unsigned long ulTimeReceived);
    void fn_vAdvance(void);
    CReckonedVector m_oPosition;
    CReckonedVector m_oSpeed;
    CReckonedVector m_oDirection;
    unsigned long    m_ulTimeSent;
    unsigned long    m_ulTimeReceived;
    int              m_iIsNew;
};

class CDeadReckoning
{
public:
    CDeadReckoning(void) { m_iType = 0; }
    void fn_vGet(CVectorPointer oPosition, CVectorPointer oDirection);
    void fn_vReceive(CVectorPointer oPosition, CVectorPointer oSpeed, CVectorPointer oDirection, unsigned long ulTimeSent, unsigned long ulTimeReceived);
    void fn_vSetType(unsigned char ucMode);
    void fn_vAdvanceReceived(void);
    void fn_vUpdate(unsigned long ulTime);
    void fn_vUpdateAsReceived(unsigned long ulTime);
    void fn_vUpdateLinear(unsigned long ulTime);
    void fn_vStay(unsigned long ulTime);
    void fn_vUpdateType3(unsigned long ulTime);
    CReckonedVector fn_oGetPosition(void) { return m_oPosition; }
    CReckonedVector fn_oGetDirection(void) { return m_oDirection; }
    int              m_iType;
    CReceivedMovement m_oReceived;
    CReckonedVector m_oPosition;
    CReckonedVector m_oDirection;
};

class CMatrixVar : public CSharedVar
{
public:
    CMatrixVar(unsigned long ulVarId, HIE_tdxHandleToSuperObject hSuperObject, int iType);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
    virtual int  fv_iGetNbBits(void);
    HIE_tdxHandleToSuperObject m_hSuperObject;
    MAT_tdstTransformation     m_stOld;
    int                        m_iType;
};

class CDeadReckoningVar : public CSharedVar
{
public:
    CDeadReckoningVar(unsigned char ucVarId, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stSpeed, MTH3D_tdstVector *p_stDirection);
    virtual bool fv_bHasChanged(void);
    virtual void fv_vWrite(CBitWriter *po_Bits);
    virtual void fv_vRead(CBitReader *po_Bits);
    virtual int  fv_iGetNbBits(void);
    virtual void fv_vUpdate(void);
    void fn_vSetType(unsigned char ucMode);
    CDeadReckoning  m_oReckoning;
    CVectorPointer  m_oPosition;
    CVectorPointer  m_oSpeed;
    CVectorPointer  m_oDirection;
};

CBitWriter *NET_fn_poWriteMatrix(CBitWriter *po_Bits, const MAT_tdstTransformation &r_stMatrix);
CBitReader *NET_fn_poReadMatrix(CBitReader *po_Bits, MAT_tdstTransformation &r_stMatrix);
CBitWriter *NET_fn_poWritePerso(CBitWriter *po_Bits, HIE_tdxHandleToSuperObject hSuperObject);
CBitReader *NET_fn_poReadPerso(CBitReader *po_Bits, HIE_tdxHandleToSuperObject *p_hSuperObject);

#endif
