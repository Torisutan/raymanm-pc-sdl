#include "NET/netgame.hpp"
#include "NET/netgamesocket.h"
#include "NET/netgamesocket.hpp"


/* 0x004A41F0 */
clOnlineClient::clOnlineClient(void)
{
    m_poConnection = NULL;
    m_bSession = false;
    m_poMessage = NULL;
    m_poQueue = NULL;
    strcpy(m_a16_cName, "");
    m_poLoginQueue = new CMsgQueue;
    m_poLogin = new clOnlineLogin;
    m_poFriends = new clOnlineFriends;
    m_poSession = new clOnlineSession;
}

/* 0x004A4450 */
clOnlineClient::~clOnlineClient()
{
    delete m_poConnection;
    delete m_poMessage;
    delete m_poQueue;
    delete m_poLoginQueue;
    delete m_poLogin;
    delete m_poFriends;
    delete m_poSession;
}

/* 0x004A4540 */
int clOnlineClient::fn_iReceive(void)
{
    int           iType;
    bool          bSession = m_bSession;
    CConnection  *po_Connection = m_poConnection;

    if (po_Connection)
    {
        if (!po_Connection->fn_bUpdate())
            return -1;
        if (m_poMessage)
        {
            delete m_poMessage;
            m_poMessage = NULL;
        }
        m_poMessage = po_Connection->fn_poReceive();
        if (m_poMessage)
        {
            if (m_poMessage->m_ucType >= 0x26 && m_poMessage->m_ucType <= 0x27)
            {
                unsigned char ucType;

                m_poMessage->m_poData->fn_bGetBytes(&ucType, 1, 0);
                iType = ucType;
            }
            else
                iType = m_poMessage->m_ucType;
            switch (iType)
            {
            case NET_eGS_PING:
                NET_fn_vPrintDebug("PING!!\n");
                break;
            case NET_eGS_JOINARENA:
                if (bSession)
                {
                    m_oSessionQueue.fn_vAddMessage(m_poMessage);
                    m_poMessage = NULL;
                    int           iError;
                    unsigned char ucResult;

                    m_poSession->fn_bJoinArenaEvent(&ucResult, &iError);
                }
                iType = 0;
                break;
            case NET_eGS_ARENANEW:
                if (bSession)
                {
                    m_oSessionQueue.fn_vAddMessage(m_poMessage);
                    m_poMessage = NULL;
                    m_poSession->fn_bArenaNewEvent();
                }
                iType = 0;
                break;
            case NET_eGS_ARENAREMOVED:
                if (bSession)
                {
                    m_oSessionQueue.fn_vAddMessage(m_poMessage);
                    m_poMessage = NULL;
                    m_poSession->fn_bArenaRemovedEvent();
                }
                iType = 0;
                break;
            case NET_eGS_LOGINSESSION:
            case NET_eGS_NEWBASICGROUP:
            case NET_eGS_DELETEBASICGROUP:
                if (!bSession)
                    iType = 0;
                break;
            }
            return iType;
        }
    }
    if (bSession)
    {
        if (!m_poSession->fn_bUpdate())
        {
            m_bSession = false;
            return -2;
        }
        if (m_poMessage)
        {
            delete m_poMessage;
            m_poMessage = NULL;
        }
        m_poMessage = m_poSession->fn_poReceive();
        if (m_poMessage)
        {
            unsigned char ucType;

            switch (m_poMessage->m_ucType)
            {
            case NET_eGS_PING:
                m_oSessionQueue.fn_vAddMessage(m_poMessage);
                m_poMessage = NULL;
                m_poSession->fn_bAnswerPing();
                return 0;
            case NET_eGS_GSSUCCESS:
            case NET_eGS_GSFAIL:
                m_poMessage->m_poData->fn_bGetBytes(&ucType, 1, 0);
                if (ucType == NET_eGS_LOGINARENA)
                {
                    m_oSessionQueue.fn_vAddMessage(m_poMessage);
                    m_poMessage = NULL;
                    m_poSession->fn_bLoginArenaEvent();
                    return 0;
                }
                iType = ucType;
                break;
            default:
                iType = m_poMessage->m_ucType;
                break;
            }
            return iType;
        }
    }
    return 0;
}

