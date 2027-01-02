/* rmserver.c -- list of games and relay for games over the internet (docs/NETWORK.md, "The relay"). Linux.
   cc -O2 -I include -o rmserver tools/server/rmserver.c src/NET/netcrypt.c src/NET/monocypher/monocypher.c
   rmserver --key FILE [--port N] [--bind ADDRESS]: one port, TCP and UDP, IPv6 and IPv4. FILE holds the secret key of this server and is made
   at the first start; nothing else is kept, and no address is written anywhere.

   Both players only connect outwards. All is encrypted between each of them and this server (NET/netcrypt.h): by TCP messages of 2 bytes for
   the size and the sealed data. One message is one line, which makes and lists games; a link is one connection of each side, whose messages
   go to the other, and UDP packets. A UDP packet that is not sealed with the key of its link is never answered. */
#define _GNU_SOURCE
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

#include "NET/netcrypt.h"

#define C_lMaxConnections   1024
#define C_lMaxPerAddress    32
#define C_lMaxGames         200
#define C_lMaxLinks         400
#define C_lMaxJoins         4               /* of one address, until both sides are there */
#define C_lMaxMessage       1400
#define C_lMaxName          96              /* as sent, %XX for what is no letter */
#define C_lMaxSettings      1200
#define C_lMaxOut           (400 * 1024)    /* a whole list of games */
#define C_lMaxLinkOut       (32 * 1024)     /* then the other side is not read any more */
#define C_lTokenSize        16
#define C_lMaxPacket        2048
#define C_lHandshakesPerSecond 50           /* of all: the races must go on */
#define C_lBytesPerSecond   (64 * 1024)     /* of one side of a link, TCP and UDP together */
#define C_lBurst            (256 * 1024)
#define C_lHelloTime        10000
#define C_lSilentTime       90000
#define C_lPartnerTime      30000
#define C_lLinkSilentTime   120000
#define C_lListTime         1000

typedef enum { eStart, eNew, eReady, eHost, eWaiting, eLinked, eEnding } tdeState;

typedef struct tdstLink_ tdstLink;

typedef struct
{
    int             hSocket;
    tdeState        eState;
    char            cEdition;
    unsigned char   a16_ucKey[16];          /* whose connection: an IPv4 address, or a network of IPv6 */
    long long       llHeard, llListed;
    NET_tdstKey     stSend, stReceive;
    unsigned char   a_ucIn[2 + C_lMaxMessage + NET_C_lSealSize + 1];
    int             lIn;
    unsigned char  *p_ucOut;
    int             lOut, lOutSize;
    int             lGame;                  /* of a host */
    tdstLink       *p_stLink;
    int             lSide;
} tdstConnection;

typedef struct
{
    int             bUsed;
    tdstConnection *p_stHost;
    char            a7_cCode[7];
    char            a_cName[C_lMaxName + 1];
    char            a_cSettings[C_lMaxSettings + 1];
    int             lPlayers, lMax;
} tdstGame;

typedef struct
{
    unsigned char           a_ucToken[C_lTokenSize];
    tdstConnection         *p_stConnection;
    unsigned char           a_ucId[NET_C_lPacketIdSize];
    NET_tdstKey             stSend, stReceive;      /* of the packets */
    NET_tdstWindow          stWindow;
    struct sockaddr_in6     stAddress;
    struct in6_addr         stOwn;      /* the one of this computer's addresses it writes to */
    int                     bAddress;
    long long               llBytes, llFilled;      /* what it may still send */
    tdstLink               *p_stLink;
} tdstSide;

struct tdstLink_
{
    int         bUsed, bJoined;
    unsigned char a16_ucKey[16];            /* who asked for it */
    long long   llMade, llHeard;
    tdstSide    a2_stSide[2];
};

static tdstConnection *gs_a_p_stConnections[C_lMaxConnections];
static int             gs_lNbConnections;
static tdstGame        gs_a_stGames[C_lMaxGames];
static tdstLink        gs_a_stLinks[C_lMaxLinks];
static int             gs_hUDP = -1;
static unsigned char   gs_a32_ucSecret[NET_C_lKeySize];
static long long       gs_llHandshakes, gs_llFilled;    /* in thousandths */
static long long       gs_llNow;
static volatile sig_atomic_t gs_bEnd;
static unsigned long   gs_ulGames, gs_ulLinks, gs_ulRefused;

static void fn_vEnd(int lSignal)
{
    (void)lSignal;
    gs_bEnd = 1;
}

static long long fn_llTime(void)
{
    struct timespec st;

    clock_gettime(CLOCK_MONOTONIC, &st);
    return (long long)st.tv_sec * 1000 + st.tv_nsec / 1000000;
}

static void fn_vRandom(void *p_v, size_t ulSize)
{
    if (getrandom(p_v, ulSize, 0) != (ssize_t)ulSize)
    {
        perror("getrandom");
        exit(1);
    }
}

