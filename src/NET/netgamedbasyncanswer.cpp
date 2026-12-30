#include "NET/netgamedb.hpp"
#include "NET/netgamelog.hpp"
#include "NET/netgamesocket.h"

extern clTraces *NET_g_poTraces;

/* 0x00563F00 */
clAsyncDBQuery::clAsyncDBQuery(void)
{
    m_iState = NET_eQuery_New;
    m_bAnswer = true;
}

/* 0x00563F80 */
/* 1: done, 0: no answer yet, -1: failed, -2: no answer in time */
int clAsyncDBQuery::fn_iUpdate(clBaseList *po_Bases, clDBResult *po_Result)
{
    if (m_iState == NET_eQuery_New)
    {
        clDataList oList;
        clDataList oQuery;

        if (po_Bases->fn_ucGetState() != NET_eBase_Main && po_Bases->fn_ucGetState() != NET_eBase_Backup)
            return -1;
        if (m_oText.empty())
        {
            m_iState = NET_eQuery_Done;
            return 1;
        }
        fn_vGetData(&oQuery);
        oList.fn_vAddList(&oQuery);
        m_iId = po_Bases->fn_iSend(m_bAnswer, NET_eGS_SQLQUERY, &oList);
        fn_vTrace(m_iId);
        if (!m_bAnswer)
            return 1;
        m_iTime = time(NULL);
        m_iState = NET_eQuery_Sent;
    }
    if (m_iState == NET_eQuery_Sent)
    {
        clDataList    oAnswer;
        unsigned char ucType;

        if (po_Bases->fn_bGetAnswer(m_iId, &ucType, &oAnswer))
        {
            m_iState = NET_eQuery_Done;
            if (ucType == NET_eGS_GSSUCCESS)
            {
                po_Result->fn_bRead(&oAnswer);
                return 1;
            }
            NET_fn_vPrintDebug("Query failed\n");
            return -1;
        }
        if (time(NULL) - m_iTime > 120)
        {
            NET_g_poTraces->fn_bTraceText(5, "DATABASE", "DATABASE", "COMMENTS", "Query timed out");
            m_iState = NET_eQuery_Done;
            return -2;
        }
    }
    return 0;
}