/* 0x004A47D0 */
int clOnlineClient::fn_iSortMessage(void)
{
    int iType = fn_iReceive();

    switch (iType)
    {
    case NET_eGS_NEWUSERREQUEST:
    case NET_eGS_PLAYERINFO:
    case NET_eGS_LOGINWAITMODULE:
    case NET_eGS_JOINWAITMODULE:
    case NET_eGS_MODIFYUSER:
    case NET_eGS_LOGIN:
    case NET_eGS_SYSTEMPAGE:
        m_poLoginQueue->fn_vAddMessage(m_poMessage);
        m_poMessage = NULL;
        break;
    case NET_eGS_SEARCHPLAYER:
    case NET_eGS_UPDATEFRIEND:
    case NET_eGS_ADDFRIEND:
    case NET_eGS_DELFRIEND:
    case NET_eGS_LOGINFRIENDS:
    case NET_eGS_ADDIGNOREFRIEND:
    case NET_eGS_DELIGNOREFRIEND:
    case NET_eGS_STATUSCHANGE:
    case NET_eGS_IGNOREFRIEND:
    case NET_eGS_GETSESSION:
    case NET_eGS_PAGEPLAYER:
    case NET_eGS_PEERMSG:
    case NET_eGS_PEERPLAYER:
    case NET_eGS_PAGER:
    case NET_eGS_CHANGEFRIEND:
    case 0x98:
    case 0xC8:
        m_oFriendsQueue.fn_vAddMessage(m_poMessage);
        m_poMessage = NULL;
        break;
    case NET_eGS_GROUPINFO:
    case NET_eGS_CREATESESSION:
    case NET_eGS_SESSIONNEW:
    case NET_eGS_JOINSESSION:
    case NET_eGS_JOINNEW:
    case NET_eGS_JOINLEAVE:
    case NET_eGS_SESSIONREMOVE:
    case NET_eGS_BEGINGAME:
    case NET_eGS_MASTERCHANGED:
    case NET_eGS_UPDATESESSIONSTATE:
    case NET_eGS_PLAYERKICK:
    case NET_eGS_LOGINSESSION:
    case NET_eGS_STARTGAME:
    case NET_eGS_JOINFAILED:
    case NET_eGS_NEWBASICGROUP:
    case NET_eGS_DELETEBASICGROUP:
    case NET_eGS_MESSAGE147:
    case NET_eGS_GROUPDATA:
    case NET_eGS_UPDATEPLAYERPING:
    case NET_eGS_UPDATEGROUPSIZE:
    case NET_eGS_FINDGROUP:
    case NET_eGS_MESSAGE183:
    case NET_eGS_UPDATEGROUPPING:
    case NET_eGS_BEGINCLIENTHOSTGAME:
    case NET_eGS_SETGROUPSZDATA:
    case NET_eGS_GROUPSZDATA:
        m_oSessionQueue.fn_vAddMessage(m_poMessage);
        m_poMessage = NULL;
        break;
    default:
        delete m_poMessage;
        m_poMessage = NULL;
        break;
    }
    return iType;
}

/* 0x004A4950 */
bool clOnlineClient::fn_bUpdateLogin(void)
{
    if (fn_iSortMessage() == -1)
    {
        m_poLogin->fn_bDisconnectedEvent();
        return true;
    }
    switch (m_poLoginQueue->fn_ucGetFirstType())
    {
    case NET_eGS_PLAYERINFO:
        m_poLogin->fn_bPlayerInfoEvent();
        break;
    case NET_eGS_JOINWAITMODULE:
        m_poLogin->fn_bJoinWaitModuleEvent();
        break;
    case NET_eGS_LOGIN:
        m_poLogin->fn_bLoginEvent();
        break;
    case NET_eGS_LOGINWAITMODULE:
        m_poLogin->fn_bLoginWaitModuleEvent();
        break;
    case NET_eGS_SYSTEMPAGE:
        m_poLogin->fn_bSystemPageEvent();
        break;
    case NET_eGS_NEWUSERREQUEST:
        m_poLogin->fn_bNewUserRequestEvent();
        break;
    case NET_eGS_MODIFYUSER:
        m_poLogin->fn_bModifyUserEvent();
        break;
    }
    return true;
}