/* ---- connections ---- */

static unsigned char *fn_p_ucGetRoom(tdstConnection *p_st, int lSize)
{
    if (p_st->lOut + lSize > C_lMaxOut)
        return NULL;
    if (p_st->lOut + lSize > p_st->lOutSize)
    {
        int            lNew = p_st->lOut + lSize + 1024;
        unsigned char *p_uc = realloc(p_st->p_ucOut, lNew);

        if (p_uc == NULL)
            return NULL;
        p_st->p_ucOut = p_uc;
        p_st->lOutSize = lNew;
    }
    p_st->lOut += lSize;
    return p_st->p_ucOut + p_st->lOut - lSize;
}

static int fn_bSend(tdstConnection *p_st, const void *p_v, int lSize)
{
    unsigned char *p_uc = fn_p_ucGetRoom(p_st, 2 + lSize + NET_C_lSealSize);

    if (p_uc == NULL)
        return 0;
    p_uc[0] = (unsigned char)((lSize + NET_C_lSealSize) >> 8);
    p_uc[1] = (unsigned char)(lSize + NET_C_lSealSize);
    NET_fn_vSeal(p_st->stSend.a32_ucKey, p_st->stSend.ullNumber++, p_v, lSize, p_uc + 2);
    return 1;
}

static int fn_bSendText(tdstConnection *p_st, const char *szText)
{
    return fn_bSend(p_st, szText, (int)strlen(szText));
}

/* what is waiting still goes out, then it is closed */
static void fn_vFinish(tdstConnection *p_st, const char *szText)
{
    if (szText)
    {
        fn_bSendText(p_st, szText);
        gs_ulRefused++;
    }
    p_st->eState = eEnding;
    p_st->llHeard = gs_llNow;
}

static void fn_vEndLink(tdstLink *p_stLink)
{
    for (int i = 0; i < 2; i++)
    {
        tdstConnection *p_st = p_stLink->a2_stSide[i].p_stConnection;

        if (p_st)
        {
            p_st->p_stLink = NULL;
            fn_vFinish(p_st, NULL);
        }
    }
    memset(p_stLink, 0, sizeof(*p_stLink));
}

static void fn_vClose(int lIndex)
{
    tdstConnection *p_st = gs_a_p_stConnections[lIndex];

    if (p_st->eState == eHost)
        memset(&gs_a_stGames[p_st->lGame], 0, sizeof(tdstGame));
    if (p_st->p_stLink)
    {
        tdstLink *p_stLink = p_st->p_stLink;

        p_stLink->a2_stSide[p_st->lSide].p_stConnection = NULL;
        fn_vEndLink(p_stLink);
    }
    close(p_st->hSocket);
    free(p_st->p_ucOut);
    free(p_st);
    gs_a_p_stConnections[lIndex] = gs_a_p_stConnections[--gs_lNbConnections];
}

static void fn_vAccept(int hListen)
{
    struct sockaddr_in6 stFrom;
    socklen_t           ulSize = sizeof(stFrom);
    int                 hSocket = accept4(hListen, (struct sockaddr *)&stFrom, &ulSize, SOCK_NONBLOCK | SOCK_CLOEXEC);
    int                 bYes = 1, lSame = 0;
    unsigned char       a16_ucKey[16];
    tdstConnection     *p_st;

    if (hSocket < 0)
        return;
    memcpy(a16_ucKey, &stFrom.sin6_addr, 16);
    if (!IN6_IS_ADDR_V4MAPPED(&stFrom.sin6_addr))
        memset(a16_ucKey + 8, 0, 8);
    for (int i = 0; i < gs_lNbConnections; i++)
        lSame += memcmp(gs_a_p_stConnections[i]->a16_ucKey, a16_ucKey, 16) == 0;
    if (gs_lNbConnections == C_lMaxConnections || lSame >= C_lMaxPerAddress || (p_st = calloc(1, sizeof(*p_st))) == NULL)
    {
        gs_ulRefused++;
        close(hSocket);
        return;
    }
    setsockopt(hSocket, IPPROTO_TCP, TCP_NODELAY, &bYes, sizeof(bYes));
    memcpy(p_st->a16_ucKey, a16_ucKey, 16);
    p_st->hSocket = hSocket;
    p_st->llHeard = gs_llNow;
    p_st->llListed = gs_llNow - C_lListTime;
    gs_a_p_stConnections[gs_lNbConnections++] = p_st;
}

/* ---- games ---- */

static void fn_vMakeCode(char *szCode)
{
    static const char s_a32_cLetters[] = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";     /* no I, O, 0, 1 */
    unsigned char     a6_uc[6];
    int               bAgain;

    do
    {
        fn_vRandom(a6_uc, 6);
        for (int i = 0; i < 6; i++)
            szCode[i] = s_a32_cLetters[a6_uc[i] & 31];
        szCode[6] = 0;
        bAgain = 0;
        for (int i = 0; i < C_lMaxGames; i++)
            bAgain |= gs_a_stGames[i].bUsed && strcmp(gs_a_stGames[i].a7_cCode, szCode) == 0;
    } while (bAgain);
}

