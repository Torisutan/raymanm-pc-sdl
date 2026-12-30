#include "NET/netgame.hpp"
#include "NET/netgamelan.hpp"
#include "NET/netsession.h"


/* 0x004A6770 */
void clOnlineSession::fn_vTakeMessage(unsigned char ucType)
{
    if (m_poMessage)
    {
        delete m_poMessage;
        m_poMessage = NULL;
    }
    m_poMessage = m_poQueue->fn_poGetMessage(ucType);
}

/* 0x004A67B0 */
bool clOnlineSession::fn_bReadAnswer(unsigned char ucType, unsigned char *p_ucResult, int *p_iError)
{
    unsigned char ucAnswered;

    if (!m_poMessage)
        return false;
    *p_ucResult = m_poMessage->m_ucType;
    if (*p_ucResult != NET_eGS_GSSUCCESS && *p_ucResult != NET_eGS_GSFAIL)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&ucAnswered, 1, 0))
        return false;
    if (ucAnswered != ucType)
        return false;
    if (*p_ucResult == NET_eGS_GSFAIL)
    {
        clDataList oList;

        if (!m_poMessage->m_poData->fn_bGetList(&oList, 1))
            return false;
        if (!oList.fn_bGetBytes(p_iError, 4, 0))
            return false;
    }
    return true;
}

/* 0x004A6970 */
bool clOnlineSession::fn_bReadGroup(clDataList *po_Data, char *szName, int *p_iId, int *p_iParentId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame)
{
    clDataStr *po_Text;

    if (!po_Data->fn_bFindDataStr(&po_Text, 0))
        return false;
    fn_vCopyText(szName, po_Text->c_str());
    if (!po_Data->fn_bGetBytes(p_iId, 4, 1))
        return false;
    if (!po_Data->fn_bGetBytes(p_iParentId, 4, 2))
        return false;
    if (!po_Data->fn_bGetBytes(p_iValue3, 4, 3))
        return false;
    if (!po_Data->fn_bGetBytes(p_iValue4, 4, 4))
        return false;
    if (!po_Data->fn_bGetBytes(p_iValue5, 4, 5))
        return false;
    if (!po_Data->fn_bGetBytes(p_iValue6, 4, 6))
        return false;
    if (!po_Data->fn_bFindDataStr(&po_Text, 7))
        return false;
    fn_vCopyText(szMaster, po_Text->c_str());
    if (!po_Data->fn_bGetBytes(p_iValue8, 4, 8))
        return false;
    if (!po_Data->fn_bFindDataStr(&po_Text, 9))
        return false;
    fn_vCopyText(szData, po_Text->c_str());
    if (!po_Data->fn_bFindDataStr(&po_Text, 10))
        return false;
    fn_vCopyText(szGame, po_Text->c_str());
    return true;
}

/* 0x004A6AE0 */
bool clOnlineSession::fn_bInit(CConnection *po_Connection, CMsgQueue *po_Queue, char *szName)
{
    if (!po_Connection || !szName)
        return false;
    if (!m_poArena)
        m_poArena = new CArenaConnectionList(po_Connection);
    m_poArena->fn_vSetNameInlined(szName);
    m_poConnection = po_Connection;
    m_poQueue = po_Queue;
    return true;
}

/* 0x004A6C30 */
bool clOnlineSession::fn_bArenaNewEvent(void)
{
    clDataStr *po_Text;
    int        iId;
    int        iNbIds;
    char       szName[33];
    char       szAddress[129];

    fn_vTakeMessage(NET_eGS_ARENANEW);
    if (!m_poMessage)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&iNbIds, 4, 1))
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 2))
        return false;
    fn_vCopyText(szName, po_Text->c_str());
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 3))
        return false;
    fn_vCopyText(szAddress, po_Text->c_str());
    if (!m_poArena->fn_bAddArena(iId, iNbIds, szName, szAddress))
        return false;
    return true;
}

/* 0x004A6D20 */
bool clOnlineSession::fn_bUpdate(void)
{
    if (!m_poArena->fn_bUpdateArenas())
        return false;
    return true;
}

/* 0x004A6D30 */
CCurMessage *clOnlineSession::fn_poReceive(void)
{
    return m_poArena->fn_poReceiveMessage();
}

/* 0x004A6D40 */
bool clOnlineSession::fn_bArenaRemovedEvent(void)
{
    int iId;

    fn_vTakeMessage(NET_eGS_ARENAREMOVED);
    if (!m_poMessage)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&iId, 4, 0))
        return false;
    if (!m_poArena->fn_bRemoveArena(iId))
        return false;
    return true;
}

/* 0x004A6D90 */
bool clOnlineSession::fn_bSendNetwork(int iId)
{
    unsigned long ulMask = 0;
    unsigned long ulAddress = 0;

    NET_fn_bGetNetwork(&ulAddress, &ulMask);
    clDataList oList;

    oList.fn_vAddBytes(&ulMask, 4);
    oList.fn_vAddBytes(&ulAddress, 4);
    if (m_poArena->fn_bSendToArena(iId, NET_eGS_NETWORK, 2, &oList))
        return true;
    else
        return false;
}

