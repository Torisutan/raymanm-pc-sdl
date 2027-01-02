#include <SDL3/SDL_stdinc.h>
#include "NET/netonline.hpp"
#include "NET/netgamelan.hpp"
#include "NET/netmatch.hpp"
#include "NET/netrelay.hpp"
extern "C"
{
#include "GAM/Specif/PC/LoadGame.h"
}
#include <stdlib.h>
#include <string.h>

#define M_poLan ((CLanService *)NET_g_poService)

/* 0x0049F030; the name, the players and the end of a game as in Rayman Arena (0x004B7E70) */
void NET_fn_vLanGameFound(char *szHost, char *szGame, char *szName, char *szAddress, unsigned short uwPort, char *szSettings, int iNbPlayers, int, int iNbMaxPlayers, int)
{
    tdNetString oValue;

    if (SDL_strcasecmp(szGame, M_poLan->m_oSessionName.c_str()) != 0)
        return;

    CLanService *po_Lan = M_poLan;
    CLanGame *po_Game = M_poLan->fn_poFindGame(szAddress);

    if (po_Game == NULL)
    {
        for (CNetVector<CLanGame *>::iterator oIt = po_Lan->m_oGames.begin(); oIt != po_Lan->m_oGames.end(); ++oIt)
            if ((*oIt)->m_oHost.compare(szHost) == 0)
                return;                     /* in the list already, with its address in another network */
        po_Game = new CLanGame;
        po_Lan->fn_vAddGame(po_Game);
        po_Game->m_oAddress = szAddress;
    }
    po_Game->m_oHost = szHost;
    po_Game->m_iNbMaxPlayers = iNbMaxPlayers;
    po_Game->m_iNbPlayers = iNbPlayers == 0 ? 1 : iNbPlayers;
    po_Game->m_iPort = uwPort;
    po_Game->m_oName = szName;
    po_Game->m_oParameters = szSettings;
    po_Game->m_ulTimeHeard = NET_fn_ulGetTicks();
    if (po_Game->fn_bGetParameter("Closing", oValue))
        po_Lan->fn_vRemoveGame(po_Game);
}

/* 0x0049F290 */
CLanService::CLanService(void) : m_iPort(0xA028)
{
    char a129_cAddress[129];

    NET_fn_iLanInit(m_iPort);
    NET_fn_vGetOwnAddress(a129_cAddress);
    m_oOwnAddress = a129_cAddress;
    NET_fn_poGetOptions()->fn_vSetAddress(a129_cAddress);
    NET_fn_iLanSetGameFound(NET_fn_vLanGameFound);
    m_bAnnounced = false;
    NET_fn_vStartOnline(a129_cAddress);
}

/* 0x0049F4B0 */
CLanService::~CLanService()
{
    NET_fn_vStopOnline();
    fn_iStopAnnouncing();
    NET_fn_iLanUpdate();
    NET_fn_iLanClose();
    fn_vClear();
}

/* 0x0049F5D0 */
void CLanService::fn_vClear(void)
{
    for (CNetVector<CLanGame *>::iterator oIt = m_oGames.begin(); oIt != m_oGames.end(); ++oIt)
        delete *oIt;
    m_oGames.clear();
    for (CNetVector<tdstGameParameter *>::iterator oIt2 = m_oParameters.begin(); oIt2 != m_oParameters.end(); ++oIt2)
        delete *oIt2;
    m_oParameters.clear();
}

/* the game this machine has opened, as the others see it */
void CLanService::fn_vGetOwnGame(CLanGame *po_Game)
{
    po_Game->m_oName = m_oGameName;
    po_Game->m_iNbMaxPlayers = m_iNbMaxPlayers;
    po_Game->m_iNbPlayers = NET_fn_lGetNumberOfPlayers();
    po_Game->m_oAddress = m_oOwnAddress;
    po_Game->m_oParameters = m_oParametersText;
    po_Game->m_iPort = m_iPort;
}

/* Rayman Arena, 0x004B8690 */
void CLanService::fn_vRemoveGame(CLanGame *po_Game)
{
    for (CNetVector<CLanGame *>::iterator oIt = m_oGames.begin(); oIt != m_oGames.end(); ++oIt)
    {
        if (*oIt == po_Game)
        {
            m_oGames.erase(oIt);
            delete po_Game;
            return;
        }
    }
}

