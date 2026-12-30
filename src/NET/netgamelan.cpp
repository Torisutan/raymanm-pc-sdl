#include "NET/netgamelan.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "NET/netgamesocket.hpp"
#include "NET/netgamesocket.h"
#include "NET/netsession.h"

/* 0x004AF1A0 */
CUnknown004AF1A0::CUnknown004AF1A0(void)
{
    m_poSockets = new CUnknown004B0B90;
    m_poSerialize = new clDataSerialize;
    memset(m_a129_cUnknown524, 0, sizeof(m_a129_cUnknown524));
    memset(m_a129_cAddress, 0, sizeof(m_a129_cAddress));
    memset(m_a129_cBroadcast, 0, sizeof(m_a129_cBroadcast));
    memset(m_a129_cMask, 0, sizeof(m_a129_cMask));
    m_llInterval = 0;
    m_bInterval = FALSE;
    m_llTime = time(NULL);
    m_llElapsed = 0;
    m_pf_vUnknown520 = NULL;
    memset(m_a33_cUnknown40, 0, sizeof(m_a33_cUnknown40));
    memset(m_a33_cUnknown61, 0, sizeof(m_a33_cUnknown61));
    memset(m_a129_cUnknown82, 0, sizeof(m_a129_cUnknown82));
    m_uwUnknown104 = 0;
    memset(m_a1025_cUnknown106, 0, sizeof(m_a1025_cUnknown106));
    m_iUnknown508 = 0;
    m_iUnknown50C = 0;
    m_iUnknown510 = 0;
    m_iUnknown514 = 0;
    m_uwPort = 0;
    m_uwBroadcastPort = 0;
    m_llNbIds = 0;
    fn_vSetOnlineInlined(0);
}

/* 0x004AF430 */
CUnknown004AF1A0::~CUnknown004AF1A0()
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
int CUnknown004AF1A0::FUN_004AF570(void)
{
    if (m_poSockets == NULL)
        return 0;
    return m_poSockets->FUN_004B0D00(FUN_004B0790(), FUN_004B0770(), FUN_004B07B0());
}

/* 0x004AF5A0 */
bool CUnknown004AF1A0::FUN_004AF5A0(const char *szAddress, const char *szMask)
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
int CUnknown004AF1A0::FUN_004AF700(void)
{
    char a161_cId[161];

    FUN_004B07C0(a161_cId);

    clDataList  oMessage;
    clDataList  oValues;
    clDataList *po_New = new clDataList;

    oValues.fn_vAddText(FUN_004B0770());
    oValues.fn_vAddNumber(FUN_004B07A0());
    oMessage.fn_vAddNumber(4);
    oMessage.fn_vAddList(&oValues);
    po_New->fn_vAddText(a161_cId);
    po_New->fn_vAddList(&oMessage);
    m_oToBroadcast.push_back(po_New);
    return 1;
}

/* 0x004AF900 */
int CUnknown004AF1A0::FUN_004AF900(const char *szAddress, unsigned short uwPort)
{
    int iResult = 0;
    const char *p_cAddress = szAddress;
    char a161_cId[161];
    clDataList oMessage;
    clDataList oValues;
    clDataList oSend;
    clDataList *po_New = new clDataList;

    FUN_004B07C0(a161_cId);
    if (szAddress != NULL && uwPort != 0)
    {
        oValues.fn_vAddText(m_a33_cUnknown40);
        oValues.fn_vAddText(m_a33_cUnknown61);
        oValues.fn_vAddText(m_a129_cUnknown82);
        oValues.fn_vAddNumber(m_uwUnknown104);
        oValues.fn_vAddText(m_a1025_cUnknown106);
        oValues.fn_vAddNumber(m_iUnknown508);
        oValues.fn_vAddNumber(m_iUnknown50C);
        oValues.fn_vAddNumber(m_iUnknown510);
        oValues.fn_vAddNumber(m_iUnknown514);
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
        oValues.fn_vAddText(m_a33_cUnknown40);
        oValues.fn_vAddText(m_a33_cUnknown61);
        oValues.fn_vAddText(m_a129_cUnknown82);
        oValues.fn_vAddNumber(m_uwUnknown104);
        oValues.fn_vAddText(m_a1025_cUnknown106);
        oValues.fn_vAddNumber(m_iUnknown508);
        oValues.fn_vAddNumber(m_iUnknown50C);
        oValues.fn_vAddNumber(m_iUnknown510);
        oValues.fn_vAddNumber(m_iUnknown514);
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
int CUnknown004AF1A0::FUN_004AFD50(void)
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
        p_cData = FUN_004B0850(&oList, &iSize);
        m_poSockets->FUN_004B0E40(p_cData, iSize, a129_cAddress, uwPort);
        NET_fn_vFree(p_cData);
        oIt = m_oToSend.erase(oIt);
    }
    for (clPointerList<clDataList *>::iterator oIt = m_oToBroadcast.begin(); oIt != m_oToBroadcast.end();)
    {
        p_cData = FUN_004B0850(*oIt, &iSize);
        m_poSockets->FUN_004B0EA0(p_cData, iSize);
        NET_fn_vFree(p_cData);
        oIt = m_oToBroadcast.erase(oIt);
    }
    return 1;
}

