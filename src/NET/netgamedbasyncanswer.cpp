#define WIN32_LEAN_AND_MEAN
#include <exception>
#include "NET/netgamedb.hpp"
#include "NET/netgamelog.hpp"
#include <stdio.h>
#include <iostream>

extern clTraces *NET_g_poTraces;

/* 0x00563E50 */
clSimpleResultSet::clSimpleResultSet(int iId, const clDBResult *po_Result)
{
    m_iId = iId;
    m_poResult = new clDBResult(po_Result);
}

/* 0x00563EE0 */
clSimpleResultSet::~clSimpleResultSet()
{
    delete m_poResult;
}

/* 0x00563F00 */
clAsyncDBQuery::clAsyncDBQuery(void)
{
    m_iState = 0;
    m_ucMode = 1;
    m_iValue24 = 1;
}

/* 0x00563F80 */
int clAsyncDBQuery::fn_iUpdate(clBaseList *po_Bases, clDBResult *po_Result)
{
    if (m_iState == 0)
    {
        clDataList    oList;
        unsigned char ucMode = po_Bases->fn_ucGetState();

        if (ucMode >= 3 && ucMode <= 4)
            return -1;

        clDataList *po_Text = fn_poGetData();

        if (po_Text == NULL)
        {
            m_iState = -1;
            return 1;
        }
        oList.fn_vAddList(po_Text);
        m_iId = po_Bases->fn_iSend(m_ucMode, 0x6F, &oList);
        fn_vTrace(m_iId);
        delete po_Text;
        if (m_ucMode == 2)
            return 1;
        fn_vSetTime();
        m_iState = 1;
    }
    if (m_iState == 1)
    {
        clDataList    oAnswer;
        unsigned char ucType;

        if (po_Bases->fn_bGetAnswer(m_iId, &ucType, &oAnswer))
        {
            if (ucType == 0x26)
            {
                if (po_Result == NULL)
                {
                    m_iState = -1;
                    return -1;
                }
                po_Result->fn_iRead(&oAnswer);
                m_iState = -1;
                return 1;
            }
            printf("Query failed\n");
            m_iState = -1;
            return -1;
        }
        if (fn_iGetIdleTime() > 120)
        {
            NET_g_poTraces->fn_bTraceText(5, "DATABASE", "DATABASE", "COMMENTS", "Query timed out");
            m_iState = -1;
            return -2;
        }
    }
    return 0;
}