/* 0x0049F730; the players and the old games as in Rayman Arena (0x004B8A50) */
void CLanService::fv_vUpdate(void)
{
    NET_fn_iLanUpdate();
    NET_fn_vUpdateOnline(this);
    if (NET_g_poSession == NULL && !m_oAddresses.empty() && NET_fn_ulGetTicks() - m_ulTimeAsked > 10000)
        fn_vAskAddresses();
    if (m_bAnnounced)
        NET_fn_iLanSetNbPlayers(NET_fn_lGetNumberOfPlayers());

    CLanGame *po_Joined = NET_g_poSession != NULL ? fn_poFindGame(m_oJoined.c_str()) : NULL;

    if (po_Joined != NULL && fn_bIsFar(po_Joined))
        po_Joined->m_iNbPlayers = NET_fn_lGetNumberOfPlayers();     /* Arena starts its level with that many */
    for (CNetVector<CLanGame *>::iterator oIt = m_oGames.begin(); oIt != m_oGames.end(); ++oIt)
    {
        if (NET_fn_ulGetTicks() - (*oIt)->m_ulTimeHeard > 30000 && *oIt != po_Joined)
        {
            fn_vRemoveGame(*oIt);
            break;
        }
    }
}

/* 0x0049F750 */
bool CLanService::fv_bGetEvent(int *, int *, tdNetString *)
{
    return true;
}

/* 0x0049F760 */
int CLanService::fn_iSearchGames(void)
{
    char a256_cAddresses[256] = "";

    GAM_fn_vReadStringInUbiIniFile("LanAddresses", sizeof(a256_cAddresses), a256_cAddresses);
    m_oAddresses = a256_cAddresses;
    fn_vAskAddresses();
    return NET_fn_iLanAskForGames();
}

/* the computers named in the settings: their games are found where no broadcast goes, and need no other way to be joined */
void CLanService::fn_vAskAddresses(void)
{
    char a256_cAddresses[256];

    m_ulTimeAsked = NET_fn_ulGetTicks();
    SDL_strlcpy(a256_cAddresses, m_oAddresses.c_str(), sizeof(a256_cAddresses));
    for (char *szAddress = strtok(a256_cAddresses, ", ;"); szAddress != NULL; szAddress = strtok(NULL, ", ;"))
        NET_fn_iLanAskAddress(szAddress);
}

/* 0x0049F770 */
CLanGame *CLanService::fn_poFindGame(const char *szName)
{
    for (CNetVector<CLanGame *>::iterator oIt = m_oGames.begin(), oEnd = m_oGames.end(); oIt != oEnd; ++oIt)
    {
        if ((*oIt)->m_oAddress.compare(szName) == 0)
            return *oIt;
    }
    return NULL;
}

/* 0x0049F800 */
int CLanService::fn_iStopAnnouncing(void)
{
    int iResult = 0;

    if (m_bAnnounced)
    {
        /* the others take it off their lists */
        NET_fn_iLanSetGame(m_oGameName.c_str(), m_oSessionName.c_str(), (m_oParametersText + "Closing=1|").c_str(), m_iNbMaxPlayers, 0);
        NET_fn_iLanSendGame();
        NET_fn_iLanUpdate();
        iResult = NET_fn_iLanStopAnnouncing();
        if (iResult > 0)
            m_bAnnounced = false;
    }
    return iResult;
}

/* 0x0049F820 */
void CLanService::fn_vAnnounce(char *szText1, char *szText2, int iNbPlayers)
{
    m_oSessionName = szText2;
    m_iNbMaxPlayers = iNbPlayers;
    m_oGameName = szText1;
    NET_fn_iLanStartAnnouncing(szText1, szText2, m_oParametersText.c_str(), iNbPlayers, 0, m_iPort, 10);
}

