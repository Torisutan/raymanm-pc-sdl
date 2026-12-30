#define WIN32_LEAN_AND_MEAN
#include <exception>
#include "NET/netgamedb.hpp"
#include "NET/netgamelog.hpp"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <iostream>
#include "NET/netgamesocket.h"

extern clTraces *NET_g_poTraces;

static bool gs_bConnectAtOnce = true;

/* 0x00561960 */
clDBInfo::clDBInfo(const char *szName, const char *szAddress, int iPort, int iType, const char *szUser)
{
    strncpy(m_a32_cName, szName, sizeof(m_a32_cName));
    strncpy(m_a129_cAddress, szAddress, sizeof(m_a129_cAddress));
    strncpy(m_a33_cUser, szUser, sizeof(m_a33_cUser));
    m_iType = iType;
    m_iPort = iPort;
}

/* 0x005619D0 */
clDBConnection::clDBConnection(const char *szName, const char *szAddress, int iPort, int iType, const char *szUser) : clConnectElem(2, 45, 1, 6, 90)
{
    strncpy(m_a32_cName, szName, sizeof(m_a32_cName));
    strncpy(m_a129_cAddress, szAddress, sizeof(m_a129_cAddress));
    strncpy(m_a33_cUser, szUser, sizeof(m_a33_cUser));
    m_iDBPort = iPort;
    m_bConnected = false;
    if (gs_bConnectAtOnce)
        fn_bOpen();
    m_iDBPort = iPort;
}

/* 0x00561B10 */
bool clDBConnection::fn_bOpen(void)
{
    clDataList oList;

    NET_fn_vPrintDebug("m_szAddress=%s\n", m_a129_cAddress);

    bool bOk = fn_bConnect(m_a129_cAddress, m_iDBPort);

    if (bOk)
    {
        char szText[1024];

        oList.fn_vAddText(m_a33_cUser);
        oList.fn_vAddText(m_a32_cName);
        fn_iSend(2, 2, &oList);
        sprintf(szText, "Connection with database (address=%s port=%d name=%s)", m_a129_cAddress, m_iDBPort, m_a32_cName);
        NET_g_poTraces->fn_bTraceText(0, m_a32_cName, "DATABASE", "COMMENTS", szText);
        m_bConnected = true;
    }
    return bOk;
}

/* 0x00561CD0 */
int clDBConnection::fn_iSend(unsigned char ucMode, unsigned char ucType, clDataList *po_Data)
{
    clDataList oList;
    int        iId = fn_iNewId(ucMode);

    oList.fn_vAddBytes(&iId, sizeof(iId));
    oList.fn_vAddList(po_Data);
    NET_g_poTraces->fn_bTraceGSMessage(5, m_a32_cName, "DATABASE", "SEND", ucType, 1, 6, &oList);
    fn_bSendGSMessage(ucType, 1, 6, &oList);
    return iId;
}

/* 0x00561E40 */
int clDBConnection::fn_iNewId(unsigned char ucMode)
{
    static int s_iId = 1;

    if (++s_iId > 1000000)
        s_iId = 1;
    switch (ucMode)
    {
    case 2:
        return s_iId | 0x80000000;
    }
    return s_iId;
}

/* 0x00561E80 */
bool clDBConnection::fn_bReceive(void)
{
    clGSMessage *po_Message;
    clDBMessage *po_New = NULL;

    while ((po_Message = (clGSMessage *)fn_poReceiveByTCP()) != NULL)
    {
        if (po_Message->m_ucKind == 0)
        {
            NET_g_poTraces->fn_bTraceMessage(5, m_a32_cName, "DATABASE", "RCV", po_Message);
            if (po_Message->m_ucType != 0x3A)
            {
                clDataList oList;
                int        iId;

                po_Message->m_poData->fn_bGetBytes(&iId, sizeof(iId), 0);
                po_Message->m_poData->fn_bGetList(&oList, 1);
                po_New = new clDBMessage(iId, po_Message->m_ucType, &oList);
                m_oAnswers.push_back(po_New);
            }
        }
        delete po_Message;
    }
    return true;
}

/* 0x00562070 */
bool clDBConnection::fn_bGetAnswer(int iId, unsigned char *p_ucType, clDataList *po_Data)
{
    for (clPointerList<clDBMessage *>::iterator oIt = m_oAnswers.begin(); oIt != m_oAnswers.end(); ++oIt)
    {
        if ((*oIt)->m_iId == iId)
        {
            po_Data->fn_vCopy((*oIt)->m_poData);
            *p_ucType = (*oIt)->m_ucType;
            m_oAnswers.erase(oIt);
            return true;
        }
    }
    return false;
}

/* 0x005620E0 */
void clDBConnection::fn_vDeleteOldAnswers(void)
{
    int iTime = time(NULL);
    clPointerList<clDBMessage *>::iterator oIt = m_oAnswers.begin();

    while (oIt != m_oAnswers.end())
    {
        if ((*oIt)->m_iTime < iTime)
            oIt = m_oAnswers.erase(oIt);
        else
            ++oIt;
    }
}

