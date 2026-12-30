#include "NET/netgamedb.hpp"
#include "NET/netgamehostlists.hpp"
#include "NET/netgamelog.hpp"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <iostream>
#include "NET/netsession.h"

extern clTraces *NET_g_poTraces;

/* 0x00562BA0 */
clExpectedPlayer::clExpectedPlayer(const char *szName)
{
    strcpy(m_a16_cName, szName);
    m_iUnknown14 = 0;
}

/* 0x00562BE0 */
bool clExpectedPlayers::fn_bIsExpected(const char *szName)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (strcmp((*oIt)->m_a16_cName, szName) == 0)
            return true;
    }
    return false;
}

/* 0x00562C40 */
clDBResult::clDBResult(void)
{
    m_iValue3 = 0;
    m_iValue0 = 0;
    m_uiNbRows = 0;
    m_iValue2 = 0;
    m_poColumns = NULL;
    m_poRows = NULL;
}

/* 0x00562C70 */
clDBResult::clDBResult(const clDBResult *po_Result)
{
    m_iValue3 = po_Result->m_iValue3;
    m_iValue0 = po_Result->m_iValue0;
    m_uiNbRows = po_Result->m_uiNbRows;
    m_iValue2 = po_Result->m_iValue2;
    m_poColumns = new clDataList(po_Result->m_poColumns);
    m_poRows = new clDataList(po_Result->m_poRows);
}

/* 0x00562D40 */
clDBResult::~clDBResult()
{
    delete m_poColumns;
    delete m_poRows;
}

/* 0x00562D60 */
clData *clDBResult::fn_poGetRow(unsigned int uiIndex)
{
    return m_poRows->fn_poGetData(uiIndex);
}

/* 0x00562D70 */
int clDBResult::fn_iRead(clDataList *po_Data)
{
    delete m_poColumns;
    delete m_poRows;
    m_poColumns = new clDataList;
    m_poRows = new clDataList;
    if (!po_Data->fn_bGetInt(&m_iValue0, 0))
        return 0;
    if (!po_Data->fn_bGetInt((int *)&m_uiNbRows, 1))
        return 0;
    if (!po_Data->fn_bGetInt(&m_iValue2, 2))
        return 0;
    if (!po_Data->fn_bGetInt(&m_iValue3, 3))
        return 0;
    if (!po_Data->fn_bGetInt(&m_iValue4, 4))
        return 0;
    if (!po_Data->fn_bGetList(m_poColumns, 5))
        return 0;
    if (!po_Data->fn_bGetList(m_poRows, 6))
        return 0;
    return 1;
}

/* 0x00562F80 */
clDBQuery::clDBQuery(void)
{
    m_szText = NULL;
    m_poValues = NULL;
    m_iValue1 = 0;
}

/* 0x00562FB0 */
clDBQuery::~clDBQuery()
{
    if (m_szText)
        NET_fn_vFree(m_szText);
    delete m_poValues;
}

/* 0x00562FD0 */
int clDBQuery::fn_iAddText(const char *szText, ...)
{
    va_list pArgs;
    int     iSize = strlen(szText);
    int     iOldSize = 0;
    int     iNb;
    int     iPos;

    if (m_szText)
        iOldSize = strlen(m_szText);
    if (iSize == 0)
        return 0;
    if (m_szText)
    {
        char *szOld = (char *)NET_fn_p_vMalloc(iOldSize + 1);

        strcpy(szOld, m_szText);
        NET_fn_vFree(m_szText);
        m_szText = (char *)NET_fn_p_vMalloc(iSize + iOldSize + 1);
        strcpy(m_szText, szOld);
        NET_fn_vFree(szOld);
    }
    else
        m_szText = (char *)NET_fn_p_vMalloc(iSize + iOldSize + 1);
    if (iOldSize == 0)
        m_szText[0] = 0;
    strncat(m_szText, szText, iSize + 1);
    for (iPos = 0, iNb = 0; iPos < iSize; iPos++)
    {
        if (szText[iPos] == '?')
            iNb++;
    }
    va_start(pArgs, szText);
    for (; iNb > 0; iNb--)
    {
        void *p_vData = va_arg(pArgs, void *);
        int   iType = va_arg(pArgs, int);
        int   iSqlType = va_arg(pArgs, int);
        int   iLength = va_arg(pArgs, int);
        int   iMax = va_arg(pArgs, int);

        if (m_poValues == NULL)
            m_poValues = new clDataList;
        m_poValues->fn_vAddNumber(iType);
        m_poValues->fn_vAddNumber(iSqlType);
        m_poValues->fn_vAddNumber(iLength);
        m_poValues->fn_vAddNumber(iMax);
        m_poValues->fn_vAddBytes(p_vData, iLength);
    }
    va_end(pArgs);
    return 1;
}

