#include "NET/netgamehostlists.hpp"
#include <string.h>
#include <time.h>
#include "NET/netsession.h"

/* 0x00560F60 */
clScore::clScore(unsigned short uwId, const char *p_cData, int iSize)
{
    m_uwId = uwId;
    if (p_cData)
    {
        m_p_cData = (char *)NET_fn_p_vMalloc(iSize);
        memcpy(m_p_cData, p_cData, iSize);
        m_iSize = iSize;
    }
    else
    {
        m_p_cData = NULL;
        m_iSize = 0;
    }
}

clScore::~clScore()
{
    if (m_p_cData)
        NET_fn_vFree(m_p_cData);
}

/* 0x00560FD0 */
void clScore::fn_vSet(const char *p_cData, int iSize)
{
    if (iSize == m_iSize)
    {
        if (iSize == 0)
        {
            if (m_p_cData)
            {
                NET_fn_vFree(m_p_cData);
                m_p_cData = NULL;
            }
        }
        else
            memcpy(m_p_cData, p_cData, iSize);
        return;
    }
    NET_fn_vFree(m_p_cData);
    if (iSize == 0)
    {
        m_p_cData = NULL;
        m_iSize = 0;
    }
    m_p_cData = (char *)NET_fn_p_vMalloc(iSize);
    memcpy(m_p_cData, p_cData, iSize);
    m_iSize = iSize;
}

/* 0x00561060 */
clPlayerInfo::clPlayerInfo(unsigned short uwId, const char *szName)
{
    m_uwId = uwId;
    strcpy(m_a16_cName, szName);
    m_iTime = 0;
}

/* 0x005611A0 */
bool clPlayerInfo::fn_bSetScore(unsigned short uwId, const char *p_cData, int iSize)
{
    bool bFound = false;

    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId || uwId == 0)
        {
            (*oIt)->fn_vSet(p_cData, iSize);
            bFound = true;
        }
    }
    if (!bFound)
        push_back(new clScore(uwId, p_cData, iSize));
    return true;
}

/* 0x00561240 */
bool clPlayerInfo::fn_bRemoveScore(unsigned short uwId)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId)
        {
            erase(oIt);
            return true;
        }
    }
    return false;
}

/* 0x00561280 */
char *clPlayerInfo::fn_p_cGetAgreedScore(int *p_iSize)
{
    char    *p_cData = NULL;
    iterator oIt;

    for (oIt = begin(); oIt != end(); ++oIt)
    {
        if (p_cData == NULL && m_uwId != (*oIt)->m_uwId)
            p_cData = (*oIt)->m_p_cData;
    }
    if (p_cData == NULL && begin() != end())
        p_cData = (*begin())->m_p_cData;
    if (p_cData)
    {
        bool bSame = true;

        for (oIt = begin(); oIt != end(); ++oIt)
        {
            bSame &= memcmp(p_cData, (*oIt)->m_p_cData, (*oIt)->m_iSize) == 0;
            *p_iSize = (*oIt)->m_iSize;
        }
        if (bSame)
        {
            char *p_cCopy = (char *)NET_fn_p_vMalloc(*p_iSize);

            memcpy(p_cCopy, p_cData, *p_iSize);
            return p_cCopy;
        }
    }
    return NULL;
}

/* 0x00561340 */
clScoreList::clScoreList(void)
{
    m_iNb = 0;
}

/* 0x005614A0 */
bool clScoreList::fn_bAddPlayer(unsigned short uwId, const char *szName)
{
    clPlayerInfo *po_Info = fn_poFindPlayer(uwId);

    if (po_Info == NULL)
    {
        po_Info = new clPlayerInfo(uwId, szName);
        push_back(po_Info);
        m_iNb++;
        FUN_00402EA0();
        return true;
    }
    return false;
}

/* 0x00561530 */
bool clScoreList::fn_bPlayerLeft(unsigned short uwId)
{
    clPlayerInfo *po_Info = fn_poFindPlayer(uwId);

    if (po_Info)
    {
        m_iNb--;
        if (m_iNb)
            po_Info->m_iTime = time(NULL) + 2;
        else
            po_Info->m_iTime = time(NULL);
        for (iterator oIt = begin(); oIt != end(); ++oIt)
        {
            if ((*oIt)->m_uwId != uwId)
                (*oIt)->fn_bRemoveScore(uwId);
        }
        FUN_00402EA0();
        return true;
    }
    return false;
}

/* 0x005615B0 */
bool clScoreList::fn_bSetScore(unsigned short uwPlayer, unsigned short uwId, const char *p_cData, int iSize)
{
    clPlayerInfo *po_Info = fn_poFindPlayer(uwPlayer);

    if (po_Info)
        return po_Info->fn_bSetScore(uwId, p_cData, iSize);
    return false;
}

/* 0x005615E0 */
bool clScoreList::fn_bEmpty(void)
{
    iterator oIt = begin();

    while (oIt != end())
        oIt = erase(oIt);
    return true;
}

/* 0x00561610 */
char *clScoreList::fn_p_cGetFinishedPlayer(char *szName, int *p_iSize)
{
    iterator oIt = begin();
    int      iTime = time(NULL);

    for (; oIt != end(); ++oIt)
    {
        if ((*oIt)->m_iTime != 0 && (*oIt)->m_iTime < iTime)
        {
            strcpy(szName, (*oIt)->m_a16_cName);

            char *p_cData = (*oIt)->fn_p_cGetAgreedScore(p_iSize);

            erase(oIt);
            return p_cData;
        }
    }
    return NULL;
}

/* 0x00561690 */
char *clScoreList::fn_p_cGetScore(unsigned short uwId, int *p_iSize)
{
    clPlayerInfo *po_Info = fn_poFindPlayer(uwId);

    if (po_Info)
        return po_Info->fn_p_cGetAgreedScore(p_iSize);
    return NULL;
}

/* 0x005616C0 */
clPlayerInfo *clScoreList::fn_poFindPlayer(unsigned short uwId)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId)
            return *oIt;
    }
    return NULL;
}

void clScoreList::FUN_00402EA0(void)
{
}
