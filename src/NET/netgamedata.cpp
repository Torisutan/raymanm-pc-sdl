#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define NET_NETGAMEDATA_CPP
#include "NET/netgame.hpp"

using std::ostream;
using std::ios;

/* 0x00556940 */
void clDataStr::fv_vPrintLong(ostream &r_oStream, int iIndent) const
{
    tString oIndent(iIndent, ' ');

    r_oStream << oIndent;
    r_oStream << "String->{" << *this << "}\n";
}

/* 0x00556AE0 */
ostream &operator<<(ostream &r_oStream, const clDataStr &r_oText)
{
    return r_oStream << r_oText.c_str();
}

/* 0x00556B00 */
void clDataBin::fn_vCopy(const tBytes &r_oData)
{
    if (&r_oData != this)
    {
        clear();
        insert(begin(), r_oData.begin(), r_oData.end());
    }
}

/* 0x00556B40 */
void clDataBin::fv_vPrintLong(ostream &r_oStream, int iIndent) const
{
    tString        oIndent(iIndent, ' ');
    const_iterator p_cByte;

    r_oStream << oIndent << "Binary->{";
    p_cByte = begin();
    r_oStream.flags(ios::hex | ios::uppercase);
    for (; p_cByte != end(); ++p_cByte)
    {
        short wHigh = (char)((*p_cByte >> 4) & 0xF);
        short wLow = (char)(*p_cByte & 0xF);

        r_oStream << wHigh << wLow << ' ';
    }
    r_oStream.unsetf(ios::hex | ios::uppercase);
    r_oStream << "}\n";
}

/* 0x00556D20 */
void clDataBin::fv_vPrintShort(ostream &r_oStream) const
{
    long  lValue;
    short wValue;
    char  cValue;

    switch (size())
    {
    case 1:
        std::copy(begin(), begin() + sizeof(cValue), (char *)&cValue);
        r_oStream << " b" << (int)cValue << " ";
        break;
    case 2:
        std::copy(begin(), begin() + sizeof(wValue), (char *)&wValue);
        r_oStream << " b" << (int)wValue << " ";
        break;
    case 4:
        std::copy(begin(), begin() + sizeof(lValue), (char *)&lValue);
        r_oStream << " b" << lValue << " ";
        break;
    default:
        r_oStream << "... " << size() << " ...";
        break;
    }
}

/* 0x00556E30 */
void clDataBin::fv_vPrint(void)
{
    long  lValue;
    short wValue;
    char  cValue;

    switch (size())
    {
    case 1:
        std::copy(begin(), begin() + sizeof(cValue), (char *)&cValue);
        printf(" b%d ", cValue);
        break;
    case 2:
        std::copy(begin(), begin() + sizeof(wValue), (char *)&wValue);
        printf(" b%d ", wValue);
        break;
    case 4:
        std::copy(begin(), begin() + sizeof(lValue), (char *)&lValue);
        printf(" b%ld ", lValue);
        break;
    default:
        printf("... %d ...", size());
        break;
    }
}

/* 0x00556F00 */
void clDataBin::fv_vSet(const char *p_cData, int iSize)
{
    clear();
    for (const char *p_cByte = p_cData, *p_cEnd = p_cData + iSize; p_cByte != p_cEnd; ++p_cByte)
        push_back(*p_cByte);
}

/* 0x00556FD0 */
void clDataLong::fv_vPrintLong(ostream &r_oStream, int iIndent) const
{
    tString oIndent(iIndent, ' ');

    r_oStream << oIndent;
    r_oStream << "Long->{" << m_lValue << "}\n";
}

/* 0x00557170 */
clDataList::clDataList(const clDataList *po_List) : clData(C_iList)
{
    clData        *po_New = NULL;
    const_iterator oIt = po_List->begin();

    while (oIt != po_List->end())
    {
        switch ((*oIt)->m_iType)
        {
        case C_iText:
            po_New = new clDataStr((clDataStr *)*oIt);
            break;
        case C_iBytes:
            po_New = new clDataBin((clDataBin *)*oIt);
            break;
        case C_iList:
            po_New = new clDataList((clDataList *)*oIt);
            break;
        case C_iLong:
            po_New = new clDataLong((clDataLong *)*oIt);
            break;
        }
        if (po_New != NULL)
            push_back(po_New);
        ++oIt;
    }
}

