#include <winsock2.h>
#include "NET/netgamesocket.hpp"
#include "TMR/Specif/SDL_Timer.h"

static long long DAT_00766250;
static bool DAT_005BEC54 = true;
int DAT_005BEC58 = 1;

static long long fn_llGetCounter(void)
{
    stTimerCount stCounter;

    fn_vTimerGetCounter(C_wTimerFrequencyMedium, &stCounter);
    return (long long)stCounter.m_ulHighPart << 32 | stCounter.m_ulLowPart;
}

/* 0x0056C820 */
bool FUN_0056C820(void)
{
    DAT_00766250 = fn_llGetCounter();
    DAT_005BEC54 = false;
    return true;
}

/* 0x0056C850 */
int FUN_0056C850(void)
{
    if (DAT_005BEC54)
        FUN_0056C820();
    return (int)((fn_llGetCounter() - DAT_00766250) * 1000 / fn_ulTimerTickPerSecond(C_wTimerFrequencyMedium));
}

/* 0x0056C8B0 */
clConnectElem::clConnectElem(int iFlags, int iUnknown4, unsigned char ucUnknown8, unsigned char ucUnknown9, int iUnknownC)
{
    int i;

    m_iId = DAT_005BEC58;
    DAT_005BEC58++;
    strcpy(m_a132_cAddress, "");
    m_iUnknown4 = iUnknown4;
    m_ucUnknown8 = ucUnknown8;
    m_ucUnknown9 = ucUnknown9;
    m_iUnknownC = iUnknownC;
    m_iFlags = iFlags;
    m_ulAddress = 0;
    m_iUnknown2C = 0;
    m_iUnknown30 = 0;
    m_iUnknown34 = 0;
    m_iUnknown38 = 99999;
    m_iUnknown3C = 800;
    for (i = 0; i < 20; i++)
        m_a20_iUnknown40[i] = 0;
    m_iUnknown90 = 0;
    m_poParent = NULL;
    m_poSocket = new CUnknown0056DC80(iFlags, iUnknown4, ucUnknown8, ucUnknown9, iUnknownC);
}

/* 0x0056CA50 */
clConnectElem::clConnectElem(int iFlags, clTCPClient *po_Client, CUnknown0056DC80 *po_Parent, int iUnknown4, unsigned char ucUnknown8, unsigned char ucUnknown9, int iUnknownC, int iIdOffset)
{
    m_iId = DAT_005BEC58 + iIdOffset;
    DAT_005BEC58++;
    m_poParent = po_Parent;
    m_iUnknown4 = iUnknown4;
    m_ucUnknown8 = ucUnknown8;
    m_ucUnknown9 = ucUnknown9;
    m_iUnknownC = iUnknownC;
    m_iFlags = iFlags;
    m_ulAddress = 0;
    m_iUnknown2C = 0;
    m_iUnknown30 = 0;
    m_iUnknown34 = 0;
    m_iUnknown38 = 99999;
    m_iUnknown3C = 500;
    m_iUnknown90 = 0;
    m_poSocket = new CUnknown0056DC80(iFlags, po_Client, iUnknown4, ucUnknown8, ucUnknown9, iUnknownC);
    m_poSocket->FUN_0056E9F0(m_a132_cAddress);
    m_ulAddress = ntohl(inet_addr(m_a132_cAddress));
    m_iPort = 0;
}

/* 0x0056CBD0 */
clConnectElem::~clConnectElem()
{
    m_poSocket->FUN_0056E3F0();
    delete m_poSocket;
}

/* 0x0056CCA0 */
bool clConnectElem::FUN_0056CCA0(const char *szAddress, unsigned short uwPort)
{
    if (m_poSocket->FUN_0056E1B0(szAddress, uwPort))
    {
        strcpy(m_a132_cAddress, "");
        m_ulAddress = 0;
        m_iPort = 0;
        return true;
    }
    return false;
}

/* 0x0056CCF0 */
bool clConnectElem::FUN_0056CCF0(void)
{
    return m_poSocket->FUN_0056E3F0();
}

/* 0x0056CD00 */
bool clConnectElem::FUN_0056CD00(void)
{
    clPointerList<clGameMessage *>::iterator oIt;
    clPointerList<clGameMessage *>::iterator oOld;
    int iNow;
    int iEcho;

    if (!m_poSocket->FUN_0056E690())
        return false;
    oIt = m_oMessages.begin();
    while (oIt != m_oMessages.end())
    {
        iNow = FUN_0056FD90();
        iEcho = m_iUnknown2C ? m_iUnknown2C - m_iUnknown30 + iNow : 0;
        m_iUnknown2C = 0;
        m_iUnknown30 = 0;
        m_iUnknown34 = iNow;
        if (m_poParent)
            m_poParent->FUN_0056E450(*oIt, iNow, iEcho, m_ulAddress, (unsigned short)m_iPort);
        else
            m_poSocket->FUN_0056E450(*oIt, iNow, iEcho, 0, 0);
        oOld = oIt;
        ++oIt;
        m_oMessages.erase(oOld);
    }
    return true;
}

