#include "NET/netgamehostlists.hpp"
#include "NET/netgamelog.hpp"
#include "NET/netgamedb.hpp"
#include <stdio.h>
#include <string.h>
#include <iostream>
#include "NET/netgamesocket.h"
#include "NET/netsession.h"

extern CUnknown0056EDA0 *g_poUnknown0076621C;

/* 0x0055FB20 */
clGroup::clGroup(unsigned char ucId)
{
    m_ucId = ucId;
}

/* 0x0055FC60 */
bool clGroup::FUN_0055FC60(unsigned short uwId)
{
    if (FUN_0055FD40(uwId))
        return false;

    unsigned short *p_uwId = (unsigned short *)NET_fn_p_vMalloc(sizeof(unsigned short));

    *p_uwId = uwId;
    push_back(p_uwId);
    return true;
}

/* 0x0055FCC0 */
bool clGroup::FUN_0055FCC0(unsigned short uwId)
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
unsigned short clGroup::FUN_0055FD00(unsigned short uwIndex)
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
bool clGroup::FUN_0055FD40(unsigned short uwId)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if (**oIt == uwId)
            return true;
    }
    return false;
}

/* 0x0055FD70 */
void clGroup::FUN_0055FD70(void)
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
bool clPlayer::FUN_0055FF00(unsigned char ucGroup)
{
    if (FUN_00560020(ucGroup))
        return false;
    push_back(new clGroup(ucGroup));
    return true;
}

/* 0x0055FF70 */
bool clPlayer::FUN_0055FF70(unsigned char ucGroup, unsigned short uwId)
{
    clGroup *po_Group = FUN_00560020(ucGroup);

    if (po_Group)
        return po_Group->FUN_0055FC60(uwId);
    return false;
}

/* 0x0055FFA0 */
bool clPlayer::FUN_0055FFA0(unsigned char ucGroup, unsigned short uwId)
{
    clGroup *po_Group = FUN_00560020(ucGroup);

    if (po_Group)
        return po_Group->FUN_0055FCC0(uwId);
    return false;
}

/* 0x0055FFD0 */
bool clPlayer::FUN_0055FFD0(unsigned char ucGroup)
{
    clGroup *po_Group = FUN_00560020(ucGroup);

    if (po_Group)
        return po_Group->FUN_005615E0();
    return false;
}

/* 0x0055FFF0 */
unsigned short clPlayer::FUN_0055FFF0(unsigned char ucGroup, unsigned short uwIndex)
{
    clGroup *po_Group = FUN_00560020(ucGroup);

    if (po_Group)
        return po_Group->FUN_0055FD00(uwIndex);
    return 0;
}

/* 0x00560020 */
clGroup *clPlayer::FUN_00560020(unsigned char ucGroup)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_ucId == ucGroup)
            return *oIt;
    }
    return NULL;
}

/* 0x00560050 */
void clPlayer::FUN_00560050(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        (*oIt)->FUN_0055FD70();
}

/* 0x00560080 */
unsigned short clPlayerList::FUN_00560080(unsigned short uwPort)
{
    m_uwPort = fn_iListen(uwPort, 1);
    return m_uwPort;
}

/* 0x005600A0 */
bool clPlayerList::FUN_005600A0(unsigned short uwPlayer, unsigned char ucType, unsigned short uwSender, unsigned char ucUnknownA, const char *p_cData, int iSize)
{
    clGameMessage *po_Message = new clGameMessage(uwSender, ucType, ucUnknownA, p_cData, iSize);

    FUN_00560130(uwPlayer, po_Message);
    delete po_Message;
    return true;
}

/* 0x00560130 */
bool clPlayerList::FUN_00560130(unsigned short uwPlayer, clGameMessage *po_Message)
{
    if (fn_bSendGameMessage(uwPlayer, po_Message))
    {
        char szSender[32];
        char szPlayer[32];

        sprintf(szSender, "%d", po_Message->m_wSender);
        sprintf(szPlayer, "SEND:%d", uwPlayer);
        g_poUnknown0076621C->FUN_0056EEA0(5, szSender, "PLAYER", szPlayer, po_Message);
    }
    return true;
}

/* 0x005601A0 */
bool clPlayerList::FUN_005601A0(unsigned short uwSender, unsigned char ucType, unsigned char ucUnknownA, const char *p_cData, int iSize)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if (!(*oIt)->m_bInvisible)
            FUN_005600A0((*oIt)->m_uwId, ucType, uwSender, ucUnknownA, p_cData, iSize);
    }
    return true;
}

/* 0x005601F0 */
bool clPlayerList::FUN_005601F0(unsigned short uwSender, clGameMessage *po_Message)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if ((*oIt)->m_uwId != uwSender && !(*oIt)->m_bInvisible)
            FUN_00560130((*oIt)->m_uwId, po_Message);
    }
    return true;
}

