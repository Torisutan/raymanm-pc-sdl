#include "NET/netgameshare.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "NET/netgameshareapi.hpp"

clShare *gs_poShare;

/* 0x004AE520 */
int NET_fn_iShareInit(const char *szName, int iUnknown98)
{
    char              a1024_cText[1024];
    clShare *po_New;

    if (gs_poShare == NULL)
    {
        po_New = new clShare(szName, iUnknown98);
        gs_poShare = po_New;
    }
    if (gs_poShare->fn_iGetMessage(1, szName, a1024_cText, 1024, FALSE))
        return -3;
    gs_poShare->fn_iAddMessage(1, "", "");
    return 1;
}

/* 0x004AE5B0 */
int NET_fn_iShareGetGame(char *p_cAddress, char *p_cUnknown1, int *p_iUnknown2, char *p_cUnknown3, int *p_iUnknown4, char *p_cUnknown5)
{
    char  a1024_cText[1024];
    char *p_cPart;

    if (!gs_poShare->fn_iGetMessage(1, "GSClient", a1024_cText, 1024, FALSE))
        return -2;
    if (!gs_poShare->fn_iGetMessage(2, "GSClient", a1024_cText, 1024, TRUE))
        return 0;
    p_cPart = strtok(a1024_cText, "@");
    strncpy(p_cAddress, p_cPart, 16);
    p_cPart = strtok(NULL, "@");
    if (strcmp(p_cPart, "0") == 0)
        strncpy(p_cUnknown1, p_cPart, 129);
    else
        strncpy(p_cUnknown1, p_cPart, 129);
    *p_iUnknown2 = atoi(strtok(NULL, "@"));
    p_cPart = strtok(NULL, "@");
    strncpy(p_cUnknown3, p_cPart, 129);
    *p_iUnknown4 = atoi(strtok(NULL, "@"));
    p_cPart = strtok(NULL, "@");
    if (p_cPart != NULL)
        strncpy(p_cUnknown5, p_cPart, 1025);
    else
        strcpy(p_cUnknown5, "");
    return 1;
}

/* 0x004AE720 */
int NET_fn_iShareGameEnded(void)
{
    char a1024_cText[1024];

    sprintf(a1024_cText, "%s@%d@%s", "0.0.0.0", 0, "none");
    gs_poShare->fn_iAddMessage(3, "GSClient", a1024_cText);
    return 1;
}
