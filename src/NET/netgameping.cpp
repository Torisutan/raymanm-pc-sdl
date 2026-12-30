#include "NET/netgame.hpp"
#include "NET/netsession.h"

int SDLCALL fn_iPingThread(void *p_vThread);

/* 0x00565D00 */
CServerPingEx::CServerPingEx(void)
{
}

/* 0x00565D50 */
CServerPingEx::~CServerPingEx()
{
}

/* 0x00565D80 */
int CServerPingEx::fn_iPing(unsigned long ulAddress, unsigned long ulTimeout, SDL_Semaphore *hStop)
{
    if (ulAddress == INADDR_NONE)
        return -2;
    if (SDL_GetSemaphoreValue(hStop) != 0)
        return -4;
    return NET_fn_iPing(ulAddress, ulTimeout);
}

/* 0x00565ED0 */
clPingThread::clPingThread(void)
{
    m_bStarted = false;
    m_hStop = NULL;
    m_hStopped = NULL;
    m_p_iResult = NULL;
    m_ulAddress = INADDR_NONE;
    m_hThread = NULL;
    m_hMutex = SDL_CreateSemaphore(1);
}

/* 0x00565F20 */
clPingThread::~clPingThread()
{
    while (m_hStop)
        fn_bStop();
    fn_bRelease();
    SDL_DestroySemaphore(m_hMutex);
}

/* 0x00565F50 */
bool clPingThread::fn_bStart(void)
{
    if (SDL_WaitSemaphoreTimeout(m_hMutex, 300))
    {
        m_hThread = SDL_CreateThread(fn_iPingThread, "Ping", this);
        m_bStarted = true;
        SDL_SignalSemaphore(m_hMutex);
        return true;
    }
    return false;
}

/* 0x00565FB0 */
bool clPingThread::fn_bRelease(void)
{
    if (m_hStop)
        SDL_DestroySemaphore(m_hStop);
    m_hStop = NULL;
    if (m_hStopped)
        SDL_DestroySemaphore(m_hStopped);
    m_hStopped = NULL;
    SDL_DetachThread(m_hThread);
    m_hThread = NULL;
    m_p_iResult = NULL;
    return true;
}

/* 0x00565FF0 */
bool clPingThread::fn_bInit(const char *szAddress, int *p_iResult)
{
    if (SDL_WaitSemaphoreTimeout(m_hMutex, 300))
    {
        m_hStop = SDL_CreateSemaphore(0);
        m_hStopped = SDL_CreateSemaphore(0);
        m_p_iResult = p_iResult;
        fn_bFindAddress(szAddress);
        SDL_SignalSemaphore(m_hMutex);
        return true;
    }
    return false;
}

/* 0x00566050 */
bool clPingThread::fn_bFindAddress(const char *szAddress)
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
bool clPingThread::fn_bEnd(int iResult)
{
    if (SDL_WaitSemaphoreTimeout(m_hMutex, 300))
    {
        *m_p_iResult = iResult;
        fn_bRelease();
        SDL_SignalSemaphore(m_hMutex);
        return true;
    }
    return false;
}

/* 0x005660D0 */
bool clPingThread::fn_bStop(void)
{
    if (SDL_WaitSemaphoreTimeout(m_hMutex, 500))
    {
        if (m_hStop && m_bStarted)
        {
            SDL_SignalSemaphore(m_hStop);
            SDL_WaitSemaphore(m_hStopped);
        }
        fn_bRelease();
        SDL_SignalSemaphore(m_hMutex);
        return true;
    }
    return false;
}

/* 0x00566130 */
clPingServer::clPingServer(int iNb, const char *szAddress, const char *szName, int iId)
{
    m_oAddress = szAddress;
    m_oName = szName;
    m_iId = iId;
    m_iNb = iNb;
    m_iCurrent = 0;
    m_p_iResults = (int *)NET_fn_p_vMalloc(iNb * sizeof(int));
    m_p_oThreads = new clPingThread[iNb];
    for (int iResult = 0; iResult < m_iNb; iResult++)
        m_p_iResults[iResult] = -1;
}

/* 0x00566360 */
clPingServer::~clPingServer()
{
    delete [] m_p_oThreads;
    NET_fn_vFree(m_p_iResults);
}

/* 0x005663E0 */
bool clPingServer::fn_bPing(void)
{
    m_p_oThreads[m_iCurrent].fn_bStop();
    m_p_oThreads[m_iCurrent].fn_bInit(m_oAddress.c_str(), &m_p_iResults[m_iCurrent]);
    m_p_oThreads[m_iCurrent].fn_bStart();
    m_iCurrent = (m_iCurrent + 1) % m_iNb;
    return true;
}

/* 0x00566430 */
clPingList::clPingList(void)
{
}

/* 0x00566590 */
clPingList::~clPingList()
{
    fn_vClear();
}

/* 0x00566720 */
bool clPingList::fn_bAdd(char *szName, char *szAddress, int iId)
{
    if (find(szAddress) == end())
    {
        clPingServer *po_Server = new clPingServer(5, szAddress, szName, iId);

        insert(value_type(szName, po_Server));
        if (iId != 0)
            m_oNames[iId] = szName;
    }
    return true;
}

/* 0x00566950 */
void clPingList::fn_vDeleteAll(void)
{
    for (iterator oIt = begin(); oIt != end(); oIt++)
        delete (*oIt).second;
    clear();
    m_oNames.clear();
}

/* 0x00566A30 */
void clPingList::fn_vPingAll(void)
{
    for (iterator oIt = begin(); oIt != end(); oIt++)
        (*oIt).second->fn_bPing();
}

/* 0x00566A70 */
void clPingList::fn_vClear(void)
{
    fn_vDeleteAll();
}

/* 0x00566A80 */
void clPingList::fn_vRemoveId(int iId)
{
    std::map<int, tString, std::less<int>, ExtAlloc::Allocator<std::pair<const int, tString> > >::iterator oIt = m_oNames.find(iId);

    if (oIt != m_oNames.end())
    {
        fn_vRemove((*oIt).second.c_str());
        m_oNames.erase(oIt);
    }
}

/* 0x00566AE0 */
void clPingList::fn_vRemove(const char *szName)
{
    iterator oIt = find(szName);

    if (oIt != end())
    {
        delete (*oIt).second;
        erase(oIt);
    }
}

/* 0x00566BF0 */
bool clPingList::fn_bPingId(int iId, int iNb)
{
    std::map<int, tString, std::less<int>, ExtAlloc::Allocator<std::pair<const int, tString> > >::iterator oIt = m_oNames.find(iId);

    if (oIt != m_oNames.end())
        return fn_bPing((*oIt).second.c_str(), iNb);
    return false;
}

/* 0x00566C30 */
bool clPingList::fn_bPing(const char *szName, int iNb)
{
    iterator oIt = find(szName);

    if (oIt != end())
    {
        if (iNb >= 5)
            iNb = 5;
        for (int iServer = 0; iServer < iNb; iServer++)
            (*oIt).second->fn_bPing();
        return true;
    }
    return false;
}

/* 0x00566D20 */
int SDLCALL fn_iPingThread(void *p_vThread)
{
    CServerPingEx     oPing;
    clPingThread *po_Thread = (clPingThread *)p_vThread;
    int               iResult;

    SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_LOW);
    iResult = oPing.fn_iPing(po_Thread->m_ulAddress, 2000, po_Thread->m_hStop);
    if (SDL_GetSemaphoreValue(po_Thread->m_hStop) == 0)
        po_Thread->fn_bEnd(iResult);
    SDL_SignalSemaphore(po_Thread->m_hStopped);
    return iResult;
}
