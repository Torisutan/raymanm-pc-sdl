#include "NET/netgamehost.hpp"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <iostream>
#include "NET/netgamesocket.h"
#include "NET/netsession.h"

extern clTraces *NET_g_poTraces;

/* 0x0055E520 */
bool clGameModule::fn_bUpdatePlayers(void)
{
    char           szText[256];
    char           szAddress[132];
    char           szName[16];
    int            iId;
    unsigned char  ucWay;
    clGameMessage *po_Message;

    while ((iId = m_poPlayers->fn_iUpdate()) != 0)
    {
        sprintf(szText, "Disconnection of player Id=%d", iId);
        NET_g_poTraces->fn_bTraceText(0, "PLAYER", "PLAYER", "COMMENTS", szText);
        fn_bRemovePlayer(iId);
    }
    if (m_uwNb == 0 && !(m_iFlags & 4) && m_iPlayersEnd == 0)
        m_iPlayersEnd = time(NULL) + 60;
    iId = m_poPlayers->fn_iAccept(m_iIdOffset);
    if (iId != 0)
    {
        m_poPlayers->fn_bGetAddress(iId, szAddress);
        sprintf(szText, "Player connection from %s  Id=%d", szAddress, iId);
        NET_g_poTraces->fn_bTraceText(0, szAddress, "PLAYER", "COMMENTS", szText);
    }
    while ((po_Message = (clGameMessage *)m_poPlayers->fn_poReceive(&iId, &ucWay)) != NULL)
    {
        if (po_Message->m_ucKind == 1)
        {
            unsigned short uwId = iId;

            if (m_poPlayers->fn_bGetPlayerName(uwId, szName) || (po_Message->m_ucType == 4 && (po_Message->m_p_ucData[0] == 0xFA || po_Message->m_p_ucData[0] == 0xED)))
            {
                if (ucWay == 2)
                    NET_g_poTraces->fn_bTraceText(5, szName, "PLAYER", "COMMENTS", "RCV: TCP");
                if (ucWay == 8)
                    NET_g_poTraces->fn_bTraceText(5, szName, "PLAYER", "COMMENTS", "RCV: UDP");
                NET_g_poTraces->fn_bTraceMessage(5, szName, "PLAYER", "RCV", po_Message);
                switch (po_Message->m_ucType)
                {
                case 4:
                    NET_fn_vPrintDebug("******* SENT TO SERVER ***********\n");
                    fn_bReadMessage(uwId, po_Message);
                    break;
                case 1:
                    NET_fn_vPrintDebug("****** SEND TO ALL OTHER PLAYERS *******\n");
                    m_poPlayers->fn_bForwardToOthers(uwId, po_Message);
                    break;
                case 5:
                    NET_fn_vPrintDebug("****** SEND TO ALL PLAYERS *******\n");
                    m_poPlayers->fn_bForwardToOthers(0, po_Message);
                    break;
                case 3:
                    NET_fn_vPrintDebug("***** SEND TO ONE PLAYER **********\n");
                    fn_bForwardToPlayer(uwId, po_Message);
                    break;
                case 2:
                    NET_fn_vPrintDebug("***** SEND TO PLAYER GROUP ********\n");
                    fn_bForwardToGroup(uwId, po_Message);
                    break;
                }
            }
        }
        delete po_Message;
    }
    return true;
}

