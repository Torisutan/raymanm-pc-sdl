#include <SDL3/SDL_stdinc.h>
#include "NET/netgamelobby.hpp"
#include <iostream>
#include <string.h>

clLobbyServer *NET_g_poLobbyServer;

/* 0x005679E0 */
bool NET_fn_bLobbyInit(const char *szName, int iId, clTraces *po_Log)
{
    if (NET_g_poLobbyServer)
        return false;
    NET_g_poLobbyServer = new clLobbyServer(po_Log);
    NET_g_poLobbyServer->fn_vInit(szName, iId);
    return true;
}

/* 0x00567A70 */
bool NET_fn_bLobbyClose(void)
{
    if (NET_g_poLobbyServer == NULL)
        return false;
    NET_g_poLobbyServer->fn_bDisconnect();
    delete NET_g_poLobbyServer;
    NET_g_poLobbyServer = NULL;
    return true;
}

/* 0x00567AC0 */
bool NET_fn_bLobbyIsUsed(void)
{
    return NET_g_poLobbyServer != NULL;
}

/* 0x00567AD0 */
bool NET_fn_bLobbyConnect(const char *szAddress, int iPort, int iPlayersPort)
{
    if (NET_g_poLobbyServer == NULL)
        return false;
    return NET_g_poLobbyServer->fn_bConnect(szAddress, iPort, iPlayersPort);
}

/* 0x00567AF0 */
bool NET_fn_bLobbyUpdate(void)
{
    if (NET_g_poLobbyServer == NULL)
        return false;
    return NET_g_poLobbyServer->fn_bUpdate();
}

/* 0x00567B10 */
bool NET_fn_bLobbySetRefused(tdfnArenaRefused pfnCallback)
{
    if (NET_g_poLobbyServer == NULL)
        return false;
    NET_g_poLobbyServer->m_pfnRefused = pfnCallback;
    return true;
}

/* 0x00567B30 */
bool NET_fn_bLobbySetLost(tdfnArenaLost pfnCallback)
{
    if (NET_g_poLobbyServer == NULL)
        return false;
    NET_g_poLobbyServer->m_pfnLost = pfnCallback;
    return true;
}

/* 0x00567B50 */
bool NET_fn_bLobbySetPlayerNew(tdfnLobbyPlayer pfnCallback)
{
    if (NET_g_poLobbyServer == NULL)
        return false;
    NET_g_poLobbyServer->m_pfnPlayerNew = pfnCallback;
    return true;
}

/* 0x00567B70 */
bool NET_fn_bLobbySetMasterChanged(tdfnLobbyPlayer pfnCallback)
{
    if (NET_g_poLobbyServer == NULL)
        return false;
    NET_g_poLobbyServer->m_pfnMasterChanged = pfnCallback;
    return true;
}

/* 0x00567B90 */
bool NET_fn_bLobbyPlayerNew(char *szName)
{
    if (NET_g_poLobbyServer == NULL)
        return false;
    return NET_g_poLobbyServer->fn_bPlayerNew(szName);
}

/* 0x00567BB0 */
bool NET_fn_bLobbyPlayerLeft(char *szName)
{
    if (NET_g_poLobbyServer == NULL)
        return false;
    return NET_g_poLobbyServer->fn_bPlayerLeft(szName);
}

/* 0x00567BE0 */
clLobbyServer::clLobbyServer(clTraces *po_Log)
{
    m_iId = 0;
    m_poConnect = new clArenaConnection;
    m_pfnRefused = NULL;
    m_pfnLost = NULL;
    m_pfnPlayerNew = NULL;
    m_pfnMasterChanged = NULL;
    m_poLog = po_Log;
}

/* 0x00567C90 */
void clLobbyServer::fn_vInit(const char *szName, int iId)
{
    SDL_strlcpy(m_a33_cName, szName, sizeof(m_a33_cName));
    m_iId = iId;
    if (m_poLog)
        m_poLog->fn_bTraceText(0, szName, "", "LOBBY SERVER", "Initialized");
}

/* 0x00567CE0 */
bool clLobbyServer::fn_bConnect(const char *szAddress, int iPort, int iPlayersPort)
{
    if (m_poConnect && m_poConnect->fn_bConnectTo(szAddress, iPort))
    {
        fn_bSendConnection(iPlayersPort);
        return true;
    }
    return false;
}

/* 0x00567D20 */
bool clLobbyServer::fn_bDisconnect(void)
{
    if (m_poConnect)
        return m_poConnect->fn_bClose();
    return false;
}

/* 0x00567D30 */
bool clLobbyServer::fn_bUpdate(void)
{
    if (m_poConnect)
        return fn_bReceive();
    return false;
}

