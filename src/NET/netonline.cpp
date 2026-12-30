#include "NET/netonline.hpp"
#include <stdio.h>
#include "NET/netonline.h"

void NET_fn_vOnlineSessionFound(char *szName, int iId, int, int iUnknown20, int iUnknown24, int iUnknown28, int iUnknown2C, char *szUnknown30, int iUnknown3C, char *szUnknown40, char *szUnknown4C, char *);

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
        FUN_004A3F40();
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
        FUN_004A3EF0(szAddress, uwPort);
        FUN_004A3F30((char *)M_poOnline->m_oName.c_str());
        p_stEvent = new tdstOnlineEvent(2, 40);
    }
    else
    {
        p_stEvent = NET_fn_p_stNewErrorEvent(iError);
        FUN_004A3F10();
    }
    M_poOnline->fn_vAddEvent(p_stEvent);
}

/* 0x0049DF60 */
void NET_fn_vOnlineListsReady(unsigned char ucResult, int iError)
{
    tdstOnlineEvent *p_stEvent;

    if (ucResult == 0x26)
    {
        FUN_004A3FE0();
        FUN_004A4000("");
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
        FUN_004A3F10();
    }
    M_poOnline->fn_vAddEvent(p_stEvent);
}

/* 0x0049E310 */
void NET_fn_vOnlineSessionFound(char *szName, int iId, int, int iUnknown20, int iUnknown24, int iUnknown28, int iUnknown2C, char *szUnknown30, int iUnknown3C, char *szUnknown40, char *szUnknown4C, char *)
{
    tdstOnlineSession *p_stSession = new tdstOnlineSession;

    p_stSession->m_iId = iId;
    p_stSession->m_iUnknown4 = 0;
    p_stSession->m_oName = szName;
    p_stSession->m_iUnknown20 = iUnknown20;
    p_stSession->m_iUnknown24 = iUnknown24;
    p_stSession->m_iUnknown28 = iUnknown28;
    p_stSession->m_iUnknown2C = iUnknown2C;
    p_stSession->m_oUnknown30 = szUnknown30;
    p_stSession->m_iUnknown3C = iUnknown3C;
    p_stSession->m_oUnknown40 = szUnknown40;
    p_stSession->m_oUnknown4C = szUnknown4C;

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
    FUN_004A4190();
    FUN_004A3F50(NET_fn_vOnlineNothing);
    FUN_004A3F60(NET_fn_vOnlineConnected);
    FUN_004A3F70(NET_fn_vOnlineLoggedIn);
    FUN_004A3F80(NET_fn_vOnlineListsReady);
    FUN_004A3F90(NET_fn_vOnlineNothing);
    FUN_004A3FA0(NET_fn_vOnlineConnectionLost);
    FUN_004A3FB0(NET_fn_vOnlineNothing);
    FUN_004A3FC0(NET_fn_vOnlineNothing);
    FUN_004A4010(NET_fn_vOnlineNothing);
    FUN_004A4020(NET_fn_vOnlineNothing);
    FUN_004A4030(NET_fn_vOnlineSessionRemoved);
    FUN_004A4040(NET_fn_vOnlineNothing);
    FUN_004A4050(NET_fn_vOnlineNothing);
    FUN_004A4060(NET_fn_vOnlineNothing);
    FUN_004A4070(NET_fn_vOnlineNothing);
    FUN_004A4080(NET_fn_vOnlineLobbyEntered);
    FUN_004A4090(NET_fn_vOnlineNothing);
    FUN_004A40A0(NET_fn_vOnlineNothing);
    FUN_004A40B0(NET_fn_vOnlineSessionFound);
    FUN_004A40C0(NET_fn_vOnlineNothing);
    FUN_004A40D0(NET_fn_vOnlineNothing);
    FUN_004A40E0(NET_fn_vOnlineNothing);
    FUN_004A40F0(NET_fn_vOnlineNothing);
    FUN_004A4100(NET_fn_vOnlineNothing);
    FUN_004A4110(NET_fn_vOnlineNothing);
    FUN_004A4120(NET_fn_vOnlineNothing);
    FUN_004A4130(NET_fn_vOnlineNothing);
    FUN_004A4140(NET_fn_vOnlineNothing);
    FUN_004A4150(NET_fn_vOnlineNothing);
    FUN_004A4160(NET_fn_vOnlineNothing);
    FUN_004A4170(NET_fn_vOnlineNothing);
    FUN_004A4180(NET_fn_vOnlineNothing);
}

/* 0x0049E930 */
COnlineService::~COnlineService()
{
    fv_vDisconnect();
    fn_vDeleteAll(m_oById);
    FUN_004A41C0();
}

/* 0x0049EBD0 */
void COnlineService::fv_vUpdate(void)
{
    FUN_004A3EE0();
    FUN_004A3FD0();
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
    FUN_004A3EF0(szAddress, uwPort);
    FUN_004A3F20(szName, szPassword, "PC3.0");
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
        FUN_004A3FF0();
        FUN_004A3F10();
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
        if (NET_g_poService)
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