/* 0x005621B0 */
clBaseList::~clBaseList()
{
    if (m_poMain)
        delete m_poMain;
    if (m_poBackup)
        delete m_poBackup;
}

/* 0x005622C0 */
bool clBaseList::fn_bUpdate(void)
{
    static int s_iTime;

    switch (m_ucMode)
    {
    case 4:
        m_ucMode = 1;
        break;
    case 3:
        if (m_poMain)
            fn_bClose(&m_poMain);
        if (time(NULL) - s_iTime > m_iDelay)
        {
            s_iTime = time(NULL);
            m_poMain = fn_poConnect(1);
            if (m_poMain)
            {
                m_ucMode = 1;
                break;
            }
            m_poMain = fn_poConnect(2);
            if (m_poMain)
                m_ucMode = 2;
        }
        break;
    case 2:
        if (!fn_bCheck(m_poMain))
            m_ucMode = 4;
        if (time(NULL) - s_iTime > m_iDelay)
        {
            s_iTime = time(NULL);
            m_poBackup = fn_poConnect(1);
            if (m_poBackup)
            {
                fn_bClose(&m_poBackup);
                m_poMain = fn_poConnect(1);
                if (m_poMain)
                    m_ucMode = 1;
            }
        }
        fn_vDeleteOldAnswers();
        break;
    case 1:
        if (!fn_bCheck(m_poMain))
            m_ucMode = 3;
        fn_vDeleteOldAnswers();
        break;
    }
    return true;
}

/* 0x00562420 */
unsigned char clBaseList::fn_ucGetState(void)
{
    return m_ucMode;
}

/* 0x00562430 */
void clBaseList::fn_vSetState(unsigned char ucMode)
{
    m_ucMode = ucMode;
}

/* 0x00562440 */
bool clBaseList::fn_bReceive(void)
{
    if (m_poMain)
        m_poMain->fn_bReceive();
    return true;
}

/* 0x00562450 */
bool clBaseList::fn_bAdd(const char *szName, const char *szAddress, int iPort, int iType)
{
    clDBInfo *po_Info = new clDBInfo(szName, szAddress, iPort, iType, m_a33_cName);

    push_back(po_Info);
    return true;
}

/* 0x005624C0 */
int clBaseList::fn_iSend(unsigned char ucMode, unsigned char ucType, clDataList *po_Data)
{
    if (m_poMain)
        return m_poMain->fn_iSend(ucMode, ucType, po_Data);
    return 0;
}

/* 0x005624F0 */
bool clBaseList::fn_bGetAnswer(int iId, unsigned char *p_ucType, clDataList *po_Data)
{
    if (m_poMain)
        return m_poMain->fn_bGetAnswer(iId, p_ucType, po_Data);
    return false;
}

/* 0x00562510 */
clDBInfo *clBaseList::fn_poFindFirst(int iFirst, int iType)
{
    m_iPos = 0;
    if (iFirst > (int)size())
        return NULL;

    iterator oIt = begin();

    while (m_iPos < iFirst)
    {
        m_iPos++;
        ++oIt;
    }
    for (; oIt != end(); ++oIt)
    {
        m_iPos++;
        if ((*oIt)->m_iType == iType)
            return *oIt;
    }
    return NULL;
}

/* 0x00562590 */
clDBInfo *clBaseList::fn_poFindNext(int iType)
{
    return fn_poFindFirst(m_iPos, iType);
}

/* 0x005625B0 */
bool clBaseList::fn_bCheck(clDBConnection *po_Base)
{
    if (po_Base == NULL)
        return false;
    if (!po_Base->fn_bUpdate())
    {
        if (po_Base->m_bConnected)
        {
            NET_g_poTraces->fn_bTraceText(0, po_Base->m_a32_cName, "DATABASE", "ERROR", "Disconnection with database");
            po_Base->m_bConnected = false;
        }
        return false;
    }
    return true;
}

/* 0x00562620 */
clDBConnection *clBaseList::fn_poConnect(int iType)
{
    clDBInfo *po_Info = fn_poFindFirst(0, iType);

    while (po_Info)
    {
        clDBConnection *po_Base = new clDBConnection(po_Info->m_a32_cName, po_Info->m_a129_cAddress, po_Info->m_iPort, po_Info->m_iType, po_Info->m_a33_cUser);

        if (po_Base->fn_bUpdate())
            return po_Base;
        delete po_Base;
        po_Info = fn_poFindNext(iType);
    }
    return NULL;
}

/* 0x00562730 */
bool clBaseList::fn_bClose(clDBConnection **p_po_Base)
{
    if (*p_po_Base)
    {
        (*p_po_Base)->fn_bEmptyQueues();
        (*p_po_Base)->fn_bClose();
        delete *p_po_Base;
        *p_po_Base = NULL;
        return true;
    }
    return false;
}

/* 0x00562820 */
void clBaseList::fn_vDeleteOldAnswers(void)
{
    if (m_poMain)
        m_poMain->fn_vDeleteOldAnswers();
}
