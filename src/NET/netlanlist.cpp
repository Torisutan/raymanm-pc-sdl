#include <SDL3/SDL_stdinc.h>
#include "NET/netonline.hpp"
#include <stdlib.h>
#include <string.h>

#define M_poLan ((CLanService *)NET_g_poService)

/* 0x0049F030 */
void NET_fn_vLanGameFound(char *szSessionName, char *, char *szAddress, unsigned short uwPort, char *szSettings, int iNbPlayers, int, int iNbMaxPlayers, int)
{
    if (SDL_strcasecmp(szSessionName, M_poLan->m_oSessionName.c_str()) != 0)
        return;

    CLanService *po_Lan = M_poLan;
    CLanGame *po_Game = M_poLan->fn_poFindGame(szAddress);

    if (po_Game == NULL)
    {
        po_Game = new CLanGame;
        po_Lan->fn_vAddGame(po_Game);
        po_Game->m_oAddress = szAddress;
    }
    po_Game->m_iNbMaxPlayers = iNbMaxPlayers;
    po_Game->m_iNbPlayers = iNbPlayers;
    po_Game->m_iPort = uwPort;
    po_Game->m_oName = szSessionName;
    po_Game->m_oParameters = szSettings;
}

/* 0x0049F290 */
CLanService::CLanService(void) : m_iPort(0xA028)
{
    char szSessionName[129];

    NET_fn_iLanInit(szSessionName, m_iPort, NULL, NULL);
    m_oOwnAddress = szSessionName;
    NET_fn_poGetOptions()->fn_vSetAddress(szSessionName);
    NET_fn_iLanSetGameFound(NET_fn_vLanGameFound);
    m_bAnnounced = false;
}

/* 0x0049F4B0 */
CLanService::~CLanService()
{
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

/* 0x0049F730 */
void CLanService::fv_vUpdate(void)
{
    NET_fn_iLanUpdate();
}

/* 0x0049F750 */
bool CLanService::fv_bGetEvent(int *, int *, tdNetString *)
{
    return true;
}

/* 0x0049F760 */
int CLanService::fn_iSearchGames(void)
{
    return NET_fn_iLanAskForGames();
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
    }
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

    int iPos = m_oParameters.find_first_of(szName);

    if (iPos != -1)
    {
        int iStart = m_oParameters.find('=', iPos);

        if (iStart != -1)
        {
            int iEnd = m_oParameters.find('|', iStart);

            if (iEnd != -1 && iEnd > iStart)
            {
                r_oValue = m_oParameters.substr(iStart + 1, iEnd - iStart - 1);
                return true;
            }
        }
    }
    r_oValue = "";
    return false;
}