static int fn_bReadNumber(const char *sz, int lMin, int lMax, int *p_l)
{
    char *p_cEnd;
    long  l = strtol(sz, &p_cEnd, 10);

    if (*sz < '0' || *sz > '9' || *p_cEnd || l < lMin || l > lMax)
        return 0;
    *p_l = (int)l;
    return 1;
}

/* players max settings */
static int fn_bReadGame(tdstGame *p_stGame, char **a_sz)
{
    int lPlayers, lMax;

    if (!fn_bReadNumber(a_sz[0], 1, 16, &lPlayers) || !fn_bReadNumber(a_sz[1], 1, 16, &lMax) || strlen(a_sz[2]) > C_lMaxSettings)
        return 0;
    p_stGame->lPlayers = lPlayers;
    p_stGame->lMax = lMax;
    strcpy(p_stGame->a_cSettings, a_sz[2]);
    return 1;
}

static void fn_vHost(tdstConnection *p_st, char **a_sz)
{
    char a32_c[32];

    for (int i = 0; i < C_lMaxGames; i++)
    {
        tdstGame *p_stGame = &gs_a_stGames[i];

        if (p_stGame->bUsed)
            continue;
        if (strlen(a_sz[1]) > C_lMaxName || !fn_bReadGame(p_stGame, a_sz + 2))
        {
            fn_vFinish(p_st, "ERROR game");
            return;
        }
        fn_vMakeCode(p_stGame->a7_cCode);
        p_stGame->bUsed = 1;
        p_stGame->p_stHost = p_st;
        strcpy(p_stGame->a_cName, a_sz[1]);
        p_st->eState = eHost;
        p_st->lGame = i;
        gs_ulGames++;
        snprintf(a32_c, sizeof(a32_c), "GAME %s", p_stGame->a7_cCode);
        fn_bSendText(p_st, a32_c);
        return;
    }
    fn_vFinish(p_st, "ERROR full");
}

static void fn_vSendGame(tdstConnection *p_st, const tdstGame *p_stGame)
{
    char a_c[C_lMaxName + C_lMaxSettings + 64];

    snprintf(a_c, sizeof(a_c), "GAME %s %s %d %d %s", p_stGame->a7_cCode, p_stGame->a_cName, p_stGame->lPlayers, p_stGame->lMax, p_stGame->a_cSettings);
    fn_bSendText(p_st, a_c);
}

static void fn_vList(tdstConnection *p_st)
{
    if (gs_llNow - p_st->llListed >= C_lListTime && p_st->lOut == 0)
    {
        p_st->llListed = gs_llNow;
        for (int i = 0; i < C_lMaxGames; i++)
            if (gs_a_stGames[i].bUsed && gs_a_stGames[i].p_stHost->cEdition == p_st->cEdition)
                fn_vSendGame(p_st, &gs_a_stGames[i]);
        fn_bSendText(p_st, "END");
    }
    else
        fn_bSendText(p_st, "WAIT");
}

static tdstGame *fn_p_stFindGame(const tdstConnection *p_st, const char *szCode)
{
    for (int i = 0; i < C_lMaxGames; i++)
        if (gs_a_stGames[i].bUsed && strcmp(gs_a_stGames[i].a7_cCode, szCode) == 0 && gs_a_stGames[i].p_stHost->cEdition == p_st->cEdition)
            return &gs_a_stGames[i];
    return NULL;
}

/* ---- links ---- */

static int fn_lWriteHex(char *szOut, const unsigned char *p_uc, int lSize)
{
    for (int i = 0; i < lSize; i++)
        sprintf(szOut + i * 2, "%02x", p_uc[i]);
    return lSize * 2;
}

static void fn_vSendToken(tdstConnection *p_st, const char *szWord, const unsigned char *p_uc)
{
    char a64_c[64];

    fn_lWriteHex(a64_c + sprintf(a64_c, "%s ", szWord), p_uc, C_lTokenSize);
    fn_bSendText(p_st, a64_c);
}

/* the keys of the packets: OK id key-to-the-server key-from-the-server */
static void fn_vSendOK(tdstSide *p_stSide)
{
    char a_c[3 + 2 * NET_C_lPacketIdSize + 1 + 4 * NET_C_lKeySize + 2];
    int  l = sprintf(a_c, "OK ");

    fn_vRandom(p_stSide->a_ucId, NET_C_lPacketIdSize);
    fn_vRandom(p_stSide->stSend.a32_ucKey, NET_C_lKeySize);
    fn_vRandom(p_stSide->stReceive.a32_ucKey, NET_C_lKeySize);
    l += fn_lWriteHex(a_c + l, p_stSide->a_ucId, NET_C_lPacketIdSize);
    a_c[l++] = ' ';
    l += fn_lWriteHex(a_c + l, p_stSide->stReceive.a32_ucKey, NET_C_lKeySize);
    a_c[l++] = ' ';
    fn_lWriteHex(a_c + l, p_stSide->stSend.a32_ucKey, NET_C_lKeySize);
    p_stSide->p_stConnection->eState = eLinked;
    fn_bSendText(p_stSide->p_stConnection, a_c);
}

