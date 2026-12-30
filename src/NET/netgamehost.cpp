#include "NET/netgamehost.hpp"
#include "NET/netgamesocket.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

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

            if (m_poPlayers->fn_bGetPlayerName(uwId, szName) || (po_Message->m_ucType == NET_eSendTo_Server && (po_Message->m_p_ucData[0] == NET_eEvent_Register || po_Message->m_p_ucData[0] == NET_eEvent_Hello)))
            {
                if (ucWay == 2)
                    NET_g_poTraces->fn_bTraceText(5, szName, "PLAYER", "COMMENTS", "RCV: TCP");
                if (ucWay == 8)
                    NET_g_poTraces->fn_bTraceText(5, szName, "PLAYER", "COMMENTS", "RCV: UDP");
                NET_g_poTraces->fn_bTraceMessage(5, szName, "PLAYER", "RCV", po_Message);
                switch (po_Message->m_ucType)
                {
                case NET_eSendTo_Server:
                    NET_fn_vPrintDebug("******* SENT TO SERVER ***********\n");
                    fn_bReadMessage(uwId, po_Message);
                    break;
                case NET_eSendTo_OtherPlayers:
                    NET_fn_vPrintDebug("****** SEND TO ALL OTHER PLAYERS *******\n");
                    m_poPlayers->fn_bForwardToOthers(uwId, po_Message);
                    break;
                case NET_eSendTo_AllPlayers:
                    NET_fn_vPrintDebug("****** SEND TO ALL PLAYERS *******\n");
                    m_poPlayers->fn_bForwardToOthers(0, po_Message);
                    break;
                case NET_eSendTo_Player:
                    NET_fn_vPrintDebug("***** SEND TO ONE PLAYER **********\n");
                    fn_bForwardToPlayer(uwId, po_Message);
                    break;
                case NET_eSendTo_PlayerGroup:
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
    case NET_eEvent_Hello:
        fn_bAnswerHello(uwPlayer);
        break;
    case NET_eEvent_Register:
        fn_bRegisterPlayer(uwPlayer, (const char *)(p_ucData + 1), po_Message->m_iSize - 1);
        break;
    case NET_eEvent_ServerTime:
        fn_bSendServerTime(uwPlayer);
        break;
    case NET_eEvent_CreateGroup:
    case NET_eEvent_CreateGroup2:
        fn_bReadCreateGroup(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        break;
    case NET_eEvent_EmptyGroup:
        fn_bReadEmptyGroup(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        break;
    case NET_eEvent_AddToGroup:
        fn_bReadAddToGroup(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        break;
    case NET_eEvent_RemoveFromGroup:
        fn_bReadRemoveFromGroup(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        break;
    case NET_eEvent_PlayerInfos:
        fn_bReadPlayerInfos(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        break;
    case NET_eEvent_EmptyInfos:
        fn_bReadEmptyInfos(uwPlayer, p_ucData + 1, po_Message->m_iSize - 1);
        break;
    default:
        fn_vAddMessage(uwPlayer, ucType, (const char *)(p_ucData + 1), po_Message->m_iSize - 1);
        break;
    }
    m_poPlayers->fn_vPrintGroups(uwPlayer);
    return true;
}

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
    unsigned short       uwTo = NET_fn_uwGetShort(p_ucData);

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
        if (NET_fn_bLobbyIsUsed() && !NET_fn_bLobbyPlayerLeft(szName))
            NET_g_poTraces->fn_bTraceText(0, "DEBUG", "DEBUG", "LOBBY", "Could not send PlayerLeave");
        if (!m_poPlayers->fn_bIsInvisible(uwId))
            fn_bSendPlayerLeft(uwId);
        fn_vAddMessage(0, NET_eEvent_PlayerLeft, (char *)&uwId, sizeof(uwId));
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
    szName[sizeof(szName) - 1] = 0;
    if (m_poPlayers->fn_bHasPlayer(uwPlayer) || m_poPlayers->fn_bHasPlayer(-uwPlayer))
        return false;
    bExpected = fn_bIsExpected(szName);
    if (!NET_fn_bLobbyIsUsed())
        bExpected = true;
    sprintf(szText, "bExpected=%d bInvisible=%d", bExpected, ucInvisible);
    NET_g_poTraces->fn_bTraceText(0, szName, "PLAYER", "COMMENTS", szText);
    if (bExpected)
        m_uwNb++;
    fn_bSendOwnId(uwPlayer);
    m_iPlayersEnd = 0;
    if (bExpected)
    {
        if (NET_fn_bLobbyIsUsed() && !NET_fn_bLobbyPlayerNew(szName))
            NET_g_poTraces->fn_bTraceText(0, "DEBUG", "DEBUG", "LOBBY", "Could not send PlayerJoin");
        fn_vAddMessage(0, NET_eEvent_NewPlayer, (char *)&uwPlayer, sizeof(uwPlayer));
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
            fn_bAddQuery(m_poValues->fn_poNewGetQuery(uwPlayer, szName));
        if (!ucInvisible)
        {
            if (NET_fn_bLobbyIsUsed())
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
    unsigned short uwOther = NET_fn_uwGetShort(p_ucData + 1);

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    m_poPlayers->fn_bAddToGroup(uwPlayer, ucGroup, uwOther);
    return true;
}

/* 0x0055F270 */
bool clGameModule::fn_bReadRemoveFromGroup(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize != 3)
        return false;

    unsigned char  ucGroup;
    unsigned short uwOther = NET_fn_uwGetShort(p_ucData + 1);

    memcpy(&ucGroup, p_ucData, sizeof(ucGroup));
    m_poPlayers->fn_bRemoveFromGroup(uwPlayer, ucGroup, uwOther);
    return true;
}

/* 0x0055F2B0 */
bool clGameModule::fn_bReadPlayerInfos(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (iSize < 2)
        return false;

    unsigned short uwId = NET_fn_uwGetShort(p_ucData);

    if (m_poScores)
        m_poScores->fn_bSetScore(uwId, uwPlayer, (const char *)p_ucData + sizeof(uwId), iSize - sizeof(uwId));
    return true;
}

/* 0x0055F2F0 */
bool clGameModule::fn_bReadEmptyInfos(unsigned short uwPlayer, const unsigned char *p_ucData, int iSize)
{
    if (m_poScores)
        m_poScores->clear();
    return true;
}

/* 0x0055F310 */
bool clGameModule::fn_bAnswerHello(unsigned short uwPlayer)
{
    char cData = 0;

    return fn_bSendToPlayer(NET_eEvent_Hello, uwPlayer, 0, true, &cData, sizeof(cData));
}

/* 0x0055F340 */
bool clGameModule::fn_bSendOwnId(unsigned short uwPlayer)
{
    char a6_cData[6];

    NET_fn_vSetShort(a6_cData, uwPlayer);
    NET_fn_vSetShort(a6_cData + 2, m_uwNb);
    NET_fn_vSetShort(a6_cData + 4, m_uwNbMax);
    return fn_bSendToPlayer(NET_eEvent_OwnId, uwPlayer, 0, false, a6_cData, sizeof(a6_cData));
}

/* 0x0055F390 */
bool clGameModule::fn_bSendPlayer(unsigned short uwPlayer, unsigned short uwId, const char *szName)
{
    char a18_cData[18];

    memset(a18_cData, 0, sizeof(a18_cData));
    NET_fn_vSetShort(a18_cData, uwId);
    memcpy(a18_cData + sizeof(uwId), szName, strlen(szName));
    return fn_bSendToPlayer(NET_eEvent_NewPlayer, uwPlayer, 0, false, a18_cData, sizeof(a18_cData));
}

/* 0x0055F400 */
bool clGameModule::fn_bSendServerTime(unsigned short uwPlayer)
{
    struct timeval stTime;
    char           a8_cData[8];

    NET_fn_vGetTimeOfDay(&stTime);
    NET_fn_vSetInt(a8_cData, (int)stTime.tv_sec);
    NET_fn_vSetInt(a8_cData + 4, (int)(stTime.tv_usec / 1000));
    return fn_bSendToPlayer(NET_eEvent_ServerTime, uwPlayer, 0, false, a8_cData, sizeof(a8_cData));
}

/* 0x0055F470 */
bool clGameModule::fn_bSendMaster(unsigned short uwPlayer, unsigned short uwMaster)
{
    char a2_cData[2];

    NET_fn_vSetShort(a2_cData, uwMaster);
    return fn_bSendToPlayer(NET_eEvent_NewMaster, uwPlayer, 0, false, a2_cData, sizeof(a2_cData));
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

            NET_fn_vSetShort(p_cData, uwId);
            memcpy(p_cData + 2, p_cScore, iSize);
            fn_bSendToPlayer(NET_eEvent_PlayerInfos, uwPlayer, 0, false, p_cData, iSize + 2);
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
    char a18_cData[18];

    memset(a18_cData, 0, sizeof(a18_cData));
    NET_fn_vSetShort(a18_cData, uwId);
    memcpy(a18_cData + sizeof(uwId), szName, strlen(szName));
    return fn_bSendToAll(NET_eEvent_NewPlayer, 0, 0, false, a18_cData, sizeof(a18_cData));
}

/* 0x0055F5B0 */
bool clGameModule::fn_bSendPlayerLeft(unsigned short uwId)
{
    char a2_cData[2];

    if (!m_poPlayers->fn_bHasPlayer(uwId))
        return false;
    NET_fn_vSetShort(a2_cData, uwId);
    return fn_bSendToAll(NET_eEvent_PlayerLeft, 0, 0, false, a2_cData, sizeof(a2_cData));
}

/* 0x0055F610 */
bool clGameModule::fn_bSendNewMaster(unsigned short uwId)
{
    char a2_cData[2];

    NET_fn_vSetShort(a2_cData, uwId);
    return fn_bSendToAll(NET_eEvent_NewMaster, 0, 0, false, a2_cData, sizeof(a2_cData));
}
