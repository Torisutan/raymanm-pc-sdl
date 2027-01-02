/* netrelay.cpp -- games over the internet through a server.
   The library knows only addresses of IPv4. Here a thread of its own stands between it and the server: to the game of a host it is a player
   of this computer, to the game of a player a host on this computer. It goes on while a level is loaded and while the library waits. */
#ifdef _WIN32
#define _CRT_RAND_S
#endif
#include <stdlib.h>
#include <SDL3/SDL.h>
#include "NET/netonline.hpp"
#include "NET/netgamelan.hpp"
#include "NET/netcrypt.h"
#include "NET/netrelay.hpp"
#include "NET/netsession.h"
#include "NET/Specif/Socket.h"
#include "app/regress.h"
#include "GAM/Edition.h"
extern "C"
{
#include "GAM/Specif/PC/LoadGame.h"
}
#include <string.h>
#ifdef __APPLE__
#include <sys/random.h>
#endif

#define C_szDefaultPort     "41510"
#define C_lMaxMessage       1400
#define C_lMaxPacket        2048
#define C_lOutSize          (48 * 1024)
#define C_lMaxWaiting       (16 * 1024)     /* then the other side is not read */
#define C_lMaxRelays        8
#define C_lMaxGames         50
#define C_lMaxSettings      1200            /* as sent, %XX for what is no letter */
#define C_lConnectTime      5000
#define C_lListTime         3000
#define C_lUpdateTime       30000
#define C_lRetryTime        10000
#define C_lJoinTime         20000
#define C_lEndTime          2000

typedef enum { E_ls_Closed, E_ls_Connecting, E_ls_Handshake, E_ls_Open } tdeLineState;
typedef enum { E_os_None, E_os_Connecting, E_os_Connected, E_os_NoName, E_os_NoAnswer, E_os_Key, E_os_Version, E_os_Refused } tdeOnlineState;
typedef enum { E_js_None, E_js_Asked, E_js_Waiting, E_js_Ready, E_js_Failed } tdeJoinState;

typedef struct
{
    NET_tdhSocket     hSocket;
    tdeLineState      eState;
    Uint64            ullBegun;
    NET_tdstHandshake stHandshake;
    NET_tdstKey       stSend, stReceive;
    unsigned char     a_ucIn[2 + C_lMaxMessage + NET_C_lSealSize + 1];
    int               lIn;
    unsigned char     a_ucOut[C_lOutSize];
    int               lOut;
} tdstLine;

/* one player of the own game, or the way to the game joined */
typedef struct
{
    bool               bUsed, bHost, bReady;
    char               a33_cToken[33];
    tdstLine           stLine;
    NET_tdhSocket      hListen, hLocal, hLocalUDP, hUDP;
    bool               bConnecting;
    unsigned char      a_ucLocalOut[C_lOutSize];
    int                lLocalOut;
    struct sockaddr_in stGame;              /* where the game's packets come from */
    bool               bGame;
    unsigned char      a8_ucId[NET_C_lPacketIdSize];
    NET_tdstKey        stSend, stReceive;
    NET_tdstWindow     stWindow;
    Uint64             ullReady, ullSent;
} tdstRelay;

typedef struct
{
    char a7_cCode[NET_C_lCodeSize + 1], a33_cName[33], a_cSettings[C_lMaxSettings + 1];
    int  lPlayers, lMax;
} tdstOnlineGame;

typedef struct
{
    SDL_Mutex     *p_stMutex;
    SDL_AtomicInt  stUsers;
    /* fixed from the start */
    char           a256_cServer[256], a8_cPort[8], cEdition;
    struct in_addr stLocal;
    /* of both threads, with the mutex */
    bool           bEnd, bSearch, bHost;
    char           a_cGame[C_lMaxMessage];          /* players max settings */
    char           a100_cName[100];
    int            lGamePort;
    char           a7_cJoin[NET_C_lCodeSize + 1];
    tdeJoinState   eJoin;
    int            lJoinPort;
    tdstOnlineGame a_stGames[C_lMaxGames];
    int            lNbGames;
    bool           bNewGames, bKey, bNewKey;
    unsigned char  a32_ucKey[NET_C_lKeySize];
    tdeOnlineState eState;
    /* of the thread alone */
    struct sockaddr_storage a8_stAddresses[8];
    int            a8_lSizes[8], lNbAddresses, lAddress;
    tdstLine       stLine;
    bool           bHello, bAsked, bHosting, bAskedJoin;
    Uint64         ullNextTry, ullNextList, ullUpdated;
    char           a_cGameSent[C_lMaxMessage];
    tdstOnlineGame a_stReading[C_lMaxGames];
    int            lNbReading;
    tdstRelay      a_stRelays[C_lMaxRelays];
} tdstOnline;

static tdstOnline *gs_p_stOnline;
static char        gs_a_cSetting[400];

/* ---- small things ---- */

static bool fn_bRandom(unsigned char *p_uc, int lSize)
{
#ifdef _WIN32
    for (int i = 0; i < lSize; i++)
    {
        unsigned int ui;

        if (rand_s(&ui) != 0)       /* of the system, for keys */
            return false;
        p_uc[i] = (unsigned char)ui;
    }
    return true;
#elif defined(NINTENDO_WII)
    return false;                   /* has none: no games over the internet */
#else
    return getentropy(p_uc, (size_t)lSize) == 0;
#endif
}

static void fn_vEncode(char *szOut, int lSize, const char *sz)
{
    int l = 0;

    if (*sz == 0)
        szOut[l++] = '-';
    for (; *sz && l + 4 < lSize; sz++)
    {
        if (SDL_isalnum((unsigned char)*sz) || strchr("=|_.,", *sz))
            szOut[l++] = *sz;
        else
            l += SDL_snprintf(szOut + l, 4, "%%%02X", (unsigned char)*sz);
    }
    szOut[l] = 0;
}

static void fn_vDecode(char *szOut, int lSize, const char *sz)
{
    unsigned int ui;
    int          l = 0;

    for (; *sz && l + 1 < lSize && strcmp(sz, "-") != 0; sz++)
    {
        if (*sz == '%' && SDL_isxdigit((unsigned char)sz[1]) && SDL_isxdigit((unsigned char)sz[2]))
        {
            SDL_sscanf(sz + 1, "%2x", &ui);
            sz += 2;
            szOut[l++] = ui < ' ' ? ' ' : (char)ui;
        }
        else
            szOut[l++] = *sz;
    }
    szOut[l] = 0;
}

