#include "NET/netgame.hpp"

/* 0x004A9EB0 */
bool clOnlineLogin::fn_bTakeMessage(unsigned char ucType)
{
    delete m_poMessage;
    m_poMessage = m_poQueue->fn_poGetMessage(ucType);
    return m_poMessage && m_poMessage->m_ucType == ucType;
}

/* 0x004A9F10 */
bool clOnlineLogin::fn_bReadAnswer(unsigned char ucType, unsigned char *p_ucResult, int *p_iError, clDataList *po_Data)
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

/* 0x004AA0D0 */
bool clOnlineLogin::fn_bInit(CConnection *po_Connection, CMsgQueue *po_Queue)
{
    if (m_poConnection)
        return false;
    m_poConnection = po_Connection;
    m_poQueue = po_Queue;
    return true;
}

/* 0x004AA0F0 */
bool clOnlineLogin::fn_bConnect(const char *szAddress, int iPort)
{
    if (!m_poConnection)
        return false;
    return m_poConnection->fn_bConnect(szAddress, iPort, 1, 30, 0);
}

/* 0x004AA120 */
bool clOnlineLogin::fn_bDisconnect(void)
{
    if (!m_poConnection)
        return false;
    return m_poConnection->fn_bClose();
}

/* 0x004AA140 */
bool clOnlineLogin::fn_bLogin(char *szName, char *szPassword, char *szVersion)
{
    clDataList oList;

    oList.fn_vAddText(szName);
    oList.fn_vAddText(szPassword);
    oList.fn_vAddText(szVersion);
    m_poConnection->fn_bSend(NET_eGS_LOGIN, 1, &oList);
    return true;
}

/* 0x004AA260 */
bool clOnlineLogin::fn_bLoginWaitModule(char *szName)
{
    clDataList oList;

    oList.fn_vAddText(szName);
    m_poConnection->fn_bSend(NET_eGS_LOGINWAITMODULE, 1, &oList);
    return true;
}

/* 0x004AA360 */
bool clOnlineLogin::fn_bJoinWaitModule(void)
{
    clDataList oList;

    m_poConnection->fn_bSend(NET_eGS_JOINWAITMODULE, 1, &oList);
    return true;
}

/* 0x004AA450 */
bool clOnlineLogin::fn_bSetJoinWaitModule(void (*pf_vCallback)(unsigned char, char *, unsigned short, int))
{
    m_poCallbacks->fn_vSetJoinWaitModule(pf_vCallback);
    return true;
}

/* 0x004AA470 */
bool clOnlineLogin::fn_bSetNewUserRequest(void (*pf_vCallback)(unsigned char, int))
{
    m_poCallbacks->fn_vSetNewUserRequest(pf_vCallback);
    return true;
}

/* 0x004AA490 */
bool clOnlineLogin::fn_bSetModifyUser(void (*pf_vCallback)(unsigned char, int))
{
    m_poCallbacks->fn_vSetModifyUser(pf_vCallback);
    return true;
}

/* 0x004AA4B0 */
bool clOnlineLogin::fn_bSetSystemPage(void (*pf_vCallback)(int, char *))
{
    m_poCallbacks->fn_vSetSystemPage(pf_vCallback);
    return true;
}

/* 0x004AA4D0 */
bool clOnlineLogin::fn_bSetDisconnected(void (*pf_vCallback)(void))
{
    m_poCallbacks->fn_vSetDisconnected(pf_vCallback);
    return true;
}

/* 0x004AA4F0 */
bool clOnlineLogin::fn_bPlayerInfoEvent(void)
{
    unsigned char ucResult;
    char          szName[NET_C_iPlayerNameSize] = "";
    char          szText2[NET_C_iNameSize] = "";
    char          szText3[NET_C_iNameSize] = "";
    char          szText4[65] = "";
    char          szText5[NET_C_iTextSize] = "";
    char          szText6[11] = "";
    char          szText7[NET_C_iTextSize] = "";
    int           iError = 0;

    if (fn_bReadPlayerInfo(&ucResult, szName, szText2, szText3, szText4, szText5, szText6, szText7, &iError))
    {
        m_poCallbacks->fv_vPlayerInfo(ucResult, szName, szText2, szText3, szText4, szText5, szText6, szText7, iError);
        return true;
    }
    return false;
}

/* 0x004AA590 */
bool clOnlineLogin::fn_bJoinWaitModuleEvent(void)
{
    unsigned char ucResult;
    char          szAddress[NET_C_iAddressSize] = "";
    int           iPort = 0;
    int           iError = 0;

    if (fn_bReadJoinWaitModule(&ucResult, szAddress, &iPort, &iError))
    {
        m_poCallbacks->fv_vJoinWaitModule(ucResult, szAddress, iPort, iError);
        return true;
    }
    return false;
}

/* 0x004AA5F0 */
bool clOnlineLogin::fn_bLoginEvent(void)
{
    unsigned char ucResult;
    int           iError = 0;

    if (fn_bReadLogin(&ucResult, &iError))
    {
        m_poCallbacks->fv_vLogin(ucResult, iError);
        return true;
    }
    return false;
}

/* 0x004AA630 */
bool clOnlineLogin::fn_bLoginWaitModuleEvent(void)
{
    unsigned char ucResult;
    int           iError = 0;

    if (fn_bReadLoginWaitModule(&ucResult, &iError))
    {
        m_poCallbacks->fv_vLoginWaitModule(ucResult, iError);
        return true;
    }
    return false;
}

