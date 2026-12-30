#include "NET/netsession.hpp"
#include "NET/netsharedserver.hpp"
#include "NET/netserverway.hpp"
#include "NET/netlanway.hpp"
#include <stdio.h>
#include <SDL3/SDL.h>
#include <string.h>
#include "ERM/Specif/cpaer.h"
#include "NET/netsession.h"


CNetOptions NET_g_oOptions;
CNetOptions *NET_g_poOptions = NULL;

/* 0x0049CFD0 */
CNetOptions *NET_fn_poGetOptions(void)
{
    return NET_g_poOptions;
}

/* 0x0049CFE0 */
CNetOptions::CNetOptions(void)
{
    NET_g_poOptions = this;
    fn_vReset();
}

/* 0x0049D000 */
CNetOptions::~CNetOptions()
{
    fn_vCloseMode(m_iMode);
    NET_g_poOptions = NULL;
}

/* 0x0049D020 */
int CNetOptions::fn_iGetFramesToSkip(void)
{
    return m_iFramesToSkip;
}

/* 0x0049D030 */
void CNetOptions::fn_vSetAddress(const char *szText)
{
    strcpy(m_szAddress, szText);
}

/* 0x0049D050 */
char *CNetOptions::fn_szGetAddress(void)
{
    return m_szAddress;
}

/* 0x0049D060 */
int CNetOptions::fn_iGetPort(void)
{
    return m_iPort;
}

/* 0x0049D070 */
void CNetOptions::fn_vSetMaxPlayers(char cValue)
{
    m_cMaxPlayers = cValue;
}

/* 0x0049D080 */
char CNetOptions::fn_cGetMaxPlayers(void)
{
    return m_cMaxPlayers;
}

/* 0x0049D090 */
char *CNetOptions::fn_szGetPlayerName(void)
{
    return m_szPlayerName;
}

/* 0x0049D0A0 */
void CNetOptions::fn_vSetPlayerName(const char *szText)
{
    strcpy(m_szPlayerName, szText);
}

/* 0x0049D0C0 */
void CNetOptions::fn_vSetHost(char cValue)
{
    m_cHost = cValue;
}

/* 0x0049D0D0 */
int CNetOptions::fn_iGetMode(void)
{
    return m_iMode;
}

/* 0x0049D0E0 */
void CNetOptions::fn_vSetMode(int iMode)
{
    if (iMode != m_iMode)
    {
        fn_vCloseMode(m_iMode);
        fn_vOpenMode(iMode);
        m_iMode = iMode;
    }
}

/* 0x0049D110 */
void CNetOptions::fn_vReset(void)
{
    m_iMode = 0;
    m_cMaxPlayers = 0;
    strcpy(m_szAddress, "");
    m_iPort = 0;
    strcpy(m_szPlayerName, "");
    m_iFramesToSkip = 0;
    m_cHost = 0;
    m_cSessionChosen = 0;
}

/* 0x0049D160 */
void CNetOptions::fn_vCloseMode(int iMode)
{
    switch (iMode)
    {
    case 1:
        FUN_004A3EB0();
        break;
    case 2:
        FUN_004A3EB0();
        break;
    case 3:
        FUN_004A3EB0();
        break;
    }
    fn_vReset();
}

/* 0x0049D180 */
void CNetOptions::fn_vOpenMode(int iMode)
{
    switch (iMode)
    {
    case 1:
        FUN_004A3E60(m_szOwnAddress);
        break;
    case 2:
        FUN_004A3E60(m_szOwnAddress);
        break;
    case 3:
        FUN_004A3E60(m_szOwnAddress);
        if (NET_g_poService)
            delete NET_g_poService;
        new CLanService;
        break;
    }
}

