#include "NET/netgamedb.hpp"
#include <SDL3/SDL_stdinc.h>
#include <stdlib.h>
#include <string.h>
#include "NET/netsession.h"

/* 0x00564300 */
clField::clField(const char *szName, int iType, int iSize)
{
    SDL_strlcpy(m_a32_cName, szName, sizeof(m_a32_cName));
    m_iType = iType;
    m_p_cData = (char *)NET_fn_p_vMalloc(iSize);
    m_iSize = iSize;
}

/* 0x00564370 */
clField::~clField()
{
    NET_fn_vFree(m_p_cData);
}

/* 0x005643D0 */
void clField::fn_vSet(const void *p_vData, int iSize)
{
    memset(m_p_cData, 0, m_iSize);
    memcpy(m_p_cData, p_vData, iSize < m_iSize ? iSize : m_iSize);
}

/* a number as text */
void clField::fn_vSetNumber(const char *szValue)
{
    int   iValue = atoi(szValue);
    float fValue = atof(szValue);

    if (m_iType == NET_eField_Long)
        fn_vSet(&iValue, sizeof(iValue));
    else
        fn_vSet(&fValue, sizeof(fValue));
}

/* 0x00564990 */
/* bytes as numbers with '-' between them */
void clField::fn_vSetBytes(const char *szValue)
{
    memset(m_p_cData, 0, m_iSize);
    for (int iByte = 0; iByte < m_iSize && szValue; iByte++)
    {
        szValue += strspn(szValue, "-");
        m_p_cData[iByte] = atoi(szValue);
        szValue = strchr(szValue, '-');
    }
}

/* 0x00564420 */
clFieldList::clFieldList(const char *szSetProc, const char *szGetProc)
{
    SDL_strlcpy(m_a30_cSetProc, szSetProc, sizeof(m_a30_cSetProc));
    SDL_strlcpy(m_a30_cGetProc, szGetProc, sizeof(m_a30_cGetProc));
}

/* 0x00564560 */
void clFieldList::fn_vAdd(const char *szName, int iType, const char *szValue, int iSize)
{
    bool     bNumber = iType == NET_eField_Long || iType == NET_eField_Float;
    clField *po_Field = new clField(szName, iType, bNumber ? 4 : iSize);

    if (bNumber)
        po_Field->fn_vSetNumber(szValue);
    else if (iType == NET_eField_Bin)
        po_Field->fn_vSetBytes(szValue);
    else
        po_Field->fn_vSet(szValue, strlen(szValue));
    push_back(po_Field);
}

/* 0x005646D0 */
void clFieldList::fn_vReadRow(clDataList *po_Row)
{
    int iPos = 1;       /* 0 is the player's name */

    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        clDataBin oData;
        char      szText[32] = "";

        if ((*oIt)->m_iType == NET_eField_Long || (*oIt)->m_iType == NET_eField_Float)
        {
            po_Row->fn_bGetBytesCut(szText, iPos, sizeof(szText) - 1);
            (*oIt)->fn_vSetNumber(szText);
        }
        else
        {
            po_Row->fn_bGetDataBin(&oData, iPos);
            (*oIt)->fn_vSet(oData.data(), oData.size());
        }
        iPos++;
    }
}

/* 0x005648D0 */
/* the values one behind the other */
char *clFieldList::fn_p_cGetData(int *p_iSize)
{
    char    *p_cData;
    iterator oIt;
    int      iSize = 0;

    for (oIt = begin(); oIt != end(); ++oIt)
        iSize += (*oIt)->m_iSize;
    p_cData = (char *)NET_fn_p_vMalloc(iSize);
    *p_iSize = iSize;
    iSize = 0;
    for (oIt = begin(); oIt != end(); ++oIt)
    {
        memcpy(p_cData + iSize, (*oIt)->m_p_cData, (*oIt)->m_iSize);
        iSize += (*oIt)->m_iSize;
    }
    return p_cData;
}

/* 0x00564950 */
void clFieldList::fn_vSetData(const char *p_cData, int iSize)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        int iFieldSize = iSize < (*oIt)->m_iSize ? iSize : (*oIt)->m_iSize;

        (*oIt)->fn_vSet(p_cData, iFieldSize);
        p_cData += iFieldSize;
        iSize -= iFieldSize;
    }
}
