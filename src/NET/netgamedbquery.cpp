#include "NET/netgamedb.hpp"
#include "NET/netgamehostlists.hpp"
#include "NET/netgamelog.hpp"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

extern clTraces *NET_g_poTraces;

/* 0x00562BA0 */
clExpectedPlayer::clExpectedPlayer(const char *szName)
{
    strcpy(m_a16_cName, szName);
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
    m_iValue0 = 0;
    m_uiNbRows = 0;
    m_iValue2 = 0;
    m_iValue3 = 0;
    m_iValue4 = 0;
}

/* 0x00562D60 */
clDataList *clDBResult::fn_poGetRow(unsigned int uiIndex)
{
    clData *po_Row = m_oRows.fn_poGetData(uiIndex);

    return po_Row && po_Row->m_iType == clData::C_iList ? (clDataList *)po_Row : NULL;
}

/* 0x00562D70 */
bool clDBResult::fn_bRead(clDataList *po_Data)
{
    return po_Data->fn_bGetInt(&m_iValue0, 0)
        && po_Data->fn_bGetInt((int *)&m_uiNbRows, 1)
        && po_Data->fn_bGetInt(&m_iValue2, 2)
        && po_Data->fn_bGetInt(&m_iValue3, 3)
        && po_Data->fn_bGetInt(&m_iValue4, 4)
        && po_Data->fn_bGetList(&m_oColumns, 5)
        && po_Data->fn_bGetList(&m_oRows, 6);
}

/* 0x00562FD0 */
/* each '?' in the text stands for a value: data, type in C, type in SQL, size and largest size */
void clDBQuery::fn_vAddText(const char *szText, ...)
{
    va_list pArgs;

    m_oText += szText;
    va_start(pArgs, szText);
    for (const char *sz = strchr(szText, '?'); sz; sz = strchr(sz + 1, '?'))
    {
        void *p_vData = va_arg(pArgs, void *);
        int   iType = va_arg(pArgs, int);
        int   iSqlType = va_arg(pArgs, int);
        int   iSize = va_arg(pArgs, int);
        int   iMaxSize = va_arg(pArgs, int);

        m_oValues.fn_vAddNumber(iType);
        m_oValues.fn_vAddNumber(iSqlType);
        m_oValues.fn_vAddNumber(iSize);
        m_oValues.fn_vAddNumber(iMaxSize);
        m_oValues.fn_vAddBytes(p_vData, iSize);
    }
    va_end(pArgs);
}

/* 0x005631B0 */
void clDBQuery::fn_vGetData(clDataList *po_Data)
{
    po_Data->fn_vAddNumber(m_oText.size());
    po_Data->fn_vAddNumber(0);
    po_Data->fn_vAddBytes(m_oText.c_str(), m_oText.size());
    if (!m_oValues.empty())
        po_Data->fn_vAddList(&m_oValues);
}

/* 0x00563270 */
void clDBQuery::fn_vTrace(int iId)
{
    char    szText[64];
    tString oText;

    sprintf(szText, "%d : ", iId);
    oText = tString(szText) + m_oText + " - Params = ";
    if (m_oValues.empty())
        oText += "NONE";
    for (unsigned int uiValue = 0; uiValue < m_oValues.size(); uiValue += 5)
    {
        int       iType = 0;
        clDataBin oData;

        m_oValues.fn_bGetInt(&iType, uiValue);
        m_oValues.fn_bGetDataBin(&oData, uiValue + 4);
        oText += " [";
        switch (iType)
        {
        case NET_eC_Long:
            sprintf(szText, "%d", *(int *)oData.data());
            oText += szText;
            break;
        case NET_eC_Float:
            sprintf(szText, "%f", *(float *)oData.data());
            oText += szText;
            break;
        case NET_eC_Binary:
            oText += "0x";
            for (unsigned int uiByte = 0; uiByte < oData.size(); uiByte++)
            {
                sprintf(szText, "%02x", (unsigned char)oData[uiByte]);
                oText += szText;
            }
            break;
        default:
            oText += tString(oData.begin(), oData.end());
            break;
        }
        oText += "] ";
    }
    NET_g_poTraces->fn_bTraceText(0, "printQuery()", "PLAYER", "DEBUG", oText.c_str());
}
