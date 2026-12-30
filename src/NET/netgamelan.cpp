#include "NET/netgamelan.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "NET/netgamesocket.hpp"
#include "NET/netgamesocket.h"
#include "NET/netsession.h"

/* 0x004AF1A0 */
clLobbyLan::clLobbyLan(void)
{
    m_poSockets = new clLobbyLanSockets;
    m_poSerialize = new clDataSerialize;
    memset(m_a129_cUnknown524, 0, sizeof(m_a129_cUnknown524));
    memset(m_a129_cAddress, 0, sizeof(m_a129_cAddress));
    memset(m_a129_cBroadcast, 0, sizeof(m_a129_cBroadcast));
    memset(m_a129_cMask, 0, sizeof(m_a129_cMask));
    m_llInterval = 0;
    m_bInterval = FALSE;
    m_llTime = time(NULL);
    m_llElapsed = 0;
    m_pfnGameFound = NULL;
    memset(m_a33_cSessionName, 0, sizeof(m_a33_cSessionName));
    memset(m_a33_cGameName, 0, sizeof(m_a33_cGameName));
    memset(m_a129_cGameAddress, 0, sizeof(m_a129_cGameAddress));
    m_uwGamePort = 0;
    memset(m_a1025_cParameters, 0, sizeof(m_a1025_cParameters));
    m_iNbPlayers = 0;
    m_iReserved1 = 0;
    m_iNbMaxPlayers = 0;
    m_iReserved2 = 0;
    m_uwPort = 0;
    m_uwBroadcastPort = 0;
    m_llNbIds = 0;
    fn_vSetOnlineInlined(0);
}

/* 0x004AF430 */
clLobbyLan::~clLobbyLan()
{
    if (m_poSockets != NULL)
    {
        delete m_poSockets;
        m_poSockets = NULL;
    }
    if (m_poSerialize != NULL)
    {
        delete m_poSerialize;
        m_poSerialize = NULL;
    }
}

/* 0x004AF570 */
int clLobbyLan::fn_iOpenSockets(void)
{
    if (m_poSockets == NULL)
        return 0;
    return m_poSockets->fn_iOpen(fn_p_cGetBroadcast(), fn_p_cGetAddress(), fn_uwGetBroadcastPort());
}

/* 0x004AF5A0 */
bool clLobbyLan::fn_bSetNetwork(const char *szAddress, const char *szMask)
{
    if (szMask == NULL)
    {
        if (szAddress == NULL)
        {
            if (NET_fn_bGetNetworkText(m_a129_cAddress, m_a129_cMask))
            {
                unsigned long ulAddress = 0;
                unsigned long ulMask = 0;

                NET_fn_bGetNetwork(&ulAddress, &ulMask);
                NET_fn_bMakeBroadcast(ulAddress, ulMask, m_a129_cBroadcast);
                return true;
            }
        }
        else
        {
            char a129_cAddress[129];

            NET_fn_bGetNetworkText(a129_cAddress, m_a129_cMask);
            strncpy(m_a129_cAddress, szAddress, 128);
            if (!NET_fn_bMakeBroadcastText(m_a129_cAddress, m_a129_cMask, m_a129_cBroadcast))
            {
                if (!NET_fn_bGetNetworkText(m_a129_cAddress, m_a129_cMask))
                    return false;
                return NET_fn_bMakeBroadcastText(m_a129_cAddress, m_a129_cMask, m_a129_cBroadcast);
            }
            return true;
        }
    }
    else if (szAddress != NULL)
    {
        strncpy(m_a129_cAddress, szAddress, 128);
        strncpy(m_a129_cMask, szMask, 128);
        if (!NET_fn_bMakeBroadcastText(m_a129_cAddress, m_a129_cMask, m_a129_cBroadcast))
        {
            if (!NET_fn_bGetNetworkText(m_a129_cAddress, m_a129_cMask))
                return false;
            return NET_fn_bMakeBroadcastText(m_a129_cAddress, m_a129_cMask, m_a129_cBroadcast);
        }
        return true;
    }
    return false;
}

/* 0x004AF700 */
int clLobbyLan::fn_iAskForGames(void)
{
    char a161_cId[161];

    fn_llMakeId(a161_cId);

    clDataList  oMessage;
    clDataList  oValues;
    clDataList *po_New = new clDataList;

    oValues.fn_vAddText(fn_p_cGetAddress());
    oValues.fn_vAddNumber(fn_uwGetPort());
    oMessage.fn_vAddNumber(4);
    oMessage.fn_vAddList(&oValues);
    po_New->fn_vAddText(a161_cId);
    po_New->fn_vAddList(&oMessage);
    m_oToBroadcast.push_back(po_New);
    return 1;
}

