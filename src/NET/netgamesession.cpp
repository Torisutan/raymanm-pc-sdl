#include "NET/netgame.hpp"
#include "NET/netgamelan.hpp"
#include "NET/netsession.h"

/* 0x004A6770 */
bool clOnlineSession::fn_bTakeMessage(unsigned char ucType)
{
    delete m_poMessage;
    m_poMessage = m_poQueue->fn_poGetMessage(ucType);
    return m_poMessage && m_poMessage->m_ucType == ucType;
}

/* 0x004A67B0 */
bool clOnlineSession::fn_bReadAnswer(unsigned char ucType, unsigned char *p_ucResult, int *p_iError, clDataList *po_Data)
{
    unsigned char ucAnswered;

    fn_bTakeMessage(ucType);
    if (!m_poMessage)
        return false;
    *p_ucResult = m_poMessage->m_ucType;
    if (*p_ucResult != NET_eGS_GSSUCCESS && *p_ucResult != NET_eGS_GSFAIL)
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&ucAnswered, 1, 0) || ucAnswered != ucType)
        return false;
    /* without data the list is empty */
    m_poMessage->m_poData->fn_bGetList(po_Data, 1);
    if (*p_ucResult == NET_eGS_GSFAIL)
        return po_Data->fn_bGetBytes(p_iError, 4, 0);
    return true;
}

/* 0x004A6970 */
bool clOnlineSession::fn_bReadGroup(clDataList *po_Data, char *szName, int *p_iId, int *p_iParentId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame)
{
    if (!po_Data->fn_bGetTextCut(szName, 0, NET_C_iNameSize))
        return false;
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
    if (!po_Data->fn_bGetTextCut(szMaster, 7, NET_C_iPlayerNameSize))
        return false;
    if (!po_Data->fn_bGetBytes(p_iValue8, 4, 8))
        return false;
    if (!po_Data->fn_bGetTextCut(szData, 9, NET_C_iDataSize))
        return false;
    return po_Data->fn_bGetTextCut(szGame, 10, NET_C_iNameSize);
}

/* 0x004A6AE0 */
bool clOnlineSession::fn_bInit(CConnection *po_Connection, CMsgQueue *po_Queue, char *szName)
{
    if (!po_Connection || !szName)
        return false;
    if (!m_poArena)
        m_poArena = new CArenaConnectionList(po_Connection);
    strcpy(m_poArena->m_a36_cName, szName);
    m_poConnection = po_Connection;
    m_poQueue = po_Queue;
    return true;
}

/* 0x004A6C30 */
bool clOnlineSession::fn_bArenaNewEvent(void)
{
    int  iId;
    int  iNbIds;
    char szName[NET_C_iNameSize];
    char szAddress[NET_C_iAddressSize];

    if (!fn_bTakeMessage(NET_eGS_ARENANEW))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&iNbIds, 4, 1))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szName, 2, NET_C_iNameSize))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szAddress, 3, NET_C_iAddressSize))
        return false;
    return m_poArena->fn_bAddArena(iId, iNbIds, szName, szAddress);
}

/* 0x004A6D20 */
bool clOnlineSession::fn_bUpdate(void)
{
    return m_poArena->fn_bUpdateArenas();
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

    if (!fn_bTakeMessage(NET_eGS_ARENAREMOVED))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&iId, 4, 0))
        return false;
    return m_poArena->fn_bRemoveArena(iId);
}

/* 0x004A6D90 */
bool clOnlineSession::fn_bSendNetwork(int iId)
{
    unsigned long ulMask = 0;
    unsigned long ulAddress = 0;
    clDataList    oList;

    NET_fn_bGetNetwork(&ulAddress, &ulMask);
    oList.fn_vAddBytes(&ulMask, 4);
    oList.fn_vAddBytes(&ulAddress, 4);
    return m_poArena->fn_bSendToArena(iId, NET_eGS_NETWORK, 2, &oList);
}

