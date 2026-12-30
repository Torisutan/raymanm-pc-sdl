#include "NET/netgamehostlists.hpp"
#include "NET/netgamelog.hpp"
#include "NET/netgamedb.hpp"
#include <stdio.h>
#include <string.h>
#include <iostream>
#include "NET/netgamesocket.h"
#include "NET/netsession.h"

extern clTraces *NET_g_poTraces;

/* 0x0055FB20 */
clGroup::clGroup(unsigned char ucId)
{
    m_ucId = ucId;
}

/* 0x0055FC60 */
bool clGroup::fn_bAdd(unsigned short uwId)
{
    if (fn_bHas(uwId))
        return false;

    unsigned short *p_uwId = (unsigned short *)NET_fn_p_vMalloc(sizeof(unsigned short));

    *p_uwId = uwId;
    push_back(p_uwId);
    return true;
}

/* 0x0055FCC0 */
bool clGroup::fn_bRemove(unsigned short uwId)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (**oIt == uwId)
        {
            erase(oIt);
            return true;
        }
    }
    return false;
}

/* 0x0055FD00 */
unsigned short clGroup::fn_uwGetId(unsigned short uwIndex)
{
    unsigned short uwPos = 1;

    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (uwPos == uwIndex)
            return **oIt;
        uwPos++;
    }
    return 0;
}

/* 0x0055FD40 */
bool clGroup::fn_bHas(unsigned short uwId)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (**oIt == uwId)
            return true;
    }
    return false;
}

/* 0x0055FD70 */
void clGroup::fn_vPrint(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        NET_fn_vPrintDebug("%d -", **oIt);
}

/* 0x0055FDA0 */
clPlayer::clPlayer(const char *szName, unsigned short uwId, bool bInvisible)
{
    strcpy(m_a16_cName, szName);
    m_uwId = uwId;
    m_p_cUnknown20 = NULL;
    m_p_cUnknown28 = NULL;
    m_iUnknown2C = 0;
    m_iUnknown24 = 0;
    m_bInvisible = bInvisible;
}

/* 0x0055FE30 */
clPlayer::~clPlayer()
{
    if (m_p_cUnknown20)
        NET_fn_vFree(m_p_cUnknown20);
    if (m_p_cUnknown28)
        NET_fn_vFree(m_p_cUnknown28);
}

/* 0x0055FF00 */
bool clPlayer::fn_bCreateGroup(unsigned char ucGroup)
{
    if (fn_poFindGroup(ucGroup))
        return false;
    push_back(new clGroup(ucGroup));
    return true;
}

/* 0x0055FF70 */
bool clPlayer::fn_bAddToGroup(unsigned char ucGroup, unsigned short uwId)
{
    clGroup *po_Group = fn_poFindGroup(ucGroup);

    if (po_Group)
        return po_Group->fn_bAdd(uwId);
    return false;
}

/* 0x0055FFA0 */
bool clPlayer::fn_bRemoveFromGroup(unsigned char ucGroup, unsigned short uwId)
{
    clGroup *po_Group = fn_poFindGroup(ucGroup);

    if (po_Group)
        return po_Group->fn_bRemove(uwId);
    return false;
}

/* 0x0055FFD0 */
bool clPlayer::fn_bEmptyGroup(unsigned char ucGroup)
{
    clGroup *po_Group = fn_poFindGroup(ucGroup);

    if (po_Group)
        return po_Group->fn_bEmpty();
    return false;
}

/* 0x0055FFF0 */
unsigned short clPlayer::fn_uwGetGroupId(unsigned char ucGroup, unsigned short uwIndex)
{
    clGroup *po_Group = fn_poFindGroup(ucGroup);

    if (po_Group)
        return po_Group->fn_uwGetId(uwIndex);
    return 0;
}

/* 0x00560020 */
clGroup *clPlayer::fn_poFindGroup(unsigned char ucGroup)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_ucId == ucGroup)
            return *oIt;
    }
    return NULL;
}

/* 0x00560050 */
void clPlayer::fn_vPrintGroups(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        (*oIt)->fn_vPrint();
}

/* 0x00560080 */
unsigned short clPlayerList::fn_uwListen(unsigned short uwPort)
{
    m_uwPort = fn_iListen(uwPort, 1);
    return m_uwPort;
}

/* 0x005600A0 */
bool clPlayerList::fn_bSendToPlayer(unsigned short uwPlayer, unsigned char ucType, unsigned short uwSender, unsigned char ucPriority, const char *p_cData, int iSize)
{
    clGameMessage *po_Message = new clGameMessage(uwSender, ucType, ucPriority, p_cData, iSize);

    fn_bForwardToPlayer(uwPlayer, po_Message);
    delete po_Message;
    return true;
}

/* 0x00560130 */
bool clPlayerList::fn_bForwardToPlayer(unsigned short uwPlayer, clGameMessage *po_Message)
{
    if (fn_bSendGameMessage(uwPlayer, po_Message))
    {
        char szSender[32];
        char szPlayer[32];

        sprintf(szSender, "%d", po_Message->m_wSender);
        sprintf(szPlayer, "SEND:%d", uwPlayer);
        NET_g_poTraces->fn_bTraceMessage(5, szSender, "PLAYER", szPlayer, po_Message);
    }
    return true;
}

/* 0x005601A0 */
bool clPlayerList::fn_bSendToAll(unsigned short uwSender, unsigned char ucType, unsigned char ucPriority, const char *p_cData, int iSize)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if (!(*oIt)->m_bInvisible)
            fn_bSendToPlayer((*oIt)->m_uwId, ucType, uwSender, ucPriority, p_cData, iSize);
    }
    return true;
}