/* 0x004A6EF0 */
bool clOnlineSession::fn_bStart(void)
{
    if (!m_poConnection)
        return false;
    return true;
}

/* 0x004A6F00 */
bool clOnlineSession::fn_bStop(void)
{
    clDataList oList;

    m_poConnection->fn_bSend(NET_eGS_DISCONNECTSESSION, 1, &oList);
    if (m_poArena)
    {
        m_poArena->fn_vClearArenas();
        delete m_poArena;
        m_poArena = NULL;
    }
    return true;
}

/* 0x004A7010 */
bool clOnlineSession::fn_bLogin(char *szGame)
{
    clDataList oList;

    oList.fn_vAddText(szGame);
    if (m_poConnection->fn_bSend(NET_eGS_LOGINSESSION, 1, &oList))
        return true;
    else
        return false;
}

/* 0x004A7140 */
bool clOnlineSession::fn_bReadBeginGame(unsigned char *p_ucResult, int *p_iError, int *p_iId)
{
    clDataList oList;
    int        iIndex;

    fn_vTakeMessage(NET_eGS_BEGINGAME);
    if (!fn_bReadAnswer(NET_eGS_BEGINGAME, p_ucResult, p_iError))
        return false;
    if (!m_poMessage->m_poData->fn_bGetList(&oList, 1))
        return false;
    iIndex = (*p_ucResult == NET_eGS_GSSUCCESS) ? 0 : 1;
    if (!oList.fn_bGetBytes(p_iId, 4, iIndex))
        return false;
    return true;
}

/* 0x004A72D0 */
bool clOnlineSession::fn_bReadBeginClientHostGame(unsigned char *p_ucResult, int *p_iError, int *p_iId, char *szText1, char *szText2, char *szAddress, int *p_iPort)
{
    clDataList oList;

    fn_vTakeMessage(NET_eGS_BEGINCLIENTHOSTGAME);
    if (!fn_bReadAnswer(NET_eGS_BEGINCLIENTHOSTGAME, p_ucResult, p_iError))
        return false;
    if (!m_poMessage->m_poData->fn_bGetList(&oList, 1))
        return false;
    if (*p_ucResult == NET_eGS_GSFAIL)
    {
        if (!oList.fn_bGetBytes(p_iId, 4, 1))
            return false;
    }
    else
    {
        clDataStr *po_Text;

        if (!oList.fn_bGetBytes(p_iId, 4, 0))
            return false;
        if (!oList.fn_bFindDataStr(&po_Text, 1))
            return false;
        fn_vCopyText(szText1, po_Text->c_str());
        if (!oList.fn_bFindDataStr(&po_Text, 2))
            return false;
        fn_vCopyText(szText2, po_Text->c_str());
        if (!oList.fn_bFindDataStr(&po_Text, 3))
            return false;
        fn_vCopyText(szAddress, po_Text->c_str());
        if (!oList.fn_bGetBytes(p_iPort, 4, 4))
            return false;
    }
    return true;
}

/* 0x004A75B0 */
bool clOnlineSession::fn_bReadCreateSession(unsigned char *p_ucResult, int *p_iError, char *szName, int *p_iId)
{
    clDataList oList;
    clDataStr *po_Text;

    fn_vTakeMessage(NET_eGS_CREATESESSION);
    if (!fn_bReadAnswer(NET_eGS_CREATESESSION, p_ucResult, p_iError))
        return false;
    if (!m_poMessage->m_poData->fn_bGetList(&oList, 1))
        return false;
    if (*p_ucResult == NET_eGS_GSSUCCESS)
    {
        if (!oList.fn_bFindDataStr(&po_Text, 0))
            return false;
        fn_vCopyText(szName, po_Text->c_str());
        if (!oList.fn_bGetBytes(p_iId, 4, 1))
            return false;
    }
    else
    {
        if (!oList.fn_bGetBytes(p_iError, 4, 0))
            return false;
        if (!oList.fn_bFindDataStr(&po_Text, 1))
            return false;
        fn_vCopyText(szName, po_Text->c_str());
    }
    return true;
}

/* 0x004A7840 */
bool clOnlineSession::fn_bReadDeleteBasicGroup(int *p_iId)
{
    fn_vTakeMessage(NET_eGS_DELETEBASICGROUP);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_DELETEBASICGROUP)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    m_poArena->fn_bRemoveGroup(*p_iId);
    return true;
}

/* 0x004A78A0 */
bool clOnlineSession::fn_bReadGroupData(int *p_iId, char *szData, int *p_iSize)
{
    clDataBin *po_Data;

    if (!szData)
        fn_vTakeMessage(NET_eGS_GROUPDATA);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_GROUPDATA)
        return false;
    if (!szData)
    {
        if (!m_poMessage->m_poData->fn_bFindDataBin(&po_Data, 1))
            return false;
        *p_iSize = po_Data->fv_iGetSize();
        return true;
    }
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(szData, *p_iSize, 1))
        return false;
    return true;
}