static void fn_vJoin(tdstConnection *p_st, const char *szCode)
{
    tdstGame *p_stGame = fn_p_stFindGame(p_st, szCode);
    int       lWaiting = 0, lSame = 0;

    if (p_stGame == NULL)
    {
        fn_bSendText(p_st, "NONE");
        return;
    }
    for (int i = 0; i < C_lMaxLinks; i++)
        if (gs_a_stLinks[i].bUsed && !gs_a_stLinks[i].bJoined)
        {
            lWaiting++;
            lSame += memcmp(gs_a_stLinks[i].a16_ucKey, p_st->a16_ucKey, 16) == 0;
        }
    if (lSame >= C_lMaxJoins)
    {
        fn_bSendText(p_st, "NONE");
        return;
    }
    for (int i = 0; i < C_lMaxLinks && lWaiting < C_lMaxLinks / 4; i++)
    {
        tdstLink *p_stLink = &gs_a_stLinks[i];

        if (p_stLink->bUsed)
            continue;
        p_stLink->bUsed = 1;
        memcpy(p_stLink->a16_ucKey, p_st->a16_ucKey, 16);
        p_stLink->llMade = p_stLink->llHeard = gs_llNow;
        for (int j = 0; j < 2; j++)
        {
            fn_vRandom(p_stLink->a2_stSide[j].a_ucToken, C_lTokenSize);
            p_stLink->a2_stSide[j].p_stLink = p_stLink;
            p_stLink->a2_stSide[j].llBytes = C_lBurst;
            p_stLink->a2_stSide[j].llFilled = gs_llNow;
        }
        fn_vSendToken(p_st, "LINK", p_stLink->a2_stSide[0].a_ucToken);
        fn_vSendToken(p_stGame->p_stHost, "PLAYER", p_stLink->a2_stSide[1].a_ucToken);
        return;
    }
    fn_vFinish(p_st, "ERROR full");
}

static tdstSide *fn_p_stFindSide(const unsigned char *p_ucToken)
{
    for (int i = 0; i < C_lMaxLinks; i++)
        if (gs_a_stLinks[i].bUsed)
            for (int j = 0; j < 2; j++)
                if (memcmp(gs_a_stLinks[i].a2_stSide[j].a_ucToken, p_ucToken, C_lTokenSize) == 0)
                    return &gs_a_stLinks[i].a2_stSide[j];
    return NULL;
}

static void fn_vLink(tdstConnection *p_st, const char *szToken)
{
    unsigned char a_ucToken[C_lTokenSize];
    tdstSide     *p_stSide = NULL;
    int           i;

    for (i = 0; i < C_lTokenSize; i++)
    {
        unsigned int ul;

        if (strspn(szToken, "0123456789abcdef") != C_lTokenSize * 2 || szToken[C_lTokenSize * 2] || sscanf(szToken + i * 2, "%2x", &ul) != 1)
            break;
        a_ucToken[i] = (unsigned char)ul;
    }
    if (i == C_lTokenSize)
        p_stSide = fn_p_stFindSide(a_ucToken);
    if (p_stSide == NULL || p_stSide->p_stConnection)
    {
        fn_vFinish(p_st, "ERROR link");
        return;
    }
    p_stSide->p_stConnection = p_st;
    p_st->p_stLink = p_stSide->p_stLink;
    p_st->lSide = p_stSide != &p_st->p_stLink->a2_stSide[0];
    p_st->eState = eWaiting;
    if (p_st->p_stLink->a2_stSide[!p_st->lSide].p_stConnection)
    {
        p_st->p_stLink->bJoined = 1;
        p_st->p_stLink->llHeard = gs_llNow;
        gs_ulLinks++;
        for (i = 0; i < 2; i++)
            fn_vSendOK(&p_st->p_stLink->a2_stSide[i]);
    }
}

static void fn_vFill(tdstSide *p_stSide)
{
    p_stSide->llBytes += (gs_llNow - p_stSide->llFilled) * C_lBytesPerSecond / 1000;
    if (p_stSide->llBytes > C_lBurst)
        p_stSide->llBytes = C_lBurst;
    p_stSide->llFilled = gs_llNow;
}

/* ---- what comes in ---- */

