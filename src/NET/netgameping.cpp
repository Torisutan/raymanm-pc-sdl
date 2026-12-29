#define WINSOCK_API_LINKAGE
#include "NET/netgame.hpp"
#include <process.h>
#include <iphlpapi.h>
#include <icmpapi.h>
#include "NET/netsession.h"

static HANDLE DAT_0076623C = NULL;

unsigned int __stdcall FUN_00566D20(void *p_vThread);

/* 0x00565D00 */
CServerPingEx::CServerPingEx(void)
{
}

/* 0x00565D50 */
CServerPingEx::~CServerPingEx()
{
}

/* 0x00565D60 */
void CServerPingEx::FUN_00565D60(void)
{
    DAT_0076623C = CreateMutex(NULL, FALSE, NULL);
    ReleaseMutex(DAT_0076623C);
}

/* 0x00565D80 */
int CServerPingEx::FUN_00565D80(unsigned long ulAddress, unsigned long ulTimeout, HANDLE hStop)
{
    IP_OPTION_INFORMATION stOptions;
    int                   iResult;
    int                   iSum;

    if (DAT_0076623C == NULL)
        FUN_00565D60();
    if (ulAddress == INADDR_NONE)
        return -2;
    if (WaitForSingleObject(DAT_0076623C, 300) == WAIT_OBJECT_0)
    {
        HANDLE hIcmp = IcmpCreateFile();

        ReleaseMutex(DAT_0076623C);
        if (hIcmp != INVALID_HANDLE_VALUE)
        {
            iSum = 0;
            stOptions.Ttl = 32;
            stOptions.Tos = 8;
            stOptions.Flags = 2;
            stOptions.OptionsSize = 0;
            stOptions.OptionsData = NULL;
            if (WaitForSingleObject(hStop, 0) != WAIT_OBJECT_0)
            {
                void            *p_vData = GlobalAlloc(GPTR, 20);
                ICMP_ECHO_REPLY *p_stReply = (ICMP_ECHO_REPLY *)GlobalAlloc(GPTR, 180);
                int              iNb = IcmpSendEcho(hIcmp, ulAddress, p_vData, 20, &stOptions, p_stReply, 180, ulTimeout);

                if (iNb != 0)
                {
                    for (int iReply = 0; iReply < iNb; iReply++)
                        iSum += p_stReply[iReply].RoundTripTime;
                    iResult = iSum / iNb;
                }
                else
                    iResult = -2;
                GlobalFree(p_vData);
                GlobalFree(p_stReply);
            }
            else
                iResult = -4;
            if (WaitForSingleObject(DAT_0076623C, INFINITE) == WAIT_OBJECT_0)
                IcmpCloseHandle(hIcmp);
            ReleaseMutex(DAT_0076623C);
            return iResult;
        }
    }
    return -3;
}

/* 0x00565ED0 */
CUnknown00565ED0::CUnknown00565ED0(void)
{
    m_bStarted = false;
    m_hStop = NULL;
    m_hStopped = NULL;
    m_p_iResult = NULL;
    m_ulAddress = INADDR_NONE;
    m_hThread = NULL;
    m_hMutex = CreateMutex(NULL, FALSE, NULL);
}

/* 0x00565F20 */
CUnknown00565ED0::~CUnknown00565ED0()
{
    while (m_hStop)
        FUN_005660D0();
    FUN_00565FB0();
    CloseHandle(m_hMutex);
}

/* 0x00565F50 */
bool CUnknown00565ED0::FUN_00565F50(void)
{
    if (WaitForSingleObject(m_hMutex, 300) == WAIT_OBJECT_0)
    {
        unsigned int uiId;

        m_hThread = (HANDLE)_beginthreadex(NULL, 0, FUN_00566D20, this, 0, &uiId);
        SetThreadPriority(m_hThread, THREAD_PRIORITY_LOWEST);
        m_bStarted = true;
        ReleaseMutex(m_hMutex);
        return true;
    }
    return false;
}

/* 0x00565FB0 */
bool CUnknown00565ED0::FUN_00565FB0(void)
{
    if (m_hStop)
        CloseHandle(m_hStop);
    m_hStop = NULL;
    if (m_hStopped)
        CloseHandle(m_hStopped);
    m_hStopped = NULL;
    if (m_hThread)
        CloseHandle(m_hThread);
    m_hThread = NULL;
    m_p_iResult = NULL;
    return true;
}

/* 0x00565FF0 */
bool CUnknown00565ED0::FUN_00565FF0(const char *szAddress, int *p_iResult)
{
    if (WaitForSingleObject(m_hMutex, 300) == WAIT_OBJECT_0)
    {
        m_hStop = CreateEvent(NULL, TRUE, FALSE, NULL);
        m_hStopped = CreateEvent(NULL, TRUE, FALSE, NULL);
        m_p_iResult = p_iResult;
        FUN_00566050(szAddress);
        ReleaseMutex(m_hMutex);
        return true;
    }
    return false;
}

/* 0x00566050 */
bool CUnknown00565ED0::FUN_00566050(const char *szAddress)
{
    if (m_ulAddress == INADDR_NONE)
    {
        m_ulAddress = inet_addr(szAddress);
        if (m_ulAddress == INADDR_NONE)
        {
            struct hostent *p_stHost = gethostbyname(szAddress);

            if (!p_stHost)
                return false;
            m_ulAddress = *(unsigned long *)p_stHost->h_addr;
        }
    }
    return true;
}

