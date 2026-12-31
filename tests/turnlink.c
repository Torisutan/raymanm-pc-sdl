/* turnlink.c GROUP INSTANCE PORT [ADDRESS] -- a LAN run of two instances (src/app/regress.c) on two computers. Each computer runs one
 * instance and this program beside it, which takes the other instance's place in the turns there and passes them on over TCP. The one
 * without an ADDRESS waits for the other. The game's own packets go their usual way. Exit code 0: both have ended. */
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET tdhSocket;
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int tdhSocket;
#endif
#include <SDL3/SDL_timer.h>
#include <stdio.h>
#include <stdlib.h>
#include "app/Specif/turns.h"

#define C_ulWait 100000                 /* ms, as REGRESS_C_ulAbsent */

static void fn_vFail(const char *szText)
{
    printf("turnlink: %s\n", szText);
    exit(1);
}

static tdhSocket fn_hConnect(int iPort, const char *szAddress)
{
    struct sockaddr_in stAddress = { 0 };
    tdhSocket          hListen, hSocket;
    int                iOn = 1, i;

#ifdef _WIN32
    WSADATA stData;

    WSAStartup(MAKEWORD(2, 2), &stData);
#endif
    stAddress.sin_family = AF_INET;
    stAddress.sin_port = htons((unsigned short)iPort);
    if (szAddress != NULL)
    {
        stAddress.sin_addr.s_addr = inet_addr(szAddress);
        for (i = 0; ; i++)
        {
            hSocket = socket(AF_INET, SOCK_STREAM, 0);
            if (connect(hSocket, (struct sockaddr *)&stAddress, sizeof(stAddress)) == 0)
                break;
            if (i == 60)
                fn_vFail("nobody answers");
#ifdef _WIN32
            closesocket(hSocket);
#else
            close(hSocket);
#endif
            SDL_Delay(500);
        }
    }
    else
    {
        hListen = socket(AF_INET, SOCK_STREAM, 0);
#ifndef _WIN32
        setsockopt(hListen, SOL_SOCKET, SO_REUSEADDR, &iOn, sizeof(iOn));
#endif
        if (bind(hListen, (struct sockaddr *)&stAddress, sizeof(stAddress)) != 0 || listen(hListen, 1) != 0)
            fn_vFail("the port is not free");
        hSocket = accept(hListen, NULL, NULL);
    }
    setsockopt(hSocket, IPPROTO_TCP, TCP_NODELAY, (const char *)&iOn, sizeof(iOn));
    return hSocket;
}

/* 1: the instance is there, and it is the other's turn; 0: it has ended */
static void fn_vSend(tdhSocket hSocket, char cThere)
{
    if (send(hSocket, &cThere, 1, 0) != 1)
        fn_vFail("the other computer is gone");
}

static int fn_bReceive(tdhSocket hSocket)
{
    char cThere;

    if (recv(hSocket, &cThere, 1, 0) != 1)
        fn_vFail("the other computer is gone");
    return cThere;
}

int main(int argc, char **argv)
{
    SDL_AtomicInt *p_stInTurn;
    tdhSocket      hSocket;
    int            iOwn, iOther, bThere = 1;
    unsigned int   ulWait;

    if (argc < 4)
        fn_vFail("GROUP INSTANCE PORT [ADDRESS]");
    iOwn = atoi(argv[2]);
    iOther = 1 - iOwn;
    p_stInTurn = REGRESS_fn_p_stOpenTurns(strtoul(argv[1], NULL, 10), 2);
    if (p_stInTurn == NULL)
        fn_vFail("no shared memory");
    hSocket = fn_hConnect(atoi(argv[3]), argc > 4 ? argv[4] : NULL);
    printf("turnlink: connected\n");
    fflush(stdout);

    /* the host is there when its game is open: the other instance waits for that */
    if (iOwn == 1)
    {
        fn_bReceive(hSocket);
        SDL_AddAtomicInt(p_stInTurn, 1 << iOther);
    }
    for (ulWait = 0; !(SDL_GetAtomicInt(p_stInTurn) & (1 << iOwn)); ulWait += 5)
    {
        if (ulWait >= C_ulWait)
            fn_vFail("the instance did not come");
        SDL_Delay(5);
    }
    fn_vSend(hSocket, 1);
    if (iOwn == 0)
    {
        fn_bReceive(hSocket);
        SDL_AddAtomicInt(p_stInTurn, 1 << iOther);
    }

    /* instance 0 begins */
    if (iOwn == 1)
    {
        bThere = fn_bReceive(hSocket);
        REGRESS_fn_vGiveTurn(iOwn);
    }
    while (bThere)
    {
        if (!REGRESS_fn_bWaitTurn(iOther, C_ulWait))
            fn_vFail("the turn did not come");
        if (!(SDL_GetAtomicInt(p_stInTurn) & (1 << iOwn)))
        {
            fn_vSend(hSocket, 0);
            break;
        }
        fn_vSend(hSocket, 1);
        bThere = fn_bReceive(hSocket);
        if (!bThere)
            SDL_AddAtomicInt(p_stInTurn, -(1 << iOther));
        REGRESS_fn_vGiveTurn(iOwn);
    }

    /* the instance that ends first keeps its connections until the other has ended too (fn_vWaitForLast in regress.c) */
    if (bThere)
    {
        fn_bReceive(hSocket);
        SDL_AddAtomicInt(p_stInTurn, -(1 << iOther));
    }
    else
    {
        while (SDL_GetAtomicInt(p_stInTurn) & (1 << iOwn))
            SDL_Delay(5);
        fn_vSend(hSocket, 0);
    }
    printf("turnlink: end\n");
    return 0;
}
