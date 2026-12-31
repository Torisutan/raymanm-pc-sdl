#include "NET/netgamelan.hpp"
#include "NET/netgamesocket.h"
#include <SDL3/SDL_stdinc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* 0x004AF1A0 */
clLobbyLan::clLobbyLan(void)
{
    m_iNbNetworks = 0;
    m_uiHost = SDL_rand_bits();
    m_poSerialize = new clDataSerialize;
    m_llInterval = 0;
    m_bInterval = FALSE;
    m_llTime = time(NULL);
    m_llElapsed = 0;
    m_pfnGameFound = NULL;
    memset(m_a33_cSessionName, 0, sizeof(m_a33_cSessionName));
    memset(m_a33_cGameName, 0, sizeof(m_a33_cGameName));
    m_uwGamePort = 0;
    memset(m_a1025_cParameters, 0, sizeof(m_a1025_cParameters));
    m_iNbPlayers = 0;
    m_iReserved1 = 0;
    m_iNbMaxPlayers = 0;
    m_iReserved2 = 0;
    m_uwPort = 0;
    m_uwBroadcastPort = 0;
    m_llNbIds = 0;
    m_uwOnline = 0;
}

/* 0x004AF430 */
clLobbyLan::~clLobbyLan()
{
    for (int iNetwork = 0; iNetwork < m_iNbNetworks; iNetwork++)
        delete m_a_poSockets[iNetwork];
    delete m_poSerialize;
}

/* 0x004AF570 */
/* in every network of the computer. Retail: only the first one */
int clLobbyLan::fn_iOpenSockets(void)
{
    tdstNetwork a_stNetworks[NET_C_iMaxNetworks];
    int         iNb = NET_fn_iGetNetworks(a_stNetworks, NET_C_iMaxNetworks);

    for (int iNetwork = 0; iNetwork < iNb; iNetwork++)
    {
        clLobbyLanSockets *po_Sockets = new clLobbyLanSockets;

        if (po_Sockets->fn_iOpen(&a_stNetworks[iNetwork], m_uwBroadcastPort))
            m_a_poSockets[m_iNbNetworks++] = po_Sockets;
        else
            delete po_Sockets;
    }
    return m_iNbNetworks;
}

/* the answer goes to this address and port; without a port it is broadcast */
clDataList *clLobbyLan::fn_poMakeAsk(const char *szAddress, unsigned short uwPort)
{
    char        a161_cId[161];
    clDataList  oMessage;
    clDataList  oValues;
    clDataList *po_New = new clDataList;

    fn_llMakeId(a161_cId, szAddress);
    oValues.fn_vAddText(szAddress);
    oValues.fn_vAddNumber(uwPort);
    oMessage.fn_vAddNumber(eLan_AskForGames);
    oMessage.fn_vAddList(&oValues);
    po_New->fn_vAddText(a161_cId);
    po_New->fn_vAddList(&oMessage);
    return po_New;
}

/* the own game, which the others reach at this address */
clDataList *clLobbyLan::fn_poMakeGame(const char *szAddress)
{
    char        a161_cId[161];
    clDataList  oMessage;
    clDataList  oValues;
    clDataList *po_New = new clDataList;

    fn_llMakeId(a161_cId, szAddress);
    oValues.fn_vAddText(m_a33_cSessionName);
    oValues.fn_vAddText(m_a33_cGameName);
    oValues.fn_vAddText(szAddress);
    oValues.fn_vAddNumber(m_uwGamePort);
    oValues.fn_vAddText(m_a1025_cParameters);
    oValues.fn_vAddNumber(m_iNbPlayers);
    oValues.fn_vAddNumber(m_iReserved1);
    oValues.fn_vAddNumber(m_iNbMaxPlayers);
    oValues.fn_vAddNumber(m_iReserved2);
    oMessage.fn_vAddNumber(eLan_Game);
    oMessage.fn_vAddList(&oValues);
    po_New->fn_vAddText(a161_cId);
    po_New->fn_vAddList(&oMessage);
    return po_New;
}

void clLobbyLan::fn_vSendTo(clDataList *po_Message, const char *szAddress, unsigned short uwPort)
{
    clDataList *po_New = new clDataList;

    po_New->fn_vAddText(szAddress);
    po_New->fn_vAddNumber(uwPort);
    po_New->fn_vAddList(po_Message);
    delete po_Message;
    m_oToSend.push_back(po_New);
}

void clLobbyLan::fn_vBroadcast(clDataList *po_Message, int iNetwork)
{
    clDataList *po_New = new clDataList;

    po_New->fn_vAddNumber(iNetwork);
    po_New->fn_vAddList(po_Message);
    delete po_Message;
    m_oToBroadcast.push_back(po_New);
}