static void fn_vReadLine(tdstConnection *p_st, char *szLine)
{
    char *a_sz[8], *p_cSave = NULL;
    int   lNb = 0;

    for (char *sz = strtok_r(szLine, " ", &p_cSave); sz && lNb < 8; sz = strtok_r(NULL, " ", &p_cSave))
        a_sz[lNb++] = sz;
    if (lNb == 0)
        return;
    if (p_st->eState == eNew && lNb == 2 && strcmp(a_sz[0], "LINK") == 0)
        fn_vLink(p_st, a_sz[1]);
    else if (p_st->eState == eNew && lNb == 2 && strcmp(a_sz[0], "HELLO") == 0 && (strcmp(a_sz[1], "M") == 0 || strcmp(a_sz[1], "A") == 0))
    {
        p_st->cEdition = a_sz[1][0];
        p_st->eState = eReady;
        fn_bSendText(p_st, "OK");
    }
    else if (p_st->eState == eReady && lNb == 5 && strcmp(a_sz[0], "HOST") == 0)
        fn_vHost(p_st, a_sz);
    else if (p_st->eState == eReady && lNb == 1 && strcmp(a_sz[0], "LIST") == 0)
        fn_vList(p_st);
    else if (p_st->eState == eReady && lNb == 2 && strcmp(a_sz[0], "JOIN") == 0)
        fn_vJoin(p_st, a_sz[1]);
    else if (p_st->eState == eHost && lNb == 4 && strcmp(a_sz[0], "UPDATE") == 0 && fn_bReadGame(&gs_a_stGames[p_st->lGame], a_sz + 1))
        ;
    else
    {
        if (p_st->eState == eHost)
            memset(&gs_a_stGames[p_st->lGame], 0, sizeof(tdstGame));
        fn_vFinish(p_st, "ERROR line");
    }
}

static tdstSide *fn_p_stOther(tdstConnection *p_st)
{
    return &p_st->p_stLink->a2_stSide[!p_st->lSide];
}

/* false: no more now, or never */
static int fn_bMayHandshake(void)
{
    gs_llHandshakes += (gs_llNow - gs_llFilled) * C_lHandshakesPerSecond;
    if (gs_llHandshakes > C_lHandshakesPerSecond * 1000)
        gs_llHandshakes = C_lHandshakesPerSecond * 1000;
    gs_llFilled = gs_llNow;
    if (gs_llHandshakes < 1000)
        return 0;
    gs_llHandshakes -= 1000;
    return 1;
}

static int fn_bReadStart(tdstConnection *p_st)
{
    unsigned char  a32_ucRandom[NET_C_lKeySize];
    unsigned char *p_uc;

    if (memcmp(p_st->a_ucIn, NET_C_szOnlineMagic, NET_C_lMagicSize - 1) != 0)
        return 0;
    if (p_st->a_ucIn[NET_C_lMagicSize - 1] != (unsigned char)NET_C_szOnlineMagic[NET_C_lMagicSize - 1])      /* it sees the version here */
    {
        if ((p_uc = fn_p_ucGetRoom(p_st, NET_C_lMagicSize)) == NULL)
            return 0;
        memcpy(p_uc, NET_C_szOnlineMagic, NET_C_lMagicSize);
        fn_vFinish(p_st, NULL);
        return 1;
    }
    if (!fn_bMayHandshake() || (p_uc = fn_p_ucGetRoom(p_st, NET_C_lMagicSize + NET_C_lAnswerSize)) == NULL)
    {
        gs_ulRefused++;
        return 0;
    }
    memcpy(p_uc, NET_C_szOnlineMagic, NET_C_lMagicSize);
    fn_vRandom(a32_ucRandom, NET_C_lKeySize);
    NET_fn_vHandshakeAnswer(gs_a32_ucSecret, a32_ucRandom, p_st->a_ucIn + NET_C_lMagicSize, p_uc + NET_C_lMagicSize, &p_st->stSend, &p_st->stReceive);
    explicit_bzero(a32_ucRandom, NET_C_lKeySize);
    p_st->eState = eNew;
    return 1;
}

/* false: the connection is over */
static int fn_bReadMessage(tdstConnection *p_st, unsigned char *p_uc, int lSize)
{
    tdstLink *p_stLink = p_st->p_stLink;

    switch (p_st->eState)
    {
    case eNew:
    case eReady:
    case eHost:
        for (int i = 0; i < lSize; i++)
            if (p_uc[i] < ' ' || p_uc[i] > '~')
            {
                fn_vFinish(p_st, "ERROR line");
                return 1;
            }
        p_uc[lSize] = 0;
        fn_vReadLine(p_st, (char *)p_uc);
        return 1;
    case eLinked:
        p_stLink->llHeard = gs_llNow;
        p_stLink->a2_stSide[p_st->lSide].llBytes -= lSize;
        return fn_bSend(fn_p_stOther(p_st)->p_stConnection, p_uc, lSize);
    default:                            /* nothing may come before the OK */
        return 0;
    }
}

