#ifndef NET_NETBITS_HPP
#define NET_NETBITS_HPP

#include "NET/netstl.hpp"

template <unsigned int N> class CBitNumber
{
public:
    CBitNumber(void) {}
    CBitNumber(unsigned int ulValue) : m_ulValue(ulValue) {}
    operator unsigned int() const { return m_ulValue; }
    CBitNumber &operator++() { m_ulValue = (m_ulValue + 1) & ((1 << N) - 1); return *this; }
    CBitNumber &operator--() { m_ulValue = (m_ulValue - 1) & ((1 << N) - 1); return *this; }
    unsigned int m_ulValue;
};

class CBitReader
{
public:
    CBitReader(unsigned char *p_ucData, unsigned int uiNbBytes);
    unsigned int fn_ulRead(unsigned int uiNbBits);
    void fn_vReadAt(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits);
    unsigned char *m_p_ucData;
    int            m_iNbBits;
    unsigned int   m_ulCurrent;
    int            m_iNbCurrent;
};

class CBitWriter
{
public:
    NET_M_NewDelete
    CBitWriter(unsigned int uiNbBits);
    void fn_vWrite(unsigned int ulValue, unsigned int uiNbBits);
    void fn_vWriteFrom(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits);
    CNetVector<unsigned char> m_oData;
    unsigned int                m_ulCurrent;
    unsigned int                m_uiNbCurrent;
};

extern "C"
{
int           NET_fn_lReadLong(CBitReader *po_Bits);
int           NET_fn_lReadSigned(CBitReader *po_Bits, unsigned int uiNbBits);
unsigned int  NET_fn_ulReadBits(CBitReader *po_Bits, int iNbBits);
void          NET_fn_vReadBytes(CBitReader *po_Bits, unsigned char *p_ucData, unsigned int uiNbBytes);
void          NET_fn_vReadData(CBitReader *po_Bits, unsigned char *p_ucData, unsigned int uiNbBits);
unsigned int  NET_fn_uiReadText(CBitReader *po_Bits, char *szText, unsigned int uiSize, int iNbBits);
void          NET_fn_vReadLongText(CBitReader *po_Bits, char *szText, unsigned int uiSize);
void          NET_fn_vSkipBits(CBitReader *po_Bits, unsigned int uiNbBits);
void          NET_fn_vWriteLong(CBitWriter *po_Bits, unsigned int ulValue);
void          NET_fn_vWriteSigned(CBitWriter *po_Bits, unsigned int ulValue, unsigned int uiNbBits);
void          NET_fn_vWriteBits(CBitWriter *po_Bits, unsigned int ulValue, unsigned int uiNbBits);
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

inline void CBitWriter::fn_vWrite(unsigned int ulValue, unsigned int uiNbBits)
{
    if (uiNbBits > 24)
        NET_fn_vWriteLong(this, ulValue);
    else
        NET_fn_vWriteBits(this, ulValue, uiNbBits);
}

inline void NET_fn_vWriteByte(CBitWriter *po_Bits, unsigned int ulValue)
{
    NET_fn_vWriteBits(po_Bits, ulValue, 8);
}

inline void NET_fn_vWriteBit(CBitWriter *po_Bits, bool bValue)
{
    NET_fn_vWriteBits(po_Bits, bValue, 1);
}

inline void NET_fn_vWritePieces(CBitWriter *po_Bits, unsigned int ulValue, unsigned int uiNbBits)
{
    do
    {
        unsigned int ulPiece = ulValue & ((1 << uiNbBits) - 1);

        NET_fn_vWriteBits(po_Bits, ulPiece, uiNbBits);
        ulValue >>= uiNbBits;
        NET_fn_vWriteBit(po_Bits, ulValue != 0);
    } while (ulValue);
}

inline void NET_fn_vWriteLongPieces(CBitWriter *po_Bits, unsigned int ulValue, unsigned int uiNbBits)
{
    do
    {
        po_Bits->fn_vWrite(ulValue & ((1 << uiNbBits) - 1), uiNbBits);
        ulValue >>= uiNbBits;
        NET_fn_vWriteBit(po_Bits, ulValue != 0);
    } while (ulValue);
}

inline unsigned int NET_fn_ulReadPieces(CBitReader *po_Bits, unsigned int uiNbBits)
{
    int           iShift = 0;
    unsigned int  ulValue = 0;

    do
    {
        unsigned int ulPiece = NET_fn_ulReadBits(po_Bits, uiNbBits);

        if (iShift < 32)
            ulValue |= ulPiece << iShift;
        iShift += uiNbBits;
    } while (NET_fn_ulReadBits(po_Bits, 1));
    return ulValue;
}

inline unsigned int NET_fn_ulReadLongPieces(CBitReader *po_Bits, unsigned int uiNbBits)
{
    int           iShift = 0;
    unsigned int  ulValue = 0;

    do
    {
        unsigned int ulPiece = po_Bits->fn_ulRead(uiNbBits);

        if (iShift < 32)
            ulValue |= ulPiece << iShift;
        iShift += uiNbBits;
    } while (NET_fn_ulReadBits(po_Bits, 1));
    return ulValue;
}

#endif