/* 0x00560240 */
bool clPlayerList::FUN_00560240(unsigned short uwSender, unsigned char ucGroup, unsigned char ucType, unsigned char ucUnknownA, const char *p_cData, int iSize)
{
    clPlayer *po_Player = FUN_00560590(uwSender);

    if (po_Player)
    {
        unsigned short uwId;

        for (int iIndex = 1; (uwId = po_Player->FUN_0055FFF0(ucGroup, iIndex)) > 0; iIndex++)
            FUN_005600A0(uwId, ucType, uwSender, ucUnknownA, p_cData, iSize);
        return true;
    }
    return false;
}

/* 0x005602B0 */
bool clPlayerList::FUN_005602B0(const char *szName, unsigned short uwId, bool bInvisible)
{
    m_oPlayers.push_back(new clPlayer(szName, uwId, bInvisible));
    m_uwNb++;
    return true;
}

/* 0x00560320 */
bool clPlayerList::FUN_00560320(unsigned short uwId)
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
bool clPlayerList::FUN_00560370(int iPlayer, char *szName, unsigned short *p_uwId)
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
bool clPlayerList::FUN_005603E0(unsigned short uwId, char *szName)
{
    strcpy(szName, "");

    clPlayer *po_Player = FUN_00560590(uwId);

    if (po_Player)
    {
        strcpy(szName, po_Player->m_a16_cName);
        return true;
    }
    return false;
}

/* 0x00560430 */
bool clPlayerList::FUN_00560430(const char *szName, unsigned short *p_uwId)
{
    clPlayer *po_Player = FUN_005605C0(szName);

    if (po_Player)
    {
        *p_uwId = po_Player->m_uwId;
        return true;
    }
    return false;
}

/* 0x00560460 */
bool clPlayerList::FUN_00560460(unsigned short uwId)
{
    return FUN_00560590(uwId) ? true : false;
}

/* 0x00560480 */
bool clPlayerList::FUN_00560480(unsigned short uwId)
{
    clPlayer *po_Player = FUN_00560590(uwId);

    if (po_Player)
        return po_Player->m_bInvisible;
    return false;
}

/* 0x005604A0 */
unsigned short clPlayerList::FUN_005604A0(void)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if (!(*oIt)->m_bInvisible)
            return (*oIt)->m_uwId;
    }
    return 0;
}

/* 0x005604D0 */
bool clPlayerList::FUN_005604D0(unsigned short uwId, unsigned char ucGroup)
{
    clPlayer *po_Player = FUN_00560590(uwId);

    if (po_Player)
        return po_Player->FUN_0055FF00(ucGroup);
    return false;
}

/* 0x00560500 */
bool clPlayerList::FUN_00560500(unsigned short uwId, unsigned char ucGroup, unsigned short uwOther)
{
    clPlayer *po_Player = FUN_00560590(uwId);

    if (po_Player && !po_Player->m_bInvisible)
        return po_Player->FUN_0055FF70(ucGroup, uwOther);
    return false;
}

/* 0x00560530 */
bool clPlayerList::FUN_00560530(unsigned short uwId, unsigned char ucGroup, unsigned short uwOther)
{
    clPlayer *po_Player = FUN_00560590(uwId);

    if (po_Player)
        return po_Player->FUN_0055FFA0(ucGroup, uwOther);
    return false;
}

/* 0x00560560 */
bool clPlayerList::FUN_00560560(unsigned short uwId, unsigned char ucGroup)
{
    clPlayer *po_Player = FUN_00560590(uwId);

    if (po_Player)
        return po_Player->FUN_0055FFD0(ucGroup);
    return false;
}

/* 0x00560590 */
clPlayer *clPlayerList::FUN_00560590(unsigned short uwId)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if ((*oIt)->m_uwId == uwId)
            return *oIt;
    }
    return NULL;
}

/* 0x005605C0 */
clPlayer *clPlayerList::FUN_005605C0(const char *szName)
{
    for (tPlayers::iterator oIt = m_oPlayers.begin(); oIt != m_oPlayers.end(); ++oIt)
    {
        if (strcmp((*oIt)->m_a16_cName, szName) == 0)
            return *oIt;
    }
    return NULL;
}

/* 0x00560620 */
void clPlayerList::FUN_00560620(unsigned short uwId)
{
    clPlayer *po_Player = FUN_00560590(uwId);

    if (po_Player)
        po_Player->FUN_00560050();
}

bool clGroup::FUN_005615E0(void)
{
    iterator oIt = begin();

    while (oIt != end())
        oIt = erase(oIt);
    return true;
}
