#include "NET/netgamehost.hpp"
#include "NET/netgameconfig.hpp"
#include "NET/netgamelobby.hpp"
#include <stdio.h>
#include <string.h>
#include "NET/netgameplayers.hpp"
#include <iostream>
#include "NET/netgamehostapi.hpp"
#include "NET/netgamesocket.h"

clTraces *NET_g_poTraces = NULL;

/* 0x0055BC50 */
clGameModule::clGameModule(const char *szGame, const char *szName, int iId, const char *szArenaAddress, int iArenaPort, bool bMessages, const char *szConfig, int iIdOffset)
{
    char          szText[4096];
    char          szDBText[1024];
    char          szDBName[256];
    char          szFile[512];
    char          szAddress[129];
    char          szGetInfo[30];
    char          szUpdate[30];
    char          szArg[33];
    char          szSection[33];
    char          szField[33];
    char          szType[33];
    int           iIndex;
    int           iSize;
    int           iType;
    int           iTimeout;
    clStoredProc *po_Proc;
    bool          bArena;

    strcpy(m_a33_cName, szName);
    strcpy(m_a33_cGame, szGame);
    m_bKeepMessages = bMessages;
    m_iIdOffset = iIdOffset;
    m_iArenaId = iId;

    clConfigFile oConfig(szConfig);

    strcpy(szText, "DATABASE");
    oConfig.FUN_005735E0(szText, "Name", "", szDBName, 256);
    oConfig.FUN_005735E0(szText, "IPAddress", "", szAddress, 129);

    int iDBPort = oConfig.FUN_005736E0("DATABASE", "Port", 0);

    oConfig.FUN_005735E0("DATABASE", "UpdateProc", "", szUpdate, 30);
    oConfig.FUN_005735E0("DATABASE", "GetInfoProc", "", szGetInfo, 30);
    NET_fn_vPrintDebug("##################################################################\n");
    NET_fn_vPrintDebug("   GAMEMODULE: %s     Game=%s\n", szName, szGame);
    NET_fn_vPrintDebug("##################################################################\n");
    oConfig.FUN_005735E0("TRACES", "Enable", "no", szText, 4);
    if (strcmp(szText, "yes") == 0)
    {
        oConfig.FUN_005735E0("TRACES", "Directory", ".", m_a128_cDirectory, sizeof(m_a128_cDirectory));

        int iLevel = oConfig.FUN_005736E0("TRACES", "Level", 0);

        oConfig.FUN_005735E0("TRACES", "DisplayScreen", "no", szText, sizeof(szText));
        if (strcmp(szText, "yes") == 0)
            iLevel = -iLevel;
        NET_fn_vPrintDebug("Traces file=%s\n", m_a128_cDirectory);
        sprintf(szFile, "%s/%s.log", m_a128_cDirectory, szName);
        NET_g_poTraces = new clTraces(szFile, iLevel, 0);
    }
    else
        NET_g_poTraces = new clTraces(NULL, 0, 0);
    sprintf(szText, "Name=%s  Game=%s", szName, szGame);
    NET_g_poTraces->fn_bTraceText(0, szName, "", "START_PROCESS", szText);
    iTimeout = oConfig.FUN_005736E0("SYSTEM", "ClientTimeout", 90);
    NET_fn_vPrintDebug("Read timeout %d Default %d\n", iTimeout, 90);
    oConfig.FUN_005735E0("SYSTEM", "ArenaConnected", "yes", szText, 32);
    bArena = strcmp(szText, "yes") == 0;
    oConfig.FUN_005735E0("SYSTEM", "Eternel", "no", szText, 32);
    if (strcmp(szText, "yes") == 0)
        m_iFlags = 4;
    else
        m_iFlags = 0;
    m_uwPort = oConfig.FUN_005736E0("SYSTEM", "PlayerStartPort", 41500);
    if (strcmp(szAddress, "") != 0 && iDBPort > 0)
    {
        NET_fn_vPrintDebug("DB Address: %s\tDB Port:  %d\nDB Update Proc: %s\nDB Get Info Proc: %s\n", szAddress, iDBPort, szUpdate, szGetInfo);
        sprintf(szDBText, "creating DB object name= %s address=%s port=%d", szDBName, szAddress, iDBPort);
        NET_g_poTraces->fn_bTraceText(0, "", "DATABASE", "COMMENTS", szDBText);
        m_poBases = new clBaseList;
        m_poBases->FUN_00562450(szDBName, szAddress, iDBPort, true);
        m_poValues = new CUnknown00560D60(szUpdate, szGetInfo);
        m_poScores = new clScoreList;
        iIndex = 1;
        do
        {
            sprintf(szSection, "FIELD%d", iIndex);
            oConfig.FUN_005735E0(szSection, "Name", "", szField, 33);
            oConfig.FUN_005735E0(szSection, "Type", "LONG", szType, 32);
            iType = 1;
            if (strcmp(szType, "FLOAT") == 0)
                iType = 2;
            if (strcmp(szType, "STRING") == 0)
                iType = 3;
            if (strcmp(szType, "BIN") == 0)
                iType = 4;
            iSize = oConfig.FUN_005736E0(szSection, "Size", 0);
            oConfig.FUN_005735E0(szSection, "Default", "", szText, 4090);
            if (strcmp(szField, "") != 0)
            {
                m_poValues->FUN_00560E30(szField, iType, szText, iSize);
                NET_fn_vPrintDebug("FIELD: %s  Type=%s  Size=%d  Default=%s\n", szField, szType, iSize, szText);
            }
            iIndex++;
        } while (strcmp(szField, "") != 0);
        m_poProcs = new clStoredProcList;
        iIndex = 1;
        do
        {
            sprintf(szSection, "PROC%d", iIndex);
            oConfig.FUN_005735E0(szSection, "Name", "", szField, 33);
            if (strcmp(szField, "") != 0)
            {
                po_Proc = m_poProcs->fn_poAdd(szField);
                NET_fn_vPrintDebug("Stored proc: %d) %s\tArguments: ", iIndex, szField);

                int iArg = 1;

                do
                {
                    iType = 0;
                    sprintf(szArg, "Type%d", iArg);
                    oConfig.FUN_005735E0(szSection, szArg, "", szType, 33);
                    if (strcmp(szType, "") != 0)
                    {
                        if (strcmp(szType, "LONG") == 0)
                            iType = 1;
                        if (strcmp(szType, "FLOAT") == 0)
                            iType = 2;
                        if (strcmp(szType, "STRING") == 0)
                            iType = 3;
                        if (strcmp(szType, "BIN") == 0)
                            iType = 4;
                    }
                    sprintf(szArg, "Size%d", iArg);
                    iSize = oConfig.FUN_005736E0(szSection, szArg, 0);
                    if (iType && iSize)
                    {
                        po_Proc->fn_vAddArg(iType, iSize);
                        NET_fn_vPrintDebug("%s (%d)\t", szType, iSize);
                    }
                    iArg++;
                } while (iType || iSize);
            }
            iIndex++;
        } while (strcmp(szField, "") != 0);
        m_poProcs->fn_vPrint();
    }
    else
    {
        NET_fn_vPrintDebug("No Database required\n");
        m_poValues = NULL;
        m_poBases = NULL;
        m_poScores = NULL;
        m_poProcs = NULL;
    }
    m_poPlayers = new clPlayerList(0x1A, 0, 0, 4, iTimeout);
    m_uwPort = m_poPlayers->fn_uwListen(m_uwPort);
    sprintf(szText, "Port %d reserved for players connections", m_uwPort);
    NET_g_poTraces->fn_bTraceText(0, m_a33_cName, "", "COMMENTS", szText);
    if (bArena)
    {
        FUN_005679E0(m_a33_cName, m_iArenaId, NET_g_poTraces);
        FUN_00567B10(NET_fn_vModuleArenaRefused);
        FUN_00567B30(NET_fn_vModuleArenaLost);
        FUN_00567B50(NET_fn_vModuleExpectPlayer);
        FUN_00567B70(NET_fn_vModuleSetMaster);
        if (!FUN_00567AD0(szArenaAddress, iArenaPort, m_uwPort))
        {
            sprintf(szText, "Connection with arena impossible   Address=%s  Port=%d\n", szArenaAddress, iArenaPort);
            NET_g_poTraces->fn_bTraceText(0, m_a33_cName, "", "COMMENTS", szText);
            FUN_00567A70();
        }
    }
    else
        NET_fn_vPrintDebug("DO NOT NEED CONNECTION ON A ARENA\n");
    strcpy(m_a18_cMaster, "");
    m_uwMaster = 0;
    m_uwNbMax = 0;
    m_uwNb = 0;
    m_iPlayersEnd = 0;
    m_iArenaEnd = 0;
    m_iUnknown130 = 0;
}