/* 0x004AF700 */
int clLobbyLan::fn_iAskForGames(void)
{
    for (int iNetwork = 0; iNetwork < m_iNbNetworks; iNetwork++)
        fn_vBroadcast(fn_poMakeAsk(m_a_poSockets[iNetwork]->m_a129_cAddress, m_uwPort), iNetwork);
    return 1;
}

/* asks one computer, which may be where no broadcast goes */
int clLobbyLan::fn_iAskAddress(const char *szAddress)
{
    char a129_cOwn[129];

    if (inet_addr(szAddress) == INADDR_NONE)
        return 0;
    NET_fn_vGetAddressFor(szAddress, a129_cOwn);
    fn_vSendTo(fn_poMakeAsk(a129_cOwn, m_uwBroadcastPort), szAddress, m_uwBroadcastPort);
    return 1;
}

/* 0x004AF900 */
int clLobbyLan::fn_iSendGame(const char *szAddress, unsigned short uwPort)
{
    char a129_cOwn[129];

    if (szAddress != NULL && uwPort != 0)
    {
        NET_fn_vGetAddressFor(szAddress, a129_cOwn);
        fn_vSendTo(fn_poMakeGame(a129_cOwn), szAddress, uwPort);
    }
    else
        for (int iNetwork = 0; iNetwork < m_iNbNetworks; iNetwork++)
            fn_vBroadcast(fn_poMakeGame(m_a_poSockets[iNetwork]->m_a129_cAddress), iNetwork);
    return 1;
}

/* in the network that leads to the address */
int clLobbyLan::fn_iSendFrom(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort)
{
    char a129_cOwn[129];

    NET_fn_vGetAddressFor(szAddress, a129_cOwn);
    for (int iNetwork = 0; iNetwork < m_iNbNetworks; iNetwork++)
        if (strcmp(m_a_poSockets[iNetwork]->m_a129_cAddress, a129_cOwn) == 0)
            return m_a_poSockets[iNetwork]->fn_iSendFromPort(p_cData, iSize, szAddress, uwPort);
    return m_a_poSockets[0]->fn_iSend(p_cData, iSize, szAddress, uwPort);
}

/* 0x004AFD50 */
int clLobbyLan::fn_iSendWaiting(void)
{
    int            iSize = 0;
    clDataList     oList;
    unsigned short uwPort = 0;
    char           a129_cAddress[129];
    char          *p_cData;

    memset(a129_cAddress, 0, sizeof(a129_cAddress));
    for (clPointerList<clDataList *>::iterator oIt = m_oToSend.begin(); oIt != m_oToSend.end();)
    {
        (*oIt)->fn_bGetTextCut(a129_cAddress, 0, 128);
        (*oIt)->fn_bGetShort((short *)&uwPort, 1);
        (*oIt)->fn_bGetList(&oList, 2);
        p_cData = fn_p_cWriteList(&oList, &iSize);
        fn_iSendFrom(p_cData, iSize, a129_cAddress, uwPort);
        NET_fn_vFree(p_cData);
        oIt = m_oToSend.erase(oIt);
    }
    for (clPointerList<clDataList *>::iterator oIt = m_oToBroadcast.begin(); oIt != m_oToBroadcast.end();)
    {
        int iNetwork = 0;

        (*oIt)->fn_bGetInt(&iNetwork, 0);
        (*oIt)->fn_bGetList(&oList, 1);
        p_cData = fn_p_cWriteList(&oList, &iSize);
        m_a_poSockets[iNetwork]->fn_iBroadcast(p_cData, iSize);
        NET_fn_vFree(p_cData);
        oIt = m_oToBroadcast.erase(oIt);
    }
    return 1;
}

/* the host in the number of a message: "address-counter", from the port "address-host-counter" */
static char *fn_szGetHost(char *szId)
{
    char *szHost = strchr(szId, '-');
    char *szCounter = strrchr(szId, '-');

    if (szCounter != NULL)
        *szCounter = 0;
    return szHost != szCounter ? szHost + 1 : szId;
}