/* 0x004AA670 */
bool clOnlineLogin::fn_bSystemPageEvent(void)
{
    int  iId;
    char szText[NET_C_iLongTextSize];

    if (fn_bReadSystemPage(&iId, szText))
    {
        m_poCallbacks->fv_vSystemPage(iId, szText);
        return true;
    }
    return false;
}

/* 0x004AA6C0 */
bool clOnlineLogin::fn_bNewUserRequestEvent(void)
{
    unsigned char ucResult;
    int           iError = 0;

    if (fn_bReadNewUserRequest(&ucResult, &iError))
    {
        m_poCallbacks->fv_vNewUserRequest(ucResult, iError);
        return true;
    }
    return false;
}

/* 0x004AA700 */
bool clOnlineLogin::fn_bModifyUserEvent(void)
{
    unsigned char ucResult;
    int           iError = 0;

    if (fn_bReadModifyUser(&ucResult, &iError))
    {
        m_poCallbacks->fv_vModifyUser(ucResult, iError);
        return true;
    }
    return false;
}

/* 0x004AA740 */
bool clOnlineLogin::fn_bDisconnectedEvent(void)
{
    m_poCallbacks->fv_vDisconnected();
    return true;
}

/* 0x004AA750 */
bool clOnlineLogin::fn_bReadPlayerInfo(unsigned char *p_ucResult, char *szName, char *szText2, char *szText3, char *szText4, char *szText5, char *szText6, char *szText7, int *p_iError)
{
    clDataList oList;

    if (!fn_bReadAnswer(NET_eGS_PLAYERINFO, p_ucResult, p_iError, &oList))
        return false;
    if (*p_ucResult == NET_eGS_GSFAIL)
        return true;
    if (!oList.fn_bGetTextCut(szText6, 0, 11))
        return false;
    if (!oList.fn_bGetTextCut(szName, 1, NET_C_iPlayerNameSize))
        return false;
    if (!oList.fn_bGetTextCut(szText2, 2, NET_C_iNameSize))
        return false;
    if (!oList.fn_bGetTextCut(szText3, 3, NET_C_iNameSize))
        return false;
    if (!oList.fn_bGetTextCut(szText4, 4, 65))
        return false;
    if (!oList.fn_bGetTextCut(szText5, 5, NET_C_iTextSize))
        return false;
    return oList.fn_bGetTextCut(szText7, 6, NET_C_iTextSize);
}

/* 0x004AA990 */
bool clOnlineLogin::fn_bReadJoinWaitModule(unsigned char *p_ucResult, char *szAddress, int *p_iPort, int *p_iError)
{
    clDataList oList;

    if (!fn_bReadAnswer(NET_eGS_JOINWAITMODULE, p_ucResult, p_iError, &oList))
        return false;
    if (*p_ucResult == NET_eGS_GSFAIL)
        return true;
    if (!oList.fn_bGetTextCut(szAddress, 0, NET_C_iAddressSize))
        return false;
    return oList.fn_bGetBytes(p_iPort, 4, 1);
}

/* 0x004AABB0 */
bool clOnlineLogin::fn_bReadLogin(unsigned char *p_ucResult, int *p_iError)
{
    clDataList oList;

    return fn_bReadAnswer(NET_eGS_LOGIN, p_ucResult, p_iError, &oList);
}

/* 0x004AABE0 */
bool clOnlineLogin::fn_bReadLoginWaitModule(unsigned char *p_ucResult, int *p_iError)
{
    clDataList oList;

    return fn_bReadAnswer(NET_eGS_LOGINWAITMODULE, p_ucResult, p_iError, &oList);
}

/* 0x004AAC10 */
bool clOnlineLogin::fn_bReadSystemPage(int *p_iId, char *szText)
{
    if (!fn_bTakeMessage(NET_eGS_SYSTEMPAGE))
        return false;
    if (!m_poMessage->m_poData->fn_bGetBytes(p_iId, 4, 0))
        return false;
    return m_poMessage->m_poData->fn_bGetTextCut(szText, 1, NET_C_iLongTextSize);
}

/* 0x004AAC90 */
bool clOnlineLogin::fn_bReadNewUserRequest(unsigned char *p_ucResult, int *p_iError)
{
    clDataList oList;

    return fn_bReadAnswer(NET_eGS_NEWUSERREQUEST, p_ucResult, p_iError, &oList);
}

/* 0x004AACC0 */
bool clOnlineLogin::fn_bReadModifyUser(unsigned char *p_ucResult, int *p_iError)
{
    clDataList oList;

    return fn_bReadAnswer(NET_eGS_MODIFYUSER, p_ucResult, p_iError, &oList);
}

bool clOnlineLogin::fn_bSetPlayerInfo(void (*pf_vCallback)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int))
{
    m_poCallbacks->fn_vSetPlayerInfo(pf_vCallback);
    return true;
}

bool clOnlineLogin::fn_bSetLogin(void (*pf_vCallback)(unsigned char, int))
{
    m_poCallbacks->fn_vSetLogin(pf_vCallback);
    return true;
}

bool clOnlineLogin::fn_bSetLoginWaitModule(void (*pf_vCallback)(unsigned char, int))
{
    m_poCallbacks->fn_vSetLoginWaitModule(pf_vCallback);
    return true;
}
