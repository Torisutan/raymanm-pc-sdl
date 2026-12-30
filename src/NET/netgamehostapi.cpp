#include "NET/netgamehost.hpp"
#include "NET/netgamehostapi.hpp"

clGameModule *NET_g_poGameModule;

/* 0x0055B960 */
void NET_fn_vModuleArenaRefused(unsigned char ucReason, const char *szReason)
{
    if (NET_g_poGameModule)
        NET_g_poGameModule->fn_vArenaRefused(ucReason, szReason);
}

/* 0x0055B980 */
void NET_fn_vModuleArenaLost(void)
{
    if (NET_g_poGameModule)
        NET_g_poGameModule->fn_vArenaLost();
}

/* 0x0055B990 */
void NET_fn_vModuleExpectPlayer(const char *szName)
{
    if (NET_g_poGameModule)
        NET_g_poGameModule->fn_vExpectPlayer(szName);
}

/* 0x0055B9B0 */
void NET_fn_vModuleSetMaster(const char *szMaster)
{
    if (NET_g_poGameModule)
        NET_g_poGameModule->fn_vSetMaster(szMaster);
}

/* 0x0055B9D0 */
bool NET_fn_bModuleStartForArena(const char *szGame, const char *szName, int iId, const char *szArenaAddress, int iArenaPort, bool bMessages, const char *szConfig, int iIdOffset)
{
    clGameModule *po_New = new clGameModule(szGame, szName, iId, szArenaAddress, iArenaPort, bMessages, szConfig, iIdOffset);

    NET_g_poGameModule = po_New;
    return true;
}

/* 0x0055BA30 */
unsigned short NET_fn_uwModuleStart(const char *szGame, const char *szName, const char *szAddress, int iPort, int iTimeout, const char *szLog, int iLevel, bool bMessages, int iIdOffset)
{
    NET_g_poGameModule = new clGameModule(szGame, szName, szAddress, iPort, iTimeout, szLog, iLevel, bMessages, iIdOffset);
    return NET_g_poGameModule->m_uwPort;
}

/* 0x0055BAA0 */
bool NET_fn_bModuleUpdate(void)
{
    if (NET_g_poGameModule == NULL)
        return false;
    return NET_g_poGameModule->fn_bUpdate() ? true : false;
}

/* 0x0055BAC0 */
bool NET_fn_bModuleStop(void)
{
    if (NET_g_poGameModule == NULL)
        return false;
    delete NET_g_poGameModule;
    NET_g_poGameModule = NULL;
    return true;
}

/* 0x0055BAF0 */
bool NET_fn_bModuleGetPlayer(int iPlayer, char *szName, unsigned short *p_uwId)
{
    if (NET_g_poGameModule == NULL)
        return false;
    return NET_g_poGameModule->fn_bGetPlayer(iPlayer, szName, p_uwId);
}

/* 0x0055BB10 */
bool NET_fn_bModuleRemovePlayer(unsigned long ulPlayer)
{
    if (NET_g_poGameModule == NULL)
        return false;
    return NET_g_poGameModule->fn_bRemovePlayer((unsigned short)ulPlayer);
}

/* 0x0055BB40 */
bool NET_fn_bModuleSendToPlayer(int iChannel, unsigned long ulPlayer, unsigned char ucMode, const unsigned char *p_ucData, unsigned long ulNbBytes)
{
    if (NET_g_poGameModule == NULL)
        return false;
    if (ucMode == 1)
        return NET_g_poGameModule->fn_bSendToPlayer(iChannel, ulPlayer, 1, false, p_ucData, ulNbBytes);
    return NET_g_poGameModule->fn_bSendToPlayer(iChannel, ulPlayer, ucMode, true, p_ucData, ulNbBytes);
}

/* 0x0055BBA0 */
unsigned char *NET_fn_p_ucModuleGetMessage(unsigned short *p_uwPlayer, unsigned char *p_ucType, unsigned long *p_ulNbBytes)
{
    if (NET_g_poGameModule == NULL)
        return NULL;
    return (unsigned char *)NET_g_poGameModule->fn_p_cGetMessage(p_uwPlayer, p_ucType, (int *)p_ulNbBytes);
}

/* 0x0055BBC0 */
void NET_fn_vModuleFreeMessage(unsigned char *p_ucData)
{
    if (NET_g_poGameModule)
        NET_g_poGameModule->fn_vFreeMessage((char *)p_ucData);
}
