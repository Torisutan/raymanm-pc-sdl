#include "NET/netgame.hpp"
#include <time.h>
#include "NET/netsession.h"

typedef std::map<int, clArena, std::less<int>, ExtAlloc::Allocator<std::pair<const int, clArena> > > tSessions;
typedef std::map<int, clGroupEnd *, std::less<int>, ExtAlloc::Allocator<std::pair<const int, clGroupEnd *> > > tEnds;
typedef std::list<clArenaMessage *, ExtAlloc::Allocator<clArenaMessage *> > tMessages;
typedef std::list<int, ExtAlloc::Allocator<int> > tIds;
typedef std::set<int, std::less<int>, ExtAlloc::Allocator<int> > tIdSet;

static time_t gs_tNoArenaTime = 0;
static time_t gs_tPingTime = 0;

/* 0x004AB450 */
CArenaConnectionList::~CArenaConnectionList()
{
    m_oPings.FUN_00566A70();
    fn_vDeleteMessages();
    clear();
}

/* 0x004AB580 */
bool CArenaConnectionList::fn_bAddArena(int iId, int iNbIds, char *szName, char *szAddress)
{
    if (m_oArenas.find(iId) != m_oArenas.end())
        return false;
    if (!m_oPings.FUN_00566720(szName, szAddress, iId))
        return false;

    tSessions::iterator oIt;

    for (oIt = m_oArenas.begin(); oIt != m_oArenas.end() && (*oIt).first <= iId; oIt++)
        ;

    clArena oSession;

    oSession.fn_vSetStateInlined(0);
    oSession.m_iNbIds = iNbIds;
    strcpy(oSession.m_a33_cName, szName);
    strcpy(oSession.m_a129_cAddress, szAddress);
    oSession.m_wPort = 0;
    oSession.m_lEmptyTime = 0;
    m_oArenas.insert(oIt, tSessions::value_type(iId, oSession));
    m_oPings.FUN_00566BF0(iId, 3);
    return true;
}

/* 0x004AB9B0 */
bool CArenaConnectionList::fn_bAddGroup(int iGroup)
{
    int iId = fn_iGetArenaOf(iGroup);
    tSessions::iterator oIt = m_oArenas.find(iId);

    if (oIt == m_oArenas.end())
        return false;
    (*oIt).second.m_oGroups.insert(iGroup);
    return true;
}

/* 0x004ABA90 */
bool CArenaConnectionList::fn_bUpdateArenas(void)
{
    int    iId;
    time_t tNow;

    while ((iId = fn_iUpdate()) != 0)
        fn_bRemoveArena(iId);
    tNow = time(NULL);
    if (m_oArenas.size() == 0 && m_oEnded.size() == 0)
    {
        if (!gs_tNoArenaTime)
            gs_tNoArenaTime = time(NULL);
        if (difftime(tNow, gs_tNoArenaTime) > 15.0)
            return false;
        return true;
    }

    tSessions::iterator oIt;

    gs_tNoArenaTime = 0;
    for (oIt = m_oArenas.begin(); oIt != m_oArenas.end(); oIt++)
    {
        if ((*oIt).second.m_ucState == 2 && (*oIt).second.m_oJoined.size() == 0)
        {
            if (!(*oIt).second.m_lEmptyTime)
                (*oIt).second.m_lEmptyTime = tNow;
            else if (difftime(tNow, (*oIt).second.m_lEmptyTime) > 30.0)
                fn_bCloseArena((*oIt).first);
        }
    }
    return true;
}

/* 0x004ABC10 */
void CArenaConnectionList::fn_vArenaFailed(int iId, int iError)
{
    tSessions::iterator oIt = m_oArenas.find(iId);

    if (oIt == m_oArenas.end())
        return;
    (*oIt).second.m_ucState = 0;
    for (tMessages::iterator oMsg = m_oWaiting.begin(); oMsg != m_oWaiting.end();)
    {
        if (fn_iGetArenaOf((*oMsg)->fn_iGetIdInlined()) == iId)
        {
            fn_vRemoveEnd((*oMsg)->m_iId);

            clGroupEnd *po_End = new clGroupEnd(iError, false);

            m_oEnded.push_back((*oMsg)->m_iId);
            m_oEnds[(*oMsg)->m_iId] = po_End;
            delete (*oMsg)->m_poData;
            NET_fn_vFree(*oMsg);
            oMsg = m_oWaiting.erase(oMsg);
        }
        else
            oMsg++;
    }
}