static bool fn_bReadHex(unsigned char *p_ucOut, int lSize, const char *sz)
{
    unsigned int ui;

    if ((int)strlen(sz) != lSize * 2)
        return false;
    for (int i = 0; i < lSize; i++, sz += 2)
    {
        if (!SDL_isxdigit((unsigned char)sz[0]) || !SDL_isxdigit((unsigned char)sz[1]) || SDL_sscanf(sz, "%2x", &ui) != 1)
            return false;
        p_ucOut[i] = (unsigned char)ui;
    }
    return true;
}

static void fn_vSetState(tdstOnline *p_st, tdeOnlineState eState)
{
    SDL_LockMutex(p_st->p_stMutex);
    p_st->eState = eState;
    SDL_UnlockMutex(p_st->p_stMutex);
}

static void fn_vSetJoin(tdstOnline *p_st, tdeJoinState eJoin, int lPort)
{
    SDL_LockMutex(p_st->p_stMutex);
    if (p_st->eJoin != E_js_None)
    {
        p_st->eJoin = eJoin;
        p_st->lJoinPort = lPort;
    }
    SDL_UnlockMutex(p_st->p_stMutex);
}

static void fn_vCloseSocket(NET_tdhSocket *p_hSocket)
{
    if (*p_hSocket != NET_C_hNoSocket)
        NET_fn_iCloseSocket(*p_hSocket);
    *p_hSocket = NET_C_hNoSocket;
}

static NET_tdhSocket fn_hOpenSocket(int iFamily, int iType)
{
    NET_tdhSocket hSocket = socket(iFamily, iType, 0);
    unsigned int  ulYes = 1;
    int           iYes = 1;

    if (hSocket == NET_C_hNoSocket)
        return hSocket;
    NET_fn_iControlSocket(hSocket, FIONBIO, &ulYes);
    if (iType == SOCK_STREAM)
        setsockopt(hSocket, IPPROTO_TCP, TCP_NODELAY, (const char *)&iYes, sizeof(iYes));
    return hSocket;
}

/* what is waiting goes out; false: the connection is over */
static bool fn_bSendWaiting(NET_tdhSocket hSocket, unsigned char *p_ucOut, int *p_lOut)
{
    int iSent;

    if (*p_lOut == 0)
        return true;
    iSent = (int)send(hSocket, (const char *)p_ucOut, *p_lOut, 0);
    if (iSent < 0)
        return NET_fn_bIsWaiting(NET_fn_iGetSocketError());
    *p_lOut -= iSent;
    memmove(p_ucOut, p_ucOut + iSent, *p_lOut);
    return true;
}

/* ---- a connection to the server ---- */

static void fn_vCloseLine(tdstLine *p_stLine)
{
    fn_vCloseSocket(&p_stLine->hSocket);
    p_stLine->eState = E_ls_Closed;
    p_stLine->lIn = p_stLine->lOut = 0;
}

static bool fn_bConnectLine(tdstOnline *p_st, tdstLine *p_stLine)
{
    struct sockaddr *p_stAddress = (struct sockaddr *)&p_st->a8_stAddresses[p_st->lAddress];

    fn_vCloseLine(p_stLine);
    p_stLine->hSocket = fn_hOpenSocket(p_stAddress->sa_family, SOCK_STREAM);
    if (p_stLine->hSocket == NET_C_hNoSocket)
        return false;
    p_stLine->eState = E_ls_Connecting;
    p_stLine->ullBegun = SDL_GetTicks();
    if (connect(p_stLine->hSocket, p_stAddress, p_st->a8_lSizes[p_st->lAddress]) == 0 || NET_fn_bIsWaiting(NET_fn_iGetSocketError()))
        return true;
    fn_vCloseLine(p_stLine);
    return false;
}

static bool fn_bSendLine(tdstLine *p_stLine, const void *p_v, int lSize)
{
    unsigned char *p_uc = p_stLine->a_ucOut + p_stLine->lOut;

    if (lSize > C_lMaxMessage || p_stLine->lOut + 2 + lSize + NET_C_lSealSize > C_lOutSize)
        return false;
    p_uc[0] = (unsigned char)((lSize + NET_C_lSealSize) >> 8);
    p_uc[1] = (unsigned char)(lSize + NET_C_lSealSize);
    NET_fn_vSeal(p_stLine->stSend.a32_ucKey, p_stLine->stSend.ullNumber++, p_v, lSize, p_uc + 2);
    p_stLine->lOut += 2 + lSize + NET_C_lSealSize;
    return true;
}

static bool fn_bSendText(tdstLine *p_stLine, const char *szText)
{
    return fn_bSendLine(p_stLine, szText, (int)strlen(szText));
}

/* The key of the server at the first contact is kept in the settings; from then on it has to be the same. */
static bool fn_bIsKeyRight(tdstOnline *p_st, const unsigned char *p_ucKey)
{
    bool bRight;

    SDL_LockMutex(p_st->p_stMutex);
    if (!p_st->bKey)
    {
        memcpy(p_st->a32_ucKey, p_ucKey, NET_C_lKeySize);
        p_st->bKey = p_st->bNewKey = true;
    }
    bRight = memcmp(p_st->a32_ucKey, p_ucKey, NET_C_lKeySize) == 0;
    SDL_UnlockMutex(p_st->p_stMutex);
    if (!bRight)
        fn_vSetState(p_st, E_os_Key);
    return bRight;
}

static bool fn_bBeginHandshake(tdstLine *p_stLine)
{
    unsigned char a32_ucRandom[NET_C_lKeySize];
    int           iError = 0;
    socklen_t     iSize = sizeof(iError);

    if (getsockopt(p_stLine->hSocket, SOL_SOCKET, SO_ERROR, (char *)&iError, &iSize) != 0 || iError != 0 || !fn_bRandom(a32_ucRandom, NET_C_lKeySize))
        return false;
    memcpy(p_stLine->a_ucOut, NET_C_szOnlineMagic, NET_C_lMagicSize);
    NET_fn_vHandshakeAsk(&p_stLine->stHandshake, a32_ucRandom, p_stLine->a_ucOut + NET_C_lMagicSize);
    SDL_memset(a32_ucRandom, 0, sizeof(a32_ucRandom));
    p_stLine->lOut = NET_C_lMagicSize + NET_C_lAskSize;
    p_stLine->eState = E_ls_Handshake;
    return true;
}

