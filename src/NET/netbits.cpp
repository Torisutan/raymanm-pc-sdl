#include "NET/netbits.hpp"
#include <math.h>

/* 0x00544800 */
CBitReader::CBitReader(unsigned char *p_ucData, unsigned int uiNbBytes)
    : m_p_ucData(p_ucData), m_iNbBits(uiNbBytes * 8), m_ulCurrent(0), m_iNbCurrent(0)
{
}

/* 0x00544830 */
long NET_fn_lReadLong(CBitReader *po_Bits)
{
    if (po_Bits->m_iNbBits < 32)
    {
        po_Bits->m_iNbBits = 0;
        return 0;
    }

    return (NET_fn_ulReadBits(po_Bits, 16) << 16) | NET_fn_ulReadBits(po_Bits, 16);
}

/* 0x00544870 */
long NET_fn_lReadSigned(CBitReader *po_Bits, unsigned int uiNbBits)
{
    int iShift = 32 - uiNbBits;

    return (long)(NET_fn_ulReadBits(po_Bits, uiNbBits) << iShift) >> iShift;
}

/* 0x005448A0 */
unsigned long NET_fn_ulReadBits(CBitReader *po_Bits, int iNbBits)
{
    unsigned long ulValue;

    po_Bits->m_iNbBits -= iNbBits;
    if (po_Bits->m_iNbBits < 0)
    {
        po_Bits->m_iNbBits = 0;
        return 0;
    }
    ulValue = po_Bits->m_ulCurrent;
    iNbBits -= po_Bits->m_iNbCurrent;
    while (iNbBits > 0)
    {
        ulValue = (ulValue << 8) | *po_Bits->m_p_ucData++;
        iNbBits -= 8;
    }
    if (iNbBits)
    {
        iNbBits = -iNbBits;
        po_Bits->m_ulCurrent = ulValue & (0xFFFFFFFF >> (32 - iNbBits));
        po_Bits->m_iNbCurrent = iNbBits;
        ulValue >>= iNbBits;
    }
    else
    {
        po_Bits->m_iNbCurrent = 0;
        po_Bits->m_ulCurrent = 0;
    }
    return ulValue;
}

/* 0x00544920 */
void NET_fn_vReadBytes(CBitReader *po_Bits, unsigned char *p_ucData, unsigned int uiNbBytes)
{
    if (uiNbBytes > (unsigned int)po_Bits->m_iNbBits / 8)
    {
        po_Bits->m_iNbBits = 0;
        return;
    }
    unsigned char *p_ucByte = p_ucData;

    while (uiNbBytes--)
        *p_ucByte++ = (unsigned char)NET_fn_ulReadBits(po_Bits, 8);
}

/* 0x00544970 */
void NET_fn_vReadData(CBitReader *po_Bits, unsigned char *p_ucData, unsigned int uiNbBits)
{
    if (uiNbBits > (unsigned int)po_Bits->m_iNbBits)
    {
        po_Bits->m_iNbBits = 0;
        return;
    }

    unsigned int uiNbBytes = uiNbBits >> 3;
    unsigned int uiRest = uiNbBits & 7;

    NET_fn_vReadBytes(po_Bits, p_ucData, uiNbBytes);
    if (uiRest)
        p_ucData[uiNbBytes] = (unsigned char)NET_fn_ulReadBits(po_Bits, uiRest);
}

/* 0x005449C0 */
unsigned int NET_fn_uiReadText(CBitReader *po_Bits, char *szText, unsigned int uiSize, int iNbBits)
{
    unsigned int uiLength = NET_fn_ulReadBits(po_Bits, iNbBits);
    unsigned int uiNb = uiLength < uiSize ? uiLength : uiSize - 1;

    szText[0] = 0;
    if (po_Bits->m_iNbBits < (int)(uiLength * 8))
    {
        po_Bits->m_iNbBits = 0;
        return 0;
    }
    NET_fn_vReadBytes(po_Bits, (unsigned char *)szText, uiNb);
    szText[uiNb] = 0;
    NET_fn_vSkipBits(po_Bits, (uiLength - uiNb) * 8);
    return uiNb;
}

/* a text as NET_fn_vWriteLongText writes it, cut to its buffer; nothing if the message is shorter than it says */
void NET_fn_vReadLongText(CBitReader *po_Bits, char *szText, unsigned int uiSize)
{
    unsigned long ulLength = NET_fn_lReadLong(po_Bits);
    unsigned int  uiNb = ulLength < uiSize ? ulLength : uiSize - 1;

    szText[0] = 0;
    if (ulLength > (unsigned int)po_Bits->m_iNbBits / 64)
    {
        po_Bits->m_iNbBits = 0;
        return;
    }
    NET_fn_vReadBytes(po_Bits, (unsigned char *)szText, uiNb);
    szText[uiNb] = 0;
    NET_fn_vSkipBits(po_Bits, (ulLength * 8 - uiNb) * 8);
}