static int fn_bMayRead(const tdstConnection *p_st)
{
    if (p_st->eState == eLinked)
        return p_st->p_stLink->a2_stSide[p_st->lSide].llBytes > 0 && p_st->p_stLink->a2_stSide[!p_st->lSide].p_stConnection->lOut < C_lMaxLinkOut;
    return p_st->eState != eEnding && p_st->lOut < C_lMaxLinkOut;
}

/* false: the connection is over */
static int fn_bRead(tdstConnection *p_st)
{
    for (int i = 0; i < 16 && fn_bMayRead(p_st); i++)
    {
        int     lWanted = p_st->eState == eStart ? NET_C_lMagicSize + NET_C_lAskSize : p_st->lIn < 2 ? 2 : 2 + (p_st->a_ucIn[0] << 8 | p_st->a_ucIn[1]);
        ssize_t l;

        if (p_st->eState != eStart && p_st->lIn >= 2 && (lWanted < 2 + NET_C_lSealSize || lWanted > 2 + C_lMaxMessage + NET_C_lSealSize))
            return 0;
        l = recv(p_st->hSocket, p_st->a_ucIn + p_st->lIn, lWanted - p_st->lIn, 0);
        if (l < 0)
            return errno == EAGAIN || errno == EINTR;
        if (l == 0)
            return 0;
        p_st->lIn += (int)l;
        if (p_st->lIn < lWanted || (p_st->eState != eStart && lWanted == 2))
            continue;
        p_st->lIn = 0;
        p_st->llHeard = gs_llNow;
        if (p_st->eState == eStart)
        {
            if (!fn_bReadStart(p_st))
                return 0;
        }
        else if (!NET_fn_bOpen(p_st->stReceive.a32_ucKey, p_st->stReceive.ullNumber++, p_st->a_ucIn + 2, lWanted - 2, p_st->a_ucIn + 2)
                 || !fn_bReadMessage(p_st, p_st->a_ucIn + 2, lWanted - 2 - NET_C_lSealSize))
            return 0;
    }
    return 1;
}

static tdstSide *fn_p_stFindPacketSide(const unsigned char *p_ucId)
{
    for (int i = 0; i < C_lMaxLinks; i++)
        if (gs_a_stLinks[i].bJoined)
            for (int j = 0; j < 2; j++)
                if (memcmp(gs_a_stLinks[i].a2_stSide[j].a_ucId, p_ucId, NET_C_lPacketIdSize) == 0)
                    return &gs_a_stLinks[i].a2_stSide[j];
    return NULL;
}

static ssize_t fn_lReceive(void *p_v, size_t ulSize, struct sockaddr_in6 *p_stFrom, struct in6_addr *p_stOwn)
{
    union { struct cmsghdr st; char a_c[256]; } uControl;
    struct iovec    stData = { p_v, ulSize };
    struct msghdr   st = { .msg_name = p_stFrom, .msg_namelen = sizeof(*p_stFrom), .msg_iov = &stData, .msg_iovlen = 1, .msg_control = &uControl, .msg_controllen = sizeof(uControl) };
    ssize_t         l = recvmsg(gs_hUDP, &st, MSG_TRUNC);

    *p_stOwn = in6addr_any;
    if (l >= 0)
        for (struct cmsghdr *p_st = CMSG_FIRSTHDR(&st); p_st != NULL; p_st = CMSG_NXTHDR(&st, p_st))
            if (p_st->cmsg_level == IPPROTO_IPV6 && p_st->cmsg_type == IPV6_PKTINFO)
            {
                struct in6_pktinfo stInfo;

                memcpy(&stInfo, CMSG_DATA(p_st), sizeof(stInfo));
                *p_stOwn = stInfo.ipi6_addr;
            }
    return l;
}

/* from the address the player writes to: a router lets no other answer in */
static void fn_vSendPacket(const tdstSide *p_stSide, void *p_v, size_t ulSize)
{
    union { struct cmsghdr st; char a_c[CMSG_SPACE(sizeof(struct in6_pktinfo))]; } uControl;
    struct in6_pktinfo  stInfo = { .ipi6_addr = p_stSide->stOwn };
    struct sockaddr_in6 stTo = p_stSide->stAddress;
    struct iovec        stData = { p_v, ulSize };
    struct msghdr       st = { .msg_name = &stTo, .msg_namelen = sizeof(stTo), .msg_iov = &stData, .msg_iovlen = 1, .msg_control = &uControl, .msg_controllen = sizeof(uControl) };

    memset(&uControl, 0, sizeof(uControl));
    uControl.st.cmsg_level = IPPROTO_IPV6;
    uControl.st.cmsg_type = IPV6_PKTINFO;
    uControl.st.cmsg_len = CMSG_LEN(sizeof(stInfo));
    memcpy(CMSG_DATA(&uControl.st), &stInfo, sizeof(stInfo));
    sendmsg(gs_hUDP, &st, MSG_DONTWAIT);
}