/* 0x004ABD80 */
bool CArenaConnectionList::fn_bArenaReady(int iId)
{
    tSessions::iterator oIt = m_oArenas.find(iId);

    if (oIt == m_oArenas.end())
        return false;
    (*oIt).second.m_ucState = 2;
    for (tMessages::iterator oMsg = m_oWaiting.begin(); oMsg != m_oWaiting.end();)
    {
        if ((!(*oMsg)->m_bArenaId && fn_iGetArenaOf((*oMsg)->m_iId) == iId) || ((*oMsg)->m_bArenaId && (*oMsg)->m_iId == iId))
        {
            fn_bSend(iId, (*oMsg)->m_ucType, (*oMsg)->m_ucReceiver, (*oMsg)->m_poData);
            delete (*oMsg)->m_poData;
            NET_fn_vFree(*oMsg);
            oMsg = m_oWaiting.erase(oMsg);
        }
        else
            oMsg++;
    }
    return true;
}

/* 0x004ABE50 */
bool CArenaConnectionList::fn_bConnectArena(int iId, int iPort)
{
    tSessions::iterator oIt;

    oIt = m_oArenas.find(iId);

    if (oIt != m_oArenas.end())
    {
        (*oIt).second.m_wPort = iPort;
        if (!fn_poFind(iId) && (*oIt).second.m_ucState == 1)
        {
            bool bOk = fn_bAdd((*oIt).second.m_a129_cAddress, (*oIt).second.m_wPort, 2, 30, iId);

            if (!bOk)
            {
                (*oIt).second.m_ucState = 0;
                fn_vArenaFailed(iId, 40);
                return false;
            }

            CConnection *po_Connection = fn_poFind(iId);
            clDataList   oList;

            oList.fn_vAddText(m_a36_cName);
            bOk = po_Connection->fn_bSend(NET_eGS_LOGINARENA, 2, &oList);
            if (!bOk)
            {
                (*oIt).second.m_ucState = 0;
                fn_vArenaFailed(iId, 41);
                return false;
            }
            return true;
        }
    }
    return false;
}

/* 0x004AC020 */
bool CArenaConnectionList::fn_bJoinArena(int iId)
{
    tSessions::iterator oIt;

    oIt = m_oArenas.find(iId);

    if (oIt == m_oArenas.end())
        return false;

    clDataList oList;

    oList.fn_vAddBytes(&iId, sizeof(iId));
    if (!m_poConnection->fn_bSend(NET_eGS_JOINARENA, 1, &oList))
        return false;
    (*oIt).second.m_ucState = 1;
    return true;
}

/* 0x004AC170 */
bool CArenaConnectionList::fn_bCloseArena(int iId)
{
    tSessions::iterator oIt = m_oArenas.find(iId);

    if (oIt == m_oArenas.end())
        return false;
    (*oIt).second.m_ucState = 0;
    (*oIt).second.m_lEmptyTime = 0;
    return fn_bRemove(iId);
}

/* 0x004AC1B0 */
void CArenaConnectionList::fn_vCloseArenas(void)
{
    tSessions::iterator oIt;

    for (oIt = m_oArenas.begin(); oIt != m_oArenas.end(); oIt++)
        fn_bCloseArena((*oIt).first);
}

/* 0x004AC200 */
void CArenaConnectionList::fn_vDeleteMessages(void)
{
    for (tMessages::iterator oMsg = m_oWaiting.begin(); oMsg != m_oWaiting.end();)
    {
        delete (*oMsg)->m_poData;
        NET_fn_vFree(*oMsg);
        oMsg = m_oWaiting.erase(oMsg);
    }
}

/* 0x004AC250 */
int CArenaConnectionList::fn_iGetArenaOf(int iGroup)
{
    tSessions::iterator oIt;

    for (oIt = m_oArenas.begin(); oIt != m_oArenas.end(); oIt++)
    {
        if (iGroup >= (*oIt).first && iGroup < (*oIt).first + (*oIt).second.m_iNbIds)
            return (*oIt).first;
    }
    return 0;
}

/* 0x004AC2C0 */
void CArenaConnectionList::fn_vGroupJoined(int iGroup)
{
    tSessions::iterator oIt = m_oArenas.find(fn_iGetArenaOf(iGroup));

    if (oIt == m_oArenas.end())
        return;
    (*oIt).second.m_lEmptyTime = 0;
    for (tIds::iterator oId = (*oIt).second.m_oJoined.begin(); oId != (*oIt).second.m_oJoined.end(); oId++)
    {
        if (*oId == iGroup)
            return;
    }
    (*oIt).second.m_oJoined.push_back(iGroup);
}