/* 0x004A4AC0 */
bool clOnlineClient::fn_bConnect(const char *szAddress, int iPort)
{
    if (m_poConnection)
        return m_poLogin->fn_bConnect(szAddress, iPort);
    m_poConnection = new CConnection;
    m_poLogin->fn_bInit(m_poConnection, m_poLoginQueue);
    return m_poLogin->fn_bConnect(szAddress, iPort);
}

/* 0x004A4B50 */
bool clOnlineClient::fn_bDisconnect(void)
{
    return m_poLogin->fn_bDisconnect();
}

/* 0x004A4B60 */
bool clOnlineClient::fn_bLogin(char *szName, char *szPassword, char *szVersion)
{
    return m_poLogin->fn_bLogin(szName, szPassword, szVersion);
}

/* 0x004A4B70 */
bool clOnlineClient::fn_bLoginWaitModule(char *szName)
{
    strncpy(m_a16_cName, szName, sizeof(m_a16_cName));
    return m_poLogin->fn_bLoginWaitModule(szName);
}

/* 0x004A4BA0 */
bool clOnlineClient::fn_bJoinWaitModule(void)
{
    return m_poLogin->fn_bJoinWaitModule();
}

/* 0x004A4BB0 */
bool clOnlineClient::fn_bSetPlayerInfo(void (*pf_vCallback)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int))
{
    m_poLogin->fn_bSetPlayerInfo(pf_vCallback);
    return true;
}

/* 0x004A4BD0 */
bool clOnlineClient::fn_bSetJoinWaitModule(void (*pf_vCallback)(unsigned char, char *, unsigned short, int))
{
    m_poLogin->fn_bSetJoinWaitModule(pf_vCallback);
    return true;
}

/* 0x004A4BF0 */
bool clOnlineClient::fn_bSetLogin(void (*pf_vCallback)(unsigned char, int))
{
    m_poLogin->fn_bSetLogin(pf_vCallback);
    return true;
}

/* 0x004A4C10 */
bool clOnlineClient::fn_bSetLoginWaitModule(void (*pf_vCallback)(unsigned char, int))
{
    m_poLogin->fn_bSetLoginWaitModule(pf_vCallback);
    return true;
}

/* 0x004A4C30 */
bool clOnlineClient::fn_bSetSystemPage(void (*pf_vCallback)(int, char *))
{
    m_poLogin->fn_bSetSystemPage(pf_vCallback);
    return true;
}

/* 0x004A4C50 */
bool clOnlineClient::fn_bSetDisconnected(void (*pf_vCallback)(void))
{
    m_poLogin->fn_bSetDisconnected(pf_vCallback);
    return true;
}

/* 0x004A4C70 */
bool clOnlineClient::fn_bSetNewUserRequest(void (*pf_vCallback)(unsigned char, int))
{
    m_poLogin->fn_bSetNewUserRequest(pf_vCallback);
    return true;
}

/* 0x004A4C90 */
bool clOnlineClient::fn_bSetModifyUser(void (*pf_vCallback)(unsigned char, int))
{
    m_poLogin->fn_bSetModifyUser(pf_vCallback);
    return true;
}