/* 0x004A6EF0 */
bool clOnlineSession::fn_bStart(void)
{
    return m_poConnection != NULL;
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
    return m_poConnection->fn_bSend(NET_eGS_LOGINSESSION, 1, &oList);
}

/* 0x004A7140 */
bool clOnlineSession::fn_bReadBeginGame(unsigned char *p_ucResult, int *p_iError, int *p_iId)
{
    clDataList oList;

    if (!fn_bReadAnswer(NET_eGS_BEGINGAME, p_ucResult, p_iError, &oList))
        return false;
    return oList.fn_bGetBytes(p_iId, 4, *p_ucResult == NET_eGS_GSSUCCESS ? 0 : 1);
}

/* 0x004A72D0 */
bool clOnlineSession::fn_bReadBeginClientHostGame(unsigned char *p_ucResult, int *p_iError, int *p_iId, char *szText1, char *szText2, char *szAddress, int *p_iPort)
{
    clDataList oList;

    if (!fn_bReadAnswer(NET_eGS_BEGINCLIENTHOSTGAME, p_ucResult, p_iError, &oList))
        return false;
    if (*p_ucResult == NET_eGS_GSFAIL)
    {
        if (!oList.fn_bGetBytes(p_iId, 4, 1))
            return false;
    }
    else
    {
        if (!oList.fn_bGetBytes(p_iId, 4, 0))
            return false;
        if (!oList.fn_bGetTextCut(szText1, 1, NET_C_iNameSize))
            return false;
        if (!oList.fn_bGetTextCut(szText2, 2, NET_C_iNameSize))
            return false;
        if (!oList.fn_bGetTextCut(szAddress, 3, NET_C_iAddressSize))
            return false;
        if (!oList.fn_bGetBytes(p_iPort, 4, 4))
            return false;
    }
    return true;
}

/* 0x004A75B0 */
bool clOnlineSession::fn_bReadCreateSession(unsigned char *p_ucResult, int *p_iError, char *szName, int *p_iId)
{
    clDataList oList;

    if (!fn_bReadAnswer(NET_eGS_CREATESESSION, p_ucResult, p_iError, &oList))
        return false;
    if (*p_ucResult == NET_eGS_GSSUCCESS)
    {
        if (!oList.fn_bGetTextCut(szName, 0, NET_C_iNameSize))
            return false;
        if (!oList.fn_bGetBytes(p_iId, 4, 1))
            return false;
    }
    else
    {
        if (!oList.fn_bGetTextCut(szName, 1, NET_C_iNameSize))
            return false;
    }
    return true;
}

/* 0x004A7840 */
bool clOnlineSession::fn_bReadDeleteBasicGroup(int *p_iId)
{
    if (!fn_bTakeMessage(NET_eGS_DELETEBASICGROUP))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    m_poArena->fn_bRemoveGroup(*p_iId);
    return true;
}

/* 0x004A78A0 */
/* without szData only the size; then the same message again, with a place of that size */
bool clOnlineSession::fn_bReadGroupData(int *p_iId, char *szData, int *p_iSize)
{
    clDataBin *po_Data;

    if (!szData)
    {
        if (!fn_bTakeMessage(NET_eGS_GROUPDATA) || !m_poMessage->m_poData->fn_bFindDataBin(&po_Data, 1))
            return false;
        *p_iSize = po_Data->fv_iGetSize();
        return true;
    }
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return m_poMessage->m_poData->fn_bGetBytes(szData, *p_iSize, 1);
}

/* 0x004A7940 */
bool clOnlineSession::fn_bReadGroupInfo(char *szName, int *p_iId, int *p_iParentId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame)
{
    if (!fn_bTakeMessage(NET_eGS_GROUPINFO))
        return false;
    return fn_bReadGroup(m_poMessage->m_poData, szName, p_iId, p_iParentId, p_iValue3, p_iValue4, p_iValue5, p_iValue6, szMaster, p_iValue8, szData, szGame);
}

