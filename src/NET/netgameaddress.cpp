#include "NET/netgamelan.hpp"
#include "NET/Specif/Socket.h"
#include <string.h>
#include "NET/netsession.h"

extern char *DAT_006276C8;

/* the address of the sockets, if the options gave none: that of the network. An empty one, or 0.0.0.0 without a network, is all */
void NET_fn_vInitLocalAddress(void)
{
    unsigned long ulAddress = 0;
    unsigned long ulMask;

    if (DAT_006276C8 != NULL)
        return;
    FUN_005542A0(&ulAddress, &ulMask);
    DAT_006276C8 = (char *)NET_fn_p_vMalloc(129);
    strncpy(DAT_006276C8, inet_ntoa(*(struct in_addr *)&ulAddress), 129);
}

/* 0x00554380 */
bool FUN_00554380(char *p_cAddress, char *p_cMask)
{
    unsigned long ulAddress;
    unsigned long ulMask;

    if (FUN_005542A0(&ulAddress, &ulMask))
    {
        strncpy(p_cAddress, inet_ntoa(*(struct in_addr *)&ulAddress), 128);
        strncpy(p_cMask, inet_ntoa(*(struct in_addr *)&ulMask), 128);
        return true;
    }
    strcpy(p_cAddress, "");
    strcpy(p_cMask, "");
    return false;
}

/* 0x00554410 */
bool FUN_00554410(unsigned long ulAddress, unsigned long ulMask, char *p_cBroadcast)
{
    char  a5_a4_cResult[5][4]; /* 1 to 4 are the parts */
    char  a5_a4_cMask[5][4];
    char  a5_a4_cAddress[5][4];
    char  a129_cMask[129];
    char  a129_cAddress[129];
    char *p_cPart;
    int   i;

    strcpy(p_cBroadcast, "");
    ulMask = ~ulMask;
    strncpy(a129_cMask, inet_ntoa(*(struct in_addr *)&ulMask), 128);
    strncpy(a129_cAddress, inet_ntoa(*(struct in_addr *)&ulAddress), 128);
    p_cPart = strtok(a129_cMask, ".");
    strncpy(a5_a4_cMask[0], p_cPart, 4);
    i = 1;
    while (p_cPart != NULL)
    {
        strncpy(a5_a4_cMask[i++], p_cPart, 4);
        p_cPart = strtok(NULL, ".");
    }
    p_cPart = strtok(a129_cAddress, ".");
    strncpy(a5_a4_cAddress[0], p_cPart, 4);
    i = 1;
    while (p_cPart != NULL)
    {
        strncpy(a5_a4_cAddress[i++], p_cPart, 4);
        p_cPart = strtok(NULL, ".");
    }
    for (i = 1; i < 5; i++)
    {
        if (strcmp(a5_a4_cMask[i], "0") == 0)
            strncpy(a5_a4_cResult[i], a5_a4_cAddress[i], 4);
        else
            strncpy(a5_a4_cResult[i], a5_a4_cMask[i], 4);
    }
    for (i = 1; i < 4; i++)
    {
        strncat(p_cBroadcast, a5_a4_cResult[i], 4);
        strncat(p_cBroadcast, ".", 1);
    }
    strncat(p_cBroadcast, "255", 3);
    return true;
}

/* 0x00554580 */
bool FUN_00554580(const char *szAddress, const char *szMask, char *p_cBroadcast)
{
    unsigned long ulAddress;
    unsigned long ulMask;

    ulAddress = inet_addr(szAddress);
    ulMask = inet_addr(szMask);
    if (ulAddress != INADDR_NONE && ulMask != INADDR_NONE)
        return FUN_00554410(ulAddress, ulMask, p_cBroadcast);
    FUN_005542A0(&ulAddress, &ulMask);
    FUN_00554410(ulAddress, ulMask, p_cBroadcast);
    return false;
}
