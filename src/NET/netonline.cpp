#include "NET/netonline.hpp"
#include <stdio.h>
#include "NET/netonline.h"

void NET_fn_vOnlineSessionFound(char *szName, int iId, int, int, int, int, int, char *, int, char *, char *, char *);

CNetService *NET_g_poService = NULL;

#define M_poOnline COnlineService::fn_poGet()

/* 0x0049DC80 */
tdstOnlineEvent *NET_fn_p_stNewErrorEvent(int iError)
{
    char                 szError[24];
    tdstOnlineEvent *p_stEvent = new tdstOnlineEvent(-1, 0);

    sprintf(szError, "NETERR_%02d", iError);
    p_stEvent->m_oText = szError;
    return p_stEvent;
}

/* 0x0049DD90 */
void NET_fn_vOnlineNothing(unsigned char, char *, char *, char *, char *, char *, char *, char *, int)
{
}

/* 0x0049DDA0 */
void NET_fn_vOnlineLoggedIn(unsigned char ucResult, int iError)
{
    tdstOnlineEvent *p_stEvent;

    if (ucResult == 0x26)
    {
        NET_fn_bOnlineJoinWaitModule();
        p_stEvent = new tdstOnlineEvent(2, 20);
    }
    else
        p_stEvent = NET_fn_p_stNewErrorEvent(iError);
    M_poOnline->fn_vAddEvent(p_stEvent);
}

/* 0x0049DE70 */
void NET_fn_vOnlineConnected(unsigned char ucResult, char *szAddress, unsigned short uwPort, int iError)
{
    tdstOnlineEvent *p_stEvent;

    if (ucResult == 0x26)
    {
        NET_fn_bOnlineConnect(szAddress, uwPort);
        NET_fn_bOnlineLoginWaitModule((char *)M_poOnline->m_oName.c_str());
        p_stEvent = new tdstOnlineEvent(2, 40);
    }
    else
    {
        p_stEvent = NET_fn_p_stNewErrorEvent(iError);
        NET_fn_bOnlineDisconnect();
    }
    M_poOnline->fn_vAddEvent(p_stEvent);
}

/* 0x0049DF60 */
void NET_fn_vOnlineListsReady(unsigned char ucResult, int iError)
{
    tdstOnlineEvent *p_stEvent;

    if (ucResult == 0x26)
    {
        NET_fn_bOnlineStartSession();
        NET_fn_bOnlineLoginSession("");
        p_stEvent = new tdstOnlineEvent(2, 60);
    }
    else
        p_stEvent = NET_fn_p_stNewErrorEvent(iError);
    M_poOnline->fn_vAddEvent(p_stEvent);
}

/* 0x0049E040 */
void NET_fn_vOnlineConnectionLost(void)
{
    COnlineService *po_Online = M_poOnline;

    po_Online->fn_vAddEvent(new tdstOnlineEvent(1, 0));
    po_Online->fn_vSetConnected(false);
}

/* 0x0049E0E0 */
void NET_fn_vOnlineSessionRemoved(int iId)
{
    COnlineService                                 *po_Online = M_poOnline;
    CNetMap<long, tdstOnlineSession *>::iterator oIt = po_Online->m_oById.find(iId);

    if (oIt != po_Online->m_oById.end())
        po_Online->fn_vDeleteSession(oIt);
}

/* 0x0049E230 */
void NET_fn_vOnlineLobbyEntered(unsigned char ucResult, int iError)
{
    tdstOnlineEvent *p_stEvent;

    if (ucResult == 0x26)
    {
        p_stEvent = new tdstOnlineEvent(2, 100);
        M_poOnline->fn_vSetConnected(true);
    }
    else
    {
        p_stEvent = NET_fn_p_stNewErrorEvent(iError);
        NET_fn_bOnlineDisconnect();
    }
    M_poOnline->fn_vAddEvent(p_stEvent);
}

/* 0x0049E310 */
void NET_fn_vOnlineSessionFound(char *szName, int iId, int, int, int, int, int, char *, int, char *, char *, char *)
{
    tdstOnlineSession *p_stSession = new tdstOnlineSession;

    p_stSession->m_iId = iId;
    p_stSession->m_oName = szName;

    COnlineService *po_Online = M_poOnline;
    po_Online->m_oById[iId] = p_stSession;
    po_Online->m_oSessions.push_back(p_stSession);
    po_Online->fn_vSetChanged();
}

/* 0x0049E570 */
void NET_fn_vOnlineNothing(char *, int, int, int, int, int, int, char *, int, char *, char *)
{
}
void NET_fn_vOnlineNothing(char *, int, int, int, int, int, char *, int, char *, char *, int)
{
}

/* 0x0049E580 */
void NET_fn_vOnlineNothing(unsigned char, int, int)
{
}
void NET_fn_vOnlineNothing(int, char *, int)
{
}
void NET_fn_vOnlineNothing(int, char *, char *)
{
}
void NET_fn_vOnlineNothing(char *, int, unsigned char)
{
}

/* 0x0049F740 */
void NET_fn_vOnlineNothing(unsigned char, int, char *, int)
{
}
void NET_fn_vOnlineNothing(int, char *, int, char *)
{
}