/* 0x004A7940 */
bool clOnlineSession::fn_bReadGroupInfo(char *szName, int *p_iId, int *p_iParentId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame)
{
    fn_vTakeMessage(NET_eGS_GROUPINFO);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_GROUPINFO)
        return false;
    if (!fn_bReadGroup(m_poMessage->m_poData, szName, p_iId, p_iParentId, p_iValue3, p_iValue4, p_iValue5, p_iValue6, szMaster, p_iValue8, szData, szGame))
        return false;
    return true;
}

/* 0x004A79B0 */
bool clOnlineSession::fn_bReadJoinFailed(int *p_iId, int *p_iError)
{
    fn_vTakeMessage(NET_eGS_JOINFAILED);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_JOINFAILED)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iError, 4, 1))
        return false;
    return true;
}

/* 0x004A7A10 */
bool clOnlineSession::fn_bJoinArenaEvent(unsigned char *p_ucId, int *p_iPort)
{
    clDataList oList;
    int        iId;
    int        iPort;

    fn_vTakeMessage(NET_eGS_JOINARENA);
    if (!fn_bReadAnswer(NET_eGS_JOINARENA, p_ucId, p_iPort))
        return false;
    if (!m_poMessage->m_poData->fn_bGetList(&oList, 1))
        return false;
    if (*p_ucId == 0x27)
    {
        if (!oList.fn_bGetBytes(&iId, 4, 1))
            return false;
        m_poArena->fn_vArenaFailed(iId, *p_iPort);
    }
    else
    {
        if (!oList.fn_bGetBytes(&iId, 4, 0))
            return false;
        if (!oList.fn_bGetBytes(&iPort, 4, 1))
            return false;
        m_poArena->fn_bConnectArena(iId, iPort);
    }
    return true;
}

/* 0x004A7C80 */
bool clOnlineSession::fn_bReadJoinSession(unsigned char *p_ucResult, int *p_iError, int *p_iId)
{
    clDataList oList;
    int        iIndex;

    fn_vTakeMessage(NET_eGS_JOINSESSION);
    if (!fn_bReadAnswer(NET_eGS_JOINSESSION, p_ucResult, p_iError))
        return false;
    if (!m_poMessage->m_poData->fn_bGetList(&oList, 1))
        return false;
    iIndex = (*p_ucResult == NET_eGS_GSSUCCESS) ? 0 : 1;
    if (!oList.fn_bGetBytes(p_iId, 4, iIndex))
        return false;
    if (*p_ucResult == NET_eGS_GSSUCCESS)
        m_poArena->fn_vGroupJoined(*p_iId);
    return true;
}

/* 0x004A7E50 */
bool clOnlineSession::fn_bLoginArenaEvent(void)
{
    int iId;
    int iError;

    fn_vTakeMessage(NET_eGS_LOGINARENA);
    if (!m_poMessage)
        return false;
    clDataList oList;

    m_poMessage->m_poData->fn_bGetList(&oList, 1);
    switch (m_poMessage->m_ucType)
    {
    case NET_eGS_GSSUCCESS:
        if (!oList.fn_bGetBytes(&iId, 4, 0))
            return false;
        fn_bSendNetwork(iId);
        m_poArena->fn_bArenaReady(iId);
        break;
    case NET_eGS_GSFAIL:
        if (!oList.fn_bGetBytes(&iError, 4, 0))
            return false;
        if (!oList.fn_bGetBytes(&iId, 4, 1))
            return false;
        m_poArena->fn_vArenaFailed(iId, iError);
        break;
    }
    return true;
}

/* 0x004A8060 */
bool clOnlineSession::fn_bReadLoginSession(unsigned char *p_ucResult, int *p_iError)
{
    fn_vTakeMessage(NET_eGS_LOGINSESSION);
    if (!fn_bReadAnswer(NET_eGS_LOGINSESSION, p_ucResult, p_iError))
        return false;
    return true;
}

/* 0x004A8090 */
bool clOnlineSession::fn_bReadMasterChanged(int *p_iId, char *szName)
{
    clDataStr *po_Text;

    fn_vTakeMessage(NET_eGS_MASTERCHANGED);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_MASTERCHANGED)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 1))
        return false;
    fn_vCopyText(szName, po_Text->c_str());
    return true;
}

/* 0x004A8110 */
bool clOnlineSession::fn_bReadPlayerKick(int *p_iId, char *szText, char *szName)
{
    clDataStr *po_Text;

    fn_vTakeMessage(NET_eGS_PLAYERKICK);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_PLAYERKICK)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 1))
        return false;
    fn_vCopyText(szText, po_Text->c_str());
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 2))
        return false;
    fn_vCopyText(szName, po_Text->c_str());
    return true;
}

