#ifndef NET_NETBITS_HPP
#define NET_NETBITS_HPP

#include "NET/netstl.hpp"

template <unsigned int N> class CBitNumber
{
public:
    CBitNumber(void) {}
    CBitNumber(unsigned long ulValue) : m_ulValue(ulValue) {}
    operator unsigned long() const { return m_ulValue; }
    CBitNumber &operator++() { m_ulValue = (m_ulValue + 1) & ((1 << N) - 1); return *this; }
    CBitNumber &operator--() { m_ulValue = (m_ulValue - 1) & ((1 << N) - 1); return *this; }
    unsigned long m_ulValue;
};

class CBitReader
{
public:
    CBitReader(unsigned char *p_ucData, unsigned int uiNbBytes);
    unsigned long fn_ulRead(unsigned int uiNbBits);
    void fn_vReadAt(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits);
    unsigned char *m_p_ucData;
    int            m_iNbBits;
    unsigned long  m_ulCurrent;
    int            m_iNbCurrent;
};

class CNetMemory
{
public:
    void *operator new(size_t uiSize) { return NET_fn_p_vMalloc(uiSize); }
    void operator delete(void *p_vMem) { NET_fn_vFree(p_vMem); }
};

class CBitWriter : public CNetMemory
{
public:
    CBitWriter(unsigned int uiNbBits);
    void fn_vWrite(unsigned long ulValue, unsigned int uiNbBits);
    void fn_vWriteFrom(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits);
    CNetVector<unsigned char> m_oData;
    unsigned long               m_ulCurrent;
    unsigned int                m_uiNbCurrent;
};

class CMessageBits : public CBitWriter
{
public:
    CMessageBits(unsigned int uiNbBits) : CBitWriter(uiNbBits) {}
};

extern "C"
{
long          NET_fn_lReadLong(CBitReader *po_Bits);
long          NET_fn_lReadSigned(CBitReader *po_Bits, unsigned int uiNbBits);
unsigned long NET_fn_ulReadBits(CBitReader *po_Bits, int iNbBits);
void          NET_fn_vReadBytes(CBitReader *po_Bits, unsigned char *p_ucData, unsigned int uiNbBytes);
void          NET_fn_vReadData(CBitReader *po_Bits, unsigned char *p_ucData, unsigned int uiNbBits);
unsigned int  NET_fn_uiReadText(CBitReader *po_Bits, char *szText, unsigned int uiSize, int iNbBits);
void          NET_fn_vReadLongText(CBitReader *po_Bits, char *szText, unsigned int uiSize);
void          NET_fn_vSkipBits(CBitReader *po_Bits, unsigned int uiNbBits);
void          NET_fn_vWriteLong(CBitWriter *po_Bits, unsigned long ulValue);
void          NET_fn_vWriteSigned(CBitWriter *po_Bits, unsigned long ulValue, unsigned int uiNbBits);
void          NET_fn_vWriteBits(CBitWriter *po_Bits, unsigned long ulValue, unsigned int uiNbBits);
void          NET_fn_vWriteBytes(CBitWriter *po_Bits, const unsigned char *p_ucData, unsigned int uiNbBytes);
void          NET_fn_vWriteData(CBitWriter *po_Bits, const unsigned char *p_ucData, unsigned int uiNbBits);
void          NET_fn_vWriteLongText(CBitWriter *po_Bits, const char *szText);
void          NET_fn_vWriteText(CBitWriter *po_Bits, const char *szText, unsigned int uiNbBits);
void          NET_fn_vAppendBits(CBitWriter *po_Bits, CBitWriter *po_Other);
unsigned char *NET_fn_p_ucGetData(CBitWriter *po_Bits);
unsigned int  NET_fn_uiGetNbBits(CBitWriter *po_Bits);
unsigned int  NET_fn_uiGetNbBytes(CBitWriter *po_Bits);
int           NET_fn_iGetNbBitsLeft(CBitReader *po_Bits);
void          NET_fn_vFillLastByte(CBitWriter *po_Bits);
double         NET_fn_dReadReal(CBitReader *po_Bits, unsigned int uiNbBits, unsigned int uiNbDecimalBits);
void          NET_fn_vWriteReal(CBitWriter *po_Bits, float fValue, unsigned int uiNbBits, unsigned int uiNbDecimalBits);
}

inline void CBitWriter::fn_vWrite(unsigned long ulValue, unsigned int uiNbBits)
{
    if (uiNbBits > 24)
        NET_fn_vWriteLong(this, ulValue);
    else
        NET_fn_vWriteBits(this, ulValue, uiNbBits);
}

inline void NET_fn_vWriteByte(CBitWriter *po_Bits, unsigned long ulValue)
{
    NET_fn_vWriteBits(po_Bits, ulValue, 8);
}

inline void NET_fn_vWriteBit(CBitWriter *po_Bits, bool bValue)
{
    NET_fn_vWriteBits(po_Bits, bValue, 1);
}

inline void NET_fn_vWritePieces(CBitWriter *po_Bits, unsigned long ulValue, unsigned int uiNbBits)
{
    do
    {
        unsigned long ulPiece = ulValue & ((1 << uiNbBits) - 1);

        NET_fn_vWriteBits(po_Bits, ulPiece, uiNbBits);
        ulValue >>= uiNbBits;
        NET_fn_vWriteBit(po_Bits, ulValue != 0);
    } while (ulValue);
}

inline void NET_fn_vWriteLongPieces(CBitWriter *po_Bits, unsigned long ulValue, unsigned int uiNbBits)
{
    do
    {
        po_Bits->fn_vWrite(ulValue & ((1 << uiNbBits) - 1), uiNbBits);
        ulValue >>= uiNbBits;
        NET_fn_vWriteBit(po_Bits, ulValue != 0);
    } while (ulValue);
}

inline unsigned long NET_fn_ulReadPieces(CBitReader *po_Bits, unsigned int uiNbBits)
{
    int           iShift = 0;
    unsigned long ulValue = 0;

    do
    {
        ulValue |= NET_fn_ulReadBits(po_Bits, uiNbBits) << iShift;
        iShift += uiNbBits;
    } while (NET_fn_ulReadBits(po_Bits, 1));
    return ulValue;
}

inline unsigned long NET_fn_ulReadLongPieces(CBitReader *po_Bits, unsigned int uiNbBits)
{
    int           iShift = 0;
    unsigned long ulValue = 0;

    do
    {
        ulValue |= po_Bits->fn_ulRead(uiNbBits) << iShift;
        iShift += uiNbBits;
    } while (NET_fn_ulReadBits(po_Bits, 1));
    return ulValue;
}

#endif
