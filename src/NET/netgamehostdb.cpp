#include "NET/netgamehost.hpp"

/* 0x0055F6D0 */
bool clGameModule::fn_bUpdateBases(void)
{
    if (m_poBases == NULL)
        return false;
    m_poBases->fn_vUpdate();
    m_poBases->fn_vReceive();
    fn_vUpdateScoreQueries();
    return true;
}

/* 0x0055F870 */
void clGameModule::fn_vUpdateScoreQueries(void)
{
    char  szName[16];
    int   iSize;
    char *p_cData;

    while ((p_cData = m_poScores->fn_p_cGetFinishedPlayer(szName, &iSize)) != NULL)
    {
        fn_bAddQuery(m_poValues->fn_poNewSetQuery(szName, p_cData, iSize));
        NET_fn_vFree(p_cData);
    }

    clPointerList<clAsyncDBQuery *>::iterator oIt = m_oQueries.begin();

    while (oIt != m_oQueries.end())
    {
        clDBResult oResult;
        bool       bAnswer = (*oIt)->m_bAnswer;
        int        iAnswer = (*oIt)->fn_iUpdate(m_poBases, &oResult);

        if (bAnswer)
        {
            int iPlayer = ((clGetInfoQuery *)*oIt)->m_iPlayer;

            if (iAnswer == 0)
            {
                ++oIt;
                continue;
            }
            if (iAnswer == -2)
                m_poBases->fn_vSetState(NET_eBase_Lost);

            clDataList *po_Row = iAnswer == 1 ? oResult.fn_poGetRow(0) : NULL;

            /* without an answer the player gets the default values */
            if (po_Row)
            {
                m_poValues->m_poSet->fn_vReadRow(po_Row);
                p_cData = m_poValues->m_poSet->fn_p_cGetData(&iSize);
            }
            else
                p_cData = m_poValues->m_poGet->fn_p_cGetData(&iSize);
            m_poScores->fn_bSetScore(iPlayer, iPlayer, p_cData, iSize);
            fn_bSendPlayerInfos(iPlayer, iPlayer);
            unsigned short uwPlayer = (unsigned short)iPlayer;

            fn_vAddMessage(0, NET_eEvent_PlayerInfos, (char *)&uwPlayer, sizeof(uwPlayer));
            NET_fn_vFree(p_cData);
        }
        oIt = m_oQueries.erase(oIt);
    }
}