void NET_fn_vOnlineNothing(int, char *)
{
}
void NET_fn_vOnlineNothing(unsigned char, int)
{
}
void NET_fn_vOnlineNothing(int, int)
{
}
void NET_fn_vOnlineNothing(char *, int)
{
}
void NET_fn_vOnlineNothing(int, unsigned char)
{
}
void NET_fn_vOnlineNothing(int)
{
}
void NET_fn_vOnlineNothing(void)
{
}

/* 0x0049E590 */
COnlineService::COnlineService(void) : m_bChanged(false), m_bConnected(false)
{
    NET_fn_vOnlineCreate();
    NET_fn_bOnlineSetPlayerInfo(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetJoinWaitModule(NET_fn_vOnlineConnected);
    NET_fn_bOnlineSetLogin(NET_fn_vOnlineLoggedIn);
    NET_fn_bOnlineSetLoginWaitModule(NET_fn_vOnlineListsReady);
    NET_fn_bOnlineSetSystemPage(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetDisconnected(NET_fn_vOnlineConnectionLost);
    NET_fn_bOnlineSetNewUserRequest(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetModifyUser(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetBeginGame(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetCreateSession(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetDeleteBasicGroup(NET_fn_vOnlineSessionRemoved);
    NET_fn_bOnlineSetGroupData(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetGroupInfo(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetJoinFailed(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetJoinSession(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetLoginSession(NET_fn_vOnlineLobbyEntered);
    NET_fn_bOnlineSetMasterChanged(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetPlayerKick(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetNewBasicGroup(NET_fn_vOnlineSessionFound);
    NET_fn_bOnlineSetMessage183(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetJoinNew(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetJoinLeave(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetFindGroup(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetSessionNew(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetUpdateSessionState(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetSessionRemove(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetMessage147(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetStartGame(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetUpdatePlayerPing(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetUpdateGroupPing(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetUpdateGroupSize(NET_fn_vOnlineNothing);
    NET_fn_bOnlineSetArenasLost(NET_fn_vOnlineNothing);
}

/* 0x0049E930 */
COnlineService::~COnlineService()
{
    fv_vDisconnect();
    fn_vDeleteAll(m_oById);
    NET_fn_bOnlineDelete();
}

/* 0x0049EBD0 */
void COnlineService::fv_vUpdate(void)
{
    NET_fn_bOnlineUpdateLogin();
    NET_fn_bOnlineUpdateSession();
    if (m_bChanged)
    {
        m_bChanged = false;
        fn_vAddEvent(new tdstOnlineEvent(3, 0));
    }
}

/* 0x0049EC70 */
void COnlineService::fv_vConnect(char *szAddress, unsigned short uwPort, char *szName, char *szPassword)
{
    m_oName = szName;
    NET_fn_bOnlineConnect(szAddress, uwPort);
    NET_fn_bOnlineLogin(szName, szPassword, "PC3.0");
}

/* 0x0049ED10 */
void COnlineService::fn_vAddEvent(tdstOnlineEvent *p_stEvent)
{
    m_oEvents.push(p_stEvent);
}

/* 0x0049ED40 */
bool COnlineService::fv_bGetEvent(int *p_iType, int *p_iValue, tdNetString *p_oText)
{
    if (m_oEvents.empty())
        return false;

    tdstOnlineEvent *p_stEvent = m_oEvents.front();

    m_oEvents.pop();
    *p_iType = p_stEvent->m_iType;
    *p_iValue = p_stEvent->m_iValue;
    *p_oText = p_stEvent->m_oText;
    delete p_stEvent;
    return true;
}

/* 0x0049EE60 */
void COnlineService::fv_vDisconnect(void)
{
    if (m_bConnected)
    {
        NET_fn_bOnlineStopSession();
        NET_fn_bOnlineDisconnect();
        m_bConnected = false;
    }
}

/* 0x0049EE80 */
extern "C" void NET_fn_vConnectOnline(char *szAddress, unsigned long ulPort, char *szName, char *szPassword)
{
    CNetService *po_Online = new COnlineService;

    po_Online->fv_vConnect(szAddress, ulPort, szName, szPassword);
}

/* 0x0049EEC0 */
extern "C" void NET_fn_vDisconnectOnline(void)
{
    if (NET_g_poService)
    {
        NET_g_poService->fv_vDisconnect();
        delete NET_g_poService;
    }
}

/* 0x0049EEE0 */
extern "C" long NET_fn_lGetEvent(long *p_lType, long *p_lValue, const char **p_szText)
{
    static tdNetString s_oText;
    int iType;
    int iValue;

    if (NET_g_poService && NET_g_poService->fv_bGetEvent(&iType, &iValue, &s_oText))
    {
        *p_lType = iType;
        *p_lValue = iValue;
        *p_szText = s_oText.c_str();
        return 1;
    }
    *p_lType = 0;
    *p_lValue = 0;
    *p_szText = "";
    return 0;
}

/* 0x0049EF90 */
extern "C" long NET_fn_lGetNumberOfOnlineSessions(void)
{
    return M_poOnline->m_oSessions.size();
}

/* 0x0049EFB0 */
extern "C" void NET_fn_vGetOnlineSession(long lSession, char *szName, long *p_lId)
{
    tdstOnlineSession *p_stSession = M_poOnline->m_oSessions[lSession];

    memset(szName, 0, 33);
    p_stSession->m_oName.copy(szName, 32);
    *p_lId = p_stSession->m_iId;
}
