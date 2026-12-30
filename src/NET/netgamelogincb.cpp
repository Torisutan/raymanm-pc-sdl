#include "NET/netgame.hpp"

/* 0x004A6210 */
clLoginCB::clLoginCB(void)
{
    m_pf_vPlayerInfo = NULL;
    m_pf_vJoinWaitModule = NULL;
    m_pf_vLogin = NULL;
    m_pf_vLoginWaitModule = NULL;
    m_pf_vSystemPage = NULL;
    m_pf_vDisconnected = NULL;
    m_pf_vNewUserRequest = NULL;
    m_pf_vModifyUser = NULL;
}

/* 0x004A6270 */
clLoginCB::~clLoginCB()
{
}

/* 0x004A6280 */
void clLoginCB::fv_vPlayerInfo(unsigned char ucResult, char *szName, char *szText2, char *szText3, char *szText4, char *szText5, char *szText6, char *szText7, int iError)
{
    if (m_pf_vPlayerInfo)
        m_pf_vPlayerInfo(ucResult, szName, szText2, szText3, szText4, szText5, szText6, szText7, iError);
}

/* 0x004A62A0 */
void clLoginCB::fv_vJoinWaitModule(unsigned char ucResult, char *szAddress, unsigned short ucPort, int iError)
{
    if (m_pf_vJoinWaitModule)
        m_pf_vJoinWaitModule(ucResult, szAddress, ucPort, iError);
}

/* 0x004A62C0 */
void clLoginCB::fv_vLogin(unsigned char ucResult, int iError)
{
    if (m_pf_vLogin)
        m_pf_vLogin(ucResult, iError);
}

/* 0x004A62E0 */
void clLoginCB::fv_vLoginWaitModule(unsigned char ucResult, int iError)
{
    if (m_pf_vLoginWaitModule)
        m_pf_vLoginWaitModule(ucResult, iError);
}

/* 0x004A6300 */
void clLoginCB::fv_vSystemPage(int iId, char *szText)
{
    if (m_pf_vSystemPage)
        m_pf_vSystemPage(iId, szText);
}

/* 0x004A6310 */
void clLoginCB::fv_vDisconnected(void)
{
    if (m_pf_vDisconnected)
        m_pf_vDisconnected();
}

/* 0x004A6320 */
void clLoginCB::fv_vNewUserRequest(unsigned char ucResult, int iError)
{
    if (m_pf_vNewUserRequest)
        m_pf_vNewUserRequest(ucResult, iError);
}

/* 0x004A6340 */
void clLoginCB::fv_vModifyUser(unsigned char ucResult, int iError)
{
    if (m_pf_vModifyUser)
        m_pf_vModifyUser(ucResult, iError);
}

/* 0x004A6370 */
void clLoginCB::fn_vSetJoinWaitModule(void (*pf_vCallback)(unsigned char, char *, unsigned short, int))
{
    m_pf_vJoinWaitModule = pf_vCallback;
}

/* 0x004A6380 */
void clLoginCB::fn_vSetLogin(void (*pf_vCallback)(unsigned char, int))
{
    m_pf_vLogin = pf_vCallback;
}

/* 0x004A6390 */
void clLoginCB::fn_vSetLoginWaitModule(void (*pf_vCallback)(unsigned char, int))
{
    m_pf_vLoginWaitModule = pf_vCallback;
}

/* 0x004A63A0 */
void clLoginCB::fn_vSetSystemPage(void (*pf_vCallback)(int, char *))
{
    m_pf_vSystemPage = pf_vCallback;
}

/* 0x004A63B0 */
void clLoginCB::fn_vSetDisconnected(void (*pf_vCallback)(void))
{
    m_pf_vDisconnected = pf_vCallback;
}

/* 0x004A63C0 */
void clLoginCB::fn_vSetNewUserRequest(void (*pf_vCallback)(unsigned char, int))
{
    m_pf_vNewUserRequest = pf_vCallback;
}

/* 0x004A63D0 */
void clLoginCB::fn_vSetModifyUser(void (*pf_vCallback)(unsigned char, int))
{
    m_pf_vModifyUser = pf_vCallback;
}

void clLoginCB::fn_vSetPlayerInfo(void (*pf_vCallback)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int))
{
    m_pf_vPlayerInfo = pf_vCallback;
}