/* size of a message of the server at p_stLine->a_ucIn + 2; -1: none yet, -2: the connection is over */
static int fn_lReadLine(tdstOnline *p_st, tdstLine *p_stLine)
{
    unsigned char a32_ucKey[NET_C_lKeySize];

    for (;;)
    {
        bool bHandshake = p_stLine->eState == E_ls_Handshake;
        int  lWanted, iRead;

        if (p_stLine->eState != E_ls_Open && !bHandshake)
            return -1;
        if (bHandshake)
            lWanted = p_stLine->lIn < NET_C_lMagicSize ? NET_C_lMagicSize : NET_C_lMagicSize + NET_C_lAnswerSize;
        else
            lWanted = p_stLine->lIn < 2 ? 2 : 2 + (p_stLine->a_ucIn[0] << 8 | p_stLine->a_ucIn[1]);
        if (!bHandshake && p_stLine->lIn >= 2 && (lWanted < 2 + NET_C_lSealSize || lWanted > 2 + C_lMaxMessage + NET_C_lSealSize))
            return -2;
        iRead = (int)recv(p_stLine->hSocket, (char *)p_stLine->a_ucIn + p_stLine->lIn, lWanted - p_stLine->lIn, 0);
        if (iRead < 0)
            return NET_fn_bIsWaiting(NET_fn_iGetSocketError()) ? -1 : -2;
        if (iRead == 0)
            return -2;
        p_stLine->lIn += iRead;
        if (p_stLine->lIn < lWanted)
            continue;
        if (bHandshake)
        {
            if (lWanted == NET_C_lMagicSize)
            {
                if (memcmp(p_stLine->a_ucIn, NET_C_szOnlineMagic, NET_C_lMagicSize) != 0)
                {
                    fn_vSetState(p_st, E_os_Version);
                    return -2;
                }
                continue;
            }
            if (!NET_fn_bHandshakeEnd(&p_stLine->stHandshake, p_stLine->a_ucIn + NET_C_lMagicSize, a32_ucKey, &p_stLine->stSend, &p_stLine->stReceive)
                || !fn_bIsKeyRight(p_st, a32_ucKey))
                return -2;
            p_stLine->eState = E_ls_Open;
            p_stLine->lIn = 0;
        }
        else if (lWanted > 2)
        {
            p_stLine->lIn = 0;
            if (!NET_fn_bOpen(p_stLine->stReceive.a32_ucKey, p_stLine->stReceive.ullNumber++, p_stLine->a_ucIn + 2, lWanted - 2, p_stLine->a_ucIn + 2))
                return -2;
            lWanted -= 2 + NET_C_lSealSize;
            p_stLine->a_ucIn[2 + lWanted] = 0;
            return lWanted;
        }
    }
}

/* ---- the way of one player ---- */

static void fn_vCloseRelay(tdstOnline *p_st, tdstRelay *p_stRelay)
{
    if (!p_stRelay->bHost && !p_stRelay->bReady)
        fn_vSetJoin(p_st, E_js_Failed, 0);
    fn_vCloseLine(&p_stRelay->stLine);
    fn_vCloseSocket(&p_stRelay->hListen);
    fn_vCloseSocket(&p_stRelay->hLocal);
    fn_vCloseSocket(&p_stRelay->hLocalUDP);
    fn_vCloseSocket(&p_stRelay->hUDP);
    p_stRelay->bUsed = false;
}

static void fn_vOpenRelay(tdstOnline *p_st, const char *szToken, bool bHost)
{
    for (int i = 0; i < C_lMaxRelays; i++)
    {
        tdstRelay *p_stRelay = &p_st->a_stRelays[i];

        if (p_stRelay->bUsed)
            continue;
        memset(p_stRelay, 0, sizeof(*p_stRelay));
        p_stRelay->bUsed = true;
        p_stRelay->bHost = bHost;
        p_stRelay->stLine.hSocket = p_stRelay->hListen = p_stRelay->hLocal = p_stRelay->hLocalUDP = p_stRelay->hUDP = NET_C_hNoSocket;
        SDL_strlcpy(p_stRelay->a33_cToken, szToken, sizeof(p_stRelay->a33_cToken));
        if (!fn_bConnectLine(p_st, &p_stRelay->stLine))
            fn_vCloseRelay(p_st, p_stRelay);
        return;
    }
    if (!bHost)
        fn_vSetJoin(p_st, E_js_Failed, 0);
}

static NET_tdhSocket fn_hOpenLocal(tdstOnline *p_st, int iType, int lPort, int *p_lPort)
{
    NET_tdhSocket      hSocket = fn_hOpenSocket(AF_INET, iType);
    struct sockaddr_in stAddress;
    socklen_t          iSize = sizeof(stAddress);

    if (hSocket == NET_C_hNoSocket)
        return hSocket;
    memset(&stAddress, 0, sizeof(stAddress));
    stAddress.sin_family = AF_INET;
    stAddress.sin_addr = p_st->stLocal;
    stAddress.sin_port = htons((unsigned short)lPort);
    if (bind(hSocket, (struct sockaddr *)&stAddress, sizeof(stAddress)) != 0 || getsockname(hSocket, (struct sockaddr *)&stAddress, &iSize) != 0)
        fn_vCloseSocket(&hSocket);
    else if (p_lPort)
        *p_lPort = ntohs(stAddress.sin_port);
    return hSocket;
}

/* the game takes the port after that of TCP for UDP */
static bool fn_bOpenForPlayer(tdstOnline *p_st, tdstRelay *p_stRelay)
{
    int lPort;

    for (int i = 0; i < 50; i++)
    {
        p_stRelay->hListen = fn_hOpenLocal(p_st, SOCK_STREAM, 0, &lPort);
        if (p_stRelay->hListen != NET_C_hNoSocket && lPort < 65535)
        {
            p_stRelay->hLocalUDP = fn_hOpenLocal(p_st, SOCK_DGRAM, lPort + 1, NULL);
            if (p_stRelay->hLocalUDP != NET_C_hNoSocket && listen(p_stRelay->hListen, 1) == 0)
            {
                p_stRelay->bReady = true;
                fn_vSetJoin(p_st, E_js_Ready, lPort);
                return true;
            }
        }
        fn_vCloseSocket(&p_stRelay->hListen);
        fn_vCloseSocket(&p_stRelay->hLocalUDP);
    }
    return false;
}