/* 0x0049F930 */
void CLanService::fn_vSetParameter(char *szName, char *szValue)
{
    if (SDL_strcasecmp(szName, "Name") == 0)
        m_oSessionName = szValue;
    else if (SDL_strcasecmp(szName, "IP") != 0 && SDL_strcasecmp(szName, "Port") != 0 && SDL_strcasecmp(szName, "NbPlayer") != 0)
    {
        if (SDL_strcasecmp(szName, "NbMaxPlayer") == 0)
            m_iNbMaxPlayers = atoi(szValue);
        else
        {
            tdstGameParameter *p_stSetting = fn_p_stFindParameter(szName);

            if (p_stSetting == NULL)
            {
                p_stSetting = new tdstGameParameter;
                p_stSetting->m_oName = szName;
                m_oParameters.push_back(p_stSetting);
            }
            p_stSetting->m_oValue = szValue;
            fn_vSendParameters();
        }
    }
}

/* 0x0049FBA0 */
void CLanService::fn_vSendParameters(void)
{
    m_oParametersText = "";
    for (CNetVector<tdstGameParameter *>::iterator oIt = m_oParameters.begin(); oIt != m_oParameters.end(); ++oIt)
    {
        m_oParametersText += (*oIt)->m_oName.c_str();
        m_oParametersText += "=";
        m_oParametersText += (*oIt)->m_oValue.c_str();
        if (oIt != m_oParameters.end())
            m_oParametersText += "|";
    }
    if (m_bAnnounced)
    {
        NET_fn_iLanSetGame(m_oGameName.c_str(), m_oSessionName.c_str(), m_oParametersText.c_str(), m_iNbMaxPlayers, 0);
        NET_fn_iLanSendGame();
        if (NET_g_poMatchServerPort != NULL)
            NET_g_poMatchServerPort->fn_vSendSettings();
    }
}

/* a game of the server, or of an address in the settings: nothing that its host announces comes here by itself */
bool CLanService::fn_bIsFar(CLanGame *po_Game)
{
    return po_Game->m_iPort == 0 || m_oAddresses.find(po_Game->m_oAddress.c_str()) != tdNetString::npos;
}

/* from the host of the session: what it announces does not reach who is in another network */
void CLanService::fn_vSetJoinedParameters(const char *szParameters)
{
    CLanGame *po_Game = fn_poFindGame(m_oJoined.c_str());

    if (po_Game != NULL)
        po_Game->m_oParameters = szParameters;
}

/* 0x0049FCB0 */
tdstGameParameter *CLanService::fn_p_stFindParameter(const char *szName)
{
    for (CNetVector<tdstGameParameter *>::iterator oIt = m_oParameters.begin(), oEnd = m_oParameters.end(); oIt != oEnd; ++oIt)
    {
        if ((*oIt)->m_oName.compare(szName) == 0)
            return *oIt;
    }
    return NULL;
}

/* 0x0049FD40 */
bool CLanGame::fn_bGetParameter(const char *szName, tdNetString &r_oValue)
{
    char a256_cNumber[256];

    if (!SDL_strcasecmp(szName, "Name"))
    {
        r_oValue = m_oName;
        return true;
    }
    if (!SDL_strcasecmp(szName, "IP"))
    {
        r_oValue = m_oAddress;
        return true;
    }
    if (!SDL_strcasecmp(szName, "Port"))
    {
        sprintf(a256_cNumber, "%d", m_iPort);
        r_oValue.resize(strlen(a256_cNumber) + 1);
        r_oValue = a256_cNumber;
        return true;
    }
    if (!SDL_strcasecmp(szName, "NbPlayer"))
    {
        sprintf(a256_cNumber, "%d", m_iNbPlayers);
        r_oValue.resize(strlen(a256_cNumber) + 1);
        r_oValue = a256_cNumber;
        return true;
    }
    if (!SDL_strcasecmp(szName, "NbMaxPlayer"))
    {
        sprintf(a256_cNumber, "%d", m_iNbMaxPlayers);
        r_oValue.resize(strlen(a256_cNumber) + 1);
        r_oValue = a256_cNumber;
        return true;
    }

    /* Name=Value|Name=Value| */
    int iLength = strlen(szName);

    for (int iPos = 0, iEnd; (iEnd = m_oParameters.find('|', iPos)) != -1; iPos = iEnd + 1)
    {
        if (iPos + iLength < iEnd && !m_oParameters.compare(iPos, iLength, szName) && m_oParameters[iPos + iLength] == '=')
        {
            r_oValue = m_oParameters.substr(iPos + iLength + 1, iEnd - iPos - iLength - 1);
            return true;
        }
    }
    r_oValue = "";
    return false;
}
