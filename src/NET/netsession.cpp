#include "NET/netshared.hpp"
#include "NET/netserverway.hpp"
#include <malloc.h>
#include "GAM/GameITF.h"
#include "NET/netmenu.h"
#include "NET/netsession.h"

extern "C" long NET_fn_lGetClientOfPlayer(long lPlayer);
extern "C" long NET_fn_lOpenSession(void);

#define M_poGetShared(hPerso) ((CPersoSlot *)((hPerso)->hLinkedObject.p_stCharacter->h_Unknown_2C->hUnknown14))

CSession *NET_g_poSession = NULL;
unsigned long NET_g_ulFramesToSkip;

/* 0x0049B370 */
extern "C" long NET_fn_lInit(void)
{
    NET_fn_vInitLauncher();
    return 1;
}

/* 0x0049B380 */
extern "C" void NET_fn_vSetMode(long lMode)
{
    NET_fn_poGetOptions()->fn_vSetMode(lMode);
}

/* 0x0049B3A0 */
extern "C" void NET_fn_vSearchGames(char *szText)
{
    ((CLanService *)NET_g_poService)->fn_vClear();
    ((CLanService *)NET_g_poService)->fn_iSearchGames();
    ((CLanService *)NET_g_poService)->m_oSessionName = szText;
}

/* 0x0049B430 */
extern "C" long NET_fn_lGetNumberOfGames(void)
{
    return ((CLanService *)NET_g_poService)->m_oGames.size();
}

/* 0x0049B450 */
extern "C" void NET_fn_vSetPlayerName(char *szText)
{
    if (NET_fn_lGetMode() == 3)
        NET_fn_poGetOptions()->fn_vSetPlayerName(szText);
}

/* 0x0049B470 */
extern "C" long NET_fn_lJoinGame(long lGame)
{
    if (NET_fn_lGetMode() == 3 && lGame < (long)((CLanService *)NET_g_poService)->m_oGames.size())
    {
        CLanGame *po_Game = ((CLanService *)NET_g_poService)->m_oGames[lGame];

        if (po_Game)
        {
            NET_fn_poGetOptions()->fn_vSetHost(0);
            NET_fn_poGetOptions()->fn_vSetSessionChosen(1);
            NET_fn_poGetOptions()->fn_vSetAddress(po_Game->fn_szGetAddress());
            NET_fn_poGetOptions()->fn_vSetPort(po_Game->m_iPort);
            NET_fn_poGetOptions()->fn_vSetMaxPlayers(po_Game->m_iNbMaxPlayers);
            if (NET_fn_lOpenSession())
                return 1;
        }
    }
    return 0;
}

/* 0x0049B500 */
extern "C" long NET_fn_lCreateGame(char *szText1, char *szText2, long lNbPlayers)
{
    if (NET_fn_lGetMode() == 3)
    {
        NET_fn_poGetOptions()->fn_vSetMaxPlayers((char)lNbPlayers);
        NET_fn_poGetOptions()->fn_vSetHost(1);
        NET_fn_poGetOptions()->fn_vSetSessionChosen(1);
        if (NET_fn_lOpenSession())
        {
            ((CLanService *)NET_g_poService)->m_iPort = ((CServerWay *)NET_g_poSession->m_poWay)->m_iPort;
            ((CLanService *)NET_g_poService)->m_bAnnounced = true;
            ((CLanService *)NET_g_poService)->fn_vAnnounce(szText1, szText2, (unsigned char)lNbPlayers);
            return 1;
        }
    }
    return 0;
}

/* 0x0049B590 */
extern "C" long NET_fn_lStopAnnouncingGame(void)
{
    if (NET_fn_lGetMode() == 3)
        return ((CLanService *)NET_g_poService)->fn_iStopAnnouncing();
    return 0;
}

/* 0x0049B5B0 */
extern "C" void NET_fn_vSetGameParameter(char *szText1, char *szText2)
{
    if (NET_fn_lGetMode() == 3)
        ((CLanService *)NET_g_poService)->fn_vSetParameter(szText1, szText2);
}