static bool fn_bOpenForHost(tdstOnline *p_st, tdstRelay *p_stRelay)
{
    struct sockaddr_in stAddress;

    memset(&stAddress, 0, sizeof(stAddress));
    stAddress.sin_family = AF_INET;
    stAddress.sin_addr = p_st->stLocal;
    SDL_LockMutex(p_st->p_stMutex);
    stAddress.sin_port = htons((unsigned short)p_st->lGamePort);
    SDL_UnlockMutex(p_st->p_stMutex);
    p_stRelay->hLocal = fn_hOpenLocal(p_st, SOCK_STREAM, 0, NULL);
    p_stRelay->hLocalUDP = fn_hOpenLocal(p_st, SOCK_DGRAM, 0, NULL);
    if (p_stRelay->hLocal == NET_C_hNoSocket || p_stRelay->hLocalUDP == NET_C_hNoSocket)
        return false;
    if (connect(p_stRelay->hLocal, (struct sockaddr *)&stAddress, sizeof(stAddress)) != 0)
    {
        if (!NET_fn_bIsWaiting(NET_fn_iGetSocketError()))
            return false;
        p_stRelay->bConnecting = true;
    }
    stAddress.sin_port = htons((unsigned short)(ntohs(stAddress.sin_port) + 1));
    p_stRelay->stGame = stAddress;
    p_stRelay->bGame = p_stRelay->bReady = true;
    return true;
}

/* OK id key-to-the-server key-from-the-server */
static bool fn_bBeginRelay(tdstOnline *p_st, tdstRelay *p_stRelay, char *szLine)
{
    char            *a4_sz[4], *p_cNext = NULL;
    struct sockaddr *p_stAddress = (struct sockaddr *)&p_st->a8_stAddresses[p_st->lAddress];
    int              i;

    for (i = 0; i < 4; i++)
    {
        a4_sz[i] = SDL_strtok_r(i == 0 ? szLine : NULL, " ", &p_cNext);
        if (a4_sz[i] == NULL)
            return false;
    }
    if (strcmp(a4_sz[0], "OK") != 0 || !fn_bReadHex(p_stRelay->a8_ucId, NET_C_lPacketIdSize, a4_sz[1])
        || !fn_bReadHex(p_stRelay->stSend.a32_ucKey, NET_C_lKeySize, a4_sz[2]) || !fn_bReadHex(p_stRelay->stReceive.a32_ucKey, NET_C_lKeySize, a4_sz[3]))
        return false;
    p_stRelay->hUDP = fn_hOpenSocket(p_stAddress->sa_family, SOCK_DGRAM);
    if (p_stRelay->hUDP == NET_C_hNoSocket || connect(p_stRelay->hUDP, p_stAddress, p_st->a8_lSizes[p_st->lAddress]) != 0)
        return false;
    p_stRelay->ullReady = SDL_GetTicks();
    return p_stRelay->bHost ? fn_bOpenForHost(p_st, p_stRelay) : fn_bOpenForPlayer(p_st, p_stRelay);
}

static void fn_vSendPacket(tdstRelay *p_stRelay, const void *p_v, int lSize)
{
    unsigned char a_uc[C_lMaxPacket + NET_C_lPacketMore];

    lSize = NET_fn_lSealPacket(&p_stRelay->stSend, p_stRelay->a8_ucId, p_v, lSize, a_uc);
    send(p_stRelay->hUDP, (const char *)a_uc, lSize, 0);
    p_stRelay->ullSent = SDL_GetTicks();
}

static void fn_vMovePackets(tdstOnline *p_st, tdstRelay *p_stRelay)
{
    unsigned char      a_uc[C_lMaxPacket + NET_C_lPacketMore], a_ucData[C_lMaxPacket];
    struct sockaddr_in stFrom;
    socklen_t          iSize;
    int                i, iRead, lData, bNewest;

    for (i = 0; i < 32; i++)
    {
        iSize = sizeof(stFrom);
        iRead = (int)recvfrom(p_stRelay->hLocalUDP, (char *)a_ucData, sizeof(a_ucData), 0, (struct sockaddr *)&stFrom, &iSize);
        if (iRead <= 0)
            break;
        if (stFrom.sin_addr.s_addr != p_st->stLocal.s_addr || (p_stRelay->bHost && stFrom.sin_port != p_stRelay->stGame.sin_port))
            continue;
        p_stRelay->stGame = stFrom;
        p_stRelay->bGame = true;
        fn_vSendPacket(p_stRelay, a_ucData, iRead);
    }
    for (i = 0; i < 32; i++)
    {
        iRead = (int)recv(p_stRelay->hUDP, (char *)a_uc, sizeof(a_uc), 0);
        if (iRead <= 0)
            break;
        if (iRead < NET_C_lPacketMore || memcmp(a_uc, p_stRelay->a8_ucId, NET_C_lPacketIdSize) != 0)
            continue;
        lData = NET_fn_lOpenPacket(p_stRelay->stReceive.a32_ucKey, &p_stRelay->stWindow, a_uc, iRead, a_ucData, &bNewest);
        if (lData > 0 && p_stRelay->bGame)
            sendto(p_stRelay->hLocalUDP, (const char *)a_ucData, lData, 0, (struct sockaddr *)&p_stRelay->stGame, sizeof(p_stRelay->stGame));
    }
    /* keeps the way through the routers open; at the start the first ones may be lost */
    if (SDL_GetTicks() - p_stRelay->ullSent > (SDL_GetTicks() - p_stRelay->ullReady < 5000 ? 500 : 5000))
        fn_vSendPacket(p_stRelay, "", 0);
}

static void fn_vAcceptGame(tdstOnline *p_st, tdstRelay *p_stRelay)
{
    struct sockaddr_in stFrom;
    socklen_t          iSize = sizeof(stFrom);
    unsigned int       ulYes = 1;
    int                iYes = 1;
    NET_tdhSocket      hSocket = accept(p_stRelay->hListen, (struct sockaddr *)&stFrom, &iSize);

    if (hSocket == NET_C_hNoSocket)
        return;
    if (stFrom.sin_addr.s_addr != p_st->stLocal.s_addr)     /* another computer has nothing to do here */
    {
        NET_fn_iCloseSocket(hSocket);
        return;
    }
    NET_fn_iControlSocket(hSocket, FIONBIO, &ulYes);
    setsockopt(hSocket, IPPROTO_TCP, TCP_NODELAY, (const char *)&iYes, sizeof(iYes));
    p_stRelay->hLocal = hSocket;
    fn_vCloseSocket(&p_stRelay->hListen);
}

