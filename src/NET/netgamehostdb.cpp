#include "NET/netgamehost.hpp"
#include "NET/netsession.h"

/* 0x0055F6D0 */
bool clGameModule::fn_bUpdateBases(void)
{
    if (m_poBases == NULL)
        return false;
    m_poBases->fn_bUpdate();
    m_poBases->fn_bReceive();
    if (!fn_bUpdateScoreQueries())
        return false;
    return fn_bUpdateProcQueries();
}

/* 0x0055F710 */
bool clGameModule::fn_bUpdateProcQueries(void)
{
    clPointerList<clAsyncDBQuery *>::iterator oIt = m_oProcQueries.begin();

    while (oIt != m_oProcQueries.end())
    {
        clDBResult oResult;

        switch ((*oIt)->fn_iUpdate(m_poBases, &oResult))
        {
        case -1:
            oIt = m_oProcQueries.erase(oIt);
            break;
        case -2:
            m_poBases->fn_vSetState(4);
            oIt = m_oProcQueries.erase(oIt);
            break;
        case 1:
            fn_bAddResult(new clSimpleResultSet((*oIt)->fn_iGetQuery(), &oResult));
            oIt = m_oProcQueries.erase(oIt);
            break;
        case 0:
            ++oIt;
            break;
        default:
            ++oIt;
            break;
        }
    }
    return true;
}

/* 0x0055F870 */
bool clGameModule::fn_bUpdateScoreQueries(void)
{
    char  szName[16];
    int   iSize;
    int   iPlayer;
    char *p_cData;

    if (m_poScores == NULL)
        return false;
    while ((p_cData = m_poScores->fn_p_cGetFinishedPlayer(szName, &iSize)) != NULL)
    {
        fn_bAddQuery(m_poValues->fn_poNewSetQuery(m_poBases, 0, szName, p_cData));
        NET_fn_vFree(p_cData);
    }

    clPointerList<clAsyncDBQuery *>::iterator oIt = m_oQueries.begin();

    while (oIt != m_oQueries.end())
    {
        clDBResult oResult;

        if ((*oIt)->m_ucMode == 2)
        {
            (*oIt)->fn_iUpdate(m_poBases, &oResult);
            oIt = m_oQueries.erase(oIt);
        }
        else
        {
            iPlayer = ((clGetInfoQuery *)*oIt)->fn_iGetPlayer();
            switch ((*oIt)->fn_iUpdate(m_poBases, &oResult))
            {
            case -1:
                p_cData = m_poValues->m_poGet->fn_p_cGetData(&iSize);
                oIt = m_oQueries.erase(oIt);
                break;
            case -2:
                p_cData = m_poValues->m_poGet->fn_p_cGetData(&iSize);
                m_poBases->fn_vSetState(4);
                oIt = m_oQueries.erase(oIt);
                break;
            case 1:
                if (oResult.m_uiNbRows > 0)
                {
                    clData *po_Row = oResult.fn_poGetRow(0);

                    m_poValues->m_poSet->fn_vReadRow((clDataList *)po_Row, szName);
                    p_cData = m_poValues->m_poSet->fn_p_cGetData(&iSize);
                }
                else
                    p_cData = m_poValues->m_poGet->fn_p_cGetData(&iSize);
                oIt = m_oQueries.erase(oIt);
                break;
            case 0:
                ++oIt;
                break;
            default:
                ++oIt;
                break;
            }
            if (p_cData)
            {
                printf("Player:ID: %d SIZE=%d\n", iPlayer, iSize);
                m_poScores->fn_bSetScore(iPlayer, iPlayer, p_cData, iSize);
                fn_bSendPlayerInfos(iPlayer, iPlayer);
                fn_vAddMessage(0, NET_eEvent_PlayerInfos, (char *)&iPlayer, sizeof(unsigned short));
                NET_fn_vFree(p_cData);
                p_cData = NULL;
            }
        }
    }
    return true;
}