/* 0x00567D40 */
bool clLobbyServer::fn_bPlayerNew(char *szName)
{
    if (m_poConnect)
        return fn_bSendPlayerNew(szName);
    return false;
}

/* 0x00567D60 */
bool clLobbyServer::fn_bPlayerLeft(char *szName)
{
    if (m_poConnect)
        return fn_bSendPlayerLeft(szName);
    return false;
}

/* 0x00567D80 */
bool clLobbyServer::fn_bReceive(void)
{
    unsigned char ucWay;
    unsigned char ucType;
    unsigned char ucReason;
    char          szText[NET_C_iLongTextSize];
    clGSMessage  *po_Message;

    if (m_poConnect == NULL)
        return false;
    if (!m_poConnect->fn_bUpdate())
    {
        m_pfnLost();
        return false;
    }
    while ((po_Message = (clGSMessage *)m_poConnect->fn_poReceive(&ucWay)) != NULL)
    {
        if (po_Message->m_ucKind != 0)
        {
            delete po_Message;
            continue;
        }
        if (m_poLog)
            m_poLog->fn_bTraceMessage(5, "ARENA", "ARENA", "RCV", po_Message);
        ucType = 0;
        strcpy(szText, "");
        switch (po_Message->m_ucType)
        {
        case NET_eGS_GSFAIL:
        {
            clDataList oList;

            ucReason = po_Message->m_ucType;
            po_Message->m_poData->fn_bGetBytes(&ucType, sizeof(ucType), 0);
            po_Message->m_poData->fn_bGetList(&oList, 1);
            oList.fn_bGetTextCut(szText, 0, sizeof(szText));
            break;
        }
        case NET_eGS_GSSUCCESS:
            ucReason = po_Message->m_ucType;
            po_Message->m_poData->fn_bGetBytes(&ucType, sizeof(ucType), 0);
            break;
        default:
            ucType = po_Message->m_ucType;
            ucReason = 0;
            break;
        }
        switch (ucType)
        {
        case NET_eGS_PLAYERNEW:
        case NET_eGS_PLAYERLIST:
            fn_bPlayerNewEvent(po_Message->m_poData);
            break;
        case NET_eGS_MASTERCHANGED:
            fn_bMasterChangedEvent(po_Message->m_poData);
            break;
        case NET_eGS_CONNECTIONREQUEST:
            fn_bRefusedEvent(ucReason, szText);
            break;
        default:
            po_Message->fv_vPrintTo(std::cout);
            break;
        }
        delete po_Message;
    }
    return true;
}

/* 0x00568070 */
bool clLobbyServer::fn_bRefusedEvent(unsigned char ucReason, const char *szReason)
{
    m_pfnRefused(ucReason, szReason);
    return true;
}

/* 0x00568090 */
bool clLobbyServer::fn_bPlayerNewEvent(clDataList *po_Data)
{
    char szName[16];
    int  iPos = 0;

    while (po_Data->fn_bGetTextCut(szName, iPos++, sizeof(szName)))
        m_pfnPlayerNew(szName);
    return true;
}

/* 0x005680E0 */
bool clLobbyServer::fn_bMasterChangedEvent(clDataList *po_Data)
{
    char szName[16];

    if (po_Data->fn_bGetTextCut(szName, 0, sizeof(szName)))
        m_pfnMasterChanged(szName);
    return true;
}

/* 0x00568110 */
bool clLobbyServer::fn_bSendConnection(int iPlayersPort)
{
    clDataList oList;

    oList.fn_vAddText(m_a33_cName);
    oList.fn_vAddBytes(&m_iId, sizeof(m_iId));
    oList.fn_vAddBytes(&iPlayersPort, sizeof(iPlayersPort));
    if (m_poConnect)
        m_poConnect->fn_bSendData(NET_eGS_CONNECTIONREQUEST, &oList);
    return true;
}

/* 0x00568230 */
bool clLobbyServer::fn_bSendPlayerNew(char *szName)
{
    clDataList oList;

    oList.fn_vAddText(szName);
    oList.fn_vAddBytes(&m_iId, sizeof(m_iId));
    if (m_poConnect)
        m_poConnect->fn_bSendData(NET_eGS_PLAYERNEW, &oList);
    return true;
}

/* 0x00568340 */
bool clLobbyServer::fn_bSendPlayerLeft(char *szName)
{
    clDataList oList;

    oList.fn_vAddText(szName);
    oList.fn_vAddBytes(&m_iId, sizeof(m_iId));
    if (m_poConnect)
        m_poConnect->fn_bSendData(NET_eGS_DISCONNECTION, &oList);
    return true;
}
