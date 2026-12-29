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


static tdstUnknown0049B360 DAT_006275B4(255);
static long                gs_lUnknown;

/* 0x0049CDA0 */
extern "C" void FUN_0049CDA0(void)
{
    FUN_004AE520("RAYMANMP", (int)FUN_004013E0());
}

/* 0x0049CDC0 */
extern "C" void FUN_0049CDC0(void)
{
    gs_lUnknown = 1;
    FUN_0049B380(1);
}

/* 0x0049CDE0 */
extern "C" void FUN_0049CDE0(void)
{
    gs_lUnknown = 0;
    FUN_0049B380(0);
}

/* 0x0049CE00 */
extern "C" long FUN_0049CE00(void)
{
    return gs_lUnknown;
}

/* 0x0049CE10 */
extern "C" void FUN_0049CE10(void)
{
    char szText[1025] = "";
    char szAddress[129] = "";
    char szUnknown[129] = "";
    char szName[16] = "";
    int  iPort = 0;
    int  iUnknown1 = 0;

    while (FUN_004AE5B0(szName, szAddress, &iUnknown1, szUnknown, &iPort, szText) != 1)
        SDL_Delay(100);
    FUN_0049CFD0()->FUN_0049D0E0(1);
    FUN_0049CFD0()->FUN_0049D030(szUnknown);
    FUN_0049CFD0()->FUN_004A5EA0(iPort);
    FUN_0049CFD0()->FUN_0049D0A0(szName);
    if (!FUN_0049CFD0()->FUN_0049D210(0))
    {
        FUN_0049CFD0()->FUN_0049D030(szAddress);
        FUN_0049CFD0()->FUN_004A5EA0(iUnknown1);
        FUN_0049CFD0()->FUN_0049D210(1);
    }
}