/* 0x004A79B0 */
bool clOnlineSession::fn_bReadJoinFailed(int *p_iId, int *p_iError)
{
    if (!fn_bTakeMessage(NET_eGS_JOINFAILED))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return m_poMessage->m_poData->fn_bGetBytes(p_iError, 4, 1);
}

/* 0x004A7A10 */
bool clOnlineSession::fn_bJoinArenaEvent(void)
{
    clDataList    oList;
    unsigned char ucResult;
    int           iError;
    int           iId;
    int           iPort;

    if (!fn_bReadAnswer(NET_eGS_JOINARENA, &ucResult, &iError, &oList))
        return false;
    if (ucResult == NET_eGS_GSFAIL)
    {
        if (!oList.fn_bGetBytes(&iId, 4, 1))
            return false;
        m_poArena->fn_vArenaFailed(iId, iError);
        return true;
    }
    if (!oList.fn_bGetBytes(&iId, 4, 0) || !oList.fn_bGetBytes(&iPort, 4, 1))
        return false;
    m_poArena->fn_bConnectArena(iId, iPort);
    return true;
}

/* 0x004A7C80 */
bool clOnlineSession::fn_bReadJoinSession(unsigned char *p_ucResult, int *p_iError, int *p_iId)
{
    clDataList oList;

    if (!fn_bReadAnswer(NET_eGS_JOINSESSION, p_ucResult, p_iError, &oList))
        return false;
    if (!oList.fn_bGetBytes(p_iId, 4, *p_ucResult == NET_eGS_GSSUCCESS ? 0 : 1))
        return false;
    if (*p_ucResult == NET_eGS_GSSUCCESS)
        m_poArena->fn_vGroupJoined(*p_iId);
    return true;
}

/* 0x004A7E50 */
bool clOnlineSession::fn_bLoginArenaEvent(void)
{
    clDataList    oList;
    unsigned char ucResult;
    int           iError;
    int           iId;

    if (!fn_bReadAnswer(NET_eGS_LOGINARENA, &ucResult, &iError, &oList))
        return false;
    if (!oList.fn_bGetBytes(&iId, 4, ucResult == NET_eGS_GSSUCCESS ? 0 : 1))
        return false;
    if (ucResult == NET_eGS_GSFAIL)
    {
        m_poArena->fn_vArenaFailed(iId, iError);
        return true;
    }
    fn_bSendNetwork(iId);
    m_poArena->fn_bArenaReady(iId);
    return true;
}

/* 0x004A8060 */
bool clOnlineSession::fn_bReadLoginSession(unsigned char *p_ucResult, int *p_iError)
{
    clDataList oList;

    return fn_bReadAnswer(NET_eGS_LOGINSESSION, p_ucResult, p_iError, &oList);
}

/* 0x004A8090 */
bool clOnlineSession::fn_bReadMasterChanged(int *p_iId, char *szName)
{
    if (!fn_bTakeMessage(NET_eGS_MASTERCHANGED))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return m_poMessage->m_poData->fn_bGetTextCut(szName, 1, NET_C_iPlayerNameSize);
}

/* 0x004A8110 */
bool clOnlineSession::fn_bReadPlayerKick(int *p_iId, char *szText, char *szName)
{
    if (!fn_bTakeMessage(NET_eGS_PLAYERKICK))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szText, 1, NET_C_iTextSize))
        return false;
    return m_poMessage->m_poData->fn_bGetTextCut(szName, 2, NET_C_iNameSize);
}

/* 0x004A81C0 */
bool clOnlineSession::fn_bReadNewBasicGroup(char *szName, int *p_iId, int *p_iParentId, int *p_iValue3, int *p_iValue4, int *p_iValue5, int *p_iValue6, char *szMaster, int *p_iValue8, char *szData, char *szGame, char *szExtraData)
{
    if (!fn_bTakeMessage(NET_eGS_NEWBASICGROUP))
        return false;
    if (!fn_bReadGroup(m_poMessage->m_poData, szName, p_iId, p_iParentId, p_iValue3, p_iValue4, p_iValue5, p_iValue6, szMaster, p_iValue8, szData, szGame))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szExtraData, 11, NET_C_iDataSize))
        return false;
    m_poArena->fn_bAddGroup(*p_iId);
    return true;
}