/* 0x004A81C0 */
bool clOnlineSession::fn_bReadNewBasicGroup(char *szName, int *p_iId, int *p_iParentId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame, char *szExtraData)
{
    clDataStr *po_Text;

    fn_vTakeMessage(NET_eGS_NEWBASICGROUP);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_NEWBASICGROUP)
        return false;
    if (!fn_bReadGroup(m_poMessage->m_poData, szName, p_iId, p_iParentId, p_iValue3, p_iValue4, p_iValue5, p_iValue6, szMaster, p_iValue8, szData, szGame))
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 11))
        return false;
    fn_vCopyText(szExtraData, po_Text->c_str());
    m_poArena->fn_bAddGroup(*p_iId);
    return true;
}

/* 0x004A8280 */
bool clOnlineSession::fn_bReadMessage183(int *p_iId, int *p_iValue)
{
    fn_vTakeMessage(NET_eGS_MESSAGE183);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_MESSAGE183)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iValue, 4, 1))
        return false;
    return true;
}

/* 0x004A82E0 */
bool clOnlineSession::fn_bAnswerPing(void)
{
    int iId;

    fn_vTakeMessage(NET_eGS_PING);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_PING)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&iId, 4, 0))
        return false;
    clDataList oList;

    if (m_poArena->fn_bSendToArena(iId, NET_eGS_PING, 2, &oList))
        return true;
    else
        return false;
}

/* 0x004A8430 */
bool clOnlineSession::fn_bReadJoinNew(char *szName, int *p_iId, unsigned char *p_ucFlag)
{
    clDataStr *po_Text;
    unsigned char ucValue;

    fn_vTakeMessage(NET_eGS_JOINNEW);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_JOINNEW)
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 0))
        return false;
    fn_vCopyText(szName, po_Text->c_str());
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 1))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&ucValue, 1, 2))
        return false;
    *p_ucFlag = ucValue != 0;
    return true;
}

/* 0x004A84E0 */
bool clOnlineSession::fn_bReadJoinLeave(char *szName, int *p_iId)
{
    clDataStr *po_Text;

    fn_vTakeMessage(NET_eGS_JOINLEAVE);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_JOINLEAVE)
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 0))
        return false;
    fn_vCopyText(szName, po_Text->c_str());
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 1))
        return false;
    return true;
}

/* 0x004A8550 */
bool clOnlineSession::fn_bReadFindGroup(int *p_iId, char *szName)
{
    clDataStr *po_Text;
    char      *szText;

    fn_vTakeMessage(NET_eGS_FINDGROUP);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_FINDGROUP)
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 0))
        return false;
    szText = (char *)po_Text->c_str();
    fn_vCopyText(szName, szText);
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 1))
        return false;
    if (*p_iId == 0)
    {
        clDataList oList;

        if (!m_poMessage->m_poData->fn_bGetList(&oList, 2))
            return false;
        if (oList.size() - 1 > 0 && strlen(szName) > 0)
        {
            int iId;

            oList.pop_front();
            if (!oList.fn_bGetBytes(&iId, 4, 0))
                return false;

            clDataList oAnswer;

            oAnswer.fn_vAddText(szName);
            oAnswer.fn_vAddList(&oList);
            if (m_poArena->fn_bSendToArena(iId, NET_eGS_FINDGROUP, 2, &oAnswer))
            {
                *p_iId = -1;
                return true;
            }
        }
    }
    return true;
}

/* 0x004A87E0 */
bool clOnlineSession::fn_bReadSessionNew(char *szName, int *p_iId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame, int *p_iParentId)
{
    clDataStr *po_Text;

    fn_vTakeMessage(NET_eGS_SESSIONNEW);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_SESSIONNEW)
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 0))
        return false;
    fn_vCopyText(szName, po_Text->c_str());
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 1))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iParentId, 4, 2))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iValue3, 4, 3))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iValue4, 4, 4))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iValue5, 4, 5))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iValue6, 4, 6))
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 7))
        return false;
    fn_vCopyText(szMaster, po_Text->c_str());
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iValue8, 4, 8))
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 9))
        return false;
    fn_vCopyText(szData, po_Text->c_str());
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 10))
        return false;
    fn_vCopyText(szGame, po_Text->c_str());
    return true;
}

/* 0x004A89A0 */
bool clOnlineSession::fn_bReadUpdateSessionState(int *p_iId, int *p_iState)
{
    fn_vTakeMessage(NET_eGS_UPDATESESSIONSTATE);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_UPDATESESSIONSTATE)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iState, 4, 1))
        return false;
    return true;
}

/* 0x004A8A00 */
bool clOnlineSession::fn_bReadSessionRemove(int *p_iId)
{
    fn_vTakeMessage(NET_eGS_SESSIONREMOVE);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_SESSIONREMOVE)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return true;
}

/* 0x004A8A40 */
bool clOnlineSession::fn_bReadMessage147(unsigned char *p_ucResult, int *p_iError, int *p_iId)
{
    clDataList oList;
    int        iIndex;

    fn_vTakeMessage(NET_eGS_MESSAGE147);
    if (!fn_bReadAnswer(NET_eGS_MESSAGE147, p_ucResult, p_iError))
        return false;
    if (!m_poMessage->m_poData->fn_bGetList(&oList, 1))
        return false;
    iIndex = (*p_ucResult == NET_eGS_GSSUCCESS) ? 0 : 1;
    if (!oList.fn_bGetBytes(p_iId, 4, iIndex))
        return false;
    return true;
}

