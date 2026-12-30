#include "NET/netgame.hpp"
#include "NET/netsession.h"

/* 0x00566D20 */
static int SDLCALL fn_iPingThread(void *p_vPing)
{
    CServerPingEx *po_Ping = (CServerPingEx *)p_vPing;

    SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_LOW);
    *po_Ping->m_p_iResult = NET_fn_iPing(po_Ping->m_ulAddress, 2000);
    return 0;
}

/* 0x00565D00 */
CServerPingEx::CServerPingEx(void)
{
    m_p_iResult = NULL;
    m_ulAddress = INADDR_NONE;
    m_hThread = NULL;
}

/* 0x00565D50 */
CServerPingEx::~CServerPingEx()
{
    fn_vStop();
}

/* 0x00565F50 */
void CServerPingEx::fn_vStart(const char *szAddress, int *p_iResult)
{
    fn_vStop();
    if (m_ulAddress == INADDR_NONE)
        m_ulAddress = inet_addr(szAddress);
    if (m_ulAddress == INADDR_NONE)
    {
        struct hostent *p_stHost = gethostbyname(szAddress);

        if (!p_stHost)
        {
            *p_iResult = -2;
            return;
        }
        m_ulAddress = ((struct in_addr *)p_stHost->h_addr)->s_addr;
    }
    m_p_iResult = p_iResult;
    m_hThread = SDL_CreateThread(fn_iPingThread, "Ping", this);
}

/* 0x005660D0 */
/* waits for the answer, 2 seconds at most */
void CServerPingEx::fn_vStop(void)
{
    SDL_WaitThread(m_hThread, NULL);
    m_hThread = NULL;
}

/* 0x00566130 */
clPingServer::clPingServer(const char *szAddress) : m_oAddress(szAddress)
{
    m_iCurrent = 0;
    for (int iResult = 0; iResult < NET_C_iNbPings; iResult++)
        m_a_iResults[iResult] = -1;
}

/* 0x005663E0 */
void clPingServer::fn_vPing(void)
{
    m_a_oPings[m_iCurrent].fn_vStart(m_oAddress.c_str(), &m_a_iResults[m_iCurrent]);
    m_iCurrent = (m_iCurrent + 1) % NET_C_iNbPings;
}

/* 0x00566720 */
void clPingList::fn_vAdd(int iId, const char *szAddress, int iNb)
{
    clPingServer *po_Server = new clPingServer(szAddress);

    erase(iId);
    (*this)[iId] = po_Server;
    for (int iPing = 0; iPing < iNb; iPing++)
        po_Server->fn_vPing();
}

/* 0x00566A30 */
void clPingList::fn_vPingAll(void)
{
    for (iterator oIt = begin(); oIt != end(); ++oIt)
        (*oIt).second->fn_vPing();
}
