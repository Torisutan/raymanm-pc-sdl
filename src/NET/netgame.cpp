#include "NET/netgame.hpp"
#include "NET/netsession.h"

char             *NET_g_szLocalAddress = NULL;
clOnlineClient *NET_g_poOnlineClient = NULL;

/* 0x004A3E60 */
bool NET_fn_bLibraryInit(char *szText)
{
    if (szText)
    {
        NET_g_szLocalAddress = (char *)NET_fn_p_vMalloc(129);
        strncpy(NET_g_szLocalAddress, szText, 129);
    }
    return NET_fn_bStartSockets();
}

/* 0x004A3EB0 */
bool NET_fn_bLibraryClose(void)
{
    NET_fn_vFree(NET_g_szLocalAddress);
    NET_g_szLocalAddress = NULL;
    return NET_fn_bStopSockets();
}

/* 0x004A3EE0 */
bool NET_fn_bOnlineUpdateLogin(void)
{
    return NET_g_poOnlineClient->fn_bUpdateLogin();
}

/* 0x004A3EF0 */
bool NET_fn_bOnlineConnect(const char *szAddress, unsigned short uwPort)
{
    return NET_g_poOnlineClient->fn_bConnect(szAddress, uwPort);
}

/* 0x004A3F10 */
bool NET_fn_bOnlineDisconnect(void)
{
    return NET_g_poOnlineClient->fn_bDisconnect();
}

/* 0x004A3F20 */
bool NET_fn_bOnlineLogin(char *szName, char *szPassword, char *szVersion)
{
    return NET_g_poOnlineClient->fn_bLogin(szName, szPassword, szVersion);
}

/* 0x004A3F30 */
bool NET_fn_bOnlineLoginWaitModule(char *szName)
{
    return NET_g_poOnlineClient->fn_bLoginWaitModule(szName);
}

/* 0x004A3F40 */
bool NET_fn_bOnlineJoinWaitModule(void)
{
    return NET_g_poOnlineClient->fn_bJoinWaitModule();
}

/* 0x004A3F50 */
bool NET_fn_bOnlineSetPlayerInfo(void (*pf_vCallback)(unsigned char, char *, char *, char *, char *, char *, char *, char *, int))
{
    return NET_g_poOnlineClient->fn_bSetPlayerInfo(pf_vCallback);
}

/* 0x004A3F60 */
bool NET_fn_bOnlineSetJoinWaitModule(void (*pf_vCallback)(unsigned char, char *, unsigned short, int))
{
    return NET_g_poOnlineClient->fn_bSetJoinWaitModule(pf_vCallback);
}

/* 0x004A3F70 */
bool NET_fn_bOnlineSetLogin(void (*pf_vCallback)(unsigned char, int))
{
    return NET_g_poOnlineClient->fn_bSetLogin(pf_vCallback);
}

/* 0x004A3F80 */
bool NET_fn_bOnlineSetLoginWaitModule(void (*pf_vCallback)(unsigned char, int))
{
    return NET_g_poOnlineClient->fn_bSetLoginWaitModule(pf_vCallback);
}

/* 0x004A3F90 */
bool NET_fn_bOnlineSetSystemPage(void (*pf_vCallback)(int, char *))
{
    return NET_g_poOnlineClient->fn_bSetSystemPage(pf_vCallback);
}

/* 0x004A3FA0 */
bool NET_fn_bOnlineSetDisconnected(void (*pf_vCallback)(void))
{
    return NET_g_poOnlineClient->fn_bSetDisconnected(pf_vCallback);
}

/* 0x004A3FB0 */
bool NET_fn_bOnlineSetNewUserRequest(void (*pf_vCallback)(unsigned char, int))
{
    return NET_g_poOnlineClient->fn_bSetNewUserRequest(pf_vCallback);
}

/* 0x004A3FC0 */
bool NET_fn_bOnlineSetModifyUser(void (*pf_vCallback)(unsigned char, int))
{
    return NET_g_poOnlineClient->fn_bSetModifyUser(pf_vCallback);
}

/* 0x004A3FD0 */
bool NET_fn_bOnlineUpdateSession(void)
{
    return NET_g_poOnlineClient->fn_bUpdateSession();
}

/* 0x004A3FE0 */
bool NET_fn_bOnlineStartSession(void)
{
    return NET_g_poOnlineClient->fn_bStartSession();
}

/* 0x004A3FF0 */
bool NET_fn_bOnlineStopSession(void)
{
    return NET_g_poOnlineClient->fn_bStopSession();
}

/* 0x004A4000 */
bool NET_fn_bOnlineLoginSession(char *szGame)
{
    return NET_g_poOnlineClient->fn_bLoginSession(szGame);
}

/* 0x004A4010 */
bool NET_fn_bOnlineSetBeginGame(void (*pf_vCallback)(unsigned char, int, int))
{
    return NET_g_poOnlineClient->fn_bSetBeginGame(pf_vCallback);
}

/* 0x004A4020 */
bool NET_fn_bOnlineSetCreateSession(void (*pf_vCallback)(unsigned char, int, char *, int))
{
    return NET_g_poOnlineClient->fn_bSetCreateSession(pf_vCallback);
}

/* 0x004A4030 */
bool NET_fn_bOnlineSetDeleteBasicGroup(void (*pf_vCallback)(int))
{
    return NET_g_poOnlineClient->fn_bSetDeleteBasicGroup(pf_vCallback);
}