/* 0x004A8BE0 */
bool clOnlineSession::fn_bReadStartGame(int *p_iId, char *szAddress, int *p_iPort, char *szOtherAddress)
{
    clDataStr *po_Text;
    clDataStr *po_Text2;

    fn_vTakeMessage(NET_eGS_STARTGAME);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_STARTGAME)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 1))
        return false;
    fn_vCopyText(szAddress, po_Text->c_str());
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iPort, 4, 2))
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text2, 3))
        fn_vCopyText(szOtherAddress, "");
    else
        fn_vCopyText(szOtherAddress, po_Text2->c_str());
    return true;
}

/* 0x004A8CD0 */
bool clOnlineSession::fn_bReadUpdatePlayerPing(char *szName, int *p_iId, unsigned char *p_ucPing)
{
    clDataStr *po_Text;

    fn_vTakeMessage(NET_eGS_UPDATEPLAYERPING);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_UPDATEPLAYERPING)
        return false;
    if (!m_poMessage->m_poData->fn_bFindDataStr(&po_Text, 0))
        return false;
    fn_vCopyText(szName, po_Text->c_str());
    if (!m_poMessage->m_poData->fn_bGetBytes(p_ucPing, 1, 1))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 2))
        return false;
    return true;
}

/* 0x004A8D60 */
bool clOnlineSession::fn_bReadUpdateGroupPing(int *p_iId, unsigned char *p_ucPing)
{
    fn_vTakeMessage(NET_eGS_UPDATEGROUPPING);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_UPDATEGROUPPING)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_ucPing, 1, 1))
        return false;
    return true;
}

/* 0x004A8DC0 */
bool clOnlineSession::fn_bReadUpdateGroupSize(int *p_iId, int *p_iSize)
{
    fn_vTakeMessage(NET_eGS_UPDATEGROUPSIZE);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_UPDATEGROUPSIZE)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iSize, 4, 1))
        return false;
    return true;
}

/* 0x004A8E20 */
bool clOnlineSession::fn_bReadSetGroupSzData(unsigned char *p_ucResult, int *p_iError, int *p_iId)
{
    clDataList oList;
    int        iIndex;

    fn_vTakeMessage(NET_eGS_SETGROUPSZDATA);
    if (!fn_bReadAnswer(NET_eGS_SETGROUPSZDATA, p_ucResult, p_iError))
        return false;
    if (!m_poMessage->m_poData->fn_bGetList(&oList, 1))
        return false;
    iIndex = (*p_ucResult == NET_eGS_GSSUCCESS) ? 0 : 1;
    if (!oList.fn_bGetBytes(p_iId, 4, iIndex))
        return false;
    return true;
}

/* 0x004A8FC0 */
bool clOnlineSession::fn_bReadGroupSzData(int *p_iId, char *szData)
{
    fn_vTakeMessage(NET_eGS_GROUPSZDATA);
    if (!m_poMessage)
        return false;
    if (m_poMessage->m_ucType != NET_eGS_GROUPSZDATA)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szData, 1, 1025))
        return false;
    return true;
}

/* 0x004A9020 */
bool clOnlineSession::fn_bSetBeginGame(void (*pf_vCallback)(unsigned char, int, int))
{
    m_poCallbacks->fn_vSetBeginGame(pf_vCallback);
    return true;
}

/* 0x004A9040 */
bool clOnlineSession::fn_bSetCreateSession(void (*pf_vCallback)(unsigned char, int, char *, int))
{
    m_poCallbacks->fn_vSetCreateSession(pf_vCallback);
    return true;
}

/* 0x004A9060 */
bool clOnlineSession::fn_bSetDeleteBasicGroup(void (*pf_vCallback)(int))
{
    m_poCallbacks->fn_vSetDeleteBasicGroup(pf_vCallback);
    return true;
}

/* 0x004A9080 */
bool clOnlineSession::fn_bSetLoginSession(void (*pf_vCallback)(unsigned char, int))
{
    m_poCallbacks->fn_vSetLoginSession(pf_vCallback);
    return true;
}

/* 0x004A90A0 */
bool clOnlineSession::fn_bSetMasterChanged(void (*pf_vCallback)(int, char *))
{
    m_poCallbacks->fn_vSetMasterChanged(pf_vCallback);
    return true;
}

/* 0x004A90C0 */
bool clOnlineSession::fn_bSetPlayerKick(void (*pf_vCallback)(int, char *, char *))
{
    m_poCallbacks->fn_vSetPlayerKick(pf_vCallback);
    return true;
}

/* 0x004A90E0 */
bool clOnlineSession::fn_bSetNewBasicGroup(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *))
{
    m_poCallbacks->fn_vSetNewBasicGroup(pf_vCallback);
    return true;
}