/* 0x00566090 */
bool CUnknown00565ED0::FUN_00566090(int iResult)
{
    if (WaitForSingleObject(m_hMutex, 300) == WAIT_OBJECT_0)
    {
        *m_p_iResult = iResult;
        FUN_00565FB0();
        ReleaseMutex(m_hMutex);
        return true;
    }
    return false;
}

/* 0x005660D0 */
bool CUnknown00565ED0::FUN_005660D0(void)
{
    if (WaitForSingleObject(m_hMutex, 500) == WAIT_OBJECT_0)
    {
        if (m_hStop && m_bStarted)
        {
            SetEvent(m_hStop);
            WaitForSingleObject(m_hStopped, INFINITE);
        }
        FUN_00565FB0();
        ReleaseMutex(m_hMutex);
        return true;
    }
    return false;
}

/* 0x00566130 */
CUnknown005663E0::CUnknown005663E0(int iNb, const char *szAddress, const char *szName, int iId)
{
    m_oAddress = szAddress;
    m_oName = szName;
    m_iId = iId;
    m_iNb = iNb;
    m_iCurrent = 0;
    m_p_iResults = (int *)FUN_0049CB30(iNb * sizeof(int));
    m_p_oThreads = new CUnknown00565ED0[iNb];
    for (int iResult = 0; iResult < m_iNb; iResult++)
        m_p_iResults[iResult] = -1;
}

/* 0x00566360 */
CUnknown005663E0::~CUnknown005663E0()
{
    delete [] m_p_oThreads;
    FUN_0049CB70(m_p_iResults);
}

/* 0x005663E0 */
bool CUnknown005663E0::FUN_005663E0(void)
{
    m_p_oThreads[m_iCurrent].FUN_005660D0();
    m_p_oThreads[m_iCurrent].FUN_00565FF0(m_oAddress.c_str(), &m_p_iResults[m_iCurrent]);
    m_p_oThreads[m_iCurrent].FUN_00565F50();
    m_iCurrent = (m_iCurrent + 1) % m_iNb;
    return true;
}

/* 0x00566430 */
CUnknown00566430::CUnknown00566430(void)
{
}

/* 0x00566590 */
CUnknown00566430::~CUnknown00566430()
{
    FUN_00566A70();
    CloseHandle(DAT_0076623C);
    DAT_0076623C = NULL;
}

/* 0x00566720 */
bool CUnknown00566430::FUN_00566720(char *szUnknown0, char *szUnknown1, int iId)
{
    if (find(szUnknown1) == end())
    {
        CUnknown005663E0 *po_Server = new CUnknown005663E0(5, szUnknown1, szUnknown0, iId);

        insert(value_type(szUnknown0, po_Server));
        if (iId != 0)
            m_oUnknown10[iId] = szUnknown0;
    }
    return true;
}

/* 0x00566950 */
void CUnknown00566430::FUN_00566950(void)
{
    for (iterator oIt = begin(); oIt != end(); oIt++)
        delete (*oIt).second;
    clear();
    m_oUnknown10.clear();
}

/* 0x00566A30 */
void CUnknown00566430::FUN_00566A30(void)
{
    for (iterator oIt = begin(); oIt != end(); oIt++)
        (*oIt).second->FUN_005663E0();
}

/* 0x00566A70 */
void CUnknown00566430::FUN_00566A70(void)
{
    FUN_00566950();
}

/* 0x00566A80 */
void CUnknown00566430::FUN_00566A80(int iId)
{
    std::map<int, tString, std::less<int>, ExtAlloc::Allocator<std::pair<const int, tString> > >::iterator oIt = m_oUnknown10.find(iId);

    if (oIt != m_oUnknown10.end())
    {
        FUN_00566AE0((*oIt).second.c_str());
        m_oUnknown10.erase(oIt);
    }
}

/* 0x00566AE0 */
void CUnknown00566430::FUN_00566AE0(const char *szName)
{
    iterator oIt = find(szName);

    if (oIt != end())
    {
        delete (*oIt).second;
        erase(oIt);
    }
}

/* 0x00566BF0 */
bool CUnknown00566430::FUN_00566BF0(int iId, int iUnknown1)
{
    std::map<int, tString, std::less<int>, ExtAlloc::Allocator<std::pair<const int, tString> > >::iterator oIt = m_oUnknown10.find(iId);

    if (oIt != m_oUnknown10.end())
        return FUN_00566C30((*oIt).second.c_str(), iUnknown1);
    return false;
}

/* 0x00566C30 */
bool CUnknown00566430::FUN_00566C30(const char *szName, int iNb)
{
    iterator oIt = find(szName);

    if (oIt != end())
    {
        if (iNb >= 5)
            iNb = 5;
        for (int iServer = 0; iServer < iNb; iServer++)
            (*oIt).second->FUN_005663E0();
        return true;
    }
    return false;
}

/* 0x00566D20 */
unsigned int __stdcall FUN_00566D20(void *p_vThread)
{
    CServerPingEx     oPing;
    CUnknown00565ED0 *po_Thread = (CUnknown00565ED0 *)p_vThread;
    int               iResult = oPing.FUN_00565D80(po_Thread->m_ulAddress, 2000, po_Thread->m_hStop);

    if (WaitForSingleObject(po_Thread->m_hStop, 0) != WAIT_OBJECT_0)
        po_Thread->FUN_00566090(iResult);
    SetEvent(po_Thread->m_hStopped);
    return iResult;
}