/* 0x004A8280 */
bool clOnlineSession::fn_bReadMessage183(int *p_iId, int *p_iValue)
{
    if (!fn_bTakeMessage(NET_eGS_MESSAGE183))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return m_poMessage->m_poData->fn_bGetBytes(p_iValue, 4, 1);
}

/* 0x004A82E0 */
bool clOnlineSession::fn_bAnswerPing(void)
{
    clDataList oList;
    int        iId;

    if (!fn_bTakeMessage(NET_eGS_PING))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(&iId, 4, 0))
        return false;
    return m_poArena->fn_bSendToArena(iId, NET_eGS_PING, 2, &oList);
}

/* 0x004A8430 */
bool clOnlineSession::fn_bReadJoinNew(char *szName, int *p_iId, unsigned char *p_ucFlag)
{
    unsigned char ucValue;

    if (!fn_bTakeMessage(NET_eGS_JOINNEW))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szName, 0, NET_C_iPlayerNameSize))
        return false;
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
    if (!fn_bTakeMessage(NET_eGS_JOINLEAVE))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szName, 0, NET_C_iPlayerNameSize))
        return false;
    return m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 1);
}

/* 0x004A8550 */
bool clOnlineSession::fn_bReadFindGroup(int *p_iId, char *szName)
{
    if (!fn_bTakeMessage(NET_eGS_FINDGROUP))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szName, 0, NET_C_iNameSize))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 1))
        return false;
    if (*p_iId == 0)
    {
        clDataList oList;

        if (!m_poMessage->m_poData->fn_bGetList(&oList, 2))
            return false;
        if (oList.size() > 1 && strlen(szName) > 0)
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
    if (!fn_bTakeMessage(NET_eGS_SESSIONNEW))
        return false;
    return fn_bReadGroup(m_poMessage->m_poData, szName, p_iId, p_iParentId, p_iValue3, p_iValue4, p_iValue5, p_iValue6, szMaster, p_iValue8, szData, szGame);
}

/* 0x004A89A0 */
bool clOnlineSession::fn_bReadUpdateSessionState(int *p_iId, int *p_iState)
{
    if (!fn_bTakeMessage(NET_eGS_UPDATESESSIONSTATE))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return m_poMessage->m_poData->fn_bGetBytes(p_iState, 4, 1);
}

/* 0x004A8A00 */
bool clOnlineSession::fn_bReadSessionRemove(int *p_iId)
{
    if (!fn_bTakeMessage(NET_eGS_SESSIONREMOVE))
        return false;
    return m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0);
}

/* 0x004A8A40 */
bool clOnlineSession::fn_bReadMessage147(unsigned char *p_ucResult, int *p_iError, int *p_iId)
{
    clDataList oList;

    if (!fn_bReadAnswer(NET_eGS_MESSAGE147, p_ucResult, p_iError, &oList))
        return false;
    return oList.fn_bGetBytes(p_iId, 4, *p_ucResult == NET_eGS_GSSUCCESS ? 0 : 1);
}

/* 0x004A8BE0 */
bool clOnlineSession::fn_bReadStartGame(int *p_iId, char *szAddress, int *p_iPort, char *szOtherAddress)
{
    if (!fn_bTakeMessage(NET_eGS_STARTGAME))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szAddress, 1, NET_C_iAddressSize))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iPort, 4, 2))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szOtherAddress, 3, NET_C_iAddressSize))
        strcpy(szOtherAddress, "");
    return true;
}

/* 0x004A8CD0 */
bool clOnlineSession::fn_bReadUpdatePlayerPing(char *szName, int *p_iId, unsigned char *p_ucPing)
{
    if (!fn_bTakeMessage(NET_eGS_UPDATEPLAYERPING))
        return false;
    if (!m_poMessage->m_poData->fn_bGetTextCut(szName, 0, NET_C_iPlayerNameSize))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_ucPing, 1, 1))
        return false;
    return m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 2);
}