/* 0x0049B5D0 */
extern "C" long NET_fn_lGetGameParameter(long lGame, char *szName, char *szValue)
{
    if (NET_fn_lGetMode() == 3 && lGame < (long)((CLanService *)NET_g_poService)->m_oGames.size())
    {
        CLanGame *po_Game = ((CLanService *)NET_g_poService)->m_oGames[lGame];

        if (po_Game)
        {
            tdNetString oValue;

            if (po_Game->fn_bGetParameter(szName, oValue))
            {
                strcpy(szValue, oValue.c_str());
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0049B660 */
extern "C" long NET_fn_lGetMode(void)
{
    if (NET_fn_poGetOptions())
        return NET_fn_poGetOptions()->fn_iGetMode();
    return 0;
}

/* 0x0049B680 */
extern "C" long NET_fn_lOpenSession(void)
{
    return NET_fn_poGetOptions()->fn_bOpenSession(1);
}

/* 0x0049B6A0 */
extern "C" void NET_fn_vUpdate(void)
{
    unsigned long ulTime = NET_fn_ulGetTicks();

    if (NET_g_poService)
    {
        NET_g_poService->fv_vUpdate();
        if (NET_g_poSession && NET_g_poSession->m_iState == 3)
        {
            if (NET_g_ulFramesToSkip == 0)
            {
                NET_g_poSession->fv_vUpdate(ulTime, true);
                NET_g_ulFramesToSkip = NET_fn_poGetOptions()->fn_iGetFramesToSkip();
            }
            else
            {
                NET_g_poSession->fv_vUpdate(ulTime, false);
                NET_g_ulFramesToSkip--;
            }
        }
    }
}

/* 0x0049B700 */
extern "C" void NET_fn_vCloseSession(void)
{
    NET_fn_poGetOptions()->fn_vCloseSession();
}

/* Rayman Arena, 0x004B4410: whether all players are ready, without a session always */
extern "C" long NET_fn_bIsEveryoneReady(void)
{
    return NET_g_poSession == NULL;
}

/* 0x0049B710 */
extern "C" long NET_fn_lGetClientID(void)
{
    if (NET_g_poSession)
        return NET_g_poSession->fv_lGetClientID();
    return 0;
}

/* 0x0049B730 */
extern "C" long NET_fn_lGetPlayerID(void)
{
    if (!NET_g_poSession)
        return 0;
    return NET_g_poSession->fv_lGetPlayerID();
}

/* 0x0049B750 */
extern "C" long NET_fn_lNeedDataDescription(HIE_tdstSuperObject *hPerso)
{
    if (NET_g_poSession && NET_g_poPersoPort)
        return NET_g_poPersoPort->fn_bStartDescription(hPerso);
    return 0;
}

inline bool fn_bHasPersoPort(void)
{
    return NET_g_poSession && NET_g_poPersoPort;
}

inline CPersoPort *fn_poGetPersoPort(void)
{
    if (NET_g_poSession)
        return NET_g_poPersoPort;
    return NULL;
}

/* 0x0049B780 */
extern "C" void NET_fn_vEndDataDescription(HIE_tdstSuperObject *hPerso)
{
    fn_poGetPersoPort()->fn_vEndDescription(hPerso);
}

/* 0x0049B7A0 */
extern "C" void NET_fn_vActivateVar(HIE_tdstSuperObject *hPerso, unsigned char ucVarId, unsigned short uwValue)
{
    CSharedVar *po_Var = fn_poGetPersoPort()->fn_poGetVar(hPerso, ucVarId);

    if (po_Var)
        po_Var->m_bActive = uwValue > 0;
}

/* 0x0049B7E0 */
extern "C" void NET_fn_vAddVar(HIE_tdstSuperObject *hPerso, void *p_vVar)
{
    fn_poGetPersoPort()->fn_vAddVar(hPerso, (CSharedVar *)p_vVar);
}

/* 0x0049B810 */
extern "C" void *NET_fn_p_vNewDeadReckoning(unsigned char ucVarId, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stSpeed, MTH3D_tdstVector *p_stDirection)
{
    return new CDeadReckoningVar(ucVarId, p_stPosition, p_stSpeed, p_stDirection);
}

/* 0x0049B840 */
extern "C" void NET_fn_vSetDeadReckoningType(HIE_tdstSuperObject *hPerso, unsigned char ucVarId, long lValue)
{
    if (hPerso)
    {
        CPersoSlot *po_Shared = M_poGetShared(hPerso);

        if (po_Shared)
        {
            CDeadReckoningVar *po_Var = po_Shared->fn_poGetDeadReckoning(ucVarId);

            if (po_Var)
                po_Var->fn_vSetType((unsigned char)lValue);
        }
    }
}

/* 0x0049C7F0 */
extern "C" long NET_fn_lGetPersoRole(HIE_tdstSuperObject *hPerso)
{
    if (!fn_bHasPersoPort())
        return 1;

    CPersoSlot *po_Shared = M_poGetShared(hPerso);

    if (po_Shared)
        return po_Shared->m_iState;
    return 0;
}

/* 0x0049C820 */
extern "C" void NET_fn_vDeleteAlways(CAlwaysSlot *po_Shared, unsigned long ulRank)
{
    if (po_Shared)
    {
        po_Shared->m_lAlways = ulRank;
        po_Shared->fn_vRelease();
    }
}

/* 0x0049C840 */
extern "C" long NET_fn_lWasUpdated(HIE_tdstSuperObject *hPerso)
{
    CPersoSlot *po_Shared = M_poGetShared(hPerso);

    if (po_Shared)
    {
        bool bResult = po_Shared->m_bUpdated;

        po_Shared->m_bUpdated = false;
        return bResult;
    }
    return 1;
}

/* 0x0049C870 */
extern "C" long NET_fn_lWasVarUpdated(HIE_tdstSuperObject *hPerso, long lVarId)
{
    CPersoSlot *po_Shared = M_poGetShared(hPerso);

    if (po_Shared)
        return po_Shared->fn_bWasVarUpdated(lVarId);
    return 1;
}

/* 0x0049C8A0 */
extern "C" void NET_fn_vTakeOwnership(HIE_tdstSuperObject *hPerso)
{
    CPersoSlot *po_Shared = M_poGetShared(hPerso);

    if (po_Shared && po_Shared->m_iState == 3)
        po_Shared->fn_vTakeOwnership();
}

/* 0x0049C8C0 */
extern "C" void NET_fn_vGiveUpOwnership(HIE_tdstSuperObject *hPerso)
{
    CPersoSlot *po_Shared = M_poGetShared(hPerso);

    if (po_Shared && po_Shared->m_iState == 1)
        po_Shared->fn_vGiveUpOwnership();
}

/* 0x0049C8E0 */
extern "C" long NET_fn_lGetCreationTime(HIE_tdstSuperObject *hPerso)
{
    CPersoSlot *po_Shared = M_poGetShared(hPerso);

    if (po_Shared)
        return po_Shared->m_ulTime;
    return 0;
}

/* 0x0049C900 */
extern "C" long NET_fn_lGetCurrentTime(void)
{
    if (NET_g_poSession)
        return NET_g_poSession->fv_lGetTime();
    /* as Rayman Arena: Rayman M took clock(), which runs on in a pause */
    return g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

/* 0x0049C920 */
extern "C" void NET_fn_vSendChatText(char *szText)
{
    if (NET_g_poChatPort)
        NET_g_poChatPort->fv_vSendText(szText);
}

/* 0x0049C940 */
extern "C" void NET_fn_vInitPerso(HIE_tdstSuperObject *hPerso, long bAlways)
{
    if (NET_g_poSession && NET_g_poPersoPort)
        NET_g_poPersoPort->fn_vInitPerso(hPerso, bAlways != 0);
}

/* 0x0049C970 */
extern "C" long NET_fn_lGetSessionState(void)
{
    if (NET_g_poSession)
        return NET_g_poSession->m_iState;
    return 0;
}

/* 0x0049C980 */
extern "C" long NET_fn_lGetAveragePing(void)
{
    if (NET_g_poSession)
        return NET_g_poSession->fv_lGetPing();
    return 0;
}

/* 0x0049C9A0 */
extern "C" char NET_fn_cIsPlayerConnected(unsigned char ucPlayer)
{
    long lPlayer = NET_fn_lGetClientOfPlayer(ucPlayer);

    if (!lPlayer)
        return 0;
    if (lPlayer == (unsigned char)NET_g_poSession->fv_lGetClientID())
        return 1;
    return NET_g_poSession->fv_bIsConnected(lPlayer);
}

/* 0x0049C9F0 */
extern "C" long NET_fn_lGetClientOfPlayer(long lPlayer)
{
    if (!NET_g_poSession)
        return 0;
    if (lPlayer == NET_g_poSession->fv_lGetPlayerID())
        return NET_g_poSession->fv_lGetClientID();
    return NET_g_poSession->fv_lGetClientOfPlayer(lPlayer);
}

/* 0x0049CA20 */
extern "C" char *NET_fn_szGetPlayerName(unsigned char ucPlayer)
{
    if (!NET_g_poSession)
        return "< Unknown >";

    long lPlayer = NET_fn_lGetClientOfPlayer(ucPlayer);

    if (!lPlayer)
        return "< Unknown >";
    if (lPlayer == (unsigned char)NET_g_poSession->fv_lGetClientID())
    {
        if (!NET_fn_poGetOptions())
            return "< Unknown >";
        return NET_fn_poGetOptions()->fn_szGetPlayerName();
    }
    if (!NET_g_poSession->fv_bIsConnected(lPlayer))
        return "< Unknown >";
    CClient *po_Player = NET_g_poSession->fv_poGetClient(lPlayer);

    return (char *)po_Player->m_oName.c_str();
}

/* 0x0049CAB0 */
extern "C" long NET_fn_lGetMaxPlayers(void)
{
    if (NET_fn_poGetOptions())
        return NET_fn_poGetOptions()->fn_cGetMaxPlayers();
    return 0;
}

/* 0x0049CAD0 */
extern "C" float NET_fn_fGetReceiveRate(void)
{
    if (!NET_g_poSession)
        return 0.0f;
    return (double)((CClientSession *)NET_g_poSession)->fn_dGetReceiveRate();
}

/* 0x0049CAF0 */
extern "C" char NET_fn_cGetRepeatedPercent(void)
{
    if (!NET_g_poSession)
        return 0;
    return (char)((CClientSession *)NET_g_poSession)->fn_dGetRepeatedPercent();
}

/* 0x0049CB10 */
extern "C" float NET_fn_fGetSendRate(void)
{
    if (!NET_g_poSession)
        return 0.0f;
    return (double)((CClientSession *)NET_g_poSession)->fn_dGetSendRate();
}

/* 0x0049CB30. The memory of the network code; not the engine's, whose blocks go with a level: a session stays. */
extern "C" void *NET_fn_p_vMalloc(size_t uiSize)
{
    return malloc(uiSize);
}

/* 0x0049CB70 */
extern "C" void NET_fn_vFree(void *p_vMem)
{
    free(p_vMem);
}
