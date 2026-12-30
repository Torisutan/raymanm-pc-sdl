#include "NET/netgameplayers.hpp"
#include <string.h>
#include "NET/netgamehost.hpp"
#include "NET/netsession.h"

extern clTraces *NET_g_poTraces;
CGameClient *NET_g_poGameClient;

/* 0x0055A020 */
int NET_fn_iClientInit(void)
{
    NET_g_poGameClient = NULL;
    if (!NET_fn_bStartSockets())
        return -1;
    NET_g_poGameClient = new CGameClient;
    return 1;
}

/* 0x0055A0C0 */
int NET_fn_iClientClose(void)
{
    delete NET_g_poGameClient;
    NET_g_poGameClient = NULL;
    NET_fn_bStopSockets();
    return 1;
}

/* 0x0055A0F0 */
int NET_fn_iClientConnect(const char *szAddress, unsigned int uiPort)
{
    return NET_g_poGameClient->fn_iConnect(szAddress, uiPort);
}

/* 0x0055A100 */
int NET_fn_iClientDisconnect(void)
{
    return NET_g_poGameClient->fn_iDisconnect();
}

/* 0x0055A110 */
int NET_fn_iClientUpdate(void)
{
    return NET_g_poGameClient->fn_iUpdate();
}

/* 0x0055A120 */
int NET_fn_iClientRegister(const char *szName, unsigned char ucInvisible)
{
    return NET_g_poGameClient->fn_iRegister(szName, ucInvisible);
}

/* 0x0055A140 */
int NET_fn_iClientSend(unsigned char ucType, unsigned char ucMode, const void *p_vData, int iSize)
{
    if (ucType > 200)
        return -9;
    switch (ucMode)
    {
    case 1:
        return NET_g_poGameClient->fn_iSendToServer(ucType, 0, false, p_vData, iSize);
    case 2:
        return NET_g_poGameClient->fn_iSendToServer(ucType, 0, true, p_vData, iSize);
    case 3:
        return NET_g_poGameClient->fn_iSendToServer(ucType, 1, true, p_vData, iSize);
    case 4:
        return NET_g_poGameClient->fn_iSendToServer(ucType, 2, true, p_vData, iSize);
    }
    return -11;
}

/* 0x0055A200 */
int NET_fn_iClientSetConnected(tdfnConnected pfnConnected)
{
    return NET_g_poGameClient->fn_iSetConnected(pfnConnected);
}

/* 0x0055A210 */
int NET_fn_iClientSetNewPlayer(tdfnPlayer pfnPlayer)
{
    return NET_g_poGameClient->fn_iSetNewPlayer(pfnPlayer);
}

/* 0x0055A220 */
int NET_fn_iClientSetPlayerLeft(tdfnPlayerId pfnPlayer)
{
    return NET_g_poGameClient->fn_iSetPlayerLeft(pfnPlayer);
}

/* 0x0055A230 */
int NET_fn_iClientSetDisconnected(tdfnVoid pfnDisconnected)
{
    return NET_g_poGameClient->fn_iSetDisconnected(pfnDisconnected);
}

/* 0x0055A240 */
int NET_fn_iClientSetData(tdfnData pfnData, unsigned char ucType)
{
    return NET_g_poGameClient->fn_iSetData(pfnData, ucType);
}

/* 0x0055A260 */
int NET_fn_iClientRemoveData(unsigned char ucType)
{
    return NET_g_poGameClient->fn_iRemoveData(ucType);
}

/* 0x0055A280 */
int NET_fn_iClientStopServerTime(void)
{
    return NET_g_poGameClient->fn_iStopServerTime();
}

/* 0x0055A290 */
CGameClient::CGameClient(void)
{
    m_poConnection = new clConnectElem(0x2A, 30, 4, 9, 0);
    NET_fn_bInitClock();
    m_iTimeAsked = -30000;
    m_pfnConnected = NULL;
    m_pfnNewPlayer = NULL;
    m_pfnPlayerLeft = NULL;
    m_pfnDisconnected = NULL;
    m_pfnNewMaster = NULL;
    m_pfnPlayerInfos = NULL;
    m_bConnected = false;
    m_bTimeWanted = false;
    m_bTimeAsked = false;
    m_bTimeKnown = false;
    m_iHelloTime = -1;
    m_iDelays = 0;
    m_iNbDelays = 0;
    m_iTimePeriod = 30000;
}

/* 0x0055A710 */
CGameClient::~CGameClient()
{
    m_poConnection->fn_bClose();
    delete m_poConnection;
}

/* 0x0055A860 */
int CGameClient::fn_iConnect(const char *szAddress, unsigned int uiPort)
{
    if (uiPort < 0x400)
        return -7;
    if (!clConnectSocket::fn_bIsAddress(szAddress))
        return -14;
    if (m_bConnected)
        return -10;
    m_oPlayers.clear();
    m_poConnection->fn_bEmptyQueues();
    if (!m_poConnection->fn_bConnect(szAddress, uiPort))
        return -6;
    m_bConnected = true;
    m_iHelloTime = NET_fn_iGetClock();
    return 1;
}