/* 0x0055CAF0 */
clGameModule::clGameModule(const char *szGame, const char *szName, const char *szAddress, int iPort, int iTimeout, const char *szLog, int iLevel, bool bMessages, int iIdOffset)
{
    char           szText[4096];
    unsigned short uwPort;

    strcpy(m_a33_cName, szName);
    strcpy(m_a33_cGame, szGame);
    m_bKeepMessages = bMessages;
    m_iIdOffset = iIdOffset;
    m_iArenaId = 0;
    NET_g_poTraces = new clTraces(szLog, iLevel, 0);
    sprintf(szText, "Name=%s  Game=%s", szName, szGame);
    NET_g_poTraces->fn_bTraceText(0, szName, "", "START_PROCESS", szText);
    if (iTimeout < 0)
        iTimeout = 90;
    m_iFlags = 4;
    m_poPlayers = new clPlayerList(0x1A, 0, 0, 4, iTimeout);
    uwPort = iPort;
    m_uwPort = m_poPlayers->fn_uwListen(uwPort);
    sprintf(szText, "Port %d reserved for players connections", m_uwPort);
    NET_g_poTraces->fn_bTraceText(0, m_a33_cName, "", "COMMENTS", szText);
    m_poValues = NULL;
    m_poBases = NULL;
    m_poScores = NULL;
    m_poProcs = NULL;
    strcpy(m_a18_cMaster, "");
    m_uwMaster = 0;
    m_uwNbMax = 0;
    m_uwNb = 0;
    m_iPlayersEnd = 0;
    m_iArenaEnd = 0;
    m_iUnknown130 = 0;
}

