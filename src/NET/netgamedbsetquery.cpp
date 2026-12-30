#include "NET/netgamedb.hpp"
#include <stdio.h>
#include <string.h>

/* 0x00562130 */
clBaseList::clBaseList(void)
{
    strcpy(m_a33_cName, "");
    m_ucMode = 3;
    m_poMain = NULL;
    m_poBackup = NULL;
    m_iDelay = 10;
}

/* 0x00563BA0 */
clSetInfoQuery::clSetInfoQuery(const char *szPlayer, clFieldList *po_Fields)
{
    if (strcmp(po_Fields->m_a30_cSetProc, "") != 0)
    {
        char szText[1024];

        m_ucMode = 2;
        sprintf(szText, "{call %s(", po_Fields->m_a30_cSetProc);
        fn_iAddText(szText);
        fn_iAddText("?", szPlayer, 1, 1, strlen(szPlayer), 16);
        for (clFieldList::iterator oIt = po_Fields->begin(); oIt != po_Fields->end(); ++oIt)
        {
            switch ((*oIt)->m_iType)
            {
            case 1:
                fn_iAddText(", ?", (*oIt)->m_p_cData, 4, 4, 4, 0);
                break;
            case 2:
                fn_iAddText(", ?", (*oIt)->m_p_cData, 7, 6, 4, 0);
                break;
            case 3:
                fn_iAddText(", ?", (*oIt)->m_p_cData, 1, 12, strlen((*oIt)->m_p_cData), (*oIt)->m_iSize);
                break;
            case 4:
                fn_iAddText(", ?", (*oIt)->m_p_cData, -2, -3, (*oIt)->m_iSize, (*oIt)->m_iSize);
                break;
            }
        }
        fn_iAddText(")}");
    }
}

/* 0x00563D40 */
clGetInfoQuery::clGetInfoQuery(int iPlayer, const char *szPlayer, clFieldList *po_Fields)
{
    if (strcmp(po_Fields->m_a30_cGetProc, "") != 0)
    {
        char szText[1024];

        m_iPlayer = iPlayer;
        m_ucMode = 1;
        sprintf(szText, "{call %s(?)}", po_Fields->m_a30_cGetProc);
        fn_iAddText(szText, szPlayer, 1, 1, strlen(szPlayer), 16);
    }
}