/* 0x004A9100 */
bool clOnlineSession::fn_bSetMessage183(void (*pf_vCallback)(int, int))
{
    m_poCallbacks->fn_vSetMessage183(pf_vCallback);
    return true;
}

/* 0x004A9120 */
bool clOnlineSession::fn_bSetJoinNew(void (*pf_vCallback)(char *, int, unsigned char))
{
    m_poCallbacks->fn_vSetJoinNew(pf_vCallback);
    return true;
}

/* 0x004A9140 */
bool clOnlineSession::fn_bSetJoinLeave(void (*pf_vCallback)(char *, int))
{
    m_poCallbacks->fn_vSetJoinLeave(pf_vCallback);
    return true;
}

/* 0x004A9160 */
bool clOnlineSession::fn_bSetFindGroup(void (*pf_vCallback)(int, char *))
{
    m_poCallbacks->fn_vSetFindGroup(pf_vCallback);
    return true;
}

/* 0x004A9180 */
bool clOnlineSession::fn_bSetSessionNew(void (*pf_vCallback)(char *, int, int, int, int, int, char *, int, char *, char *, int))
{
    m_poCallbacks->fn_vSetSessionNew(pf_vCallback);
    return true;
}

/* 0x004A91A0 */
bool clOnlineSession::fn_bSetUpdateSessionState(void (*pf_vCallback)(int, int))
{
    m_poCallbacks->fn_vSetUpdateSessionState(pf_vCallback);
    return true;
}

/* 0x004A91C0 */
bool clOnlineSession::fn_bSetSessionRemove(void (*pf_vCallback)(int))
{
    m_poCallbacks->fn_vSetSessionRemove(pf_vCallback);
    return true;
}

/* 0x004A91E0 */
bool clOnlineSession::fn_bSetMessage147(void (*pf_vCallback)(unsigned char, int, int))
{
    m_poCallbacks->fn_vSetMessage147(pf_vCallback);
    return true;
}

/* 0x004A9200 */
bool clOnlineSession::fn_bSetStartGame(void (*pf_vCallback)(int, char *, int, char *))
{
    m_poCallbacks->fn_vSetStartGame(pf_vCallback);
    return true;
}

/* 0x004A9220 */
bool clOnlineSession::fn_bSetUpdatePlayerPing(void (*pf_vCallback)(char *, int, unsigned char))
{
    m_poCallbacks->fn_vSetUpdatePlayerPing(pf_vCallback);
    return true;
}

/* 0x004A9240 */
bool clOnlineSession::fn_bSetUpdateGroupPing(void (*pf_vCallback)(int, unsigned char))
{
    m_poCallbacks->fn_vSetUpdateGroupPing(pf_vCallback);
    return true;
}

/* 0x004A9260 */
bool clOnlineSession::fn_bSetUpdateGroupSize(void (*pf_vCallback)(int, int))
{
    m_poCallbacks->fn_vSetUpdateGroupSize(pf_vCallback);
    return true;
}

/* 0x004A9280 */
bool clOnlineSession::fn_bSetDisconnected(void (*pf_vCallback)(void))
{
    m_poCallbacks->fn_vSetDisconnected(pf_vCallback);
    return true;
}

/* 0x004A92A0 */
bool clOnlineSession::fn_bBeginGameEvent(void)
{
    unsigned char ucResult;
    int iError;
    int iId;

    if (fn_bReadBeginGame(&ucResult, &iError, &iId))
    {
        m_poCallbacks->fv_vBeginGame(ucResult, iError, iId);
        return true;
    }
    return false;
}

/* 0x004A92F0 */
bool clOnlineSession::fn_bBeginClientHostGameEvent(void)
{
    unsigned char ucResult;
    int iError;
    int iId;
    char szText1[33];
    char szText2[33];
    char szAddress[129];
    int iPort;

    if (fn_bReadBeginClientHostGame(&ucResult, &iError, &iId, szText1, szText2, szAddress, &iPort))
    {
        m_poCallbacks->fv_vBeginClientHostGame(ucResult, iError, iId, szText1, szText2, szAddress, iPort);
        return true;
    }
    return false;
}

/* 0x004A9370 */
bool clOnlineSession::fn_bCreateSessionEvent(void)
{
    unsigned char ucResult;
    int iError;
    char szName[33];
    int iId;

    if (fn_bReadCreateSession(&ucResult, &iError, szName, &iId))
    {
        m_poCallbacks->fv_vCreateSession(ucResult, iError, szName, iId);
        return true;
    }
    return false;
}

/* 0x004A93C0 */
bool clOnlineSession::fn_bDeleteBasicGroupEvent(void)
{
    int iId;

    if (fn_bReadDeleteBasicGroup(&iId))
    {
        m_poCallbacks->fv_vDeleteBasicGroup(iId);
        return true;
    }
    return false;
}