/* 0x004AFF40 */
int CUnknown004AF1A0::FUN_004AFF40(void)
{
    char      *p_cData = NULL;
    clDataList oList;
    clDataList oUnused;
    char       a161_cId[161];

    memset(a161_cId, 0, sizeof(a161_cId));
    if (m_poSockets != NULL)
    {
        p_cData = m_poSockets->FUN_004B0DC0();
        if (p_cData != NULL)
        {
            if (FUN_004B0970(p_cData, &oList))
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
                FUN_004B0160(&oMessage);
            }
        }
    }
    return 1;
}

/* 0x004B0160 */
int CUnknown004AF1A0::FUN_004B0160(clDataList *po_Message)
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
                FUN_004AF900(a129_cAddress, uwPort);
            }
            break;
        case 6:
            FUN_004B0350(&oValues);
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
int CUnknown004AF1A0::FUN_004B0350(clDataList *po_Message)
{
    char           a33_cUnknown0[33];
    char           a33_cUnknown1[33];
    char           a129_cAddress[129];
    unsigned short uwPort;
    char           a1025_cUnknown4[1025];
    int            iUnknown5;
    int            iUnknown6;
    int            iUnknown7;
    int            iUnknown8;

    if (m_pf_vUnknown520 != NULL)
    {
        memset(a33_cUnknown0, 0, sizeof(a33_cUnknown0));
        memset(a33_cUnknown1, 0, sizeof(a33_cUnknown1));
        memset(a129_cAddress, 0, sizeof(a129_cAddress));
        uwPort = 0;
        memset(a1025_cUnknown4, 0, sizeof(a1025_cUnknown4));
        iUnknown5 = 0;
        iUnknown6 = 0;
        iUnknown7 = 0;
        iUnknown8 = 0;
        if (po_Message->fn_bGetTextCut(a33_cUnknown0, 0, 32) && po_Message->fn_bGetTextCut(a33_cUnknown1, 1, 32)
            && po_Message->fn_bGetTextCut(a129_cAddress, 2, 128) && po_Message->fn_bGetShort((short *)&uwPort, 3)
            && po_Message->fn_bGetTextCut(a1025_cUnknown4, 4, 1024) && po_Message->fn_bGetInt(&iUnknown5, 5)
            && po_Message->fn_bGetInt(&iUnknown6, 6) && po_Message->fn_bGetInt(&iUnknown7, 7) && po_Message->fn_bGetInt(&iUnknown8, 8))
        {
            m_pf_vUnknown520(a33_cUnknown0, a33_cUnknown1, a129_cAddress, uwPort, a1025_cUnknown4, iUnknown5, iUnknown6, iUnknown7, iUnknown8);
            return 1;
        }
    }
    return 0;
}

/* 0x004B04E0 */
int CUnknown004AF1A0::FUN_004B04E0(unsigned short uwPort, int iInterval)
{
    if (m_poSockets != NULL && m_uwOnline == 0)
    {
        if (iInterval != 0)
        {
            m_llInterval = iInterval;
            m_bInterval = TRUE;
        }
        m_uwOnline = 1;
        FUN_004B0750(uwPort);
        return m_poSockets->FUN_004B0D50(FUN_004B07B0());
    }
    return 0;
}