/* false: it is over */
static bool fn_bUpdateRelay(tdstOnline *p_st, tdstRelay *p_stRelay)
{
    tdstLine     *p_stLine = &p_stRelay->stLine;
    unsigned char a_uc[C_lMaxMessage];
    bool          bWasOpen = p_stLine->eState == E_ls_Open, bEnd = false;
    int           lSize;

    while (p_stRelay->lLocalOut < C_lMaxWaiting && (lSize = fn_lReadLine(p_st, p_stLine)) != -1)
    {
        if (lSize == -2)
        {
            bEnd = true;
            break;
        }
        if (!p_stRelay->bReady)
        {
            if (!fn_bBeginRelay(p_st, p_stRelay, (char *)p_stLine->a_ucIn + 2))
                return false;
            continue;
        }
        memcpy(p_stRelay->a_ucLocalOut + p_stRelay->lLocalOut, p_stLine->a_ucIn + 2, lSize);
        p_stRelay->lLocalOut += lSize;
    }
    if (!bWasOpen && p_stLine->eState == E_ls_Open)
    {
        char a40_c[40];

        SDL_snprintf(a40_c, sizeof(a40_c), "LINK %s", p_stRelay->a33_cToken);
        fn_bSendText(p_stLine, a40_c);
    }
    if (!p_stRelay->bReady)
        return !bEnd && SDL_GetTicks() - p_stLine->ullBegun < C_lJoinTime && fn_bSendWaiting(p_stLine->hSocket, p_stLine->a_ucOut, &p_stLine->lOut);
    fn_vMovePackets(p_st, p_stRelay);
    if (p_stRelay->hListen != NET_C_hNoSocket)
    {
        fn_vAcceptGame(p_st, p_stRelay);
        if (SDL_GetTicks() - p_stRelay->ullReady > C_lJoinTime)
            return false;
    }
    if (p_stRelay->hLocal != NET_C_hNoSocket && !p_stRelay->bConnecting)
    {
        if (!fn_bSendWaiting(p_stRelay->hLocal, p_stRelay->a_ucLocalOut, &p_stRelay->lLocalOut))
            bEnd = true;
        while (!bEnd && p_stLine->lOut < C_lMaxWaiting)
        {
            lSize = (int)recv(p_stRelay->hLocal, (char *)a_uc, sizeof(a_uc), 0);
            if (lSize < 0 && NET_fn_bIsWaiting(NET_fn_iGetSocketError()))
                break;
            if (lSize <= 0)
                bEnd = true;
            else
                fn_bSendLine(p_stLine, a_uc, lSize);
        }
    }
    return fn_bSendWaiting(p_stLine->hSocket, p_stLine->a_ucOut, &p_stLine->lOut) && !bEnd;
}

/* ---- the connection that knows the games ---- */

static void fn_vReadAddresses(tdstOnline *p_st)
{
    struct addrinfo stHint, *p_stFirst, *p_stInfo;

    memset(&stHint, 0, sizeof(stHint));
    stHint.ai_socktype = SOCK_STREAM;
    p_st->lNbAddresses = p_st->lAddress = 0;
    if (getaddrinfo(p_st->a256_cServer, p_st->a8_cPort, &stHint, &p_stFirst) != 0)
        return;
    for (p_stInfo = p_stFirst; p_stInfo != NULL && p_st->lNbAddresses < 8; p_stInfo = p_stInfo->ai_next)
    {
        if (p_stInfo->ai_family != AF_INET && p_stInfo->ai_family != AF_INET6)
            continue;
        memcpy(&p_st->a8_stAddresses[p_st->lNbAddresses], p_stInfo->ai_addr, p_stInfo->ai_addrlen);
        p_st->a8_lSizes[p_st->lNbAddresses++] = (int)p_stInfo->ai_addrlen;
    }
    freeaddrinfo(p_stFirst);
}

static void fn_vLineFailed(tdstOnline *p_st, tdstLine *p_stLine)
{
    bool bUnreached = p_stLine->eState == E_ls_Closed || p_stLine->eState == E_ls_Connecting;

    fn_vCloseLine(p_stLine);
    if (p_st->bAskedJoin)
        fn_vSetJoin(p_st, E_js_Failed, 0);
    p_st->bHello = p_st->bAsked = p_st->bHosting = p_st->bAskedJoin = false;
    p_st->ullNextTry = SDL_GetTicks() + C_lRetryTime;
    if (bUnreached && ++p_st->lAddress < p_st->lNbAddresses)        /* IPv6 and IPv4 */
        p_st->ullNextTry = 0;
    else
    {
        if (p_st->lNbAddresses == 0)
            fn_vSetState(p_st, E_os_NoName);
        else if (p_st->eState == E_os_Connecting || p_st->eState == E_os_Connected)
            fn_vSetState(p_st, bUnreached ? E_os_NoAnswer : E_os_Refused);
        p_st->lNbAddresses = 0;
        fn_vSetJoin(p_st, E_js_Failed, 0);
    }
}

static void fn_vReadGame(tdstOnline *p_st, char **a_sz)
{
    tdstOnlineGame *p_stGame = &p_st->a_stReading[p_st->lNbReading];

    if (p_st->lNbReading == C_lMaxGames || strlen(a_sz[1]) != NET_C_lCodeSize)
        return;
    strcpy(p_stGame->a7_cCode, a_sz[1]);
    fn_vDecode(p_stGame->a33_cName, sizeof(p_stGame->a33_cName), a_sz[2]);
    p_stGame->lPlayers = atoi(a_sz[3]);
    p_stGame->lMax = atoi(a_sz[4]);
    fn_vDecode(p_stGame->a_cSettings, sizeof(p_stGame->a_cSettings), a_sz[5]);
    p_st->lNbReading++;
}