/* 0x0049D210 */
bool CNetOptions::fn_bOpenSession(int iUnused)
{
    if (m_cSessionChosen)
    {
        if (NET_g_poService)
            NET_g_poService->fv_vSessionOpening();
        if (NET_g_poSession)
            delete NET_g_poSession;
        NET_g_poSession = NULL;
        try
        {
            switch (m_iMode)
            {
            case 2:
            case 3:
                {
    if (m_cHost)
    {
        CHostSession *po_Server = new CHostSession(new CServerWay("RAYMANMP", "Session_RaymanMP", 0, m_szAddress, m_iPort, m_szPlayerName, false, 0));

        m_iPort = ((CServerWay *)po_Server->m_poWay)->m_iPort;
        po_Server->fn_vAddPorts(1, new CControlServerPort, new CControlPort(NULL));
        po_Server->fn_vAddPorts(2, new CSlotServerPort, new CPersoPort);
        po_Server->fn_vAddPorts(3, new CTextServerPort, new CChatPort);
        NET_g_poSession = po_Server;
    }
    else
    {
        CClientSession *po_Session = new CClientSession(new CClientWay(m_szAddress, m_iPort, m_szPlayerName));

        po_Session->fn_vAddPort(1, new CControlPort(NULL));
        po_Session->fn_vAddPort(2, new CPersoPort);
        po_Session->fn_vAddPort(3, new CChatPort);
        NET_g_poSession = po_Session;
    }
                }
                break;
            case 1:
                if (m_cSessionChosen)
                    {
    if (m_cHost)
    {
        CHostSession *po_Server = new CHostSession(new CServerWay("RAYMANMP", "Session_RaymanMP", 0, m_szAddress, m_iPort, m_szPlayerName, false, 0));

        m_iPort = ((CServerWay *)po_Server->m_poWay)->m_iPort;
        po_Server->fn_vAddPorts(1, new CControlServerPort, new CControlPort(NULL));
        po_Server->fn_vAddPorts(2, new CSlotServerPort, new CPersoPort);
        po_Server->fn_vAddPorts(3, new CTextServerPort, new CChatPort);
        NET_g_poSession = po_Server;
    }
    else
    {
        CClientSession *po_Session = new CClientSession(new CClientWay(m_szAddress, m_iPort, m_szPlayerName));

        po_Session->fn_vAddPort(1, new CControlPort(NULL));
        po_Session->fn_vAddPort(2, new CPersoPort);
        po_Session->fn_vAddPort(3, new CChatPort);
        NET_g_poSession = po_Session;
    }
                }
                break;
            }
        }
        catch (int iError)
        {
        }
        if (NET_g_poSession)
            return fn_bWaitForSession(iUnused);
    }
    return false;
}

/* 0x0049D970 */
bool CNetOptions::fn_bWaitForSession(int iUnused)
{
    char cState = 0;
    int  iState;
    char szText[256];

    for (;;)
    {
        iState = NET_g_poSession->fv_iConnect();
        if (iState == 0)
        {
            sprintf(szText, "[NETSER] Connect with ID %ld", NET_fn_lGetClientID());
            FUN_00402EA0(szText);
            if (m_iMode != 3)
                NET_fn_poGetOptions()->fn_vSetMaxPlayers(NET_g_poSession->fv_bIsMaster());

            CNetGroups oFlags;

            oFlags.m_ulFlags |= 1;
            NET_g_poControlPort->fn_vSetGroups(oFlags);
            return true;
        }
        if (iState == 1)
        {
            if (cState != 1)
            {
                sprintf(szText, "[NETSER] Trying to connect to %s (Port %i)", NET_fn_poGetOptions()->fn_szGetAddress(), NET_fn_poGetOptions()->fn_iGetPort());
                FUN_00402EA0(szText);
                cState = 1;
            }
        }
        else if (iState == 2)
        {
            if (cState != 2)
            {
                FUN_00402EA0("[NETSER] Waiting for Player ID...");
                cState = 2;
            }
        }
        else
        {
            if (NET_g_poSession)
                delete NET_g_poSession;
            NET_g_poSession = NULL;
            return false;
        }
        if (SDL_GetKeyboardState(NULL)[SDL_SCANCODE_ESCAPE])
        {
            NET_g_poSession->fv_bDisconnect();
            if (NET_g_poSession)
                delete NET_g_poSession;
            NET_g_poSession = NULL;
            return false;
        }
    }
}

/* 0x0049DAC0 */
void CNetOptions::fn_vCloseSession(void)
{
    if (NET_g_poSession)
    {
        if (NET_g_poSession->m_iState != 0)
            NET_g_poSession->fv_bDisconnect();
        if (NET_g_poSession)
            delete NET_g_poSession;
        NET_g_poSession = NULL;
        if (NET_g_poService)
            NET_g_poService->fv_vSessionClosed();
        switch (m_iMode)
        {
        case 1:
            FUN_004AE720();
            break;
        }
    }
}

/* 0x0049DB10 */
void CNetOptions::fn_vSetSessionChosen(int iChosen)
{
    m_cSessionChosen = iChosen;
}

/* 0x004A5EA0 */
void CNetOptions::fn_vSetPort(int iPort)
{
    m_iPort = iPort;
}