/* 0x0055CE10 */
clGameModule::~clGameModule()
{
    if (m_poPlayers)
    {
        delete m_poPlayers;
        m_poPlayers = NULL;
    }
    if (m_poScores)
    {
        delete m_poScores;
        m_poScores = NULL;
    }
    if (m_poValues)
    {
        delete m_poValues;
        m_poValues = NULL;
    }
    if (m_poBases)
    {
        delete m_poBases;
        m_poBases = NULL;
    }
    if (m_poProcs)
    {
        delete m_poProcs;
        m_poProcs = NULL;
    }
    if (NET_g_poTraces)
    {
        delete NET_g_poTraces;
        NET_g_poTraces = NULL;
    }
    FUN_00567A70();
}

/* 0x0055CFE0 */
bool clGameModule::fn_bUpdate(void)
{
    if (FUN_00567AC0() && m_iArenaEnd == 0 && !FUN_00567AF0())
        m_iArenaEnd = time(NULL) + 5;
    fn_bUpdatePlayers();
    fn_bUpdateBases();
    return fn_iCheckEnd() >= 0;
}

/* 0x0055D030 */
void clGameModule::fn_vArenaRefused(unsigned char ucReason, const char *szReason)
{
    char szText[256];

    if (ucReason == 39)
    {
        sprintf(szText, "Connection to arena refused: %s", szReason);
        NET_g_poTraces->fn_bTraceText(0, m_a33_cName, "", "COMMENTS", szText);
        m_iArenaEnd = time(NULL) + 5;
    }
}

/* 0x0055D0A0 */
void clGameModule::fn_vArenaLost(void)
{
    m_iArenaEnd = time(NULL) + 5;
}

/* 0x0055D0C0 */
void clGameModule::fn_vSetMaster(const char *szMaster)
{
    m_uwMaster = 0;
    strcpy(m_a18_cMaster, szMaster);
    if (m_poPlayers->fn_bGetPlayerId(szMaster, &m_uwMaster))
        fn_bSendNewMaster(m_uwMaster);
}

/* 0x0055D110 */
void clGameModule::fn_vExpectPlayer(const char *szName)
{
    m_oExpected.push_back(new clExpectedPlayer(szName));
    m_uwNbMax++;
}

/* 0x0055D1B0 */
bool clGameModule::fn_bIsExpected(const char *szName)
{
    return m_oExpected.fn_bIsExpected(szName);
}

/* 0x0055D1C0 */
int clGameModule::fn_iCheckEnd(void)
{
    if (m_iPlayersEnd > 0 && m_iPlayersEnd < time(NULL))
    {
        NET_g_poTraces->fn_bTraceText(0, m_a33_cName, "", "COMMENTS", "No more players connected");
        return -1;
    }
    if (m_iArenaEnd > 0 && m_iArenaEnd < time(NULL))
    {
        NET_g_poTraces->fn_bTraceText(0, m_a33_cName, "", "COMMENTS", "No more arena connected");
        return -1;
    }
    return 0;
}

/* 0x0055D240 */
bool clGameModule::fn_bAddQuery(clAsyncDBQuery *po_Query)
{
    m_oQueries.push_back(po_Query);
    return true;
}

/* 0x0055D280 */
bool clGameModule::fn_bAddResult(clSimpleResultSet *po_Result)
{
    m_oResults.push_back(po_Result);
    return true;
}
