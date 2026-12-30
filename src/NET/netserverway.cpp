#include "NET/netserverway.hpp"
#include "NET/netgamemoduleapi.hpp"
#include "NET/netgameapi.hpp"
#include <iostream>

static tdstClientNumber gs_stLocalClient(255);

/* 0x0054D360 */
CServerWay::CServerWay(const char *szGame, const char *szSessionName, int iSession, const char *szAddress, int iPort, const char *szName, bool bOnline, int iMasterPort) :
    m_oGame(szGame), m_oSessionName(szSessionName), m_iSession(iSession), m_oAddress(szAddress), m_iPort(iPort), m_iMasterPort(iMasterPort), m_ulAdmin(0)
{
    m_bOnline = bOnline;
    if (!bOnline)
        m_oName = szName;
    else
        m_oMaster = szName;
}

/* 0x0054D5D0 */
CServerWay::~CServerWay()
{
}

/* 0x0054D690 */
void CServerWay::fv_vOpen(CSession *po_Session)
{
    NET_fn_bLibraryInit((char *)m_oAddress.c_str());
    CWay::fv_vOpen(po_Session);
    if (m_bOnline)
    {
        if (!NET_fn_bModuleStartForArena(m_oGame.c_str(), m_oSessionName.c_str(), m_iSession, m_oAddress.c_str(), m_iPort, true, m_oMaster.c_str(), m_iMasterPort))
            NET_fn_vThrowError("InitializeGame() failed");
    }
    else
        m_iPort = NET_fn_uwModuleStart(m_oGame.c_str(), m_oSessionName.c_str(), m_oAddress.c_str(), 41500, 90, 0, 0, 1, 0);
}

/* 0x0054D720 */
void CServerWay::fv_vClose(void)
{
    std::clog << "Stopping...\n";
    NET_fn_bModuleStop();
    std::clog << "Stopped.\n";
    NET_fn_bLibraryClose();
}

/* 0x0054D750 */
bool CServerWay::fv_bConnect(void)
{
    m_poSession->m_ulClientID = gs_stLocalClient.m_ulValue;
    m_poSession->m_bMaster = false;
    return true;
}

/* 0x0054D770 */
void CServerWay::fv_vUpdate(void)
{
    unsigned short uwPlayer;
    unsigned char  ucType;
    unsigned long  ulNbBytes;
    unsigned char *p_ucData;

    if (!NET_fn_bModuleUpdate())
        NET_fn_vThrowError("GameEngine() failed");
    while ((p_ucData = NET_fn_p_ucModuleGetMessage(&uwPlayer, &ucType, &ulNbBytes)) != NULL)
    {
        if (uwPlayer == 0)
        {
            switch (ucType)
            {
            case 0xF3:
                fn_vClientJoined(*(unsigned short *)p_ucData);
                break;
            case 0xF2:
                fn_vClientLeft(*(unsigned short *)p_ucData);
                break;
            }
        }
        else
        {
            CBitReader oBits(p_ucData, ulNbBytes);

            fn_vReceive(uwPlayer, &oBits);
        }
        NET_fn_vModuleFreeMessage(p_ucData);
    }
}

/* 0x0054D830 */
void CServerWay::fv_vSendTo(unsigned long ulPlayer, CBitWriter *po_Bits)
{
    unsigned char *p_ucData = NET_fn_p_ucGetData(po_Bits);

    NET_fn_bModuleSendToPlayer(1, ulPlayer, 4, p_ucData, NET_fn_uiGetNbBytes(po_Bits));
}

/* 0x0054D860 */
void CServerWay::fv_vSendGuaranteedTo(unsigned long ulPlayer, CBitWriter *po_Bits)
{
    unsigned char *p_ucData = NET_fn_p_ucGetData(po_Bits);

    NET_fn_bModuleSendToPlayer(1, ulPlayer, 1, p_ucData, NET_fn_uiGetNbBytes(po_Bits));
}

/* 0x0054D890 */
void CServerWay::fv_vRemoveClient(unsigned long ulPlayer)
{
    NET_fn_bModuleRemovePlayer(ulPlayer);
}

/* 0x0054D8A0 */
void CServerWay::fn_vClientJoined(unsigned long ulPlayer)
{
    unsigned long ulId = 0;
    char          szName[64];

    for (int iPlayer = 1; NET_fn_bModuleGetPlayer(iPlayer, szName, (unsigned short *)&ulId); iPlayer++)
    {
        if ((unsigned short)ulId == (unsigned short)ulPlayer)
            break;
    }
    if (strcmp(szName, "ADMIN") == 0)
    {
        if (m_ulAdmin != 0)
            fv_vRemoveClient(ulPlayer);
        else
        {
            m_ulAdmin = ulPlayer;
            m_poSession->fv_vAddAdministrator(ulPlayer);
        }
    }
    else
        m_poSession->fv_vAddClient(ulPlayer, szName);
}

/* 0x0054D950 */
void CServerWay::fn_vClientLeft(unsigned long ulPlayer)
{
    if (ulPlayer == m_ulAdmin)
    {
        m_ulAdmin = 0;
        m_poSession->fv_vRemoveAdministrator(ulPlayer);
    }
    else
        m_poSession->fv_vRemoveClient(ulPlayer);
}