/* 0x00557410 */
void clDataList::fn_vCopy(const clDataList *po_List)
{
    clData        *po_New = NULL;
    const_iterator oIt = po_List->begin();

    if (po_List != this)
    {
        clear();
        while (oIt != po_List->end())
        {
            switch ((*oIt)->m_iType)
            {
            case C_iText:
                po_New = new clDataStr((clDataStr *)*oIt);
                break;
            case C_iBytes:
                po_New = new clDataBin((clDataBin *)*oIt);
                break;
            case C_iList:
                po_New = new clDataList((clDataList *)*oIt);
                break;
            case C_iLong:
                po_New = new clDataLong((clDataLong *)*oIt);
                break;
            }
            if (po_New != NULL)
                push_back(po_New);
            ++oIt;
            po_New = NULL;
        }
    }
}

/* 0x00557680 */
void clDataList::fv_vPrintAll(ostream &r_oStream, int iIndent) const
{
    tString        oIndent(iIndent, ' ');
    const_iterator oIt = begin();

    r_oStream << oIndent;
    r_oStream << "[\n";
    for (; oIt != end(); oIt++)
        (*oIt)->fv_vPrintAll(r_oStream, iIndent + 2);
    r_oStream << oIndent;
    r_oStream << "]\n";
}

/* 0x00557900 */
void clDataList::fv_vPrintLong(ostream &r_oStream, int iIndent) const
{
    tString        oIndent(iIndent, ' ');
    const_iterator oIt = begin();

    r_oStream << oIndent;
    r_oStream << "[\n";
    for (; oIt != end(); oIt++)
    {
        if ((*oIt)->m_iType != C_iList)
            (*oIt)->fv_vPrintLong(r_oStream, iIndent + 2);
    }
    r_oStream << oIndent;
    r_oStream << "]\n";
}

/* 0x00557B80 */
void clDataList::fv_vPrintShort(ostream &r_oStream) const
{
    const_iterator oIt = begin();

    r_oStream << '[';
    for (; oIt != end(); ++oIt)
        (*oIt)->fv_vPrintShort(r_oStream);
    r_oStream << ']';
}

/* 0x00557BC0 */
void clDataList::fv_vPrint(void)
{
    iterator oIt = begin();

    printf("[");
    for (; oIt != end(); ++oIt)
        (*oIt)->fv_vPrint();
    printf("]");
}

/* 0x00557C00 */
int clDataList::fv_iGetSize(void)
{
    int      iSize = 0;
    iterator oIt = begin();

    for (; oIt != end(); ++oIt)
        iSize += (*oIt)->fv_iGetSize();
    return iSize;
}

/* 0x00557C30 */
int clDataList::fv_iGetNbElements(void)
{
    return size();
}

/* 0x00557C50 */
void clDataList::fn_vAddText(const char *szText)
{
    clDataStr *po_Text = new clDataStr;

    *po_Text = szText;
    push_back(po_Text);
}

/* 0x00557DB0 */
void clDataList::fn_vAddBytes(const void *p_vData, int iSize)
{
    clDataBin *po_Data = new clDataBin;

    po_Data->fv_vSet((const char *)p_vData, iSize);
    push_back(po_Data);
}

/* 0x00557E90 */
void clDataList::fn_vAddList(clDataList *po_List)
{
    clDataList *po_New = new clDataList;

    po_New->fn_vCopy(po_List);
    push_back(po_New);
}

/* 0x00557F70 */
void clDataList::fn_vAddNumber(const int &r_iValue)
{
    char a32_cText[32];

    sprintf(a32_cText, "%d", r_iValue);
    fn_vAddText(a32_cText);
}

/* 0x00557FB0 */
bool clDataList::fn_bGetDataStr(clDataStr *po_Text, unsigned int uiIndex)
{
    bool bError = false;

    if (uiIndex < size())
    {
        iterator oIt = begin();

        for (unsigned int uiElt = 0; uiElt < uiIndex; uiElt++)
            ++oIt;
        if ((*oIt)->m_iType == C_iText)
            po_Text->fn_vSet((clDataStr *)*oIt);
        else
            bError = true;
    }
    else
        bError = true;
    return bError ? false : true;
}

