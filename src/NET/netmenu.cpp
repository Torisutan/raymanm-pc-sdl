#include "NET/netsession.hpp"
#include "NET/netgameapi.hpp"
#include "NET/netgameshareapi.hpp"

extern "C"
{
#include "GAM/GameITF.h"
#include "NET/netmenu.h"
#include <SDL3/SDL.h>
#include "NET/netsession.h"
}


static long                gs_lGameLaunched;

/* 0x0049CDA0 */
extern "C" void NET_fn_vInitLauncher(void)
{
    FUN_004AE520("RAYMANMP", (int)FUN_004013E0());
}

/* 0x0049CDC0 */
extern "C" void NET_fn_vStartLaunchedGame(void)
{
    gs_lGameLaunched = 1;
    NET_fn_vSetMode(1);
}

/* 0x0049CDE0 */
extern "C" void NET_fn_vStopLaunchedGame(void)
{
    gs_lGameLaunched = 0;
    NET_fn_vSetMode(0);
}

/* 0x0049CE00 */
extern "C" long NET_fn_lIsGameLaunched(void)
{
    return gs_lGameLaunched;
}

/* 0x0049CE10 */
extern "C" void NET_fn_vWaitForLauncher(void)
{
    char szText[1025] = "";
    char szAddress[129] = "";
    char szAddress2[129] = "";
    char szName[16] = "";
    int  iPort = 0;
    int  iPort2 = 0;

    while (FUN_004AE5B0(szName, szAddress, &iPort2, szAddress2, &iPort, szText) != 1)
        SDL_Delay(100);
    NET_fn_poGetOptions()->fn_vSetMode(1);
    NET_fn_poGetOptions()->fn_vSetAddress(szAddress2);
    NET_fn_poGetOptions()->fn_vSetPort(iPort);
    NET_fn_poGetOptions()->fn_vSetPlayerName(szName);
    if (!NET_fn_poGetOptions()->fn_bOpenSession(0))
    {
        NET_fn_poGetOptions()->fn_vSetAddress(szAddress);
        NET_fn_poGetOptions()->fn_vSetPort(iPort2);
        NET_fn_poGetOptions()->fn_bOpenSession(1);
    }
}