/* 0x004AF900 */
int clLobbyLan::fn_iSendGame(const char *szAddress, unsigned short uwPort)
{
    int iResult = 0;
    const char *p_cAddress = szAddress;
    char a161_cId[161];
    clDataList oMessage;
    clDataList oValues;
    clDataList oSend;
    clDataList *po_New = new clDataList;

    fn_llMakeId(a161_cId);
    if (szAddress != NULL && uwPort != 0)
    {
        oValues.fn_vAddText(m_a33_cSessionName);
        oValues.fn_vAddText(m_a33_cGameName);
        oValues.fn_vAddText(m_a129_cGameAddress);
        oValues.fn_vAddNumber(m_uwGamePort);
        oValues.fn_vAddText(m_a1025_cParameters);
        oValues.fn_vAddNumber(m_iNbPlayers);
        oValues.fn_vAddNumber(m_iReserved1);
        oValues.fn_vAddNumber(m_iNbMaxPlayers);
        oValues.fn_vAddNumber(m_iReserved2);
        oMessage.fn_vAddNumber(6);
        oMessage.fn_vAddList(&oValues);
        oSend.fn_vAddText(a161_cId);
        oSend.fn_vAddList(&oMessage);
        po_New->fn_vAddText(p_cAddress);
        po_New->fn_vAddNumber(uwPort);
        po_New->fn_vAddList(&oSend);
        m_oToSend.push_back(po_New);
        iResult = 1;
        return iResult;
    }
    else
    {
        oValues.fn_vAddText(m_a33_cSessionName);
        oValues.fn_vAddText(m_a33_cGameName);
        oValues.fn_vAddText(m_a129_cGameAddress);
        oValues.fn_vAddNumber(m_uwGamePort);
        oValues.fn_vAddText(m_a1025_cParameters);
        oValues.fn_vAddNumber(m_iNbPlayers);
        oValues.fn_vAddNumber(m_iReserved1);
        oValues.fn_vAddNumber(m_iNbMaxPlayers);
        oValues.fn_vAddNumber(m_iReserved2);
        oMessage.fn_vAddNumber(6);
        oMessage.fn_vAddList(&oValues);
        po_New->fn_vAddText(a161_cId);
        po_New->fn_vAddList(&oMessage);
        m_oToBroadcast.push_back(po_New);
    }
    iResult = 1;
    return iResult;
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
        m_poSockets->fn_iSend(p_cData, iSize, a129_cAddress, uwPort);
        NET_fn_vFree(p_cData);
        oIt = m_oToSend.erase(oIt);
    }
    for (clPointerList<clDataList *>::iterator oIt = m_oToBroadcast.begin(); oIt != m_oToBroadcast.end();)
    {
        p_cData = fn_p_cWriteList(*oIt, &iSize);
        m_poSockets->fn_iBroadcast(p_cData, iSize);
        NET_fn_vFree(p_cData);
        oIt = m_oToBroadcast.erase(oIt);
    }
    return 1;
}

/* 0x004AFF40 */
int clLobbyLan::fn_iReceive(void)
{
    char      *p_cData = NULL;
    clDataList oList;
    clDataList oUnused;
    char       a161_cId[161];

    memset(a161_cId, 0, sizeof(a161_cId));
    if (m_poSockets != NULL)
    {
        p_cData = m_poSockets->fn_p_cReceive();
        if (p_cData != NULL)
        {
            if (fn_bReadList(p_cData, &oList))
                NET_fn_vFree(p_cData);
            else
            {
                NET_fn_vFree(p_cData);
                return 0;
            }
            if (oList.fn_bGetTextCut(a161_cId, 0, 160))
            {
                clDataList oMessage;

                oList.fn_bGetList(&oMessage, 1);
                fn_iReadMessage(&oMessage);
            }
        }
    }
    return 1;
}

/* 0x004B0160 */
int clLobbyLan::fn_iReadMessage(clDataList *po_Message)
{
    int        iType;
    char       a129_cAddress[129];
    char       a32_cPort[32];

    memset(a129_cAddress, 0, sizeof(a129_cAddress));

    clDataList oValues;
    iType = 0;

    if (po_Message->fn_bGetInt(&iType, 0) && po_Message->fn_bGetList(&oValues, 1))
    {
        switch (iType)
        {
        case 4:
        case 5:
            if (m_uwOnline)
            {
                unsigned short uwPort;

                oValues.fn_bGetTextCut(a129_cAddress, 0, 128);
                oValues.fn_bGetTextCut(a32_cPort, 1, 31);
                uwPort = atoi(a32_cPort);
                fn_iSendGame(a129_cAddress, uwPort);
            }
            break;
        case 6:
            fn_iReadGame(&oValues);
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
int clLobbyLan::fn_iReadGame(clDataList *po_Message)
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
            m_pfnGameFound(a33_cSessionName, a33_cGameName, a129_cAddress, uwPort, a1025_cParameters, iNbPlayers, iReserved1, iNbMaxPlayers, iReserved2);
            return 1;
        }
    }
    return 0;
}

