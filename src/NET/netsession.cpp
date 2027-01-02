#include "NET/netserverway.hpp"
#include "NET/netmatch.hpp"
#include "NET/netrelay.hpp"
#include "GAM/Edition.h"
#include "NET/netsession.h"
#include <SDL3/SDL_stdinc.h>

extern "C" int NET_fn_lGetClientOfPlayer(int lPlayer);
extern "C" int NET_fn_lOpenSession(void);

#define M_poGetShared(hPerso) ((CPersoSlot *)((hPerso)->hLinkedObject.p_stCharacter->h_Net->p_vSharedSlot))

CSession *NET_g_poSession = NULL;
unsigned int NET_g_ulFramesToSkip;

/* 0x0049B380 */
extern "C" void NET_fn_vSetMode(int lMode)
{
    NET_fn_poGetOptions()->fn_vSetMode(lMode);
}

/* Both menus call their game "RaymanM"; the editions cannot play together and must not find each other's games. */
static char *fn_szGetGameOfEdition(char *szGame)
{
    static char s_szArena[] = "RaymanArena";

    return GAM_g_eEdition == GAM_eRaymanArena ? s_szArena : szGame;
}

/* 0x0049B3A0 */
extern "C" void NET_fn_vSearchGames(char *szText)
{
    ((CLanService *)NET_g_poService)->fn_vClear();
    ((CLanService *)NET_g_poService)->fn_iSearchGames();
    ((CLanService *)NET_g_poService)->m_oSessionName = fn_szGetGameOfEdition(szText);
}

/* 0x0049B430 */
extern "C" int NET_fn_lGetNumberOfGames(void)
{
    return ((CLanService *)NET_g_poService)->m_oGames.size();
}

/* 0x0049B450 */
extern "C" void NET_fn_vSetPlayerName(char *szText)
{
    if (NET_fn_lGetMode() == 3)
    {
        /* Rayman Arena, 0x004B13E0 */
        if (GAM_g_eEdition == GAM_eRaymanArena && strpbrk(szText, "1234567890abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ") == NULL)
            szText = "< Unknown >";
        NET_fn_poGetOptions()->fn_vSetPlayerName(szText);
    }
}