/* 0x004A93F0 */
bool clOnlineSession::fn_bGroupDataEvent(void)
{
    int iId;
    int iSize;
    char *szText;

    if (fn_bReadGroupData(&iId, NULL, &iSize))
    {
        szText = (char *)NET_fn_p_vMalloc(iSize);
        if (fn_bReadGroupData(&iId, szText, &iSize))
        {
            m_poCallbacks->fv_vGroupData(iId, szText, iSize);
            NET_fn_vFree(szText);
            return true;
        }
        NET_fn_vFree(szText);
    }
    return false;
}

/* 0x004A9460 */
bool clOnlineSession::fn_bGroupInfoEvent(void)
{
    char szName[33];
    int iId;
    int iParentId;
    int iValue3;
    int iValue4;
    int iValue5;
    int iValue6;
    char szMaster[16];
    int iValue8;
    char szData[1024];
    char szGame[33];

    if (fn_bReadGroupInfo(szName, &iId, &iParentId, &iValue3, &iValue4, &iValue5, &iValue6, szMaster, &iValue8, szData, szGame))
    {
        m_poCallbacks->fv_vGroupInfo(szName, iId, iParentId, iValue3, iValue4, iValue5, iValue6, szMaster, iValue8, szData, szGame);
        return true;
    }
    return false;
}

/* 0x004A9500 */
bool clOnlineSession::fn_bJoinFailedEvent(void)
{
    int iId;
    int iError;

    if (fn_bReadJoinFailed(&iId, &iError))
    {
        m_poCallbacks->fv_vJoinFailed(iId, iError);
        return true;
    }
    return false;
}

/* 0x004A9540 */
bool clOnlineSession::fn_bJoinSessionEvent(void)
{
    unsigned char ucResult;
    int iError;
    int iId;

    if (fn_bReadJoinSession(&ucResult, &iError, &iId))
    {
        m_poCallbacks->fv_vJoinSession(ucResult, iError, iId);
        return true;
    }
    return false;
}

/* 0x004A9590 */
bool clOnlineSession::fn_bLoginSessionEvent(void)
{
    unsigned char ucResult;
    int iError;

    if (fn_bReadLoginSession(&ucResult, &iError))
    {
        m_poCallbacks->fv_vLoginSession(ucResult, iError);
        return true;
    }
    return false;
}

/* 0x004A95D0 */
bool clOnlineSession::fn_bMasterChangedEvent(void)
{
    int iId;
    char szName[16];

    if (fn_bReadMasterChanged(&iId, szName))
    {
        m_poCallbacks->fv_vMasterChanged(iId, szName);
        return true;
    }
    return false;
}

/* 0x004A9610 */
bool clOnlineSession::fn_bPlayerKickEvent(void)
{
    int iId;
    char szText[129];
    char szName[33];

    if (fn_bReadPlayerKick(&iId, szText, szName))
    {
        m_poCallbacks->fv_vPlayerKick(iId, szText, szName);
        return true;
    }
    return false;
}

/* 0x004A9660 */
bool clOnlineSession::fn_bNewBasicGroupEvent(void)
{
    char szName[33];
    int iId;
    int iParentId;
    int iValue3;
    int iValue4;
    int iValue5;
    int iValue6;
    char szMaster[16];
    int iValue8;
    char szData[1024];
    char szGame[33];
    char szExtraData[1024];

    if (fn_bReadNewBasicGroup(szName, &iId, &iParentId, &iValue3, &iValue4, &iValue5, &iValue6, szMaster, &iValue8, szData, szGame, szExtraData))
    {
        m_poCallbacks->fv_vNewBasicGroup(szName, iId, iParentId, iValue3, iValue4, iValue5, iValue6, szMaster, iValue8, szData, szGame, szExtraData);
        return true;
    }
    return false;
}

/* 0x004A9710 */
bool clOnlineSession::fn_bMessage183Event(void)
{
    int iId;
    int iValue;

    if (fn_bReadMessage183(&iId, &iValue))
    {
        m_poCallbacks->fv_vMessage183(iId, iValue);
        return true;
    }
    return false;
}

/* 0x004A9750 */
bool clOnlineSession::fn_bJoinNewEvent(void)
{
    char szName[16];
    int iId;
    unsigned char ucFlag;

    if (fn_bReadJoinNew(szName, &iId, &ucFlag))
    {
        m_poCallbacks->fv_vJoinNew(szName, iId, ucFlag);
        return true;
    }
    return false;
}

/* 0x004A97A0 */
bool clOnlineSession::fn_bJoinLeaveEvent(void)
{
    char szName[16];
    int iId;

    if (fn_bReadJoinLeave(szName, &iId))
    {
        m_poCallbacks->fv_vJoinLeave(szName, iId);
        return true;
    }
    return false;
}

/* 0x004A97E0 */
bool clOnlineSession::fn_bFindGroupEvent(void)
{
    int iId;
    char szName[33];

    if (fn_bReadFindGroup(&iId, szName))
    {
        m_poCallbacks->fv_vFindGroup(iId, szName);
        return true;
    }
    return false;
}

