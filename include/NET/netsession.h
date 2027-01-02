/* NET/netsession.h -- C functions of NET/netsession.cpp for other files. */
#ifndef NET_NETSESSION_H
#define NET_NETSESSION_H

#include "MTH/MTH3D.h"

#ifdef __cplusplus
extern "C" {
#endif

struct CAlwaysSlot;
struct HIE_tdstSuperObject_;
void NET_fn_vSetMode(int lMode);
void NET_fn_vSearchGames(char *szText);
int NET_fn_lGetNumberOfGames(void);
void NET_fn_vSetPlayerName(char *szText);
int NET_fn_lJoinGame(int lGame);
int NET_fn_lCreateGame(char *szText1, char *szText2, int lNbPlayers);
int NET_fn_lStopAnnouncingGame(void);
void NET_fn_vSetGameParameter(char *szText1, char *szText2);
int NET_fn_lGetGameParameter(int lGame, char *szName, char *szValue);
int NET_fn_lGetMode(void);
const char *NET_fn_szGetOnlineState(void);      /* netrelay.cpp, for the player; "" without a server */
void NET_fn_vUpdate(void);
void NET_fn_vCloseSession(void);
/* Rayman Arena */
int NET_fn_bIsEveryoneReady(void);
int NET_fn_bIsTimeKnown(void);
void NET_fn_vAskForChangeOfLevel(void);
void NET_fn_vRestartLevel(void);
void NET_fn_vUsePlayerValues(void);
void NET_fn_vSetPlayerValue(int lValue);
int NET_fn_lGetPlayerValue(int lPlayer);
int NET_fn_lGetNumberOfPlayers(void);
void NET_fn_vShareNumbers(void);
void NET_fn_vReportResults(void);
int NET_fn_lGetResultsState(void);

int NET_fn_lGetClientID(void);
int NET_fn_lGetPlayerID(void);
int NET_fn_lNeedDataDescription(struct HIE_tdstSuperObject_ *hPerso);
void NET_fn_vEndDataDescription(struct HIE_tdstSuperObject_ *hPerso);
void NET_fn_vActivateVar(struct HIE_tdstSuperObject_ *hPerso, unsigned char ucVarId, unsigned short uwValue);
void NET_fn_vAddVar(struct HIE_tdstSuperObject_ *hPerso, void *p_vVar);
void *NET_fn_p_vNewDeadReckoning(unsigned char ucVarId, MTH3D_tdstVector *p_stPosition, MTH3D_tdstVector *p_stSpeed, MTH3D_tdstVector *p_stDirection);
void NET_fn_vSetDeadReckoningType(struct HIE_tdstSuperObject_ *hPerso, unsigned char ucVarId, int lValue);
int NET_fn_lGetPersoRole(struct HIE_tdstSuperObject_ *hPerso);
void NET_fn_vDeleteAlways(struct CAlwaysSlot *po_Shared, unsigned int ulRank);
int NET_fn_lWasUpdated(struct HIE_tdstSuperObject_ *hPerso);
int NET_fn_lWasVarUpdated(struct HIE_tdstSuperObject_ *hPerso, int lVarId);
void NET_fn_vTakeOwnership(struct HIE_tdstSuperObject_ *hPerso);
void NET_fn_vGiveUpOwnership(struct HIE_tdstSuperObject_ *hPerso);
int NET_fn_lGetCreationTime(struct HIE_tdstSuperObject_ *hPerso);
int NET_fn_lGetCurrentTime(void);
void NET_fn_vSendChatText(char *szText);
void NET_fn_vInitPerso(struct HIE_tdstSuperObject_ *hPerso, int bAlways);
int NET_fn_lGetSessionState(void);
int NET_fn_lGetAveragePing(void);
char NET_fn_cIsPlayerConnected(unsigned char ucPlayer);
char *NET_fn_szGetPlayerName(unsigned char ucPlayer);
int NET_fn_lGetMaxPlayers(void);
float NET_fn_fGetReceiveRate(void);
char NET_fn_cGetRepeatedPercent(void);
float NET_fn_fGetSendRate(void);
void *NET_fn_p_vMalloc(size_t uiSize);
void NET_fn_vFree(void *p_vMem);

#ifdef __cplusplus
}
#endif

#endif