/* 0x004A4CB0 */
bool clOnlineClient::fn_bUpdateSession(void)
{
    if (fn_iSortMessage() == -2)
    {
        m_poSession->fn_bDisconnectedEvent();
        return true;
    }
    switch (m_oSessionQueue.fn_ucGetFirstType())
    {
    case NET_eGS_BEGINGAME:
        m_poSession->fn_bBeginGameEvent();
        break;
    case NET_eGS_BEGINCLIENTHOSTGAME:
        m_poSession->fn_bBeginClientHostGameEvent();
        break;
    case NET_eGS_CREATESESSION:
        m_poSession->fn_bCreateSessionEvent();
        break;
    case NET_eGS_DELETEBASICGROUP:
        m_poSession->fn_bDeleteBasicGroupEvent();
        break;
    case NET_eGS_GROUPDATA:
        m_poSession->fn_bGroupDataEvent();
        break;
    case NET_eGS_GROUPINFO:
        m_poSession->fn_bGroupInfoEvent();
        break;
    case NET_eGS_JOINFAILED:
        m_poSession->fn_bJoinFailedEvent();
        break;
    case NET_eGS_JOINSESSION:
        m_poSession->fn_bJoinSessionEvent();
        break;
    case NET_eGS_LOGINSESSION:
        m_poSession->fn_bLoginSessionEvent();
        break;
    case NET_eGS_MASTERCHANGED:
        m_poSession->fn_bMasterChangedEvent();
        break;
    case NET_eGS_PLAYERKICK:
        m_poSession->fn_bPlayerKickEvent();
        break;
    case NET_eGS_NEWBASICGROUP:
        m_poSession->fn_bNewBasicGroupEvent();
        break;
    case NET_eGS_MESSAGE183:
        m_poSession->fn_bMessage183Event();
        break;
    case NET_eGS_JOINNEW:
        m_poSession->fn_bJoinNewEvent();
        break;
    case NET_eGS_JOINLEAVE:
        m_poSession->fn_bJoinLeaveEvent();
        break;
    case NET_eGS_FINDGROUP:
        m_poSession->fn_bFindGroupEvent();
        break;
    case NET_eGS_SESSIONNEW:
        m_poSession->fn_bSessionNewEvent();
        break;
    case NET_eGS_UPDATESESSIONSTATE:
        m_poSession->fn_bUpdateSessionStateEvent();
        break;
    case NET_eGS_SESSIONREMOVE:
        m_poSession->fn_bSessionRemoveEvent();
        break;
    case NET_eGS_MESSAGE147:
        m_poSession->fn_bMessage147Event();
        break;
    case NET_eGS_STARTGAME:
        m_poSession->fn_bStartGameEvent();
        break;
    case NET_eGS_UPDATEPLAYERPING:
        m_poSession->fn_bUpdatePlayerPingEvent();
        break;
    case NET_eGS_UPDATEGROUPPING:
        m_poSession->fn_bUpdateGroupPingEvent();
        break;
    case NET_eGS_UPDATEGROUPSIZE:
        m_poSession->fn_bUpdateGroupSizeEvent();
        break;
    case NET_eGS_SETGROUPSZDATA:
        m_poSession->fn_bSetGroupSzDataEvent();
        break;
    case NET_eGS_GROUPSZDATA:
        m_poSession->fn_bGroupSzDataEvent();
        break;
    }
    return true;
}

/* 0x004A4F60 */
bool clOnlineClient::fn_bStartSession(void)
{
    m_poSession->fn_bInit(m_poConnection, &m_oSessionQueue, m_a16_cName);
    m_bSession = true;
    return m_poSession->fn_bStart();
}

/* 0x004A4F90 */
bool clOnlineClient::fn_bStopSession(void)
{
    m_bSession = false;
    return m_poSession->fn_bStop();
}

/* 0x004A4FA0 */
bool clOnlineClient::fn_bLoginSession(char *szGame)
{
    return m_poSession->fn_bLogin(szGame);
}

/* 0x004A4FB0 */
bool clOnlineClient::fn_bSetBeginGame(void (*pf_vCallback)(unsigned char, int, int))
{
    return m_poSession->fn_bSetBeginGame(pf_vCallback);
}

/* 0x004A4FC0 */
bool clOnlineClient::fn_bSetCreateSession(void (*pf_vCallback)(unsigned char, int, char *, int))
{
    return m_poSession->fn_bSetCreateSession(pf_vCallback);
}

/* 0x004A4FD0 */
bool clOnlineClient::fn_bSetDeleteBasicGroup(void (*pf_vCallback)(int))
{
    return m_poSession->fn_bSetDeleteBasicGroup(pf_vCallback);
}

/* 0x004A4FE0 */
bool clOnlineClient::fn_bSetGroupData(void (*pf_vCallback)(int, char *, int))
{
    return m_poSession->fn_bSetGroupData(pf_vCallback);
}

/* 0x004A4FF0 */
bool clOnlineClient::fn_bSetGroupInfo(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *))
{
    return m_poSession->fn_bSetGroupInfo(pf_vCallback);
}