/* 0x004AFF40 */
/* one message of each network */
int clLobbyLan::fn_iReceive(void)
{
    int iResult = 1;

    for (int iNetwork = 0; iNetwork < m_iNbNetworks; iNetwork++)
    {
        int            iSize = 0;
        unsigned int   ulFrom = 0;
        unsigned short uwFromPort = 0;
        char          *p_cData = m_a_poSockets[iNetwork]->fn_p_cReceive(&iSize, &ulFrom, &uwFromPort);
        clDataList     oList;
        char           a161_cId[161];
        bool           bRead;

        if (p_cData == NULL)
            continue;
        bRead = fn_bReadList(p_cData, iSize, &oList);
        NET_fn_vFree(p_cData);
        if (!bRead)
            iResult = 0;
        else if (oList.fn_bGetTextCut(a161_cId, 0, 160))
        {
            clDataList     oMessage;
            struct in_addr stFrom;
            char           a16_cFrom[16];

            oList.fn_bGetList(&oMessage, 1);
            stFrom.s_addr = htonl(ulFrom);
            SDL_strlcpy(a16_cFrom, inet_ntoa(stFrom), sizeof(a16_cFrom));
            fn_iReadMessage(&oMessage, fn_szGetHost(a161_cId), a16_cFrom, uwFromPort);
        }
    }
    return iResult;
}

/* 0x004B0160 */
/* a message that comes from another address than the one written in it has passed a router that changed it: the written one is valid only
   behind that router. Retail: only the written one counts */
int clLobbyLan::fn_iReadMessage(clDataList *po_Message, char *szHost, char *szFrom, unsigned short uwFromPort)
{
    int        iType;
    char       a129_cAddress[129];
    char       a32_cPort[32];

    memset(a129_cAddress, 0, sizeof(a129_cAddress));
    a32_cPort[0] = 0;

    clDataList oValues;
    iType = 0;

    if (po_Message->fn_bGetInt(&iType, 0) && po_Message->fn_bGetList(&oValues, 1))
    {
        switch (iType)
        {
        case eLan_AskForGames:
        case eLan_AskForGames2:
            if (m_uwOnline)
            {
                unsigned short uwPort;

                oValues.fn_bGetTextCut(a129_cAddress, 0, 128);
                oValues.fn_bGetTextCut(a32_cPort, 1, 31);
                uwPort = atoi(a32_cPort);
                if (uwPort != 0 && strcmp(a129_cAddress, szFrom) != 0)
                    fn_iSendGame(szFrom, uwFromPort);
                else if (uwPort == 0 || inet_addr(a129_cAddress) != INADDR_NONE)       /* a name would be looked up for seconds */
                    fn_iSendGame(a129_cAddress, uwPort);
                if (uwPort == 0)  /* the broadcast does not pass a firewall, the answer to the question does */
                    fn_iSendGame(szFrom, uwFromPort);
            }
            break;
        case eLan_Game:
            fn_iReadGame(&oValues, szHost, szFrom);
            break;
        default:
            NET_fn_vPrintDebug("Bad message type.\n");
            break;
        }
    }
    else
        return 0;
    return 1;
}

/* 0x004B0350 */
int clLobbyLan::fn_iReadGame(clDataList *po_Message, char *szHost, char *szFrom)
{
    char           a33_cSessionName[33];
    char           a33_cGameName[33];
    char           a129_cAddress[129];
    unsigned short uwPort;
    char           a1025_cParameters[1025];
    int            iNbPlayers;
    int            iReserved1;
    int            iNbMaxPlayers;
    int            iReserved2;

    if (m_pfnGameFound != NULL)
    {
        memset(a33_cSessionName, 0, sizeof(a33_cSessionName));
        memset(a33_cGameName, 0, sizeof(a33_cGameName));
        memset(a129_cAddress, 0, sizeof(a129_cAddress));
        uwPort = 0;
        memset(a1025_cParameters, 0, sizeof(a1025_cParameters));
        iNbPlayers = 0;
        iReserved1 = 0;
        iNbMaxPlayers = 0;
        iReserved2 = 0;
        if (po_Message->fn_bGetTextCut(a33_cSessionName, 0, 32) && po_Message->fn_bGetTextCut(a33_cGameName, 1, 32)
            && po_Message->fn_bGetTextCut(a129_cAddress, 2, 128) && po_Message->fn_bGetShort((short *)&uwPort, 3)
            && po_Message->fn_bGetTextCut(a1025_cParameters, 4, 1024) && po_Message->fn_bGetInt(&iNbPlayers, 5)
            && po_Message->fn_bGetInt(&iReserved1, 6) && po_Message->fn_bGetInt(&iNbMaxPlayers, 7) && po_Message->fn_bGetInt(&iReserved2, 8))
        {
            m_pfnGameFound(szHost, a33_cSessionName, a33_cGameName, szFrom, uwPort, a1025_cParameters, iNbPlayers, iReserved1, iNbMaxPlayers, iReserved2);
            return 1;
        }
    }
    return 0;
}