static void fn_vReadUDP(void)
{
    for (int i = 0; i < 64; i++)
    {
        unsigned char       a_uc[C_lMaxPacket + NET_C_lPacketMore], a_ucData[C_lMaxPacket];
        struct sockaddr_in6 stFrom;
        struct in6_addr     stOwn;
        ssize_t             l = fn_lReceive(a_uc, sizeof(a_uc), &stFrom, &stOwn);
        tdstSide           *p_stSide, *p_stOther;
        int                 lData, bNewest;

        if (l < 0)
            return;
        if (l < NET_C_lPacketMore || l > (ssize_t)sizeof(a_uc) || (p_stSide = fn_p_stFindPacketSide(a_uc)) == NULL)
            continue;
        lData = NET_fn_lOpenPacket(p_stSide->stReceive.a32_ucKey, &p_stSide->stWindow, a_uc, (int)l, a_ucData, &bNewest);
        if (lData < 0)
            continue;
        if (bNewest)
        {
            p_stSide->stAddress = stFrom;
            p_stSide->stOwn = stOwn;
            p_stSide->bAddress = 1;
        }
        p_stSide->p_stLink->llHeard = gs_llNow;
        fn_vFill(p_stSide);
        if (p_stSide->llBytes < l)
            continue;
        p_stSide->llBytes -= l;
        p_stOther = &p_stSide->p_stLink->a2_stSide[p_stSide == &p_stSide->p_stLink->a2_stSide[0]];
        if (lData > 0 && p_stOther->bAddress)       /* an empty one only keeps the way open */
        {
            int lSize = NET_fn_lSealPacket(&p_stOther->stSend, p_stOther->a_ucId, a_ucData, lData, a_uc);

            fn_vSendPacket(p_stOther, a_uc, (size_t)lSize);
        }
    }
}

static int fn_bWrite(tdstConnection *p_st)
{
    ssize_t l = send(p_st->hSocket, p_st->p_ucOut, p_st->lOut, MSG_NOSIGNAL);

    if (l < 0)
        return errno == EAGAIN || errno == EINTR;
    p_st->lOut -= (int)l;
    memmove(p_st->p_ucOut, p_st->p_ucOut + l, p_st->lOut);
    return 1;
}

static int fn_bIsOver(const tdstConnection *p_st)
{
    long long llSilent = gs_llNow - p_st->llHeard;

    switch (p_st->eState)
    {
    case eStart:
    case eNew:
        return llSilent > C_lHelloTime;
    case eReady:
    case eHost:
        return llSilent > C_lSilentTime;
    case eWaiting:
        return gs_llNow - p_st->p_stLink->llMade > C_lPartnerTime;
    case eLinked:
        return gs_llNow - p_st->p_stLink->llHeard > C_lLinkSilentTime;
    default:
        return p_st->lOut == 0 || llSilent > C_lHelloTime;
    }
}

static int fn_hOpen(int lType, const char *szAddress, int lPort)
{
    struct sockaddr_in6 st;
    int                 bYes = 1, bNo = 0;
    int                 hSocket = socket(AF_INET6, lType | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);

    memset(&st, 0, sizeof(st));
    st.sin6_family = AF_INET6;
    st.sin6_port = htons((unsigned short)lPort);
    if (hSocket < 0 || inet_pton(AF_INET6, szAddress, &st.sin6_addr) != 1)
        return -1;
    setsockopt(hSocket, IPPROTO_IPV6, IPV6_V6ONLY, &bNo, sizeof(bNo));
    if (lType == SOCK_DGRAM)
        setsockopt(hSocket, IPPROTO_IPV6, IPV6_RECVPKTINFO, &bYes, sizeof(bYes));
    else
        setsockopt(hSocket, SOL_SOCKET, SO_REUSEADDR, &bYes, sizeof(bYes));
    if (bind(hSocket, (struct sockaddr *)&st, sizeof(st)) != 0 || (lType == SOCK_STREAM && listen(hSocket, 64) != 0))
        return -1;
    return hSocket;
}