/* 0x0049B470 */
extern "C" int NET_fn_lJoinGame(int lGame)
{
    if (NET_fn_lGetMode() == 3 && lGame < (int)((CLanService *)NET_g_poService)->m_oGames.size())
    {
        CLanGame *po_Game = ((CLanService *)NET_g_poService)->m_oGames[lGame];

        if (po_Game)
        {
            char a16_cAddress[16];
            int  iPort = po_Game->m_iPort;
            bool bFar = ((CLanService *)NET_g_poService)->fn_bIsFar(po_Game);

            SDL_strlcpy(a16_cAddress, po_Game->fn_szGetAddress(), sizeof(a16_cAddress));
            if (iPort == 0 && !NET_fn_bJoinOnline(po_Game->fn_szGetAddress(), a16_cAddress, sizeof(a16_cAddress), &iPort))
                return 0;
            ((CLanService *)NET_g_poService)->m_oJoined = po_Game->m_oAddress;
            NET_fn_poGetOptions()->fn_vSetHost(0);
            NET_fn_poGetOptions()->fn_vSetSessionChosen(1);
            NET_fn_poGetOptions()->fn_vSetAddress(a16_cAddress);
            NET_fn_poGetOptions()->fn_vSetPort(iPort);
            NET_fn_poGetOptions()->fn_vSetMaxPlayers(po_Game->m_iNbMaxPlayers);
            if (NET_fn_lOpenSession())
            {
                if (bFar && NET_g_poMatchPort)
                    NET_g_poMatchPort->fn_vSend(NET_eMatchSettings);
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0049B500 */
extern "C" int NET_fn_lCreateGame(char *szText1, char *szText2, int lNbPlayers)
{
    if (NET_fn_lGetMode() == 3)
    {
        NET_fn_poGetOptions()->fn_vSetMaxPlayers((char)lNbPlayers);
        NET_fn_poGetOptions()->fn_vSetHost(1);
        ((CLanService *)NET_g_poService)->m_oJoined = "";
        NET_fn_poGetOptions()->fn_vSetAddress(((CLanService *)NET_g_poService)->m_oOwnAddress.c_str());    /* not that of a game joined before */
        NET_fn_poGetOptions()->fn_vSetSessionChosen(1);
        if (NET_fn_lOpenSession())
        {
            ((CLanService *)NET_g_poService)->m_iPort = ((CServerWay *)NET_g_poSession->m_poWay)->m_iPort;
            ((CLanService *)NET_g_poService)->m_bAnnounced = true;
            ((CLanService *)NET_g_poService)->fn_vAnnounce(szText1, fn_szGetGameOfEdition(szText2), (unsigned char)lNbPlayers);
            return 1;
        }
    }
    return 0;
}

/* 0x0049B590 */
extern "C" int NET_fn_lStopAnnouncingGame(void)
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
extern "C" int NET_fn_lGetGameParameter(int lGame, char *szName, char *szValue)
{
    CLanGame oOwnGame;

    if (NET_fn_lGetMode() == 3 && lGame < (int)((CLanService *)NET_g_poService)->m_oGames.size())
    {
        CLanGame *po_Game = &oOwnGame;

        if (lGame == -1)    /* Rayman Arena, 0x004B9340 */
            ((CLanService *)NET_g_poService)->fn_vGetOwnGame(&oOwnGame);
        else
            po_Game = ((CLanService *)NET_g_poService)->m_oGames[lGame];
        if (po_Game)
        {
            tdNetString oValue;

            if (po_Game->fn_bGetParameter(szName, oValue))
            {
                SDL_strlcpy(szValue, oValue.c_str(), 256); /* the room the scripts' commands have; the value comes from the network */
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0049B660 */
extern "C" int NET_fn_lGetMode(void)
{
    if (NET_fn_poGetOptions())
        return NET_fn_poGetOptions()->fn_iGetMode();
    return 0;
}

/* 0x0049B680 */
extern "C" int NET_fn_lOpenSession(void)
{
    return NET_fn_poGetOptions()->fn_bOpenSession();
}

/* 0x0049B6A0 */
extern "C" void NET_fn_vUpdate(void)
{
    unsigned int ulTime = NET_fn_ulGetTicks();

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

/* Rayman Arena, 0x004B4410: whether all players are ready for the next level, told once; without a session always */
extern "C" int NET_fn_bIsEveryoneReady(void)
{
    if (NET_g_poMatchPort == NULL)
        return 1;
    return NET_g_poMatchPort->fn_bWasEveryoneReady();
}

/* Rayman Arena, 0x004B4460 */
extern "C" void NET_fn_vAskForChangeOfLevel(void)
{
    if (!NET_fn_bIsEveryoneReady())
        NET_g_poMatchPort->fn_vSend(NET_eMatchAskForChange);
}

extern "C" void NET_fn_vRestartLevel(void)
{
    if (NET_g_poPersoPort)
        NET_g_poPersoPort->fn_vRestartLevel();
}

/* Rayman Arena, 0x004B4490 */
extern "C" int NET_fn_bIsTimeKnown(void)
{
    return NET_fn_lGetSessionState() == 3;
}

/* for sessions opened from now on in Rayman M; those of Rayman Arena always have them */
extern "C" void NET_fn_vUsePlayerValues(void)
{
    NET_g_bPlayerValues = true;
}

/* Rayman Arena, 0x004B1430: Arena keeps the speed of the line in the upper four bits, which only its online service needs */
extern "C" void NET_fn_vSetPlayerValue(int lValue)
{
    if (NET_g_poMatchPort)
        NET_g_poMatchPort->fn_vSetValue(lValue & 0x0FFFFFFF);
}

/* Rayman Arena, 0x004B4380 */
extern "C" int NET_fn_lGetPlayerValue(int lPlayer)
{
    int lClient = NET_fn_lGetClientOfPlayer((unsigned char)lPlayer);

    if (!NET_g_poMatchPort || !lClient)
        return 0;
    return NET_g_poMatchPort->fn_ulGetValueOfClient(lClient);
}

/* Rayman Arena, 0x005206EC */
extern "C" int NET_fn_lGetNumberOfPlayers(void)
{
    if (!NET_g_poSession)
        return 0;
    return NET_g_poClientSession->m_oClients.size() + 1;
}

/* Rayman Arena, 0x00568010 */
extern "C" void NET_fn_vShareNumbers(void)
{
    if (NET_g_poMatchPort)
        NET_g_poMatchPort->fn_vSend(NET_eMatchShareNumbers);
}

/* Rayman Arena, 0x004B4550: the host compares what all players report and hands it to Ubi's game service (0x0056E820, 0x0056FFF0) */
extern "C" void NET_fn_vReportResults(void)
{
    if (NET_g_poMatchPort)
        NET_g_poMatchPort->m_bResultsReported = true;
}

/* Rayman Arena, 0x004B4580: 0 no answer yet, 1 not accepted; without the service nothing else is ever answered */
extern "C" int NET_fn_lGetResultsState(void)
{
    if (NET_g_poMatchPort == NULL || !NET_g_poMatchPort->m_bResultsReported)
        return 0;
    NET_g_poMatchPort->m_bResultsReported = false;
    return 1;
}

/* 0x0049B710 */
extern "C" int NET_fn_lGetClientID(void)
{
    if (NET_g_poSession)
        return NET_g_poSession->fv_lGetClientID();
    return 0;
}

/* 0x0049B730 */
extern "C" int NET_fn_lGetPlayerID(void)
{
    if (!NET_g_poSession)
        return 0;
    return NET_g_poSession->fv_lGetPlayerID();
}

/* 0x0049B750 */
extern "C" int NET_fn_lNeedDataDescription(HIE_tdstSuperObject *hPerso)
{
    if (NET_g_poSession && NET_g_poPersoPort)
        return NET_g_poPersoPort->fn_bStartDescription(hPerso);
    return 0;
}

/* 0x0049B780 */
extern "C" void NET_fn_vEndDataDescription(HIE_tdstSuperObject *hPerso)
{
    NET_g_poPersoPort->fn_vEndDescription(hPerso);
}

/* 0x0049B7A0 */
extern "C" void NET_fn_vActivateVar(HIE_tdstSuperObject *hPerso, unsigned char ucVarId, unsigned short uwValue)
{
    CSharedVar *po_Var = NET_g_poPersoPort->fn_poGetVar(hPerso, ucVarId);

    if (po_Var)
        po_Var->m_bActive = uwValue > 0;
}

/* 0x0049B7E0 */
extern "C" void NET_fn_vAddVar(HIE_tdstSuperObject *hPerso, void *p_vVar)
{
    NET_g_poPersoPort->fn_vAddVar(hPerso, (CSharedVar *)p_vVar);
}

/* 0x0049B810 */
extern "C" void *NET_fn_p_vNewDeadReckoning(unsigned char ucVarId, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stSpeed, MTH3D_tdstVector *p_stDirection)
{
    return new CDeadReckoningVar(ucVarId, p_stPosition, p_stSpeed, p_stDirection);
}

/* 0x0049B840 */
extern "C" void NET_fn_vSetDeadReckoningType(HIE_tdstSuperObject *hPerso, unsigned char ucVarId, int lValue)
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
extern "C" int NET_fn_lGetPersoRole(HIE_tdstSuperObject *hPerso)
{
    if (!NET_g_poSession || !NET_g_poPersoPort)
        return 1;

    CPersoSlot *po_Shared = M_poGetShared(hPerso);

    if (!po_Shared)
        return 0;

    char cOwner = hPerso->hLinkedObject.p_stCharacter->h_Net->cOwner;

    /* the character of a player who has not started the level yet: it is not there, else the race would begin without its player */
    if (po_Shared->m_iState == 3 && cOwner >= 1 && cOwner <= 4 && NET_fn_cIsPlayerConnected(cOwner))
        return 0;
    return po_Shared->m_iState;
}

/* 0x0049C820 */
extern "C" void NET_fn_vDeleteAlways(CAlwaysSlot *po_Shared, unsigned int ulRank)
{
    if (po_Shared)
    {
        po_Shared->m_lAlways = ulRank;
        po_Shared->fn_vRelease();
    }
}

/* 0x0049C840 */
extern "C" int NET_fn_lWasUpdated(HIE_tdstSuperObject *hPerso)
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
extern "C" int NET_fn_lWasVarUpdated(HIE_tdstSuperObject *hPerso, int lVarId)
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
extern "C" int NET_fn_lGetCreationTime(HIE_tdstSuperObject *hPerso)
{
    CPersoSlot *po_Shared = M_poGetShared(hPerso);

    if (po_Shared)
        return po_Shared->m_ulTime;
    return 0;
}

/* 0x0049C900 */
extern "C" int NET_fn_lGetCurrentTime(void)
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
extern "C" void NET_fn_vInitPerso(HIE_tdstSuperObject *hPerso, int bAlways)
{
    if (NET_g_poSession && NET_g_poPersoPort)
        NET_g_poPersoPort->fn_vInitPerso(hPerso, bAlways != 0);
}

/* 0x0049C970 */
extern "C" int NET_fn_lGetSessionState(void)
{
    if (NET_g_poSession)
        return NET_g_poSession->m_iState;
    return 0;
}

/* 0x0049C980 */
extern "C" int NET_fn_lGetAveragePing(void)
{
    if (NET_g_poSession)
        return NET_g_poSession->fv_lGetPing();
    return 0;
}

/* 0x0049C9A0 */
extern "C" char NET_fn_cIsPlayerConnected(unsigned char ucPlayer)
{
    int lPlayer = NET_fn_lGetClientOfPlayer(ucPlayer);

    if (!lPlayer)
        return 0;
    if (lPlayer == (unsigned char)NET_g_poSession->fv_lGetClientID())
        return 1;
    return NET_g_poSession->fv_bIsConnected(lPlayer);
}

/* 0x0049C9F0 */
extern "C" int NET_fn_lGetClientOfPlayer(int lPlayer)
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

    int lPlayer = NET_fn_lGetClientOfPlayer(ucPlayer);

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
extern "C" int NET_fn_lGetMaxPlayers(void)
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
    return (float)NET_g_poClientSession->fn_dGetReceiveRate();
}

/* 0x0049CAF0 */
extern "C" char NET_fn_cGetRepeatedPercent(void)
{
    if (!NET_g_poSession)
        return 0;
    return (char)NET_g_poClientSession->fn_dGetRepeatedPercent();
}

/* 0x0049CB10 */
extern "C" float NET_fn_fGetSendRate(void)
{
    if (!NET_g_poSession)
        return 0.0f;
    return (float)NET_g_poClientSession->fn_dGetSendRate();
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
