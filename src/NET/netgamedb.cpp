#include <SDL3/SDL_stdinc.h>
#include "NET/netgamedb.hpp"
#include "NET/netgamelog.hpp"
#include "NET/netgamesocket.h"
#include <stdio.h>
#include <time.h>

extern clTraces *NET_g_poTraces;

/* 0x00561960 */
clDBInfo::clDBInfo(const char *szName, const char *szAddress, int iPort, int iType, const char *szUser)
{
    SDL_strlcpy(m_a32_cName, szName, sizeof(m_a32_cName));
    SDL_strlcpy(m_a129_cAddress, szAddress, sizeof(m_a129_cAddress));
    SDL_strlcpy(m_a33_cUser, szUser, sizeof(m_a33_cUser));
    m_iType = iType;
    m_iPort = iPort;
}

/* 0x005619D0 */
clDBConnection::clDBConnection(const clDBInfo *po_Info) : clConnectElem(2, 45, 1, 6, 90), m_oInfo(*po_Info)
{
    m_bConnected = false;
    fn_vOpen();
}

/* 0x00561B10 */
void clDBConnection::fn_vOpen(void)
{
    clDataList oList;
    char       szText[256];

    NET_fn_vPrintDebug("m_szAddress=%s\n", m_oInfo.m_a129_cAddress);
    if (!fn_bConnect(m_oInfo.m_a129_cAddress, m_oInfo.m_iPort))
        return;
    oList.fn_vAddText(m_oInfo.m_a33_cUser);
    oList.fn_vAddText(m_oInfo.m_a32_cName);
    fn_iSend(false, NET_eGS_CONNECTIONREQUEST, &oList);
    sprintf(szText, "Connection with database (address=%s port=%d name=%s)", m_oInfo.m_a129_cAddress, m_oInfo.m_iPort, m_oInfo.m_a32_cName);
    NET_g_poTraces->fn_bTraceText(0, m_oInfo.m_a32_cName, "DATABASE", "COMMENTS", szText);
    m_bConnected = true;
}

/* 0x00561CD0 */
/* gives the number the answer will have; without an answer its highest bit is set */
int clDBConnection::fn_iSend(bool bAnswer, unsigned char ucType, clDataList *po_Data)
{
    static int s_iId = 1;
    clDataList oList;
    int        iId;

    if (++s_iId > 1000000)
        s_iId = 1;
    iId = bAnswer ? s_iId : s_iId | 0x80000000;
    oList.fn_vAddBytes(&iId, sizeof(iId));
    oList.fn_vAddList(po_Data);
    NET_g_poTraces->fn_bTraceGSMessage(5, m_oInfo.m_a32_cName, "DATABASE", "SEND", ucType, 1, 6, &oList);
    fn_bSendGSMessage(ucType, 1, 6, &oList);
    return iId;
}

/* 0x00561E80 */
void clDBConnection::fn_vReceive(void)
{
    clGSMessage *po_Message;

    while ((po_Message = (clGSMessage *)fn_poReceiveByTCP()) != NULL)
    {
        if (po_Message->m_ucKind == 0)
        {
            clDataList oList;
            int        iId;

            NET_g_poTraces->fn_bTraceMessage(5, m_oInfo.m_a32_cName, "DATABASE", "RCV", po_Message);
            if (po_Message->m_ucType != NET_eGS_STILLALIVE && po_Message->m_poData->fn_bGetBytes(&iId, sizeof(iId), 0))
            {
                po_Message->m_poData->fn_bGetList(&oList, 1);
                m_oAnswers.push_back(new clDBMessage(iId, po_Message->m_ucType, &oList));
            }
        }
        delete po_Message;
    }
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
    delete m_poMain;
}

/* 0x005622C0 */
void clBaseList::fn_vUpdate(void)
{
    bool bTry = time(NULL) - m_iTime > m_iDelay;

    switch (m_ucState)
    {
    case NET_eBase_Lost:
        m_ucState = NET_eBase_Main;
        break;
    case NET_eBase_None:
        fn_vClose();
        if (bTry)
        {
            m_iTime = time(NULL);
            if (!fn_bConnect(NET_eBase_Main))
                fn_bConnect(NET_eBase_Backup);
        }
        break;
    case NET_eBase_Backup:
        if (!fn_bCheck())
            m_ucState = NET_eBase_Lost;
        if (bTry)
        {
            m_iTime = time(NULL);
            fn_bConnect(NET_eBase_Main);
        }
        break;
    case NET_eBase_Main:
        if (!fn_bCheck())
            m_ucState = NET_eBase_None;
        break;
    }
    if (m_poMain)
        m_poMain->fn_vDeleteOldAnswers();
}

/* 0x00562440 */
void clBaseList::fn_vReceive(void)
{
    if (m_poMain)
        m_poMain->fn_vReceive();
}

/* 0x00562450 */
void clBaseList::fn_vAdd(const char *szName, const char *szAddress, int iPort, int iType)
{
    push_back(new clDBInfo(szName, szAddress, iPort, iType, m_a33_cName));
}

/* 0x005624C0 */
int clBaseList::fn_iSend(bool bAnswer, unsigned char ucType, clDataList *po_Data)
{
    if (m_poMain)
        return m_poMain->fn_iSend(bAnswer, ucType, po_Data);
    return 0;
}

/* 0x005624F0 */
bool clBaseList::fn_bGetAnswer(int iId, unsigned char *p_ucType, clDataList *po_Data)
{
    return m_poMain && m_poMain->fn_bGetAnswer(iId, p_ucType, po_Data);
}

/* 0x005625B0 */
bool clBaseList::fn_bCheck(void)
{
    if (m_poMain == NULL)
        return false;
    if (m_poMain->fn_bUpdate())
        return true;
    if (m_poMain->m_bConnected)
    {
        NET_g_poTraces->fn_bTraceText(0, m_poMain->m_oInfo.m_a32_cName, "DATABASE", "ERROR", "Disconnection with database");
        m_poMain->m_bConnected = false;
    }
    return false;
}

/* 0x00562620 */
/* the first base of this kind that answers takes the place of the one in use */
bool clBaseList::fn_bConnect(int iType)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
    {
        if ((*oIt)->m_iType == iType)
        {
            clDBConnection *po_Base = new clDBConnection(*oIt);

            if (po_Base->fn_bUpdate())
            {
                fn_vClose();
                m_poMain = po_Base;
                m_ucState = iType;
                return true;
            }
            delete po_Base;
        }
    }
    return false;
}

/* 0x00562730 */
void clBaseList::fn_vClose(void)
{
    if (m_poMain)
    {
        m_poMain->fn_bEmptyQueues();
        m_poMain->fn_bClose();
        delete m_poMain;
        m_poMain = NULL;
    }
}