/* 0x004B04E0 */
int clLobbyLan::fn_iStartAnnouncing(unsigned short uwPort, int iInterval)
{
    if (m_poSockets != NULL && m_uwOnline == 0)
    {
        if (iInterval != 0)
        {
            m_llInterval = iInterval;
            m_bInterval = TRUE;
        }
        m_uwOnline = 1;
        fn_vSetPort(uwPort);
        return m_poSockets->fn_iOpenPort(fn_uwGetBroadcastPort());
    }
    return 0;
}

/* 0x004B0550 */
int clLobbyLan::fn_iStopAnnouncing(void)
{
    if (m_poSockets != NULL && m_uwOnline != 0)
    {
        m_llInterval = 0;
        m_bInterval = FALSE;
        memset(m_a33_cSessionName, 0, sizeof(m_a33_cSessionName));
        memset(m_a33_cGameName, 0, sizeof(m_a33_cGameName));
        memset(m_a129_cGameAddress, 0, sizeof(m_a129_cGameAddress));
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
    strncpy(m_a129_cGameAddress, fn_p_cGetAddress(), 128);
    strncpy(m_a33_cGameName, szGameName, 32);
    strncpy(m_a33_cSessionName, szSessionName, 32);
    strncpy(m_a1025_cParameters, szParameters, 1024);
    m_iNbMaxPlayers = iNbMaxPlayers;
    m_iReserved2 = iReserved;
    m_uwGamePort = fn_uwGetPort();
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

/* 0x004B0750 */
void clLobbyLan::fn_vSetPort(unsigned short uwPort)
{
    m_uwPort = uwPort;
}

/* 0x004B0760 */
void clLobbyLan::fn_vSetBroadcastPort(unsigned short uwPort)
{
    m_uwBroadcastPort = uwPort;
}

/* 0x004B0770 */
char *clLobbyLan::fn_p_cGetAddress(void)
{
    return m_a129_cAddress;
}

/* 0x004B0780 */
char *clLobbyLan::fn_p_cGetMask(void)
{
    return m_a129_cMask;
}

/* 0x004B0790 */
char *clLobbyLan::fn_p_cGetBroadcast(void)
{
    return m_a129_cBroadcast;
}

/* 0x004B07A0 */
unsigned short clLobbyLan::fn_uwGetPort(void)
{
    return m_uwPort;
}

/* 0x004B07B0 */
unsigned short clLobbyLan::fn_uwGetBroadcastPort(void)
{
    return m_uwBroadcastPort;
}

/* 0x004B07C0 */
long long clLobbyLan::fn_llMakeId(char *p_cId)
{
    char a32_cNumber[32];

    strncpy(p_cId, m_a129_cAddress, 129);
    strncat(p_cId, "-", 2);
    m_llNbIds++;
    sprintf(a32_cNumber, "%lld", m_llNbIds);
    strncat(p_cId, a32_cNumber, 31);
    return m_llNbIds;
}

/* 0x004B0850 */
char *clLobbyLan::fn_p_cWriteList(clDataList *po_List, int *p_iSize)
{
    clDataBin oData;
    char     *p_cData;
    int       iSize;

    if (m_poSerialize == NULL)
        return NULL;
    m_poSerialize->fn_bWrite(po_List, &oData);
    iSize = oData.size() + 3;
    *p_iSize = iSize;
    p_cData = (char *)NET_fn_p_vMalloc(iSize);
    memset(p_cData, 0, 3);
    fn_vSetHeadSize(p_cData, iSize);
    std::copy(oData.begin(), oData.end(), p_cData + 3);
    return p_cData;
}

/* 0x004B0970 */
bool clLobbyLan::fn_bReadList(const char *p_cData, clDataList *po_List)
{
    clDataBin oData;

    oData.fv_vSet(p_cData + 3, fn_uwGetHeadSize(p_cData) - 3);
    if (m_poSerialize != NULL && m_poSerialize->fn_bRead(&oData, po_List))
        return true;
    return false;
}

/* 0x004B0A70 */
int NET_fn_iGetHeadSize(const char *p_cHead)
{
    int iSize = 0;

    memcpy((char *)&iSize + 1, p_cHead, 3);
    return ntohl(iSize);
}

unsigned short clLobbyLan::fn_uwGetHeadSize(const char *p_cHead)
{
    int iSize = 0;

    memcpy((char *)&iSize + 1, p_cHead, 3);
    return ntohl(iSize);
}

void clLobbyLan::fn_vSetHeadSize(char *p_cHead, int iSize)
{
    iSize = htonl(iSize);
    memcpy(p_cHead, (char *)&iSize + 1, 3);
}