/* 0x0055E7F0 */
bool clGameModule::fn_bReadMessage(unsigned short uwPlayer, clGameMessage *po_Message)
{
    if (po_Message->m_iSize < 1)
        return false;

    const unsigned char *p_ucData = po_Message->m_p_ucData;
    unsigned char ucType = *p_ucData;

    switch (ucType)
    {
    case 0xED:
        fn_bAnswerHello(uwPlayer);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    case 0xFA:
        fn_bRegisterPlayer(uwPlayer, (const char *)(p_ucData + 1), po_Message->m_iSize - 1);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    case 0xF0:
        fn_bSendServerTime(uwPlayer);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    case 0xF8:
        fn_bReadCreateGroup(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    case 0xF7:
        fn_bReadCreateGroup(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    case 0xF6:
        fn_bReadEmptyGroup(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    case 0xF5:
        fn_bReadAddToGroup(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    case 0xF4:
        fn_bReadRemoveFromGroup(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    case 0xEF:
        fn_bReadPlayerInfos(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    case 0xEE:
        fn_bReadEmptyInfos(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    default:
        fn_vAddMessage(uwPlayer, ucType, (const char *)(p_ucData + 1), po_Message->m_iSize - 1);
        m_poPlayers->fn_vPrintGroups(uwPlayer);
        break;
    }
    return true;
}

/* 0x0055E7F0 */

/* 0x0055E9F0 */
char *clGameModule::fn_p_cGetMessage(unsigned short *p_uwPlayer, unsigned char *p_ucType, int *p_iSize)
{
    clPointerList<clServerMessage *>::iterator oIt = m_oMessages.begin();

    if (oIt != m_oMessages.end())
    {
        *p_uwPlayer = (*oIt)->m_uwPlayer;
        *p_ucType = (*oIt)->m_ucType;
        *p_iSize = (*oIt)->m_iSize;

        char *p_cData = (*oIt)->m_p_cData;

        (*oIt)->m_p_cData = NULL;
        m_oMessages.erase(oIt);
        return p_cData;
    }
    return NULL;
}

/* 0x0055EA60 */
void clGameModule::fn_vFreeMessage(char *p_cData)
{
    NET_fn_vFree(p_cData);
}

/* 0x0055EA70 */
void clGameModule::fn_vAddMessage(unsigned short uwPlayer, unsigned char ucType, const char *p_cData, int iSize)
{
    if (m_bKeepMessages)
        m_oMessages.push_back(new clServerMessage(uwPlayer, ucType, p_cData, iSize));
}

/* 0x0055EB20 */
bool clGameModule::fn_bForwardToPlayer(unsigned short uwPlayer, clGameMessage *po_Message)
{
    int iSize = po_Message->m_iSize;

    if (iSize < sizeof(unsigned char) + sizeof(unsigned short))
        return false;

    const unsigned char *p_ucData = po_Message->m_p_ucData;
    unsigned char        ucType = *p_ucData++;
    unsigned short       uwTo = *(unsigned short *)p_ucData;

    p_ucData += 2;

    int iData = iSize - 2;

    char *p_cData = (char *)NET_fn_p_vMalloc(iData);

    p_cData[0] = ucType;
    memcpy(p_cData + 1, p_ucData, iData - 1);
    m_poPlayers->fn_bSendToPlayer(uwTo, 3, uwPlayer, po_Message->m_ucPriority, p_cData, iData);
    NET_fn_vFree(p_cData);
    return true;
}

/* 0x0055EBC0 */
bool clGameModule::fn_bForwardToGroup(unsigned short uwPlayer, clGameMessage *po_Message)
{
    int iSize = po_Message->m_iSize;

    if (iSize < 2 * sizeof(unsigned char))
        return false;

    const unsigned char *p_ucData = po_Message->m_p_ucData;
    unsigned char        ucType = *p_ucData++;
    unsigned char        ucGroup = *p_ucData++;

    iSize--;

    char *p_cData = (char *)NET_fn_p_vMalloc(iSize);

    p_cData[0] = ucType;
    memcpy(p_cData + 1, p_ucData, iSize - 1);
    m_poPlayers->fn_bSendToGroup(uwPlayer, ucGroup, 3, po_Message->m_ucPriority, p_cData, iSize);
    NET_fn_vFree(p_cData);
    return true;
}

/* 0x0055EC50 */
bool clGameModule::fn_bSendToPlayer(unsigned char ucType, unsigned short uwPlayer, unsigned char ucFlags, bool bLastOnly, const void *p_vData, int iSize)
{
    unsigned char ucPriority = bLastOnly ? 0x20 : 0;
    char         *p_cData = (char *)NET_fn_p_vMalloc(iSize + 1);

    p_cData[0] = ucType;
    if (p_cData)
        memcpy(p_cData + 1, p_vData, iSize);
    ucPriority |= ucFlags;
    m_poPlayers->fn_bSendToPlayer(uwPlayer, 3, 0, ucPriority, p_cData, iSize + 1);
    NET_fn_vFree(p_cData);
    return true;
}

/* 0x0055ECD0 */
bool clGameModule::fn_bSendToAll(unsigned char ucType, unsigned short uwSender, unsigned char ucFlags, bool bLastOnly, const void *p_vData, int iSize)
{
    unsigned char ucPriority = bLastOnly ? 0x20 : 0;
    char         *p_cData = (char *)NET_fn_p_vMalloc(iSize + 1);

    p_cData[0] = ucType;
    if (p_cData)
        memcpy(p_cData + 1, p_vData, iSize);
    ucPriority |= ucFlags;
    m_poPlayers->fn_bSendToAll(uwSender, 3, ucPriority, p_cData, iSize + 1);
    NET_fn_vFree(p_cData);
    return true;
}

/* 0x0055ED50 */
bool clGameModule::fn_bGetPlayer(int iPlayer, char *szName, unsigned short *p_uwId)
{
    return m_poPlayers->fn_bGetPlayer(iPlayer, szName, p_uwId);
}

/* 0x0055ED60 */
bool clGameModule::fn_bRemovePlayer(int iPlayer)
{
    char           szName[16];
    unsigned short uwId;

    uwId = iPlayer;
    m_poPlayers->fn_bRemove(iPlayer);
    if (m_poPlayers->fn_bGetPlayerName(uwId, szName))
    {
        if (FUN_00567AC0() && !FUN_00567BB0(szName))
            NET_g_poTraces->fn_bTraceText(0, "DEBUG", "DEBUG", "LOBBY", "Could not send PlayerLeave");
        if (!m_poPlayers->fn_bIsInvisible(uwId))
            fn_bSendPlayerLeft(uwId);
        fn_vAddMessage(0, 0xF2, (char *)&uwId, sizeof(uwId));
        m_poPlayers->fn_bRemovePlayer(uwId);
        if (m_poScores)
            m_poScores->fn_bPlayerLeft(uwId);
        if (m_uwMaster == uwId)
        {
            m_uwMaster = m_poPlayers->fn_uwGetFirstPlayer();
            if (m_uwMaster)
                fn_bSendNewMaster(m_uwMaster);
        }
        m_uwNb--;
        return true;
    }
    if (m_poPlayers->fn_bHasPlayer(-uwId))
    {
        m_poPlayers->fn_bRemovePlayer(-uwId);
        return true;
    }
    return false;
}

/* 0x0055EEA0 */
bool clGameModule::fn_bRegisterPlayer(unsigned short uwPlayer, const char *p_cData, int iSize)
{
    char           szName[16];
    char           szOther[16];
    char           szText[256];
    unsigned short uwId;
    unsigned char  ucInvisible;
    bool           bExpected;

    if (iSize == 16)
        ucInvisible = 0;
    else if (iSize == 17)
        ucInvisible = p_cData[16];
    else
        return false;
    memcpy(szName, p_cData, sizeof(szName));
    bExpected = fn_bIsExpected(szName);
    if (!FUN_00567AC0())
        bExpected = true;
    sprintf(szText, "bExpected=%d bInvisible=%d", bExpected, ucInvisible);
    NET_g_poTraces->fn_bTraceText(0, szName, "PLAYER", "COMMENTS", szText);
    if (bExpected)
        m_uwNb++;
    fn_bSendOwnId(uwPlayer);
    m_iPlayersEnd = 0;
    if (bExpected)
    {
        if (FUN_00567AC0() && !FUN_00567B90(szName))
            NET_g_poTraces->fn_bTraceText(0, "DEBUG", "DEBUG", "LOBBY", "Could not send PlayerJoin");
        fn_vAddMessage(0, 0xF3, (char *)&uwPlayer, sizeof(uwPlayer));
        if (!ucInvisible)
        {
            fn_bSendNewPlayer(uwPlayer, szName);
            for (int iPlayer = 1; m_poPlayers->fn_bGetPlayer(iPlayer, szOther, &uwId); iPlayer++)
            {
                if (uwId > 0 && !m_poPlayers->fn_bIsInvisible(uwId))
                    fn_bSendPlayer(uwPlayer, uwId, szOther);
            }
        }
        m_poPlayers->fn_bAddPlayer(szName, uwPlayer, ucInvisible ? true : false);
    }
    else
        m_poPlayers->fn_bAddPlayer(szName, -uwPlayer, true);
    if (bExpected)
    {
        if (m_poScores)
            m_poScores->fn_bAddPlayer(uwPlayer, szName);
        if (m_poBases)
            fn_bAddQuery(m_poValues->FUN_00560EF0(m_poBases, uwPlayer, szName));
        if (!ucInvisible)
        {
            if (FUN_00567AC0())
            {
                if (strcmp(szName, m_a18_cMaster) == 0)
                {
                    m_uwMaster = uwPlayer;
                    fn_bSendNewMaster(uwPlayer);
                }
                else if (m_uwMaster)
                    fn_bSendMaster(uwPlayer, m_uwMaster);
            }
            else if (!m_uwMaster)
            {
                m_uwMaster = uwPlayer;
                fn_bSendNewMaster(uwPlayer);
            }
            else
                fn_bSendMaster(uwPlayer, m_uwMaster);
        }
    }
    return true;
}

/* 0x0055F1D0 */
bool clGameModule::fn_bReadCreateGroup(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize != 1)
        return false;

    unsigned char ucGroup;

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    m_poPlayers->fn_bCreateGroup(uwPlayer, ucGroup);
    return true;
}

/* 0x0055F200 */
bool clGameModule::fn_bReadEmptyGroup(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize != 1)
        return false;

    unsigned char ucGroup;

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    m_poPlayers->fn_bEmptyGroup(uwPlayer, ucGroup);
    return true;
}

/* 0x0055F230 */
bool clGameModule::fn_bReadAddToGroup(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize != 3)
        return false;

    unsigned char  ucGroup;
    unsigned short uwOther;

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    memcpy(&uwOther, p_ucData + 1, sizeof(uwOther));
    m_poPlayers->fn_bAddToGroup(uwPlayer, ucGroup, uwOther);
    return true;
}

/* 0x0055F270 */
bool clGameModule::fn_bReadRemoveFromGroup(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize != 3)
        return false;

    unsigned char  ucGroup;
    unsigned short uwOther;

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    memcpy(&uwOther, p_ucData + 1, sizeof(uwOther));
    m_poPlayers->fn_bRemoveFromGroup(uwPlayer, ucGroup, uwOther);
    return true;
}

/* 0x0055F2B0 */
bool clGameModule::fn_bReadPlayerInfos(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize < 2)
        return false;

    unsigned short uwId;

    memcpy(&uwId, p_ucData, sizeof(uwId));
    if (m_poScores)
        m_poScores->fn_bSetScore(uwId, uwPlayer, (const char *)p_ucData + sizeof(uwId), iSize - sizeof(uwId));
    return true;
}

/* 0x0055F2F0 */
bool clGameModule::fn_bReadEmptyInfos(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (m_poScores)
        m_poScores->fn_bEmpty();
    return true;
}

/* 0x0055F310 */
bool clGameModule::fn_bAnswerHello(unsigned short uwPlayer)
{
    char cData = 0;

    fn_bSendToPlayer(0xED, uwPlayer, 0, true, &cData, 1);
    return true;
}

/* 0x0055F340 */
bool clGameModule::fn_bSendOwnId(unsigned short uwPlayer)
{
    unsigned short *p_uwData = (unsigned short *)NET_fn_p_vMalloc(3 * sizeof(unsigned short));

    p_uwData[0] = uwPlayer;
    p_uwData[1] = m_uwNb;
    p_uwData[2] = m_uwNbMax;
    fn_bSendToPlayer(0xF9, uwPlayer, 0, false, p_uwData, 3 * sizeof(unsigned short));
    NET_fn_vFree(p_uwData);
    return true;
}

/* 0x0055F390 */
bool clGameModule::fn_bSendPlayer(unsigned short uwPlayer, unsigned short uwId, const char *szName)
{
    char *p_cData = (char *)NET_fn_p_vMalloc(18);

    memset(p_cData, 0, 18);
    *(unsigned short *)p_cData = uwId;
    memcpy(p_cData + 2, szName, strlen(szName));
    fn_bSendToPlayer(0xF3, uwPlayer, 0, false, p_cData, 18);
    NET_fn_vFree(p_cData);
    return true;
}

/* 0x0055F400 */
bool clGameModule::fn_bSendServerTime(unsigned short uwPlayer)
{
    struct timeval stTime;

    NET_fn_vGetTimeOfDay(&stTime);
    stTime.tv_usec /= 1000;

    int   iSize = sizeof(stTime);
    char *p_cData = (char *)NET_fn_p_vMalloc(iSize);

    memcpy(p_cData, &stTime, iSize);
    fn_bSendToPlayer(0xF0, uwPlayer, 0, false, p_cData, sizeof(stTime));
    NET_fn_vFree(p_cData);
    return true;
}

/* 0x0055F470 */
bool clGameModule::fn_bSendMaster(unsigned short uwPlayer, unsigned short uwMaster)
{
    char *p_cData = (char *)NET_fn_p_vMalloc(sizeof(uwMaster));

    memset(p_cData, 0, sizeof(uwMaster));
    *(unsigned short *)p_cData = uwMaster;
    fn_bSendToPlayer(0xF1, uwPlayer, 0, false, p_cData, sizeof(uwMaster));
    NET_fn_vFree(p_cData);
    return true;
}

/* 0x0055F4B0 */
bool clGameModule::fn_bSendPlayerInfos(unsigned short uwPlayer, unsigned short uwId)
{
    if (m_poScores)
    {
        int   iSize;
        char *p_cScore = m_poScores->fn_p_cGetScore(uwId, &iSize);

        if (p_cScore)
        {
            char *p_cData = (char *)NET_fn_p_vMalloc(iSize + 2);

            *(unsigned short *)p_cData = uwId;
            memcpy(p_cData + 2, p_cScore, iSize);
            fn_bSendToPlayer(0xEF, uwPlayer, 0, false, p_cData, iSize + 2);
            NET_fn_vFree(p_cScore);
            NET_fn_vFree(p_cData);
            return true;
        }
    }
    return false;
}

/* 0x0055F540 */
bool clGameModule::fn_bSendNewPlayer(unsigned short uwId, const char *szName)
{
    char *p_cData = (char *)NET_fn_p_vMalloc(18);

    memset(p_cData, 0, 18);
    *(unsigned short *)p_cData = uwId;
    memcpy(p_cData + 2, szName, strlen(szName));
    fn_bSendToAll(0xF3, 0, 0, false, p_cData, 18);
    NET_fn_vFree(p_cData);
    return true;
}

/* 0x0055F5B0 */
bool clGameModule::fn_bSendPlayerLeft(unsigned short uwId)
{
    if (m_poPlayers->fn_bHasPlayer(uwId))
    {
        char *p_cData = (char *)NET_fn_p_vMalloc(sizeof(uwId));

        memset(p_cData, 0, sizeof(uwId));
        *(unsigned short *)p_cData = uwId;
        fn_bSendToAll(0xF2, 0, 0, false, p_cData, sizeof(uwId));
        NET_fn_vFree(p_cData);
        return true;
    }
    return false;
}

/* 0x0055F610 */
bool clGameModule::fn_bSendNewMaster(unsigned short uwId)
{
    char *p_cData = (char *)NET_fn_p_vMalloc(sizeof(uwId));

    memset(p_cData, 0, sizeof(uwId));
    *(unsigned short *)p_cData = uwId;
    fn_bSendToAll(0xF1, 0, 0, false, p_cData, sizeof(uwId));
    NET_fn_vFree(p_cData);
    return true;
}