/* 0x004A4040 */
bool NET_fn_bOnlineSetGroupData(void (*pf_vCallback)(int, char *, int))
{
    return NET_g_poOnlineClient->fn_bSetGroupData(pf_vCallback);
}

/* 0x004A4050 */
bool NET_fn_bOnlineSetGroupInfo(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *))
{
    return NET_g_poOnlineClient->fn_bSetGroupInfo(pf_vCallback);
}

/* 0x004A4060 */
bool NET_fn_bOnlineSetJoinFailed(void (*pf_vCallback)(int, int))
{
    return NET_g_poOnlineClient->fn_bSetJoinFailed(pf_vCallback);
}

/* 0x004A4070 */
bool NET_fn_bOnlineSetJoinSession(void (*pf_vCallback)(unsigned char, int, int))
{
    return NET_g_poOnlineClient->fn_bSetJoinSession(pf_vCallback);
}

/* 0x004A4080 */
bool NET_fn_bOnlineSetLoginSession(void (*pf_vCallback)(unsigned char, int))
{
    return NET_g_poOnlineClient->fn_bSetLoginSession(pf_vCallback);
}

/* 0x004A4090 */
bool NET_fn_bOnlineSetMasterChanged(void (*pf_vCallback)(int, char *))
{
    return NET_g_poOnlineClient->fn_bSetMasterChanged(pf_vCallback);
}

/* 0x004A40A0 */
bool NET_fn_bOnlineSetPlayerKick(void (*pf_vCallback)(int, char *, char *))
{
    return NET_g_poOnlineClient->fn_bSetPlayerKick(pf_vCallback);
}

/* 0x004A40B0 */
bool NET_fn_bOnlineSetNewBasicGroup(void (*pf_vCallback)(char *, int, int, int, int, int, int, char *, int, char *, char *, char *))
{
    return NET_g_poOnlineClient->fn_bSetNewBasicGroup(pf_vCallback);
}

/* 0x004A40C0 */
bool NET_fn_bOnlineSetMessage183(void (*pf_vCallback)(int, int))
{
    return NET_g_poOnlineClient->fn_bSetMessage183(pf_vCallback);
}

/* 0x004A40D0 */
bool NET_fn_bOnlineSetJoinNew(void (*pf_vCallback)(char *, int, unsigned char))
{
    return NET_g_poOnlineClient->fn_bSetJoinNew(pf_vCallback);
}

/* 0x004A40E0 */
bool NET_fn_bOnlineSetJoinLeave(void (*pf_vCallback)(char *, int))
{
    return NET_g_poOnlineClient->fn_bSetJoinLeave(pf_vCallback);
}

/* 0x004A40F0 */
bool NET_fn_bOnlineSetFindGroup(void (*pf_vCallback)(int, char *))
{
    return NET_g_poOnlineClient->fn_bSetFindGroup(pf_vCallback);
}

/* 0x004A4100 */
bool NET_fn_bOnlineSetSessionNew(void (*pf_vCallback)(char *, int, int, int, int, int, char *, int, char *, char *, int))
{
    return NET_g_poOnlineClient->fn_bSetSessionNew(pf_vCallback);
}

/* 0x004A4110 */
bool NET_fn_bOnlineSetUpdateSessionState(void (*pf_vCallback)(int, int))
{
    return NET_g_poOnlineClient->fn_bSetUpdateSessionState(pf_vCallback);
}

/* 0x004A4120 */
bool NET_fn_bOnlineSetSessionRemove(void (*pf_vCallback)(int))
{
    return NET_g_poOnlineClient->fn_bSetSessionRemove(pf_vCallback);
}

/* 0x004A4130 */
bool NET_fn_bOnlineSetMessage147(void (*pf_vCallback)(unsigned char, int, int))
{
    return NET_g_poOnlineClient->fn_bSetMessage147(pf_vCallback);
}

/* 0x004A4140 */
bool NET_fn_bOnlineSetStartGame(void (*pf_vCallback)(int, char *, int, char *))
{
    return NET_g_poOnlineClient->fn_bSetStartGame(pf_vCallback);
}

/* 0x004A4150 */
bool NET_fn_bOnlineSetUpdatePlayerPing(void (*pf_vCallback)(char *, int, unsigned char))
{
    return NET_g_poOnlineClient->fn_bSetUpdatePlayerPing(pf_vCallback);
}

/* 0x004A4160 */
bool NET_fn_bOnlineSetUpdateGroupPing(void (*pf_vCallback)(int, unsigned char))
{
    return NET_g_poOnlineClient->fn_bSetUpdateGroupPing(pf_vCallback);
}

/* 0x004A4170 */
bool NET_fn_bOnlineSetUpdateGroupSize(void (*pf_vCallback)(int, int))
{
    return NET_g_poOnlineClient->fn_bSetUpdateGroupSize(pf_vCallback);
}

/* 0x004A4180 */
bool NET_fn_bOnlineSetArenasLost(void (*pf_vCallback)(void))
{
    return NET_g_poOnlineClient->fn_bSetArenasLost(pf_vCallback);
}

/* 0x004A4190 */
void NET_fn_vOnlineCreate(void)
{
    clOnlineClient *po_Client = new clOnlineClient;

    NET_g_poOnlineClient = po_Client;
    NET_fn_bLibraryInit(NULL);
}

/* 0x004A41C0 */
bool NET_fn_bOnlineDelete(void)
{
    if (NET_g_poOnlineClient)
    {
        delete NET_g_poOnlineClient;
        NET_g_poOnlineClient = NULL;
    }
    return true;
}