/* 0x004AC350 */
CCurMessage *CArenaConnectionList::fn_poReceiveMessage(void)
{
    time_t tNow = time(NULL);

    if (gs_tPingTime + 30 < tNow)
    {
        m_oPings.FUN_00566A30();
        gs_tPingTime = tNow;
    }
    if (m_oEnded.size() != 0)
    {
        CCurMessage *po_Message = NULL;
        int               iId = m_oEnded.front();
        tEnds::iterator   oIt = m_oEnds.find(iId);

        if (oIt != m_oEnds.end())
        {
            if ((*oIt).second->m_bDeleted)
            {
                clDataList oList;

                oList.fn_vAddBytes(&iId, sizeof(iId));
                po_Message = new CCurMessage(NET_eGS_DELETEBASICGROUP, &oList);
            }
            else
            {
                int        iError = (*oIt).second->m_iError;
                clDataList oList;

                oList.fn_vAddBytes(&iId, sizeof(iId));
                oList.fn_vAddBytes(&iError, sizeof(iError));
                po_Message = new CCurMessage(NET_eGS_JOINFAILED, &oList);
            }
        }
        fn_vRemoveEnd(iId);
        return po_Message;
    }
    return fn_poReceive();
}

/* 0x004AC5E0 */
bool CArenaConnectionList::fn_bRemoveArena(int iId)
{
    tSessions::iterator oIt;

    oIt = m_oArenas.find(iId);

    if (oIt == m_oArenas.end())
        return false;
    for (tIds::iterator oId = (*oIt).second.m_oJoined.begin(); oId != (*oIt).second.m_oJoined.end(); oId++)
    {
        fn_vRemoveEnd(*oId);

        clGroupEnd *po_End = new clGroupEnd(44, false);

        m_oEnded.push_back(*oId);
        m_oEnds[*oId] = po_End;
    }
    for (tIdSet::iterator oId2 = (*oIt).second.m_oGroups.begin(); oId2 != (*oIt).second.m_oGroups.end(); oId2++)
    {
        fn_vRemoveEnd(*oId2);

        clGroupEnd *po_End = new clGroupEnd(0, true);

        m_oEnded.push_back(*oId2);
        m_oEnds[*oId2] = po_End;
    }
    fn_bCloseArena(iId);
    m_oArenas.erase(oIt);
    m_oPings.FUN_00566A80(iId);
    return true;
}

/* 0x004AC850 */
bool CArenaConnectionList::fn_bRemoveGroup(int iGroup)
{
    tSessions::iterator oIt = m_oArenas.find(fn_iGetArenaOf(iGroup));

    if (oIt == m_oArenas.end())
        return false;
    (*oIt).second.m_oGroups.erase(iGroup);
    return true;
}

/* 0x004AC9C0 */
void CArenaConnectionList::fn_vRemoveEnd(int iGroup)
{
    tEnds::iterator oIt = m_oEnds.find(iGroup);

    if (oIt == m_oEnds.end())
        return;
    for (tIds::iterator oId = m_oEnded.begin(); oId != m_oEnded.end(); oId++)
    {
        if (*oId == iGroup)
        {
            delete (*oIt).second;
            m_oEnds.erase(oIt);
            m_oEnded.erase(oId);
            return;
        }
    }
}

/* 0x004ACA50 */
void CArenaConnectionList::fn_vClearArenas(void)
{
    fn_vCloseArenas();
    m_oArenas.clear();
    m_oPings.FUN_00566A70();
    fn_vDeleteMessages();
    for (tEnds::iterator oIt = m_oEnds.begin(); oIt != m_oEnds.end(); oIt++)
        delete (*oIt).second;
    m_oEnds.clear();
    m_oEnded.clear();
    strcpy(m_a36_cName, "");
}

/* 0x004ACB70 */
bool CArenaConnectionList::fn_bSendToArena(int iId, unsigned char ucType, unsigned char ucReceiver, clDataList *po_Data)
{
    tSessions::iterator oIt = m_oArenas.find(iId);

    if (oIt == m_oArenas.end())
        return false;
    if (!fn_poFind(iId) && ucType == NET_eGS_FINDGROUP)
    {
        if (!(*oIt).second.m_ucState)
            fn_bJoinArena(iId);

        clDataList       *po_Copy = new clDataList(po_Data);
        clArenaMessage *po_Message = (clArenaMessage *)NET_fn_p_vMalloc(sizeof(clArenaMessage));

        po_Message->m_iId = iId;
        po_Message->m_poData = po_Copy;
        po_Message->m_ucReceiver = ucReceiver;
        po_Message->m_ucType = NET_eGS_FINDGROUP;
        po_Message->m_bArenaId = true;
        m_oWaiting.push_back(po_Message);
        return true;
    }
    return fn_bSend(iId, ucType, ucReceiver, po_Data);
}