/* the secret key of this server, made if there is no file */
static int fn_bReadKey(const char *szFile)
{
    int h = open(szFile, O_RDONLY | O_CLOEXEC);

    if (h >= 0)
    {
        ssize_t l = read(h, gs_a32_ucSecret, NET_C_lKeySize);

        close(h);
        return l == NET_C_lKeySize;
    }
    if (errno != ENOENT || (h = open(szFile, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600)) < 0)
        return 0;
    fn_vRandom(gs_a32_ucSecret, NET_C_lKeySize);
    if (write(h, gs_a32_ucSecret, NET_C_lKeySize) != NET_C_lKeySize || fsync(h) != 0 || close(h) != 0)
    {
        unlink(szFile);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv)
{
    static struct pollfd s_a_st[C_lMaxConnections + 2];
    const char          *szAddress = "::", *szKey = NULL;
    unsigned char        a32_ucPublic[NET_C_lKeySize];
    char                 a_cPublic[NET_C_lKeySize * 2 + 1];
    int                  lPort = 41510, hListen;
    long long            llReport;

    for (int i = 1; i < argc; i += 2)
    {
        if (i + 1 < argc && strcmp(argv[i], "--port") == 0 && fn_bReadNumber(argv[i + 1], 1, 65535, &lPort))
            continue;
        if (i + 1 < argc && strcmp(argv[i], "--bind") == 0)
        {
            szAddress = argv[i + 1];
            continue;
        }
        if (i + 1 < argc && strcmp(argv[i], "--key") == 0)
        {
            szKey = argv[i + 1];
            continue;
        }
        szKey = NULL;
        break;
    }
    if (szKey == NULL)
    {
        fprintf(stderr, "rmserver --key FILE [--port N] [--bind IPV6-ADDRESS, ::ffff:a.b.c.d for IPv4]\n");
        return 2;
    }
    if (!fn_bReadKey(szKey))
    {
        fprintf(stderr, "rmserver: no key in %s\n", szKey);
        return 1;
    }
    NET_fn_vGetPublicKey(a32_ucPublic, gs_a32_ucSecret);
    fn_lWriteHex(a_cPublic, a32_ucPublic, NET_C_lKeySize);
    signal(SIGPIPE, SIG_IGN);
    signal(SIGTERM, fn_vEnd);
    signal(SIGINT, fn_vEnd);
    hListen = fn_hOpen(SOCK_STREAM, szAddress, lPort);
    gs_hUDP = fn_hOpen(SOCK_DGRAM, szAddress, lPort);
    if (hListen < 0 || gs_hUDP < 0)
    {
        perror("rmserver: port");
        return 1;
    }
    setvbuf(stdout, NULL, _IOLBF, 0);
    printf("ready, port %d, key %s\n", lPort, a_cPublic);
    llReport = fn_llTime();
    while (!gs_bEnd)
    {
        int lNb = gs_lNbConnections, lWait = lNb ? 250 : 5000;

        gs_llNow = fn_llTime();
        s_a_st[0] = (struct pollfd){ hListen, POLLIN, 0 };
        s_a_st[1] = (struct pollfd){ gs_hUDP, POLLIN, 0 };
        for (int i = 0; i < lNb; i++)
        {
            tdstConnection *p_st = gs_a_p_stConnections[i];
            short           wEvents = p_st->lOut ? POLLOUT : 0;

            if (p_st->eState == eLinked)
                fn_vFill(&p_st->p_stLink->a2_stSide[p_st->lSide]);
            if (fn_bMayRead(p_st))
                wEvents |= POLLIN;
            if (p_st->eState == eEnding && p_st->lOut == 0)      /* the player learns at once that the other has left */
                lWait = 0;
            s_a_st[i + 2] = (struct pollfd){ p_st->hSocket, wEvents, 0 };
        }
        if (poll(s_a_st, lNb + 2, lWait) < 0)
            continue;
        gs_llNow = fn_llTime();
        if (s_a_st[1].revents)
            fn_vReadUDP();
        for (int i = lNb - 1; i >= 0; i--)      /* from the end: a closed one is replaced by the last */
        {
            tdstConnection *p_st = gs_a_p_stConnections[i];
            short           wEvents = s_a_st[i + 2].revents;
            int             bGood = !(wEvents & (POLLERR | POLLNVAL)) && !((wEvents & POLLHUP) && !(wEvents & POLLIN));

            if (bGood && (wEvents & POLLIN) && p_st->eState != eEnding)
                bGood = fn_bRead(p_st);
            if (bGood && p_st->lOut)
                bGood = fn_bWrite(p_st);
            if (!bGood || fn_bIsOver(p_st))
                fn_vClose(i);
        }
        for (int i = 0; i < C_lMaxLinks; i++)       /* nobody came */
            if (gs_a_stLinks[i].bUsed && !gs_a_stLinks[i].bJoined && gs_llNow - gs_a_stLinks[i].llMade > C_lPartnerTime)
                fn_vEndLink(&gs_a_stLinks[i]);
        if (s_a_st[0].revents)
            fn_vAccept(hListen);
        if (gs_llNow - llReport > 600000)
        {
            llReport = gs_llNow;
            printf("%d connections; since the start %lu games, %lu links, %lu refused\n", gs_lNbConnections, gs_ulGames, gs_ulLinks, gs_ulRefused);
        }
    }
    while (gs_lNbConnections)
        fn_vClose(gs_lNbConnections - 1);
    printf("end: %lu games, %lu links, %lu refused\n", gs_ulGames, gs_ulLinks, gs_ulRefused);
    return 0;
}