/* 0x004A8D60 */
bool clOnlineSession::fn_bReadUpdateGroupPing(int *p_iId, unsigned char *p_ucPing)
{
    if (!fn_bTakeMessage(NET_eGS_UPDATEGROUPPING))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return m_poMessage->m_poData->fn_bGetBytes(p_ucPing, 1, 1);
}

/* 0x004A8DC0 */
bool clOnlineSession::fn_bReadUpdateGroupSize(int *p_iId, int *p_iSize)
{
    if (!fn_bTakeMessage(NET_eGS_UPDATEGROUPSIZE))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return m_poMessage->m_poData->fn_bGetBytes(p_iSize, 4, 1);
}

/* 0x004A8E20 */
bool clOnlineSession::fn_bReadSetGroupSzData(unsigned char *p_ucResult, int *p_iError, int *p_iId)
{
    clDataList oList;

    if (!fn_bReadAnswer(NET_eGS_SETGROUPSZDATA, p_ucResult, p_iError, &oList))
        return false;
    return oList.fn_bGetBytes(p_iId, 4, *p_ucResult == NET_eGS_GSSUCCESS ? 0 : 1);
}

/* 0x004A8FC0 */
bool clOnlineSession::fn_bReadGroupSzData(int *p_iId, char *szData)
{
    if (!fn_bTakeMessage(NET_eGS_GROUPSZDATA))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return m_poMessage->m_poData->fn_bGetTextCut(szData, 1, NET_C_iLongTextSize);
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
    int iError = 0;
    int iId = 0;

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
    int iError = 0;
    int iId = 0;
    char szText1[NET_C_iNameSize] = "";
    char szText2[NET_C_iNameSize] = "";
    char szAddress[NET_C_iAddressSize] = "";
    int iPort = 0;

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
    int iError = 0;
    char szName[NET_C_iNameSize] = "";
    int iId = 0;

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
    char szName[NET_C_iNameSize];
    int iId;
    int iParentId;
    int iValue3;
    int iValue4;
    int iValue5;
    int iValue6;
    char szMaster[NET_C_iPlayerNameSize];
    int iValue8;
    char szData[NET_C_iDataSize];
    char szGame[NET_C_iNameSize];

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
    int iError = 0;
    int iId = 0;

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
    int iError = 0;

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
    char szName[NET_C_iPlayerNameSize];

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
    char szText[NET_C_iTextSize];
    char szName[NET_C_iNameSize];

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
    char szName[NET_C_iNameSize];
    int iId;
    int iParentId;
    int iValue3;
    int iValue4;
    int iValue5;
    int iValue6;
    char szMaster[NET_C_iPlayerNameSize];
    int iValue8;
    char szData[NET_C_iDataSize];
    char szGame[NET_C_iNameSize];
    char szExtraData[NET_C_iDataSize];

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
    char szName[NET_C_iPlayerNameSize];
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
    char szName[NET_C_iPlayerNameSize];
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
    char szName[NET_C_iNameSize];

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
    char szName[NET_C_iNameSize];
    int iId;
    int iValue3;
    int iValue4;
    int iValue5;
    int iValue6;
    char szMaster[NET_C_iPlayerNameSize];
    int iValue8;
    char szData[NET_C_iDataSize];
    char szGame[NET_C_iNameSize];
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
    int iError = 0;
    int iId = 0;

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
    char szAddress[NET_C_iAddressSize];
    int iPort;
    char szOtherAddress[NET_C_iAddressSize];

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
    char szName[NET_C_iPlayerNameSize];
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
    int iError = 0;
    int iId = 0;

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
    char szData[NET_C_iLongTextSize];

    if (fn_bReadGroupSzData(&iId, szData))
    {
        m_poCallbacks->fv_vGroupSzData(iId, szData);
        return true;
    }
    return false;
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