/* 0x005580B0 */
bool clDataList::fn_bGetDataBin(clDataBin *po_Data, unsigned int uiIndex)
{
    bool bError = false;

    if (uiIndex < size())
    {
        iterator oIt = begin();

        for (unsigned int uiElt = 0; uiElt < uiIndex; uiElt++)
            ++oIt;
        if ((*oIt)->m_iType == C_iBytes)
            po_Data->fn_vSet((clDataBin *)*oIt);
        else
            bError = true;
    }
    else
        bError = true;
    return bError ? false : true;
}

/* 0x00558140 */
bool clDataList::fn_bGetList(clDataList *po_List, unsigned int uiIndex)
{
    bool bError = false;

    po_List->clear();
    if (fn_bUnknownInlinedHas(uiIndex) && po_List != this)
    {
        iterator oIt = begin();

        for (unsigned int uiElt = 0; uiElt < uiIndex; uiElt++)
            ++oIt;
        if ((*oIt)->m_iType == C_iList)
            po_List->fn_vCopy((clDataList *)*oIt);
        else
            bError = true;
    }
    else
        bError = true;
    return bError ? false : true;
}

/* 0x005581C0 */
bool clDataList::fn_bGetText(char *szText, int iIndex)
{
    clDataStr oText;
    bool      bOk = fn_bGetDataStr(&oText, iIndex);

    if (bOk)
        strcpy(szText, oText.c_str());
    return bOk;
}

/* 0x005582D0 */
bool clDataList::fn_bGetTextCut(char *szText, int iIndex, int iSize)
{
    clDataStr oText;
    bool      bOk = fn_bGetDataStr(&oText, iIndex);

    if (bOk)
    {
        strncpy(szText, oText.c_str(), iSize);
        if (oText.size() >= iSize)
        {
            szText[iSize - 1] = 0;
            return false;
        }
    }
    return bOk;
}

/* 0x00558410 */
bool clDataList::fn_bGetInt(int *p_iValue, int iIndex)
{
    clDataStr oText;
    bool      bOk = fn_bGetDataStr(&oText, iIndex);

    if (bOk)
        *p_iValue = atoi(oText.c_str());
    return bOk;
}

/* 0x00558520 */
bool clDataList::fn_bGetShort(short *p_wValue, int iIndex)
{
    clDataStr oText;
    bool      bOk = fn_bGetDataStr(&oText, iIndex);

    if (bOk)
        *p_wValue = atoi(oText.c_str());
    return bOk;
}

/* 0x00558630 */
bool clDataList::fn_bGetChar(char *p_cValue, int iIndex)
{
    clDataStr oText;
    bool      bOk = fn_bGetDataStr(&oText, iIndex);

    if (bOk)
        *p_cValue = atoi(oText.c_str());
    return bOk;
}

/* 0x00558740 */
bool clDataList::fn_bGetBytes(void *p_vValue, int iSize, int iIndex)
{
    clDataBin oData;
    bool      bOk = fn_bGetDataBin(&oData, iIndex);

    if (bOk)
        bOk &= iSize == oData.size();
    if (bOk)
        std::copy(oData.begin(), oData.end(), (char *)p_vValue);
    return bOk;
}

/* 0x00558830 */
bool clDataList::fn_bGetBytesCut(void *p_vValue, int iIndex, unsigned int uiSize)
{
    clDataBin    oData;
    bool         bOk = fn_bGetDataBin(&oData, iIndex);

    if (bOk)
        bOk &= oData.size() <= uiSize;

    unsigned int uiCount = uiSize < oData.size() ? uiSize : oData.size();

    memset(p_vValue, 0, uiSize);
    if (bOk)
        std::copy(oData.begin(), oData.begin() + uiCount, (char *)p_vValue);
    return bOk;
}

/* 0x00558950 */
clData *clDataList::fn_poGetData(unsigned int uiIndex)
{
    if (uiIndex < size())
    {
        iterator oIt = begin();

        for (unsigned int uiElt = 0; uiElt < uiIndex; uiElt++)
            ++oIt;
        return *oIt;
    }
    return NULL;
}

/* 0x00558990 */
bool clDataList::fn_bFindDataStr(clDataStr **p_po_Text, int iIndex)
{
    bool    bError = false;
    clData *po_Data = fn_poGetData(iIndex);

    if (po_Data != NULL && po_Data->m_iType == C_iText)
        *p_po_Text = (clDataStr *)po_Data;
    else
        bError = true;
    return bError ? false : true;
}

