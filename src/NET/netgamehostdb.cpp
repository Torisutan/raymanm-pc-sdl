#include "NET/netgamehost.hpp"
#include "NET/netsession.h"

/* 0x0055F6D0 */
bool clGameModule::fn_bUpdateBases(void)
{
    if (m_poBases == NULL)
        return false;
    m_poBases->FUN_005622C0();
    m_poBases->FUN_00562440();
    if (!fn_bUpdateScoreQueries())
        return false;
    return fn_bUpdateProcQueries() ? true : false;
}

/* 0x0055F710 */
bool clGameModule::fn_bUpdateProcQueries(void)
{
    clPointerList<clAsyncDBQuery *>::iterator oIt = m_oProcQueries.begin();

    while (oIt != m_oProcQueries.end())
    {
        CUnknown00562C40 oResult;

        switch ((*oIt)->FUN_00563F80(m_poBases, &oResult))
        {
        case -1:
            oIt = m_oProcQueries.erase(oIt);
            break;
        case -2:
            m_poBases->FUN_00562430(4);
            oIt = m_oProcQueries.erase(oIt);
            break;
        case 1:
            fn_bAddResult(new clSimpleResultSet((*oIt)->fn_iUnknownInlinedId(), &oResult));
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
    m_poScores->FUN_00402EA0();
    while ((p_cData = m_poScores->fn_p_cGetFinishedPlayer(szName, &iSize)) != NULL)
    {
        fn_bAddQuery(m_poValues->FUN_00560E70(m_poBases, 0, szName, p_cData));
        NET_fn_vFree(p_cData);
    }

    clPointerList<clAsyncDBQuery *>::iterator oIt = m_oQueries.begin();

    while (oIt != m_oQueries.end())
    {
        CUnknown00562C40 oResult;

        if ((*oIt)->m_ucMode == 2)
        {
            (*oIt)->FUN_00563F80(m_poBases, &oResult);
            oIt = m_oQueries.erase(oIt);
        }
        else
        {
            iPlayer = ((CUnknown00563D40 *)*oIt)->fn_iUnknownInlinedPlayer();
            switch ((*oIt)->FUN_00563F80(m_poBases, &oResult))
            {
            case -1:
                p_cData = m_poValues->m_poGet->FUN_005648D0(&iSize);
                oIt = m_oQueries.erase(oIt);
                break;
            case -2:
                p_cData = m_poValues->m_poGet->FUN_005648D0(&iSize);
                m_poBases->FUN_00562430(4);
                oIt = m_oQueries.erase(oIt);
                break;
            case 1:
                if (oResult.m_uiUnknown8 > 0)
                {
                    clData *po_Row = oResult.FUN_00562D60(0);

                    m_poValues->m_poSet->FUN_005646D0((clDataList *)po_Row, szName);
                    p_cData = m_poValues->m_poSet->FUN_005648D0(&iSize);
                }
                else
                    p_cData = m_poValues->m_poGet->FUN_005648D0(&iSize);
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
                fn_vAddMessage(0, 0xEF, (char *)&iPlayer, sizeof(unsigned short));
                NET_fn_vFree(p_cData);
                p_cData = NULL;
            }
        }
    }
    return true;
}
