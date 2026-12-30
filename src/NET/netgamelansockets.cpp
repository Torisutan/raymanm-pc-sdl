#include "NET/netgamelan.hpp"
#include <string.h>
#include "NET/netsession.h"

/* 0x004B0B90 */
CUnknown004B0B90::CUnknown004B0B90(void)
{
    memset(m_a129_cBroadcast, 0, sizeof(m_a129_cBroadcast));
    memset(m_a129_cAddress, 0, sizeof(m_a129_cAddress));
    m_poReceive = new CUnknown005545F0;
    m_poReceiveBroadcast = new CUnknown005545F0;
    m_poBroadcast = new CUnknown005545F0;
    m_poSend = new CUnknown005545F0;
    m_uwPort = 0;
}

/* 0x004B0C90 */
CUnknown004B0B90::~CUnknown004B0B90()
{
    if (m_poReceive != NULL)
    {
        delete m_poReceive;
        m_poReceive = NULL;
    }
    if (m_poReceiveBroadcast != NULL)
    {
        delete m_poReceiveBroadcast;
        m_poReceiveBroadcast = NULL;
    }
    if (m_poBroadcast != NULL)
    {
        delete m_poBroadcast;
        m_poBroadcast = NULL;
    }
    if (m_poSend != NULL)
    {
        delete m_poSend;
        m_poSend = NULL;
    }
}

/* 0x004B0D00 */
int CUnknown004B0B90::FUN_004B0D00(const char *szBroadcast, const char *szAddress, unsigned short uwPort)
{
    strncpy(m_a129_cBroadcast, szBroadcast, 128);
    strncpy(m_a129_cAddress, szAddress, 128);
    m_uwPort = uwPort;
    return FUN_004B0D50(uwPort) != 0;
}

/* 0x004B0D50 */
int CUnknown004B0B90::FUN_004B0D50(unsigned short uwPort)
{
    if (m_poReceive->m_iState != 0)
        m_poReceive->FUN_00554F10();
    if (m_poReceiveBroadcast->m_iState != 0)
        m_poReceiveBroadcast->FUN_00554F10();
    if (NET_C_bBroadcastSocket && !m_poReceiveBroadcast->FUN_00554970(uwPort, m_a129_cBroadcast))
        return 0;
    if (m_poBroadcast->m_iState != 0)
        m_poBroadcast->FUN_00554F10();
    if (m_poReceive->FUN_00554970(uwPort, m_a129_cAddress) && m_poBroadcast->FUN_00554D00(m_a129_cBroadcast, uwPort))
        return 1;
    return 0;
}

/* 0x004B0DC0 */
char *CUnknown004B0B90::FUN_004B0DC0(void)
{
    if (m_poReceive->m_iState != 0)
    {
        int            iSize = 0;
        unsigned short uwPort = 0;
        unsigned long  ulAddress = 0;
        char          *p_cReceived;
        char          *p_cData;

        p_cReceived = m_poReceive->FUN_00555050(&ulAddress, &uwPort, &iSize);
        if (p_cReceived == NULL)
            p_cReceived = m_poReceiveBroadcast->FUN_00555050(&ulAddress, &uwPort, &iSize);
        if (p_cReceived != NULL)
        {
            p_cData = (char *)NET_fn_p_vMalloc(iSize);
            memcpy(p_cData, p_cReceived, iSize);
            NET_fn_vFree(p_cReceived);
            return p_cData;
        }
    }
    return NULL;
}

/* 0x004B0E40 */
int CUnknown004B0B90::FUN_004B0E40(const char *p_cData, int iSize, const char *szAddress, unsigned short uwPort)
{
    if (m_poSend->FUN_00554A60(szAddress, uwPort) && m_poSend->FUN_00554F20(p_cData, iSize, 0, 0))
    {
        m_poSend->FUN_00554F10();
        return 1;
    }
    return 0;
}

/* 0x004B0EA0 */
int CUnknown004B0B90::FUN_004B0EA0(const char *p_cData, int iSize)
{
    if (m_poBroadcast->m_iState == 0)
        return 0;
    return m_poBroadcast->FUN_00554F20(p_cData, iSize, 0, 0) ? 1 : 0;
}