/* 0x005589D0 */
bool clDataList::fn_bFindDataBin(clDataBin **p_po_Data, int iIndex)
{
    bool    bError = false;
    clData *po_Data = fn_poGetData(iIndex);

    if (po_Data != NULL && po_Data->m_iType == C_iBytes)
        *p_po_Data = (clDataBin *)po_Data;
    else
        bError = true;
    return bError ? false : true;
}

/* 0x00558A10 */
bool clDataSerialize::fn_bRead(const clDataBin *po_Source, clDataList *po_List)
{
    bool        bError = false;
    const char *p_cPos;
    const char *p_cEnd;

    po_List->clear();
    p_cPos = po_Source->data();
    p_cEnd = po_Source->data() + po_Source->size();
    while (!bError && p_cPos != p_cEnd)
    {
        if (*p_cPos == m_cOpen)
        {
            ++p_cPos;
            bError = !fn_bReadList(po_Source, p_cPos, po_List);
        }
        else if (*p_cPos == m_cText)
        {
            ++p_cPos;
            bError = !fn_bReadText(po_Source, p_cPos, po_List);
        }
        else if (*p_cPos == m_cLong)
        {
            ++p_cPos;
            bError = !fn_bReadLong(po_Source, p_cPos, po_List);
        }
        else if (*p_cPos == m_cBytes)
        {
            ++p_cPos;
            bError = !fn_bReadBytes(po_Source, p_cPos, po_List);
        }
        else
            bError = true;
    }
    return bError ? false : true;
}

/* 0x00558AD0 */
bool clDataSerialize::fn_bReadList(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List)
{
    bool        bError = false;
    const char *p_cPos = r_p_cPos;
    const char *p_cEnd = po_Source->data() + po_Source->size();
    clDataList *po_New = new clDataList;

    while (!bError && p_cPos != p_cEnd && *p_cPos != m_cClose)
    {
        if (*p_cPos == m_cOpen)
        {
            ++p_cPos;
            bError = !fn_bReadList(po_Source, p_cPos, po_New);
        }
        else if (*p_cPos == m_cText)
        {
            ++p_cPos;
            bError = !fn_bReadText(po_Source, p_cPos, po_New);
        }
        else if (*p_cPos == m_cLong)
        {
            ++p_cPos;
            bError = !fn_bReadLong(po_Source, p_cPos, po_New);
        }
        else if (*p_cPos == m_cBytes)
        {
            ++p_cPos;
            bError = !fn_bReadBytes(po_Source, p_cPos, po_New);
        }
        else
            bError = true;
    }
    if (!bError && p_cPos != p_cEnd && *p_cPos == m_cClose)
        ++p_cPos;
    else
        bError = true;
    po_List->push_back(po_New);
    r_p_cPos = p_cPos;
    return bError ? false : true;
}

/* 0x00558C70 */
bool clDataSerialize::fn_bReadText(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List)
{
    tString     oText("");
    bool        bError = false;
    const char *p_cPos = r_p_cPos;
    const char *p_cEnd = po_Source->data() + po_Source->size();
    clDataStr  *po_New = new clDataStr;

    for (; p_cPos != p_cEnd && *p_cPos != 0; ++p_cPos)
        oText.push_back(*p_cPos);
    if (p_cPos != p_cEnd)
    {
        po_New->append(oText);
        ++p_cPos;
    }
    else
        bError = true;
    po_List->push_back(po_New);
    r_p_cPos = p_cPos;
    return bError ? false : true;
}

/* 0x00558E20 */
bool clDataSerialize::fn_bReadLong(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List)
{
    bool        bError = false;
    const char *p_cPos = r_p_cPos;
    const char *p_cEnd = po_Source->data() + po_Source->size();
    clDataLong *po_New = new clDataLong;

    if (p_cPos != p_cEnd && p_cPos + 1 != p_cEnd && p_cEnd - p_cPos >= sizeof(unsigned long))
    {
        unsigned long ulNetValue = *(const unsigned long *)p_cPos;

        p_cPos += sizeof(ulNetValue);
        po_New->fn_vSetNet(ulNetValue);
    }
    else
        bError = true;
    po_List->push_back(po_New);
    r_p_cPos = p_cPos;
    return bError ? false : true;
}