/* 0x005601F0 */
bool clPlayerList::fn_bForwardToOthers(unsigned short uwSender, clGameMessage *po_Message)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if ((*oIt)->m_uwId != uwSender && !(*oIt)->m_bInvisible)
            fn_bForwardToPlayer((*oIt)->m_uwId, po_Message);
    }
    return true;
}

/* 0x00560240 */
bool clPlayerList::fn_bSendToGroup(unsigned short uwSender, unsigned char ucGroup, unsigned char ucType, unsigned char ucPriority, const char *p_cData, int iSize)
{
    clPlayer *po_Player = fn_poFindPlayer(uwSender);

    if (po_Player)
    {
        unsigned short uwId;

        for (int iIndex = 1; (uwId = po_Player->fn_uwGetGroupId(ucGroup, iIndex)) > 0; iIndex++)
            fn_bSendToPlayer(uwId, ucType, uwSender, ucPriority, p_cData, iSize);
        return true;
    }
    return false;
}

/* 0x005602B0 */
bool clPlayerList::fn_bAddPlayer(const char *szName, unsigned short uwId, bool bInvisible)
{
    m_oPlayers.push_back(new clPlayer(szName, uwId, bInvisible));
    m_uwNb++;
    return true;
}

/* 0x00560320 */
bool clPlayerList::fn_bRemovePlayer(unsigned short uwId)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId)
        {
            m_oPlayers.erase(oIt);
            m_uwNb--;
            return true;
        }
    }
    return false;
}

/* 0x00560370 */
bool clPlayerList::fn_bGetPlayer(int iPlayer, char *szName, unsigned short *p_uwId)
{
    tPlayers::iterator oIt = m_oPlayers.begin();

    for (int iPos = 1; iPos < iPlayer && oIt != m_oPlayers.end(); iPos++)
        ++oIt;
    if (oIt == m_oPlayers.end())
    {
        strcpy(szName, "");
        return false;
    }
    strcpy(szName, (*oIt)->m_a16_cName);
    *p_uwId = (*oIt)->m_uwId;
    return true;
}

/* 0x005603E0 */
bool clPlayerList::fn_bGetPlayerName(unsigned short uwId, char *szName)
{
    strcpy(szName, "");

    clPlayer *po_Player = fn_poFindPlayer(uwId);

    if (po_Player)
    {
        strcpy(szName, po_Player->m_a16_cName);
        return true;
    }
    return false;
}

/* 0x00560430 */
bool clPlayerList::fn_bGetPlayerId(const char *szName, unsigned short *p_uwId)
{
    clPlayer *po_Player = fn_poFindPlayerNamed(szName);

    if (po_Player)
    {
        *p_uwId = po_Player->m_uwId;
        return true;
    }
    return false;
}

/* 0x00560460 */
bool clPlayerList::fn_bHasPlayer(unsigned short uwId)
{
    return fn_poFindPlayer(uwId) ? true : false;
}

/* 0x00560480 */
bool clPlayerList::fn_bIsInvisible(unsigned short uwId)
{
    clPlayer *po_Player = fn_poFindPlayer(uwId);

    if (po_Player)
        return po_Player->m_bInvisible;
    return false;
}

/* 0x005604A0 */
unsigned short clPlayerList::fn_uwGetFirstPlayer(void)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if (!(*oIt)->m_bInvisible)
            return (*oIt)->m_uwId;
    }
    return 0;
}

/* 0x005604D0 */
bool clPlayerList::fn_bCreateGroup(unsigned short uwId, unsigned char ucGroup)
{
    clPlayer *po_Player = fn_poFindPlayer(uwId);

    if (po_Player)
        return po_Player->fn_bCreateGroup(ucGroup);
    return false;
}

/* 0x00560500 */
bool clPlayerList::fn_bAddToGroup(unsigned short uwId, unsigned char ucGroup, unsigned short uwOther)
{
    clPlayer *po_Player = fn_poFindPlayer(uwId);

    if (po_Player && !po_Player->m_bInvisible)
        return po_Player->fn_bAddToGroup(ucGroup, uwOther);
    return false;
}

/* 0x00560530 */
bool clPlayerList::fn_bRemoveFromGroup(unsigned short uwId, unsigned char ucGroup, unsigned short uwOther)
{
    clPlayer *po_Player = fn_poFindPlayer(uwId);

    if (po_Player)
        return po_Player->fn_bRemoveFromGroup(ucGroup, uwOther);
    return false;
}

/* 0x00560560 */
bool clPlayerList::fn_bEmptyGroup(unsigned short uwId, unsigned char ucGroup)
{
    clPlayer *po_Player = fn_poFindPlayer(uwId);

    if (po_Player)
        return po_Player->fn_bEmptyGroup(ucGroup);
    return false;
}

/* 0x00560590 */
clPlayer *clPlayerList::fn_poFindPlayer(unsigned short uwId)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId)
            return *oIt;
    }
    return NULL;
}

/* 0x005605C0 */
clPlayer *clPlayerList::fn_poFindPlayerNamed(const char *szName)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if (strcmp((*oIt)->m_a16_cName, szName) == 0)
            return *oIt;
    }
    return NULL;
}

/* 0x00560620 */
void clPlayerList::fn_vPrintGroups(unsigned short uwId)
{
    clPlayer *po_Player = fn_poFindPlayer(uwId);

    if (po_Player)
        po_Player->fn_vPrintGroups();
}

/* 0x005615E0 */
bool clGroup::fn_bEmpty(void)
{
    iterator oIt = begin();

    while (oIt != end())
        oIt = erase(oIt);
    return true;
}