/* 0x004B04E0 */
int clLobbyLan::fn_iStartAnnouncing(unsigned short uwPort, int iInterval)
{
    if (m_uwOnline == 0)
    {
        if (iInterval != 0)
        {
            m_llInterval = iInterval;
            m_bInterval = TRUE;
        }
        m_uwOnline = 1;
        m_uwPort = uwPort;
        int iNbOpen = 0;

        for (int iNetwork = 0; iNetwork < m_iNbNetworks; iNetwork++)
            iNbOpen += m_a_poSockets[iNetwork]->fn_iOpenPort(m_uwBroadcastPort);
        return iNbOpen != 0;
    }
    return 0;
}

/* 0x004B0550 */
int clLobbyLan::fn_iStopAnnouncing(void)
{
    if (m_uwOnline != 0)
    {
        m_llInterval = 0;
        m_bInterval = FALSE;
        memset(m_a33_cSessionName, 0, sizeof(m_a33_cSessionName));
        memset(m_a33_cGameName, 0, sizeof(m_a33_cGameName));
        m_uwGamePort = 0;
        memset(m_a1025_cParameters, 0, sizeof(m_a1025_cParameters));
        m_iNbPlayers = 0;
        m_iReserved1 = 0;
        m_iNbMaxPlayers = 0;
        m_iReserved2 = 0;
        m_uwOnline = 0;
        return 1;
    }
    return 0;
}

/* 0x004B05F0 */
int clLobbyLan::fn_iSetGame(const char *szGameName, const char *szSessionName, const char *szParameters, int iNbMaxPlayers, int iReserved)
{
    if (m_uwOnline == 0)
        return 0;
    strncpy(m_a33_cGameName, szGameName, 32);
    strncpy(m_a33_cSessionName, szSessionName, 32);
    strncpy(m_a1025_cParameters, szParameters, 1024);
    m_iNbMaxPlayers = iNbMaxPlayers;
    m_iReserved2 = iReserved;
    m_uwGamePort = m_uwPort;
    return 1;
}

/* 0x004B0680 */
int clLobbyLan::fn_iSetGameFound(tdfnLanGame pfnGameFound)
{
    m_pfnGameFound = pfnGameFound;
    return 1;
}

/* 0x004B06A0 */
int clLobbyLan::fn_iAnnounce(void)
{
    if (m_uwOnline != 0 && m_bInterval && fn_iIsTimeToAnnounce())
    {
        fn_iSendGame(NULL, 0);
        return 1;
    }
    return 0;
}

/* 0x004B06E0 */
int clLobbyLan::fn_iIsTimeToAnnounce(void)
{
    long long llTime = time(NULL);

    m_llElapsed = llTime - m_llTime;
    if (m_llElapsed >= m_llInterval)
    {
        m_llTime = llTime;
        return 1;
    }
    return 0;
}

/* 0x004B0760 */
void clLobbyLan::fn_vSetBroadcastPort(unsigned short uwPort)
{
    m_uwBroadcastPort = uwPort;
}

/* 0x004B07C0 */
long long clLobbyLan::fn_llMakeId(char *p_cId, const char *szAddress)
{
    char a32_cNumber[32];

    strncpy(p_cId, szAddress, 129);
    m_llNbIds++;
    sprintf(a32_cNumber, "-%08X-%lld", m_uiHost, m_llNbIds);
    strncat(p_cId, a32_cNumber, 31);
    return m_llNbIds;
}

/* 0x004B0850 */
char *clLobbyLan::fn_p_cWriteList(clDataList *po_List, int *p_iSize)
{
    clDataBin oData;
    char     *p_cData;
    int       iSize;

    m_poSerialize->fn_bWrite(po_List, &oData);
    iSize = oData.size() + 3;
    *p_iSize = iSize;
    p_cData = (char *)NET_fn_p_vMalloc(iSize);
    memset(p_cData, 0, 3);
    NET_fn_vSetHeadSize(p_cData, iSize);
    std::copy(oData.begin(), oData.end(), p_cData + 3);
    return p_cData;
}

/* 0x004B0970 */
bool clLobbyLan::fn_bReadList(const char *p_cData, int iSize, clDataList *po_List)
{
    clDataBin oData;
    int       iHeadSize;

    if (iSize < 3)
        return false;
    iHeadSize = NET_fn_iGetHeadSize(p_cData);
    if (iHeadSize < 3 || iHeadSize > iSize)
        return false;
    oData.fv_vSet(p_cData + 3, iHeadSize - 3);
    return m_poSerialize->fn_bRead(&oData, po_List);
}

/* 0x004B0A70 */
int NET_fn_iGetHeadSize(const char *p_cHead)
{
    int iSize = 0;

    memcpy((char *)&iSize + 1, p_cHead, 3);
    return ntohl(iSize);
}