/* 0x005631B0 */
clDataList *clDBQuery::fn_poGetData(void)
{
    if (m_szText == NULL)
        return NULL;

    int         iSize = strlen(m_szText);
    clDataList *po_List = new clDataList;

    po_List->fn_vAddNumber(iSize);
    po_List->fn_vAddNumber(m_iValue1);
    po_List->fn_vAddBytes(m_szText, iSize);
    if (m_poValues)
        po_List->fn_vAddList(m_poValues);
    return po_List;
}

/* 0x00563270 */
void clDBQuery::fn_vTrace(int iId)
{
    char    a16_cDigits[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f' };
    tString oText;
    char    a20_cId[20];

    sprintf(a20_cId, "%d : ", iId);
    oText = tString(a20_cId) + tString(m_szText) + " - Params = ";
    if (m_poValues == NULL)
        oText += "NONE";
    else
    {
        int iType = 0;
        int iSize = 0;
        int iNb = m_poValues->fv_iGetNbElements() / 5U;

        for (int iValue = 0; iValue < iNb; iValue++)
        {
            m_poValues->fn_bGetInt(&iSize, iValue * 5 + 2);
            m_poValues->fn_bGetInt(&iType, iValue * 5);

            unsigned char *p_ucData = (unsigned char *)NET_fn_p_vMalloc(iSize + 1);
            char          *szValue;

            memset(p_ucData, 0, iSize + 1);
            m_poValues->fn_bGetBytes(p_ucData, iSize, iValue * 5 + 4);
            switch (iType)
            {
            case 4:
                szValue = (char *)NET_fn_p_vMalloc(11);
                sprintf(szValue, "%d", *(int *)p_ucData);
                break;
            case 7:
                szValue = (char *)NET_fn_p_vMalloc(65);
                sprintf(szValue, "%f", *(float *)p_ucData);
                break;
            case -2:
            {
                int iByte;

                szValue = (char *)NET_fn_p_vMalloc(iSize * 2 + 3);
                strcpy(szValue, "0x");
                szValue[2] = a16_cDigits[p_ucData[0] >> 4];
                szValue[3] = a16_cDigits[p_ucData[0] % 16];
                for (iByte = 1; iByte < iSize; iByte++)
                {
                    szValue[iByte * 2 + 2] = a16_cDigits[p_ucData[iByte] >> 4];
                    szValue[iByte * 2 + 3] = a16_cDigits[p_ucData[iByte] % 16];
                }
                szValue[iByte * 2 + 2] = 0;
                break;
            }
            default:
                szValue = (char *)NET_fn_p_vMalloc(iSize + 1);
                memset(szValue, 0, iSize + 1);
                memcpy(szValue, p_ucData, iSize);
                break;
            }
            oText += " [" + tString(szValue) + "] ";
            NET_fn_vFree(szValue);
            NET_fn_vFree(p_ucData);
        }
    }
    NET_g_poTraces->fn_bTraceText(0, "printQuery()", "PLAYER", "DEBUG", oText.c_str());
}