/* 0x0055A8F0 */
int CGameClient::fn_iDisconnect(void)
{
    if (m_bConnected)
    {
        m_poConnection->fn_bClose();
        m_bConnected = false;
        m_oPlayers.clear();
        m_poConnection->fn_bEmptyQueues();
        return 1;
    }
    return -6;
}

/* 0x0055A930 */
int CGameClient::fn_iSendToServer(unsigned char ucType, unsigned char ucFlags, bool bLastOnly, const void *p_vData, int iSize)
{
    if (!m_bConnected)
        return -6;

    unsigned char ucPriority = bLastOnly ? 0x20 : 0;
    char         *p_cData = (char *)NET_fn_p_vMalloc(iSize + 1);

    p_cData[0] = ucType;
    if (p_vData)
        memcpy(p_cData + 1, p_vData, iSize);
    ucPriority |= ucFlags;
    m_poConnection->fn_bSendGameData(4, m_uwId, ucPriority, p_cData, iSize + 1);
    NET_fn_vFree(p_cData);
    return 1;
}

/* 0x0055A9C0 */
int CGameClient::fn_iReceive(void)
{
    if (!m_bConnected)
        return -6;

    unsigned char  ucWay;
    clGameMessage *po_Message;

    while ((po_Message = (clGameMessage *)m_poConnection->fn_poReceive(&ucWay)) != NULL)
    {
        if (po_Message->m_ucType != 0x3A && po_Message->m_ucType != 0x3B)
        {
            unsigned char ucType = po_Message->m_p_ucData[0];

            switch (ucType)
            {
            case 0xED:
                m_iHelloTime = -1;
                break;
            case 0xF9:
                fn_iOwnIdEvent(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xF3:
                fn_iNewPlayerEvent(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xF2:
                fn_iPlayerLeftEvent(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xF1:
                fn_iNewMasterEvent(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xF0:
                fn_iServerTimeEvent(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            case 0xEF:
                fn_iPlayerInfosEvent(po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            default:
                fn_iDataEvent(po_Message->m_wSender, ucType, po_Message->m_p_ucData + 1, po_Message->m_iSize - 1);
                break;
            }
            delete po_Message;
        }
        else
            delete po_Message;
    }
    return 1;
}

/* 0x0055AB60 */
int CGameClient::fn_iUpdate(void)
{
    if (m_bConnected && !m_poConnection->fn_bUpdate())
    {
        m_bConnected = false;
        if (m_pfnDisconnected)
            m_pfnDisconnected();
    }

    int iTime = NET_fn_iGetClock();

    if (m_bTimeWanted && iTime - m_iTimeAsked > m_iTimePeriod && !m_bTimeAsked)
    {
        if (fn_iAskServerTime() > 0)
        {
            m_iTimeAsked = iTime;
            m_bTimeAsked = true;
        }
    }
    if (m_iHelloTime >= 0 && iTime - m_iHelloTime > 500)
    {
        if (fn_iSendHello() > 0)
            m_iHelloTime = iTime;
    }
    if (m_bConnected)
    {
        fn_iReceive();
        return 1;
    }
    return -6;
}

/* 0x0055AC00 */
int CGameClient::fn_iOwnIdEvent(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 6)
        return -8;

    unsigned short uwId = *(unsigned short *)p_ucData;

    m_uwId = uwId;

    unsigned short uwNbPlayers = *(unsigned short *)(p_ucData + 2);
    unsigned short uwNbMaxPlayers = *(unsigned short *)(p_ucData + 4);

    m_oPlayers.fn_bAdd(m_a17_cName, uwId);
    if (m_pfnConnected)
    {
        m_pfnConnected(uwId, uwNbPlayers, uwNbMaxPlayers);
        return 1;
    }
    return -5;
}

/* 0x0055AC60 */
int CGameClient::fn_iNewPlayerEvent(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 18)
        return -8;

    unsigned short uwId = *(unsigned short *)p_ucData;
    const char    *szName = (const char *)p_ucData + 2;

    m_oPlayers.fn_bAdd(szName, uwId);
    if (m_pfnNewPlayer && uwId)
    {
        m_pfnNewPlayer(uwId, szName);
        return 1;
    }
    return -5;
}

/* 0x0055ACC0 */
int CGameClient::fn_iPlayerLeftEvent(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 2)
        return -8;

    unsigned short uwId = *(unsigned short *)p_ucData;

    if (m_pfnPlayerLeft)
    {
        m_pfnPlayerLeft(uwId);
        m_oPlayers.fn_bRemove(uwId);
        return 1;
    }
    return -5;
}

/* 0x0055AD10 */
int CGameClient::fn_iNewMasterEvent(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 2)
        return -8;

    unsigned short uwId;

    memcpy(&uwId, p_ucData, sizeof(uwId));

    if (m_pfnNewMaster)
    {
        m_pfnNewMaster(uwId);
        return 1;
    }
    return -5;
}

/* 0x0055AD50 */
int CGameClient::fn_iServerTimeEvent(const unsigned char *p_ucData, int iSize)
{
    if (iSize != 8)
        return -8;
    m_bTimeAsked = false;
    m_bTimeKnown = true;
    memcpy(&m_stTime, p_ucData, iSize);
    m_iTimeReceived = NET_fn_iGetClock();

    int iDelay = (m_iTimeReceived - m_iTimeAsked) / 2;

    m_stTime.m_iSeconds += iDelay / 1000;
    m_stTime.m_iMilliseconds += iDelay % 1000;
    if (m_stTime.m_iMilliseconds > 999)
    {
        m_stTime.m_iSeconds++;
        m_stTime.m_iMilliseconds -= 1000;
    }
    memcpy(&m_stLastTime, p_ucData, iSize);
    m_iDelays += iDelay;
    m_iNbDelays++;
    return 1;
}

/* 0x0055ADF0 */
int CGameClient::fn_iPlayerInfosEvent(const unsigned char *p_ucData, int iSize)
{
    if (iSize < 2)
        return -8;

    unsigned short uwId = *(unsigned short *)p_ucData;

    if (m_pfnPlayerInfos)
    {
        if (iSize == 2)
            m_pfnPlayerInfos(uwId, NULL, 0);
        else
            m_pfnPlayerInfos(uwId, (void *)(p_ucData + 2), iSize - 2);
        return 1;
    }
    return -5;
}

/* 0x0055AE50 */
int CGameClient::fn_iDataEvent(unsigned short uwPlayer, unsigned char ucType, unsigned char *p_ucData, int iSize)
{
    tdfnData pfnData = m_oCallbacks.fn_pfnFind(ucType);

    if (pfnData)
    {
        pfnData(uwPlayer, p_ucData, iSize);
        return 1;
    }
    return -5;
}

/* 0x0055AE90 */
int CGameClient::fn_iSendHello(void)
{
    char cData = 0;

    if (!m_bConnected)
        return -6;
    return fn_iSendToServer(0xED, 3, true, &cData, 1);
}

/* 0x0055AEC0 */
int CGameClient::fn_iRegister(const char *szName, unsigned char ucInvisible)
{
    if (m_bConnected && m_iHelloTime == -1)
    {
        if (szName == NULL)
            return -2;
        if (strlen(szName) > 16)
            return -2;

        bool bInvisible = ucInvisible ? true : false;

        strcpy(m_a17_cName, szName);

        char *p_cData = (char *)NET_fn_p_vMalloc(17);

        memset(p_cData, 0, 17);
        memcpy(p_cData, szName, strlen(szName));
        p_cData[16] = bInvisible;

        int iResult = fn_iSendToServer(0xFA, 0, false, p_cData, 17);

        NET_fn_vFree(p_cData);
        return iResult;
    }
    return -6;
}

/* 0x0055AFA0 */
int CGameClient::fn_iAskServerTime(void)
{
    if (!m_bConnected)
        return -6;
    return fn_iSendToServer(0xF0, 0, false, NULL, 0);
}

/* 0x0055AFC0 */
int CGameClient::fn_iStopServerTime(void)
{
    m_bTimeWanted = false;
    if (m_iNbDelays > 0)
    {
        m_iDelays /= m_iNbDelays;
        m_stTime.m_iSeconds = m_stLastTime.m_iSeconds + m_iDelays / 1000;
        m_stTime.m_iMilliseconds = m_stLastTime.m_iMilliseconds + m_iDelays % 1000;
        if (m_stTime.m_iMilliseconds > 999)
        {
            m_stTime.m_iSeconds++;
            m_stTime.m_iMilliseconds -= 1000;
        }
    }
    else
        m_iDelays = 0;
    return 1;
}

/* 0x0055B020 */
int CGameClient::fn_iSetConnected(tdfnConnected pfnConnected)
{
    m_pfnConnected = pfnConnected;
    return m_pfnConnected ? 1 : -5;
}

/* 0x0055B040 */
int CGameClient::fn_iSetNewPlayer(tdfnPlayer pfnPlayer)
{
    m_pfnNewPlayer = pfnPlayer;
    return m_pfnNewPlayer ? 1 : -5;
}

/* 0x0055B060 */
int CGameClient::fn_iSetPlayerLeft(tdfnPlayerId pfnPlayer)
{
    m_pfnPlayerLeft = pfnPlayer;
    return m_pfnPlayerLeft ? 1 : -5;
}

/* 0x0055B080 */
int CGameClient::fn_iSetData(tdfnData pfnData, unsigned char ucType)
{
    if (pfnData == NULL)
        return -5;
    if (ucType > 200)
        return -9;
    return m_oCallbacks.fn_bAdd(ucType, pfnData) ? 1 : -13;
}

/* 0x0055B0C0 */
int CGameClient::fn_iSetDisconnected(tdfnVoid pfnDisconnected)
{
    m_pfnDisconnected = pfnDisconnected;
    return m_pfnDisconnected ? 1 : -5;
}

/* 0x0055B0E0 */
int CGameClient::fn_iRemoveData(unsigned char ucType)
{
    return m_oCallbacks.fn_bRemove(ucType) ? 1 : -9;
}
