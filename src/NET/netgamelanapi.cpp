#include "NET/netgamelan.hpp"
#include <string.h>
#include "NET/netgamesocket.h"

CUnknown004AF1A0 *g_poUnknown006276EC;

/* 0x004AEF20 */
int FUN_004AEF20(char *p_cAddress, unsigned short uwPort, const char *szAddress, const char *szMask)
{
    CUnknown004AF1A0 *po_New;

    FUN_004A3E60(NULL);
    if (uwPort > 0x401)
    {
        if (g_poUnknown006276EC == NULL)
        {
            po_New = new CUnknown004AF1A0;
            g_poUnknown006276EC = po_New;
        }
        g_poUnknown006276EC->FUN_004B0760(uwPort);
        if (g_poUnknown006276EC->FUN_004AF5A0(szAddress, szMask) && g_poUnknown006276EC->FUN_004AF570())
        {
            NET_fn_vPrintDebug("\nLobbyLan library initialised successfully.\nLocal ip: %s\nBroadcast ip: %s:%hd\nNetmask: %s\n", g_poUnknown006276EC->FUN_004B0770(),
                g_poUnknown006276EC->FUN_004B0790(), g_poUnknown006276EC->FUN_004B07B0(), g_poUnknown006276EC->FUN_004B0780());
            strncpy(p_cAddress, g_poUnknown006276EC->FUN_004B0770(), 128);
            return 1;
        }
        NET_fn_vPrintDebug("\nLobbyLan library initialisation failure.\n");
        if (g_poUnknown006276EC != NULL)
        {
            delete g_poUnknown006276EC;
            g_poUnknown006276EC = NULL;
        }
    }
    return 0;
}

/* 0x004AF030 */
int FUN_004AF030(void)
{
    NET_fn_vPrintDebug("\nLobbyLan library uninitialized.\n");
    if (g_poUnknown006276EC != NULL)
    {
        delete g_poUnknown006276EC;
        g_poUnknown006276EC = NULL;
    }
    return 1;
}

/* 0x004AF070 */
int FUN_004AF070(void)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    g_poUnknown006276EC->FUN_004AFD50();
    g_poUnknown006276EC->FUN_004AFF40();
    g_poUnknown006276EC->FUN_004B06A0();
    return 1;
}

/* 0x004AF0A0 */
int FUN_004AF0A0(const char *szUnknown61, const char *szUnknown40, const char *szUnknown106, int iUnknown510, int iUnknown514, unsigned short uwPort, int iInterval)
{
    if (g_poUnknown006276EC != NULL && uwPort > 0x400 && g_poUnknown006276EC->FUN_004B04E0(uwPort, iInterval)
        && g_poUnknown006276EC->FUN_004B05F0(szUnknown61, szUnknown40, szUnknown106, iUnknown510, iUnknown514))
        return 1;
    return 0;
}

/* 0x004AF100 */
int FUN_004AF100(void)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004B0550();
}

/* 0x004AF120 */
int FUN_004AF120(const char *szUnknown61, const char *szUnknown40, const char *szUnknown106, int iUnknown510, int iUnknown514)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004B05F0(szUnknown61, szUnknown40, szUnknown106, iUnknown510, iUnknown514);
}

/* 0x004AF140 */
int FUN_004AF140(void)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004AF700();
}

/* 0x004AF160 */
int FUN_004AF160(tdfnUnknown004B0680 pf_vUnknown)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004B0680(pf_vUnknown);
}

/* 0x004AF180 */
int FUN_004AF180(void)
{
    if (g_poUnknown006276EC == NULL)
        return 0;
    return g_poUnknown006276EC->FUN_004AF900(NULL, 0);
}