/* 0x0056CDA0 */
bool clConnectElem::FUN_0056CDA0(void)
{
    m_poSocket->FUN_0056E9A0();
    m_oMessages.clear();
    return true;
}

/* 0x0056CDC0 */
bool clConnectElem::FUN_0056CDC0(unsigned char ucType, unsigned char ucUnknownC, unsigned char ucUnknownD, const clDataList *po_Data)
{
    clGSMessage *po_Message = new clGSMessage(ucType, 0, ucUnknownC, ucUnknownD, po_Data);

    m_poSocket->FUN_0056E410(po_Message);
    delete po_Message;
    return true;
}

/* 0x0056CE50 */
bool clConnectElem::FUN_0056CE50(clMessage *po_Message)
{
    m_poSocket->FUN_0056E410(po_Message);
    return true;
}

/* 0x0056CE70 */
bool clConnectElem::FUN_0056CE70(unsigned char ucType, short wSender, unsigned char ucUnknownA, const char *p_cData, int iSize)
{
    clGameMessage *po_Message;

    if (ucUnknownA & 0x20)
    {
        po_Message = new clGameMessage(wSender, ucType, ucUnknownA, p_cData, iSize);
        FUN_0056CF50(po_Message);
    }
    else
    {
        po_Message = new clGameMessage(wSender, ucType, ucUnknownA, p_cData, iSize);
        m_poSocket->FUN_0056E410(po_Message);
    }
    delete po_Message;
    return true;
}

/* 0x0056CF50 */
bool clConnectElem::FUN_0056CF50(clGameMessage *po_Message)
{
    clPointerList<clGameMessage *>::iterator oIt;
    clGameMessage *po_New;
    bool           bSame;

    if (po_Message->m_ucUnknownA & 0x20)
    {
        for (oIt = m_oMessages.begin(); oIt != m_oMessages.end(); ++oIt)
        {
            bSame = (*oIt)->m_ucType == po_Message->m_ucType;
            bSame &= (*oIt)->m_wSender == po_Message->m_wSender;
            bSame &= (*oIt)->m_p_ucData[0] == po_Message->m_p_ucData[0];
            if (bSame && (po_Message->m_ucType == 3 || po_Message->m_ucType == 2))
                bSame &= (*oIt)->m_p_ucData[1] == po_Message->m_p_ucData[1] && (*oIt)->m_p_ucData[2] == po_Message->m_p_ucData[2];
            if (bSame)
            {
                m_oMessages.erase(oIt);
                break;
            }
        }
        po_New = new clGameMessage(*po_Message);
        m_oMessages.push_back(po_New);
    }
    else
        m_poSocket->FUN_0056E410(po_Message);
    return true;
}

/* 0x0056D0B0 */
clMessage *clConnectElem::FUN_0056D0B0(void)
{
    unsigned char ucUnknown;

    return m_poSocket->FUN_0056E5A0(&ucUnknown);
}

/* 0x0056D0C0 */
clMessage *clConnectElem::FUN_0056D0C0(void)
{
    int            iUnknown0;
    int            iUnknown1;
    unsigned long  ulAddress;
    unsigned short uwPort;
    clMessage     *po_Message;

    if (m_iFlags & 8)
    {
        po_Message = m_poSocket->FUN_0056E5C0(&iUnknown0, &iUnknown1, &ulAddress, &uwPort);
        if (po_Message)
            FUN_0056D140(iUnknown1, iUnknown0);
        return po_Message;
    }
    return NULL;
}

/* 0x0056D110 */
clMessage *clConnectElem::FUN_0056D110(unsigned char *p_ucUnknown)
{
    clMessage *po_Message;

    *p_ucUnknown = 2;
    po_Message = FUN_0056D0B0();
    if (po_Message == NULL)
    {
        *p_ucUnknown = 8;
        po_Message = FUN_0056D0C0();
    }
    return po_Message;
}

/* 0x0056D140 */
void clConnectElem::FUN_0056D140(int iUnknown30, int iUnknown2C)
{
    m_iUnknown2C = iUnknown2C;
    m_iUnknown30 = FUN_0056FD90();
}