/* 0x005449F0 */
void NET_fn_vSkipBits(CBitReader *po_Bits, unsigned int uiNbBits)
{
    if (uiNbBits > (unsigned int)po_Bits->m_iNbBits)
    {
        po_Bits->m_iNbBits = 0;
        return;
    }
    if (uiNbBits > 15)
    {
        unsigned int uiNbBytes = (uiNbBits >> 3) - 1;

        po_Bits->m_p_ucData += uiNbBytes;
        po_Bits->m_iNbBits -= uiNbBytes * 8;
        uiNbBits -= uiNbBytes * 8;
    }
    if (uiNbBits)
        NET_fn_ulReadBits(po_Bits, uiNbBits);
}

/* 0x00544A40 */
CBitWriter::CBitWriter(unsigned int uiNbBits)
{
    m_oData.reserve((uiNbBits + 7) >> 3);
    m_ulCurrent = 0;
    m_uiNbCurrent = 0;
}

/* 0x00544B00 */
void NET_fn_vWriteLong(CBitWriter *po_Bits, unsigned long ulValue)
{
    NET_fn_vWriteBits(po_Bits, ulValue >> 16, 16);
    NET_fn_vWriteBits(po_Bits, ulValue & 0xFFFF, 16);
}

/* 0x00544B30 */
void NET_fn_vWriteSigned(CBitWriter *po_Bits, unsigned long ulValue, unsigned int uiNbBits)
{
    NET_fn_vWriteBits(po_Bits, ulValue & (0xFFFFFFFF >> (32 - uiNbBits)), uiNbBits);
}

/* 0x00544B60 */
void NET_fn_vWriteBits(CBitWriter *po_Bits, unsigned long ulValue, unsigned int uiNbBits)
{
    uiNbBits += po_Bits->m_uiNbCurrent;
    ulValue = (ulValue << (32 - uiNbBits)) | po_Bits->m_ulCurrent;
    while (uiNbBits > 7)
    {
        po_Bits->m_oData.push_back((unsigned char)(ulValue >> 24));
        ulValue <<= 8;
        uiNbBits -= 8;
    }
    po_Bits->m_ulCurrent = ulValue;
    po_Bits->m_uiNbCurrent = uiNbBits;
}

/* 0x00544C90 */
void NET_fn_vWriteBytes(CBitWriter *po_Bits, const unsigned char *p_ucData, unsigned int uiNbBytes)
{
    const unsigned char *p_ucByte = p_ucData;

    while (uiNbBytes--)
        NET_fn_vWriteBits(po_Bits, *p_ucByte++, 8);
}

/* 0x00544CC0 */
void NET_fn_vWriteData(CBitWriter *po_Bits, const unsigned char *p_ucData, unsigned int uiNbBits)
{
    unsigned int uiNbBytes = uiNbBits >> 3;
    unsigned int uiRest = uiNbBits & 7;

    while (uiNbBytes--)
        NET_fn_vWriteBits(po_Bits, *p_ucData++, 8);
    if (uiRest)
        NET_fn_vWriteBits(po_Bits, *p_ucData >> (8 - uiRest), uiRest);
}

/* a text with its length in 32 bits; eight bytes for each letter as in the original, which took bits for bytes: zero behind the text */
void NET_fn_vWriteLongText(CBitWriter *po_Bits, const char *szText)
{
    unsigned int uiLength = strlen(szText);

    NET_fn_vWriteLong(po_Bits, uiLength);
    NET_fn_vWriteBytes(po_Bits, (const unsigned char *)szText, uiLength);
    for (uiLength *= 7; uiLength != 0; uiLength--)
        NET_fn_vWriteBits(po_Bits, 0, 8);
}

/* 0x00544D20 */
void NET_fn_vWriteText(CBitWriter *po_Bits, const char *szText, unsigned int uiNbBits)
{
    unsigned int uiLength = strlen(szText);

    NET_fn_vWriteBits(po_Bits, uiLength, uiNbBits);
    NET_fn_vWriteBytes(po_Bits, (const unsigned char *)szText, uiLength);
}

/* 0x00544D60 */
void NET_fn_vAppendBits(CBitWriter *po_Bits, CBitWriter *po_Other)
{
    NET_fn_vWriteBytes(po_Bits, po_Other->m_oData.data(), po_Other->m_oData.size());
    if (po_Other->m_uiNbCurrent)
        NET_fn_vWriteBits(po_Bits, po_Other->m_ulCurrent >> (32 - po_Other->m_uiNbCurrent), po_Other->m_uiNbCurrent);
}