/* 0x004A9820 */
bool clOnlineSession::fn_bSessionNewEvent(void)
{
    char szName[33];
    int iId;
    int iValue3;
    int iValue4;
    int iValue5;
    int iValue6;
    char szMaster[16];
    int iValue8;
    char szData[1024];
    char szGame[33];
    int iParentId;

    if (fn_bReadSessionNew(szName, &iId, &iValue3, &iValue4, &iValue5, &iValue6, szMaster, &iValue8, szData, szGame, &iParentId))
    {
        m_poCallbacks->fv_vSessionNew(szName, iId, iValue3, iValue4, iValue5, iValue6, szMaster, iValue8, szData, szGame, iParentId);
        return true;
    }
    return false;
}

/* 0x004A98D0 */
bool clOnlineSession::fn_bUpdateSessionStateEvent(void)
{
    int iId;
    int iState;

    if (fn_bReadUpdateSessionState(&iId, &iState))
    {
        m_poCallbacks->fv_vUpdateSessionState(iId, iState);
        return true;
    }
    return false;
}

/* 0x004A9910 */
bool clOnlineSession::fn_bSessionRemoveEvent(void)
{
    int iId;

    if (fn_bReadSessionRemove(&iId))
    {
        m_poCallbacks->fv_vSessionRemove(iId);
        return true;
    }
    return false;
}

/* 0x004A9940 */
bool clOnlineSession::fn_bMessage147Event(void)
{
    unsigned char ucResult;
    int iError;
    int iId;

    if (fn_bReadMessage147(&ucResult, &iError, &iId))
    {
        m_poCallbacks->fv_vMessage147(ucResult, iError, iId);
        return true;
    }
    return false;
}

/* 0x004A9990 */
bool clOnlineSession::fn_bStartGameEvent(void)
{
    int iId;
    char szAddress[129];
    int iPort;
    char szOtherAddress[129];

    if (fn_bReadStartGame(&iId, szAddress, &iPort, szOtherAddress))
    {
        m_poCallbacks->fv_vStartGame(iId, szAddress, iPort, szOtherAddress);
        return true;
    }
    return false;
}

/* 0x004A99F0 */
bool clOnlineSession::fn_bUpdatePlayerPingEvent(void)
{
    char szName[16];
    int iId;
    unsigned char ucPing;

    if (fn_bReadUpdatePlayerPing(szName, &iId, &ucPing))
    {
        m_poCallbacks->fv_vUpdatePlayerPing(szName, iId, ucPing);
        return true;
    }
    return false;
}

/* 0x004A9A40 */
bool clOnlineSession::fn_bUpdateGroupPingEvent(void)
{
    int iId;
    unsigned char ucPing;

    if (fn_bReadUpdateGroupPing(&iId, &ucPing))
    {
        m_poCallbacks->fv_vUpdateGroupPing(iId, ucPing);
        return true;
    }
    return false;
}

/* 0x004A9A80 */
bool clOnlineSession::fn_bUpdateGroupSizeEvent(void)
{
    int iId;
    int iSize;

    if (fn_bReadUpdateGroupSize(&iId, &iSize))
    {
        m_poCallbacks->fv_vUpdateGroupSize(iId, iSize);
        return true;
    }
    return false;
}

/* 0x004A9AC0 */
bool clOnlineSession::fn_bDisconnectedEvent(void)
{
    m_poCallbacks->fv_vDisconnected();
    return true;
}

/* 0x004A9AD0 */
bool clOnlineSession::fn_bSetGroupSzDataEvent(void)
{
    unsigned char ucResult;
    int iError;
    int iId;

    if (fn_bReadSetGroupSzData(&ucResult, &iError, &iId))
    {
        m_poCallbacks->fv_vSetGroupSzData(ucResult, iError, iId);
        return true;
    }
    return false;
}

/* 0x004A9B20 */
bool clOnlineSession::fn_bGroupSzDataEvent(void)
{
    int iId;
    char szData[1025];

    if (fn_bReadGroupSzData(&iId, szData))
    {
        m_poCallbacks->fv_vGroupSzData(iId, szData);
        return true;
    }
    return false;
}

void clOnlineSession::fn_vCopyText(char *szDest, const char *szSource)
{
    strcpy(szDest, szSource);
}

bool clOnlineSession::fn_bSetJoinFailed(void (*pf_vCallback)(int, int))
{
    m_poCallbacks->fn_vSetJoinFailed(pf_vCallback);
    return true;
}

bool clOnlineSession::fn_bSetJoinSession(void (*pf_vCallback)(unsigned char, int, int))
{
    m_poCallbacks->fn_vSetJoinSession(pf_vCallback);
    return true;
}

bool clOnlineSession::fn_bSetGroupData(void (*pf_vCallback)(int, char *, int))
{
    m_poCallbacks->fn_vSetGroupData(pf_vCallback);
    return true;
}

bool clOnlineSession::fn_bSetGroupInfo(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *))
{
    m_poCallbacks->fn_vSetGroupInfo(pf_vCallback);
    return true;
}