/* false: the server does not want us */
static bool fn_bReadAnswer(tdstOnline *p_st, char *szLine)
{
    char *a6_sz[6], *p_cNext = NULL;
    int   lNb = 0;

    for (char *sz = SDL_strtok_r(szLine, " ", &p_cNext); sz != NULL && lNb < 6; sz = SDL_strtok_r(NULL, " ", &p_cNext))
        a6_sz[lNb++] = sz;
    if (lNb == 1 && strcmp(a6_sz[0], "OK") == 0)
    {
        p_st->bHello = true;
        fn_vSetState(p_st, E_os_Connected);
    }
    else if (lNb == 6 && strcmp(a6_sz[0], "GAME") == 0)
        fn_vReadGame(p_st, a6_sz);
    else if (lNb == 1 && strcmp(a6_sz[0], "END") == 0)
    {
        SDL_LockMutex(p_st->p_stMutex);
        memcpy(p_st->a_stGames, p_st->a_stReading, sizeof(p_st->a_stGames));
        p_st->lNbGames = p_st->lNbReading;
        p_st->bNewGames = true;
        SDL_UnlockMutex(p_st->p_stMutex);
        p_st->lNbReading = 0;
    }
    else if (lNb == 2 && strcmp(a6_sz[0], "LINK") == 0 && p_st->bAskedJoin)
    {
        p_st->bAskedJoin = false;
        fn_vOpenRelay(p_st, a6_sz[1], false);
    }
    else if (lNb == 1 && strcmp(a6_sz[0], "NONE") == 0)
    {
        p_st->bAskedJoin = false;
        fn_vSetJoin(p_st, E_js_Failed, 0);
    }
    else if (lNb == 2 && strcmp(a6_sz[0], "PLAYER") == 0 && p_st->bHosting)
        fn_vOpenRelay(p_st, a6_sz[1], true);
    else if (lNb > 0 && strcmp(a6_sz[0], "ERROR") == 0)
        return false;
    return true;                    /* what a later server says more */
}

/* what the game wants now */
static void fn_vAskServer(tdstOnline *p_st, bool bSearch, bool bHost)
{
    Uint64 ullNow = SDL_GetTicks();
    char   a_c[C_lMaxMessage + 200];

    SDL_LockMutex(p_st->p_stMutex);
    if (bHost && !p_st->bHosting)
    {
        SDL_snprintf(a_c, sizeof(a_c), "HOST %s %s", p_st->a100_cName, p_st->a_cGame);
        fn_bSendText(&p_st->stLine, a_c);
        p_st->bHosting = true;
        p_st->ullUpdated = ullNow;
        strcpy(p_st->a_cGameSent, p_st->a_cGame);
    }
    else if (bHost && (ullNow - p_st->ullUpdated > C_lUpdateTime || strcmp(p_st->a_cGameSent, p_st->a_cGame) != 0))
    {
        SDL_snprintf(a_c, sizeof(a_c), "UPDATE %s", p_st->a_cGame);
        fn_bSendText(&p_st->stLine, a_c);
        p_st->ullUpdated = ullNow;
        strcpy(p_st->a_cGameSent, p_st->a_cGame);
    }
    else if (p_st->eJoin == E_js_Asked)
    {
        SDL_snprintf(a_c, sizeof(a_c), "JOIN %s", p_st->a7_cJoin);
        fn_bSendText(&p_st->stLine, a_c);
        p_st->eJoin = E_js_Waiting;
        p_st->bAskedJoin = true;
    }
    else if (bSearch && !bHost && ullNow >= p_st->ullNextList)
    {
        fn_bSendText(&p_st->stLine, "LIST");
        p_st->lNbReading = 0;
        p_st->ullNextList = ullNow + C_lListTime;
    }
    SDL_UnlockMutex(p_st->p_stMutex);
}

static void fn_vUpdateLine(tdstOnline *p_st)
{
    tdstLine *p_stLine = &p_st->stLine;
    bool      bSearch, bHost, bWanted;
    char      a16_c[16];
    int       lSize;

    SDL_LockMutex(p_st->p_stMutex);
    bHost = p_st->bHost && !p_st->bEnd;
    bSearch = p_st->bSearch && !p_st->bEnd;
    bWanted = bHost || bSearch || (!p_st->bEnd && p_st->eJoin == E_js_Asked) || p_st->bAskedJoin;
    SDL_UnlockMutex(p_st->p_stMutex);
    if (!bWanted || (p_st->bHosting && !bHost))     /* the end of the connection takes the game off the list */
    {
        fn_vCloseLine(p_stLine);
        p_st->bHello = p_st->bAsked = p_st->bHosting = p_st->bAskedJoin = false;
        return;
    }
    if (p_stLine->eState == E_ls_Closed)
    {
        if (SDL_GetTicks() < p_st->ullNextTry)
            return;
        if (p_st->lNbAddresses == 0)
        {
            fn_vSetState(p_st, E_os_Connecting);
            fn_vReadAddresses(p_st);
        }
        p_st->ullNextList = 0;
        if (p_st->lNbAddresses == 0 || !fn_bConnectLine(p_st, p_stLine))
            fn_vLineFailed(p_st, p_stLine);
        return;
    }
    while ((lSize = fn_lReadLine(p_st, p_stLine)) >= 0)
    {
        if (!fn_bReadAnswer(p_st, (char *)p_stLine->a_ucIn + 2))
            lSize = -2;
        if (lSize == -2)
            break;
    }
    if (lSize == -2 || (!p_st->bHello && SDL_GetTicks() - p_stLine->ullBegun > C_lConnectTime))
    {
        fn_vLineFailed(p_st, p_stLine);
        return;
    }
    if (p_stLine->eState == E_ls_Open && !p_st->bAsked)
    {
        SDL_snprintf(a16_c, sizeof(a16_c), "HELLO %c", p_st->cEdition);
        fn_bSendText(p_stLine, a16_c);
        p_st->bAsked = true;
    }
    if (p_st->bHello)
        fn_vAskServer(p_st, bSearch, bHost);
    if (!fn_bSendWaiting(p_stLine->hSocket, p_stLine->a_ucOut, &p_stLine->lOut))
        fn_vLineFailed(p_st, p_stLine);
}

/* ---- the thread ---- */

static void fn_vWatch(NET_tdhSocket hSocket, bool bRead, bool bWrite, fd_set *p_stRead, fd_set *p_stWrite, int *p_iMax)
{
    if (hSocket == NET_C_hNoSocket || (!bRead && !bWrite))
        return;
    if (bRead)
        FD_SET(hSocket, p_stRead);
    if (bWrite)
        FD_SET(hSocket, p_stWrite);
    if ((int)hSocket > *p_iMax)
        *p_iMax = (int)hSocket;
}

/* a connection that is being made; false: it failed */
static bool fn_bCheckConnecting(tdstLine *p_stLine, fd_set *p_stWrite, fd_set *p_stError)
{
    if (p_stLine->eState != E_ls_Connecting)
        return true;
    if (FD_ISSET(p_stLine->hSocket, p_stError) || SDL_GetTicks() - p_stLine->ullBegun > C_lConnectTime)
        return false;
    return !FD_ISSET(p_stLine->hSocket, p_stWrite) || fn_bBeginHandshake(p_stLine);
}