/* 0x004A5000 */
bool clOnlineClient::fn_bSetJoinFailed(void (*pf_vCallback)(int, int))
{
    return m_poSession->fn_bSetJoinFailed(pf_vCallback);
}

/* 0x004A5010 */
bool clOnlineClient::fn_bSetJoinSession(void (*pf_vCallback)(unsigned char, int, int))
{
    return m_poSession->fn_bSetJoinSession(pf_vCallback);
}

/* 0x004A5020 */
bool clOnlineClient::fn_bSetLoginSession(void (*pf_vCallback)(unsigned char, int))
{
    return m_poSession->fn_bSetLoginSession(pf_vCallback);
}

/* 0x004A5030 */
bool clOnlineClient::fn_bSetMasterChanged(void (*pf_vCallback)(int, char *))
{
    return m_poSession->fn_bSetMasterChanged(pf_vCallback);
}

/* 0x004A5040 */
bool clOnlineClient::fn_bSetPlayerKick(void (*pf_vCallback)(int, char *, char *))
{
    return m_poSession->fn_bSetPlayerKick(pf_vCallback);
}

/* 0x004A5050 */
bool clOnlineClient::fn_bSetNewBasicGroup(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *))
{
    return m_poSession->fn_bSetNewBasicGroup(pf_vCallback);
}

/* 0x004A5060 */
bool clOnlineClient::fn_bSetMessage183(void (*pf_vCallback)(int, int))
{
    return m_poSession->fn_bSetMessage183(pf_vCallback);
}

/* 0x004A5070 */
bool clOnlineClient::fn_bSetJoinNew(void (*pf_vCallback)(char *, int, unsigned char))
{
    return m_poSession->fn_bSetJoinNew(pf_vCallback);
}

/* 0x004A5080 */
bool clOnlineClient::fn_bSetJoinLeave(void (*pf_vCallback)(char *, int))
{
    return m_poSession->fn_bSetJoinLeave(pf_vCallback);
}

/* 0x004A5090 */
bool clOnlineClient::fn_bSetFindGroup(void (*pf_vCallback)(int, char *))
{
    return m_poSession->fn_bSetFindGroup(pf_vCallback);
}

/* 0x004A50A0 */
bool clOnlineClient::fn_bSetSessionNew(void (*pf_vCallback)(char *, int, int, int, int, int, char *, int, char *, char *, int))
{
    return m_poSession->fn_bSetSessionNew(pf_vCallback);
}

/* 0x004A50B0 */
bool clOnlineClient::fn_bSetUpdateSessionState(void (*pf_vCallback)(int, int))
{
    return m_poSession->fn_bSetUpdateSessionState(pf_vCallback);
}

/* 0x004A50C0 */
bool clOnlineClient::fn_bSetSessionRemove(void (*pf_vCallback)(int))
{
    return m_poSession->fn_bSetSessionRemove(pf_vCallback);
}

/* 0x004A50D0 */
bool clOnlineClient::fn_bSetMessage147(void (*pf_vCallback)(unsigned char, int, int))
{
    return m_poSession->fn_bSetMessage147(pf_vCallback);
}

/* 0x004A50E0 */
bool clOnlineClient::fn_bSetStartGame(void (*pf_vCallback)(int, char *, int, char *))
{
    return m_poSession->fn_bSetStartGame(pf_vCallback);
}

/* 0x004A50F0 */
bool clOnlineClient::fn_bSetUpdatePlayerPing(void (*pf_vCallback)(char *, int, unsigned char))
{
    return m_poSession->fn_bSetUpdatePlayerPing(pf_vCallback);
}

/* 0x004A5100 */
bool clOnlineClient::fn_bSetUpdateGroupPing(void (*pf_vCallback)(int, unsigned char))
{
    return m_poSession->fn_bSetUpdateGroupPing(pf_vCallback);
}

/* 0x004A5110 */
bool clOnlineClient::fn_bSetUpdateGroupSize(void (*pf_vCallback)(int, int))
{
    return m_poSession->fn_bSetUpdateGroupSize(pf_vCallback);
}

/* 0x004A5120 */
bool clOnlineClient::fn_bSetArenasLost(void (*pf_vCallback)(void))
{
    return m_poSession->fn_bSetDisconnected(pf_vCallback);
}