/* 0x004B0550 */
int CUnknown004AF1A0::FUN_004B0550(void)
{
    if (m_poSockets != NULL && m_uwOnline != 0)
    {
        m_llInterval = 0;
        m_bInterval = FALSE;
        memset(m_a33_cUnknown40, 0, sizeof(m_a33_cUnknown40));
        memset(m_a33_cUnknown61, 0, sizeof(m_a33_cUnknown61));
        memset(m_a129_cUnknown82, 0, sizeof(m_a129_cUnknown82));
        m_uwUnknown104 = 0;
        memset(m_a1025_cUnknown106, 0, sizeof(m_a1025_cUnknown106));
        m_iUnknown508 = 0;
        m_iUnknown50C = 0;
        m_iUnknown510 = 0;
        m_iUnknown514 = 0;
        m_uwOnline = 0;
        return 1;
    }
    return 0;
}

/* 0x004B05F0 */
int CUnknown004AF1A0::FUN_004B05F0(const char *szUnknown61, const char *szUnknown40, const char *szUnknown106, int iUnknown510, int iUnknown514)
{
    if (m_uwOnline == 0)
        return 0;
    strncpy(m_a129_cUnknown82, FUN_004B0770(), 128);
    strncpy(m_a33_cUnknown61, szUnknown61, 32);
    strncpy(m_a33_cUnknown40, szUnknown40, 32);
    strncpy(m_a1025_cUnknown106, szUnknown106, 1024);
    m_iUnknown510 = iUnknown510;
    m_iUnknown514 = iUnknown514;
    m_uwUnknown104 = FUN_004B07A0();
    return 1;
}

/* 0x004B0680 */
int CUnknown004AF1A0::FUN_004B0680(tdfnUnknown004B0680 pf_vUnknown)
{
    m_pf_vUnknown520 = pf_vUnknown;
    return 1;
}

/* 0x004B06A0 */
int CUnknown004AF1A0::FUN_004B06A0(void)
{
    if (m_uwOnline != 0 && m_bInterval && FUN_004B06E0())
    {
        FUN_004AF900(NULL, 0);
        return 1;
    }
    return 0;
}

/* 0x004B06E0 */
int CUnknown004AF1A0::FUN_004B06E0(void)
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
void CUnknown004AF1A0::FUN_004B0750(unsigned short uwPort)
{
    m_uwPort = uwPort;
}

/* 0x004B0760 */
void CUnknown004AF1A0::FUN_004B0760(unsigned short uwPort)
{
    m_uwBroadcastPort = uwPort;
}

/* 0x004B0770 */
char *CUnknown004AF1A0::FUN_004B0770(void)
{
    return m_a129_cAddress;
}

/* 0x004B0780 */
char *CUnknown004AF1A0::FUN_004B0780(void)
{
    return m_a129_cMask;
}

/* 0x004B0790 */
char *CUnknown004AF1A0::FUN_004B0790(void)
{
    return m_a129_cBroadcast;
}

/* 0x004B07A0 */
unsigned short CUnknown004AF1A0::FUN_004B07A0(void)
{
    return m_uwPort;
}

/* 0x004B07B0 */
unsigned short CUnknown004AF1A0::FUN_004B07B0(void)
{
    return m_uwBroadcastPort;
}

/* 0x004B07C0 */
long long CUnknown004AF1A0::FUN_004B07C0(char *p_cId)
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
char *CUnknown004AF1A0::FUN_004B0850(clDataList *po_List, int *p_iSize)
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
bool CUnknown004AF1A0::FUN_004B0970(const char *p_cData, clDataList *po_List)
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

unsigned short CUnknown004AF1A0::fn_uwGetHeadSize(const char *p_cHead)
{
    int iSize = 0;

    memcpy((char *)&iSize + 1, p_cHead, 3);
    return ntohl(iSize);
}

void CUnknown004AF1A0::fn_vSetHeadSize(char *p_cHead, int iSize)
{
    iSize = htonl(iSize);
    memcpy(p_cHead, (char *)&iSize + 1, 3);
}