/* 0x00544DA0 */
unsigned int NET_fn_uiGetNbBits(CBitWriter *po_Bits)
{
    return po_Bits->m_oData.size() * 8 + po_Bits->m_uiNbCurrent;
}

/* 0x00544DC0 */
unsigned int NET_fn_uiGetNbBytes(CBitWriter *po_Bits)
{
    return po_Bits->m_oData.size() + (po_Bits->m_uiNbCurrent ? 1 : 0);
}

/* 0x00544DE0 */
int NET_fn_iGetNbBitsLeft(CBitReader *po_Bits)
{
    return po_Bits->m_iNbBits + po_Bits->m_iNbCurrent;
}

/* 0x00544DF0 */
void NET_fn_vFillLastByte(CBitWriter *po_Bits)
{
    if (po_Bits->m_uiNbCurrent)
    {
        po_Bits->m_oData.push_back((unsigned char)(po_Bits->m_ulCurrent >> 24));
        po_Bits->m_uiNbCurrent = 0;
    }
}

/* 0x00544EC0 */
double NET_fn_dReadReal(CBitReader *po_Bits, unsigned int uiNbBits, unsigned int uiNbDecimalBits)
{
    long lValue;

    if (uiNbBits + uiNbDecimalBits < 24)
        lValue = NET_fn_lReadSigned(po_Bits, uiNbBits + uiNbDecimalBits);
    else
        lValue = NET_fn_lReadLong(po_Bits);
    return (double)ldexp(lValue, -(int)uiNbDecimalBits);
}

/* 0x00544F10 */
void NET_fn_vWriteReal(CBitWriter *po_Bits, float fValue, unsigned int uiNbBits, unsigned int uiNbDecimalBits)
{
    long lValue = (long)ldexp(fValue, uiNbDecimalBits);

    if (uiNbBits + uiNbDecimalBits < 24)
        NET_fn_vWriteSigned(po_Bits, lValue, uiNbBits + uiNbDecimalBits);
    else
        NET_fn_vWriteLong(po_Bits, lValue);
}

/* 0x00544F60 */
void CBitReader::fn_vReadAt(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits)
{
    unsigned char *p_ucByte = p_ucData + (uiFirstBit >> 3);
    unsigned int   uiBit = uiFirstBit & 7;

    if (uiNbBits > (unsigned int)m_iNbBits)
    {
        m_iNbBits = 0;
        return;
    }
    if (uiBit)
    {
        unsigned int uiRest = 8 - uiBit;

        *p_ucByte &= ~((1 << uiRest) - 1);
        if (uiRest <= uiNbBits)
        {
            *p_ucByte++ |= NET_fn_ulReadBits(this, uiRest);
            uiNbBits -= uiRest;
        }
        else
        {
            *p_ucByte |= NET_fn_ulReadBits(this, uiNbBits) << (uiRest - uiNbBits);
            return;
        }
    }
    while (uiNbBits > 8)
    {
        *p_ucByte++ = (unsigned char)NET_fn_ulReadBits(this, 8);
        uiNbBits -= 8;
    }
    if (uiNbBits)
        *p_ucByte = (unsigned char)NET_fn_ulReadBits(this, uiNbBits) << (8 - uiNbBits);
}

/* 0x00545010 */
void CBitWriter::fn_vWriteFrom(unsigned char *p_ucData, unsigned int uiFirstBit, unsigned int uiNbBits)
{
    unsigned char *p_ucByte = p_ucData + (uiFirstBit >> 3);
    unsigned int   uiBit = uiFirstBit & 7;

    if (uiBit)
    {
        unsigned int uiRest = 8 - uiBit;
        unsigned int uiValue = *p_ucByte++ & ((1 << uiRest) - 1);

        if (uiRest <= uiNbBits)
        {
            NET_fn_vWriteBits(this, uiValue, uiRest);
            uiNbBits -= uiRest;
        }
        else
        {
            NET_fn_vWriteBits(this, uiValue >> (uiRest - uiNbBits), uiNbBits);
            return;
        }
    }
    while (uiNbBits >= 8)
    {
        NET_fn_vWriteBits(this, *p_ucByte++, 8);
        uiNbBits -= 8;
    }
    if (uiNbBits)
        NET_fn_vWriteBits(this, *p_ucByte >> (8 - uiNbBits), uiNbBits);
}

unsigned char *NET_fn_p_ucGetData(CBitWriter *po_Bits)
{
    return po_Bits->m_oData.data();
}