/* 0x00558ED0 */
bool clDataSerialize::fn_bReadBytes(const clDataBin *po_Source, const char *&r_p_cPos, clDataList *po_List)
{
    bool        bError = false;
    const char *p_cPos = r_p_cPos;
    const char *p_cEnd = po_Source->data() + po_Source->size();
    clDataBin  *po_New = new clDataBin;

    if (p_cEnd - p_cPos >= sizeof(unsigned long))
    {
        unsigned long ulSize;
        char         *p_cSize = (char *)&ulSize;

        p_cSize[0] = *p_cPos++;
        p_cSize[1] = *p_cPos++;
        p_cSize[2] = *p_cPos++;
        p_cSize[3] = *p_cPos++;
        ulSize = ntohl(ulSize);
        if (p_cEnd - p_cPos >= ulSize && ulSize <= 0xFFFFFFFF)
        {
            r_p_cPos = p_cPos;
            p_cPos += ulSize;
            po_New->insert(po_New->begin(), r_p_cPos, p_cPos);
        }
        else
            bError = true;
    }
    else
        bError = true;
    po_List->push_back(po_New);
    r_p_cPos = p_cPos;
    return bError ? false : true;
}

/* 0x00559020 */
bool clDataSerialize::fn_bWrite(const clDataList *po_List, clDataBin *po_Dest)
{
    po_Dest->clear();
    return fn_bWriteList(po_List, po_Dest);
}

/* 0x00559050 */
bool clDataSerialize::fn_bWriteList(const clDataList *po_List, clDataBin *po_Dest)
{
    bool bError = false;
    clDataList::const_iterator oEnd = po_List->end();
    clDataList::const_iterator oIt = po_List->begin();

    while (!bError && oIt != oEnd)
    {
        if ((*oIt)->m_iType == clData::C_iList)
        {
            po_Dest->push_back(m_cOpen);
            bError = !fn_bWriteList((const clDataList *)(*oIt), po_Dest);
            po_Dest->push_back(m_cClose);
            oIt++;
        }
        else if ((*oIt)->m_iType == clData::C_iText)
        {
            bError = !fn_bWriteText((const clDataStr *)(*oIt), po_Dest);
            oIt++;
        }
        else if ((*oIt)->m_iType == clData::C_iLong)
        {
            bError = !fn_bWriteLong((const clDataLong *)(*oIt), po_Dest);
            oIt++;
        }
        else if ((*oIt)->m_iType == clData::C_iBytes)
        {
            bError = !fn_bWriteBytes((const clDataBin *)(*oIt), po_Dest);
            oIt++;
        }
        else
        {
            bError = true;
        }
    }
    return bError ? false : true;
}

/* 0x00559150 */
bool clDataSerialize::fn_bWriteText(const clDataStr *po_Text, clDataBin *po_Dest)
{
    po_Dest->push_back(m_cText);
    po_Dest->insert(po_Dest->end(), po_Text->begin(), po_Text->end());
    po_Dest->push_back(0);
    return true;
}

/* 0x00559230 */
bool clDataSerialize::fn_bWriteLong(const clDataLong *po_Long, clDataBin *po_Dest)
{
    po_Dest->push_back(m_cLong);
    for (unsigned int uiByte = 0; uiByte < sizeof(po_Long->m_ulNetValue); uiByte++)
        po_Dest->push_back(po_Long->fn_cUnknownInlinedNetByte(uiByte));
    return true;
}

/* 0x00559370 */
bool clDataSerialize::fn_bWriteBytes(const clDataBin *po_Data, clDataBin *po_Dest)
{
    bool bError = false;

    if (po_Data->size() <= 0xFFFFFFFF)
    {
        unsigned long ulSize = htonl(po_Data->size());

        po_Dest->push_back(m_cBytes);
        po_Dest->push_back((char)((unsigned char *)&ulSize)[0]);
        po_Dest->push_back((char)((unsigned char *)&ulSize)[1]);
        po_Dest->push_back((char)((unsigned char *)&ulSize)[2]);
        po_Dest->push_back((char)((unsigned char *)&ulSize)[3]);
        po_Dest->insert(po_Dest->end(), po_Data->begin(), po_Data->end());
    }
    else
        bError = true;
    return bError ? false : true;
}

#include "NET/netgamedatainl.hpp"