static void fn_vWaitForSockets(tdstOnline *p_st)
{
    fd_set         stRead, stWrite, stError;
    struct timeval stTime = { 0, 20000 };
    tdstLine      *p_stLine = &p_st->stLine;
    int            i, iMax = -1;

    FD_ZERO(&stRead);
    FD_ZERO(&stWrite);
    FD_ZERO(&stError);
    fn_vWatch(p_stLine->hSocket, true, p_stLine->lOut > 0 || p_stLine->eState == E_ls_Connecting, &stRead, &stWrite, &iMax);
    for (i = 0; i < C_lMaxRelays; i++)
    {
        tdstRelay *p_stRelay = &p_st->a_stRelays[i];

        if (!p_stRelay->bUsed)
            continue;
        p_stLine = &p_stRelay->stLine;
        fn_vWatch(p_stLine->hSocket, p_stRelay->lLocalOut < C_lMaxWaiting, p_stLine->lOut > 0 || p_stLine->eState == E_ls_Connecting, &stRead, &stWrite, &iMax);
        fn_vWatch(p_stRelay->hListen, true, false, &stRead, &stWrite, &iMax);
        fn_vWatch(p_stRelay->hLocal, p_stLine->lOut < C_lMaxWaiting, p_stRelay->lLocalOut > 0 || p_stRelay->bConnecting, &stRead, &stWrite, &iMax);
        fn_vWatch(p_stRelay->hLocalUDP, true, false, &stRead, &stWrite, &iMax);
        fn_vWatch(p_stRelay->hUDP, true, false, &stRead, &stWrite, &iMax);
    }
    if (iMax == -1)
    {
        SDL_Delay(20);
        return;
    }
    stError = stWrite;              /* Windows tells there that a connection failed */
    if (select(iMax + 1, &stRead, &stWrite, &stError, &stTime) < 0)
    {
        SDL_Delay(20);
        return;
    }
    if (!fn_bCheckConnecting(&p_st->stLine, &stWrite, &stError))
        fn_vLineFailed(p_st, &p_st->stLine);
    for (i = 0; i < C_lMaxRelays; i++)
    {
        tdstRelay *p_stRelay = &p_st->a_stRelays[i];

        if (!p_stRelay->bUsed)
            continue;
        if (!fn_bCheckConnecting(&p_stRelay->stLine, &stWrite, &stError))
            fn_vCloseRelay(p_st, p_stRelay);
        else if (p_stRelay->bConnecting && FD_ISSET(p_stRelay->hLocal, &stError))
            fn_vCloseRelay(p_st, p_stRelay);
        else if (p_stRelay->bConnecting && FD_ISSET(p_stRelay->hLocal, &stWrite))
            p_stRelay->bConnecting = false;
    }
}

static void fn_vRelease(tdstOnline *p_st)
{
    if (!SDL_AtomicDecRef(&p_st->stUsers))
        return;
    SDL_DestroyMutex(p_st->p_stMutex);
    SDL_free(p_st);
}

static int SDLCALL fn_iOnlineThread(void *p_v)
{
    tdstOnline *p_st = (tdstOnline *)p_v;
    Uint64      ullEnd = 0;
    bool        bEnd, bUsed;

    SDL_SetCurrentThreadPriority(SDL_THREAD_PRIORITY_HIGH);     /* it mostly waits; a packet must not wait for the game */
    NET_fn_bStartSockets();
    do
    {
        fn_vWaitForSockets(p_st);
        fn_vUpdateLine(p_st);
        bUsed = false;
        for (int i = 0; i < C_lMaxRelays; i++)
        {
            tdstRelay *p_stRelay = &p_st->a_stRelays[i];

            if (p_stRelay->bUsed && p_stRelay->stLine.eState != E_ls_Connecting && !fn_bUpdateRelay(p_st, p_stRelay))
                fn_vCloseRelay(p_st, p_stRelay);
            bUsed |= p_stRelay->bUsed;
        }
        SDL_LockMutex(p_st->p_stMutex);
        bEnd = p_st->bEnd;
        SDL_UnlockMutex(p_st->p_stMutex);
        if (bEnd && ullEnd == 0)
            ullEnd = SDL_GetTicks() + C_lEndTime;
    } while (!bEnd || (bUsed && SDL_GetTicks() < ullEnd));      /* the last messages of the game still go out */
    fn_vCloseLine(&p_st->stLine);
    for (int i = 0; i < C_lMaxRelays; i++)
        if (p_st->a_stRelays[i].bUsed)
            fn_vCloseRelay(p_st, &p_st->a_stRelays[i]);
    NET_fn_bStopSockets();
    fn_vRelease(p_st);
    return 0;
}

/* ---- for the game ---- */

/* name, name:port, address of IPv6, [address of IPv6]:port; then the key of the server */
static bool fn_bReadSetting(tdstOnline *p_st)
{
    char  a_c[sizeof(gs_a_cSetting)];
    char *szKey, *szPort, *sz = a_c;

    SDL_strlcpy(a_c, gs_a_cSetting, sizeof(a_c));
    szKey = strchr(a_c, ' ');
    if (szKey != NULL)
    {
        *szKey++ = 0;
        p_st->bKey = fn_bReadHex(p_st->a32_ucKey, NET_C_lKeySize, szKey);
        if (!p_st->bKey)
            return false;
    }
    szPort = strrchr(a_c, ':');
    if (a_c[0] == '[')
    {
        sz++;
        szPort = strchr(a_c, ']');
        if (szPort == NULL)
            return false;
        *szPort++ = 0;
        if (*szPort != ':')
            szPort = NULL;
    }
    else if (szPort != NULL && strchr(a_c, ':') != szPort)
        szPort = NULL;
    if (szPort != NULL)
        *szPort++ = 0;
    SDL_strlcpy(p_st->a256_cServer, sz, sizeof(p_st->a256_cServer));
    SDL_strlcpy(p_st->a8_cPort, szPort != NULL ? szPort : C_szDefaultPort, sizeof(p_st->a8_cPort));
    return p_st->a256_cServer[0] != 0;
}

void NET_fn_vStartOnline(const char *szLocal)
{
    tdstOnline *p_st;
    SDL_Thread *p_stThread;

    NET_fn_vStopOnline();
    gs_a_cSetting[0] = 0;
    GAM_fn_vReadStringInUbiIniFile((char *)"OnlineServer", sizeof(gs_a_cSetting), gs_a_cSetting);
    if (gs_a_cSetting[0] == 0)
        return;
    p_st = (tdstOnline *)SDL_calloc(1, sizeof(tdstOnline));
    if (p_st == NULL)
        return;
    p_st->p_stMutex = SDL_CreateMutex();
    p_st->stLine.hSocket = NET_C_hNoSocket;
    p_st->stLocal.s_addr = inet_addr(szLocal);
    if (p_st->stLocal.s_addr == 0 || p_st->stLocal.s_addr == INADDR_NONE)   /* the game's sockets have all addresses */
        p_st->stLocal.s_addr = htonl(INADDR_LOOPBACK);
    p_st->cEdition = GAM_g_eEdition == GAM_eRaymanArena ? 'A' : 'M';
    SDL_SetAtomicInt(&p_st->stUsers, 2);
    p_st->eState = E_os_Connecting;
    gs_p_stOnline = p_st;
    if (!fn_bReadSetting(p_st))
        p_st->eState = E_os_NoName;
    else if ((p_stThread = SDL_CreateThread(fn_iOnlineThread, "online", p_st)) != NULL)
    {
        SDL_DetachThread(p_stThread);   /* it may hang on a name for long: it ends by itself */
        return;
    }
    fn_vRelease(p_st);                  /* there is no thread */
}

void NET_fn_vStopOnline(void)
{
    if (gs_p_stOnline == NULL)
        return;
    SDL_LockMutex(gs_p_stOnline->p_stMutex);
    gs_p_stOnline->bEnd = true;
    SDL_UnlockMutex(gs_p_stOnline->p_stMutex);
    fn_vRelease(gs_p_stOnline);
    gs_p_stOnline = NULL;
}

/* the games of the server have their code as address and no port */
static void fn_vShowGames(CLanService *po_Lan, tdstOnline *p_st)
{
    unsigned int ui;
    int          i;

    for (i = 0; i < p_st->lNbGames; i++)
    {
        tdstOnlineGame *p_stGame = &p_st->a_stGames[i];

        NET_fn_vLanGameFound(p_stGame->a7_cCode, (char *)po_Lan->m_oSessionName.c_str(), p_stGame->a33_cName, p_stGame->a7_cCode, 0,
                             p_stGame->a_cSettings, p_stGame->lPlayers, 0, p_stGame->lMax, 0);
    }
    for (ui = 0; ui < po_Lan->m_oGames.size();)
    {
        CLanGame *po_Game = po_Lan->m_oGames[ui];

        for (i = 0; i < p_st->lNbGames && po_Game->m_oAddress.compare(p_st->a_stGames[i].a7_cCode) != 0; i++)
            ;
        if (po_Game->m_iPort == 0 && i == p_st->lNbGames)
            po_Lan->fn_vRemoveGame(po_Game);
        else
            ui++;
    }
}

void NET_fn_vUpdateOnline(CLanService *po_Lan)
{
    tdstOnline *p_st = gs_p_stOnline;
    char        a_cSettings[C_lMaxSettings + 1];

    if (p_st == NULL)
        return;
    SDL_LockMutex(p_st->p_stMutex);
    p_st->bSearch = NET_g_poSession == NULL && !po_Lan->m_oSessionName.empty();
    p_st->bHost = po_Lan->m_bAnnounced && NET_g_poSession != NULL;
    if (p_st->bHost)
    {
        fn_vEncode(p_st->a100_cName, sizeof(p_st->a100_cName), po_Lan->m_oGameName.substr(0, 32).c_str());
        fn_vEncode(a_cSettings, sizeof(a_cSettings), po_Lan->m_oParametersText.c_str());
        SDL_snprintf(p_st->a_cGame, sizeof(p_st->a_cGame), "%d %d %s", SDL_clamp(NET_fn_lGetNumberOfPlayers(), 1, 16), SDL_clamp(po_Lan->m_iNbMaxPlayers, 1, 16), a_cSettings);
        p_st->lGamePort = po_Lan->m_iPort;
    }
    if (p_st->bNewGames && p_st->bSearch)
        fn_vShowGames(po_Lan, p_st);
    p_st->bNewGames = false;
    if (p_st->bNewKey)
    {
        int l = (int)strlen(gs_a_cSetting);

        if (l + 2 + NET_C_lKeySize * 2 < (int)sizeof(gs_a_cSetting))
        {
            gs_a_cSetting[l++] = ' ';
            for (int i = 0; i < NET_C_lKeySize; i++)
                SDL_snprintf(gs_a_cSetting + l + i * 2, 3, "%02x", p_st->a32_ucKey[i]);
            GAM_fn_vWriteStringInUbiIniFile((char *)"OnlineServer", gs_a_cSetting);
        }
        p_st->bNewKey = false;
    }
    SDL_UnlockMutex(p_st->p_stMutex);
}

bool NET_fn_bJoinOnline(const char *szCode, char *szAddress, int iSize, int *p_iPort)
{
    tdstOnline  *p_st = gs_p_stOnline;
    Uint64       ullEnd = SDL_GetTicks() + C_lJoinTime;
    tdeJoinState eJoin;

    if (p_st == NULL)
        return false;
    SDL_LockMutex(p_st->p_stMutex);
    SDL_strlcpy(p_st->a7_cJoin, szCode, sizeof(p_st->a7_cJoin));
    p_st->eJoin = E_js_Asked;
    SDL_UnlockMutex(p_st->p_stMutex);
    do
    {
        SDL_Delay(1);
        REGRESS_fn_vWaitForOthers();
        SDL_LockMutex(p_st->p_stMutex);
        eJoin = p_st->eJoin;
        *p_iPort = p_st->lJoinPort;
        SDL_UnlockMutex(p_st->p_stMutex);
    } while (eJoin != E_js_Ready && eJoin != E_js_Failed && SDL_GetTicks() < ullEnd);
    SDL_LockMutex(p_st->p_stMutex);
    p_st->eJoin = E_js_None;
    SDL_UnlockMutex(p_st->p_stMutex);
    SDL_strlcpy(szAddress, inet_ntoa(p_st->stLocal), iSize);
    return eJoin == E_js_Ready;
}

extern "C" const char *NET_fn_szGetOnlineState(void)
{
    static const char *const s_a_szTexts[] = { "", "Connecting to the server ...", "Connected to the server", "Server: name not found",
        "Server: no answer", "Server: its key has changed", "Server: needs another version", "Server: ended the connection" };
    tdeOnlineState eState;

    if (gs_p_stOnline == NULL)
        return "";
    SDL_LockMutex(gs_p_stOnline->p_stMutex);
    eState = gs_p_stOnline->eState;
    SDL_UnlockMutex(gs_p_stOnline->p_stMutex);
    return s_a_szTexts[eState];
}
