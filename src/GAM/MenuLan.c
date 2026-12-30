/* The LAN entry of Rayman M's front end, whose scripts have none. It uses the calls, windows and pictures of the scripts of the
 * front end's own pages (docs/NETWORK.md). Rayman Arena has its LAN menu in its data. */
#include "AI.h"
#include "GAM.h"
#include "GLI.h"
#include "AGO/AGO_pub.h"
#include "AGO/AGO.h"
#include "AI/DsgMem.h"
#include "GAM/Edition.h"
#include "GAM/GamSave2.h"
#include "GAM/Micros.h"
#include "GAM/MenuLan.h"
#include "GAM/ObjType.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "GLI/mater_st.h"
#include "GLI/Specif/textu_st.h"
#include "GLI/Tex.h"
#include "FON/fontext.h"
#include "INO/INO.h"
#include "INO/Specif/PC_INO.h"
#include "IPT/IPT_Main.h"
#include "NET/netsession.h"
#include "ORB/ORBApi.h"
#include "SND/sound3D.h"
#include "SND/snd3d.h"
#include "SND/sndbank.h"
#include "app/regress.h"
#include <SDL3/SDL_stdinc.h>
#include <stdlib.h>
#include <string.h>

#define C_lMainPage         2       /* numbers of the scripts of MenuBin */
#define C_ucBuilderButton   30      /* variables of FRA_Menu_Target_I1: the button chosen; the page waits for a window; so does the disc */
#define C_ucBuilderWait     42
#define C_ucBuilderWindow   43
#define C_ucControlsConfirm 18      /* variables of PAO_MultiControl_I1 */
#define C_ucControlsBack    30
#define C_ucPointerX        0       /* variables of FRA_MouseController_I1, in hundredths of the screen */
#define C_ucPointerY        1

/* variables of XTE_Waitress_I1, which starts a level with them: "go", the game, people and computer players, those of a race, the level,
 * and for each player character, costume, device and colour */
#define C_ucLaunchGo        171
#define C_ucLaunchGame      32
#define C_ucLaunchMulti     33      /* 0: for one player, always three laps */
#define C_ucLaunchPeople    22
#define C_ucLaunchComputers 23
#define C_ucLaunchMode      12
#define C_ucLaunchLaps      13
#define C_ucLaunchBonus     14
#define C_ucLaunchKillTime  15
#define C_ucLaunchLevel     35
#define C_ucLaunchCharacter 24
#define C_ucLaunchCostume   25
#define C_ucLaunchDevice    26
#define C_ucLaunchColour    27

#define C_lGameRace         1
#define C_lModeNetwork      6       /* itribe_gamemode */
#define C_lNoDevice         5

#define C_lSoundMove        62      /* sound events of the front end's windows */
#define C_lSoundConfirm     54
#define C_lSoundBack        59

#define C_lLanButtonSet     1100    /* own numbers, free there */
#define C_lLanButton        1101
#define C_lLanWindow        1102
#define C_iFirstText        161
#define C_iLineIcon         199
#define C_iMaxLines         12

#define C_xLeft             55.0f   /* the window, in hundredths of the screen */
#define C_xTop              15.0f
#define C_xRight            96.0f
#define C_xBottom           83.0f
#define C_xFirstLine        22.0f
#define C_xLineHeight       5.0f
#define C_xTextHeight       4.5f    /* a text hangs that much higher than its position says */

#define C_ucKeyEscape       0x01
#define C_ucKeyUp           0xC8
#define C_ucKeyDown         0xD0

#define C_lSessionRuns      3
#define C_lMaxPlayers       4
#define C_lMaxLaps          5       /* 1, 3 or 5 as in the front end */
#define C_szDefaultName     "Rayman"

typedef enum tdeLanPage_
{
    E_lp_Closed,
    E_lp_List,          /* name, address, the games found */
    E_lp_Create,        /* settings of an own game */
    E_lp_Wait,          /* in a session, until all players are there */
    E_lp_Start          /* the race loads */
} tdeLanPage;

typedef enum tdeLanLine_
{
    E_ll_Text,          /* cannot be chosen */
    E_ll_PlayerName,
    E_ll_Character,
    E_ll_Address,
    E_ll_GameName,
    E_ll_NbPlayers,
    E_ll_Level,
    E_ll_NbLaps,
    E_ll_ToCreate,
    E_ll_Create,
    E_ll_Game
} tdeLanLine;

typedef struct tdstLanLine_
{
    tdeLanLine eLine;
    long       lGame;
    char       a80_cText[80];
    char       a100_cShown[100];    /* with the colour in front */
} tdstLanLine;

typedef struct tdstLanLevel_
{
    char *szName;
    long  lNumber;      /* in the front end */
    long  lText;
} tdstLanLevel;

typedef struct tdstLanCharacter_
{
    long          lText;
    unsigned char bCostumes;
} tdstLanCharacter;

static const tdstLanLevel gs_a_stLevel[] =
{
    { "crypt1", 21, 87 }, { "crypt2", 23, 89 }, { "crypt3", 25, 91 }, { "lagoon1", 28, 94 }, { "lagoon2", 30, 96 }, { "lagoon3", 32, 98 },
    { "pirate1", 33, 99 }, { "pirate2", 35, 101 }, { "pirate3", 37, 103 }, { "factory1", 40, 106 }, { "factory2", 42, 108 }, { "factory3", 44, 110 }
};
static const tdstLanCharacter gs_a_stCharacter[] = { { 78, 0 }, { 86, 1 }, { 80, 0 }, { 81, 1 }, { 79, 1 }, { 82, 0 }, { 83, 0 }, { 84, 1 } };

#define C_iNbLevels     ((int)(sizeof(gs_a_stLevel) / sizeof(gs_a_stLevel[0])))
#define C_iNbCharacters ((int)(sizeof(gs_a_stCharacter) / sizeof(gs_a_stCharacter[0])))

static struct GLI_tdstMaterial_ gs_stIcon, gs_stLineIcon;
static tdstEngineObject        *gs_p_stBuilder, *gs_p_stControls, *gs_p_stPointer, *gs_p_stLauncher;

static tdeLanPage  gs_ePage;
static tdstLanLine gs_a_stLine[C_iMaxLines];
static int         gs_iNbLines, gs_iLine;
static char       *gs_szTyped;                  /* the text the keys go to, NULL: none */
static long        gs_lTypedSize;
static char        gs_a17_cPlayer[17], gs_a17_cGame[17], gs_a40_cAddress[40];
static long        gs_lNbPlayers = 2, gs_lNbLaps = 3;
static unsigned char gs_bRace;                          /* a race was started from here and the front end is not back yet */
static int         gs_iLevel, gs_iCharacter;
static float       gs_xPointerY;
static int         gs_iNbLinesSeen;     /* by the pointer */

static tdstEngineObject *fn_p_stFindActor(const char *szName)
{
    HIE_tdxHandleToSuperObject hChild;
    tdstEngineObject          *p_stActor;
    char                      *szActor;
    long                       i;

    HIE_M_ForEachChildOf(gp_stDynamicWorld, hChild, i)
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
            continue;
        p_stActor = (tdstEngineObject *)HIE_fn_hGetSuperObjectObject(hChild);
        szActor = fn_szFindPersonalTypeNameOfPersonalType(M_ObjectGetPersonalType(p_stActor));
        if (szActor != NULL && strcmp(szActor, szName) == 0)
            return p_stActor;
    }
    return NULL;
}

static double fn_xGetVariable(tdstEngineObject *p_stActor, unsigned char ucVariable)
{
    tdstGetSetParam stValue;

    fn_ucGetDsgVar(ucVariable, 0, p_stActor->h_Brain->p_stMind, &stValue);
    return stValue.eType == E_vt_Float ? stValue.uParam.xValue : (double)stValue.uParam.lValue;
}

static void fn_vSetElement(tdstEngineObject *p_stActor, unsigned char ucVariable, int iIndex, long lValue)
{
    tdstGetSetParam stValue;

    stValue.eType = E_vt_Integer;
    stValue.uParam.lValue = lValue;
    fn_ucSetDsgVar(ucVariable, (unsigned char)iIndex, p_stActor->h_Brain->p_stMind, &stValue);
}

static void fn_vSetVariable(tdstEngineObject *p_stActor, unsigned char ucVariable, long lValue)
{
    fn_vSetElement(p_stActor, ucVariable, 0, lValue);
}

static void fn_vPlaySound(long lEvent)
{
    SND_tduRefEvt uEvent;

    uEvent.pstPtr = SND_fn_pstGetBlockEventFromId(lEvent);
    if (uEvent.pstPtr == NULL)
        return;
    SND_fn_s32SendRequestSemaphoreSound(-3, -1, -1, g_lSoundObjectTypeMenu, uEvent, 0, 0);
}

static unsigned char fn_bMakeIcon(struct GLI_tdstMaterial_ *p_stIcon, char *szTexture)
{
    struct GLI_tdstMaterial_ *p_stModel = (struct GLI_tdstMaterial_ *)ORB_fn_hButtonGetIcon();
    struct GLI_tdstTexture_  *p_stTexture = GLI_fn_p_stFindTexture(szTexture);

    if (p_stModel == NULL || p_stTexture == NULL)
        return 0;
    *p_stIcon = *p_stModel;
    p_stIcon->a_stMultiMaterial[0].pst_Texture = p_stTexture;
    return 1;
}

/* Before the separators of a disc are made: the last button of the main menu */
void GAM_fn_vAddLanButton(void)
{
    if (GAM_g_eEdition != GAM_eRaymanM || ORB_fn_lMenuGetCurrentPage() != C_lMainPage)
        return;
    if (REGRESS_fn_bActive() && !REGRESS_fn_bNetMenu())     /* compared with the original, which has no such button */
        return;
    gs_ePage = E_lp_Closed;
    gs_p_stControls = fn_p_stFindActor("PAO_MultiControl_I1");
    gs_p_stPointer = fn_p_stFindActor("FRA_MouseController_I1");
    gs_p_stBuilder = fn_p_stFindActor("FRA_Menu_Target_I1");
    gs_p_stLauncher = fn_p_stFindActor("XTE_Waitress_I1");
    if (gs_p_stLauncher == NULL || gs_p_stControls == NULL || gs_p_stPointer == NULL || gs_p_stBuilder == NULL ||
        !fn_bMakeIcon(&gs_stIcon, "icons\\icona_arcade.tga") || !fn_bMakeIcon(&gs_stLineIcon, "windows\\illumina_testo.tga"))
    {
        gs_p_stBuilder = NULL;
        return;
    }
    ORB_fn_vDiscAddButtonSet(C_lLanButtonSet);
    if (!ORB_fn_bButtonSetAddButton(C_lLanButton))
        return;
    ORB_fn_vButtonSetData("LAN GAME", "", 0, 1.0f, 0);
    ORB_fn_vButtonSetIconData(&gs_stIcon, &gs_stIcon, 0.35f, 0.46f);
}

/* ---- lines ---- */

static void fn_vAddLine(tdeLanLine eLine, long lGame, const char *szFormat, const char *szText)
{
    tdstLanLine *p_stLine;

    if (gs_iNbLines == C_iMaxLines)
        return;
    p_stLine = &gs_a_stLine[gs_iNbLines++];
    p_stLine->eLine = eLine;
    p_stLine->lGame = lGame;
    SDL_snprintf(p_stLine->a80_cText, sizeof(p_stLine->a80_cText), szFormat, szText);
}

static void fn_vAddField(tdeLanLine eLine, const char *szFormat, char *szText)
{
    char a48_cText[48];

    SDL_snprintf(a48_cText, sizeof(a48_cText), "%s%s", szText, gs_szTyped == szText ? "_" : "");
    fn_vAddLine(eLine, 0, szFormat, a48_cText);
}

/* the level of a game found; -1: none that is known here */
static int fn_iFindLevel(long lGame)
{
    char a256_cLevel[256];
    int  i;

    if (NET_fn_lGetGameParameter(lGame, "MapName", a256_cLevel))
    {
        for (i = 0; i < C_iNbLevels; i++)
        {
            if (strcmp(gs_a_stLevel[i].szName, a256_cLevel) == 0)
                return i;
        }
    }
    return -1;
}

/* a name from the network must not hold format codes */
static void fn_vRemoveCodes(char *szText)
{
    for (; *szText; szText++)
    {
        if (*szText == '\\')
            *szText = '/';
    }
}

static void fn_vMakeLines(void)
{
    char a256_cName[256], a256_cNb[256], a256_cMax[256], a80_cText[80];
    long i, lNbGames;
    int  iLevel;

    gs_iNbLines = 0;
    switch (gs_ePage)
    {
    case E_lp_List:
        fn_vAddField(E_ll_PlayerName, "Player name: %s", gs_a17_cPlayer);
        fn_vAddLine(E_ll_Character, 0, "Character: %s", FON_fn_szGetTextPointerForHandle(gs_a_stCharacter[gs_iCharacter].lText));
        fn_vAddField(E_ll_Address, "IP address: %s", gs_a40_cAddress);
        fn_vAddLine(E_ll_ToCreate, 0, "%s", "Create game");
        lNbGames = NET_fn_lGetNumberOfGames();
        fn_vAddLine(E_ll_Text, 0, "%s", lNbGames == 0 ? "Searching for games ..." : "Join game:");
        for (i = 0; i < lNbGames && gs_iNbLines < C_iMaxLines; i++)
        {
            iLevel = fn_iFindLevel(i);
            if (iLevel < 0)
                continue;
            NET_fn_lGetGameParameter(i, "Name", a256_cName);
            NET_fn_lGetGameParameter(i, "NbPlayer", a256_cNb);
            NET_fn_lGetGameParameter(i, "NbMaxPlayer", a256_cMax);
            SDL_snprintf(a80_cText, sizeof(a80_cText), "%.16s  %.2s/%.2s  ", a256_cName, a256_cNb, a256_cMax);
            fn_vRemoveCodes(a80_cText);
            SDL_strlcat(a80_cText, FON_fn_szGetTextPointerForHandle(gs_a_stLevel[iLevel].lText), sizeof(a80_cText));
            fn_vAddLine(E_ll_Game, i, "%s", a80_cText);
        }
        break;
    case E_lp_Create:
        fn_vAddField(E_ll_GameName, "Game name: %s", gs_a17_cGame);
        SDL_snprintf(a80_cText, sizeof(a80_cText), "%ld", gs_lNbPlayers);
        fn_vAddLine(E_ll_NbPlayers, 0, "Players: %s", a80_cText);
        fn_vAddLine(E_ll_Level, 0, "Level: %s", FON_fn_szGetTextPointerForHandle(gs_a_stLevel[gs_iLevel].lText));
        SDL_snprintf(a80_cText, sizeof(a80_cText), "%ld", gs_lNbLaps);
        fn_vAddLine(E_ll_NbLaps, 0, "Laps: %s", a80_cText);
        fn_vAddLine(E_ll_Create, 0, "%s", "Create game");
        break;
    case E_lp_Wait:
        fn_vAddLine(E_ll_Text, 0, "%s", "Waiting for other players");
        SDL_snprintf(a80_cText, sizeof(a80_cText), "%ld/%ld", NET_fn_lGetNumberOfPlayers(), gs_lNbPlayers);
        fn_vAddLine(E_ll_Text, 0, "Players: %s", a80_cText);
        fn_vAddLine(E_ll_Text, 0, "Level: %s", FON_fn_szGetTextPointerForHandle(gs_a_stLevel[gs_iLevel].lText));
        break;
    default:
        break;
    }
    if (gs_iLine >= gs_iNbLines)
        gs_iLine = gs_iNbLines - 1;
}

static void fn_vDrawLines(void)
{
    static char      s_szNone[] = " ";
    const char      *szColor;
    MTH3D_tdstVector stPosition, stEnd;
    int              i;

    for (i = 0; i < C_iMaxLines; i++)
    {
        stPosition.xX = (C_xLeft + 4.5f) * 10.0f;
        stPosition.xY = (C_xFirstLine + C_xLineHeight * i + C_xTextHeight) * 10.0f;
        stPosition.xZ = 0.0f;
        if (i < gs_iNbLines)
        {
            szColor = gs_a_stLine[i].eLine == E_ll_Text ? "\\c255:255:0:" : i == gs_iLine ? "" : "\\c155:155:155:";
            SDL_snprintf(gs_a_stLine[i].a100_cShown, sizeof(gs_a_stLine[i].a100_cShown), "%s%s", szColor, gs_a_stLine[i].a80_cText);
            JFFTXT_vAddText(C_iFirstText + i, &stPosition, (unsigned char *)gs_a_stLine[i].a100_cShown, 255.0f);
        }
        else
            JFFTXT_vAddText(C_iFirstText + i, &stPosition, (unsigned char *)s_szNone, 0.0f);
    }
    if (gs_iNbLines != 0 && gs_a_stLine[gs_iLine].eLine != E_ll_Text)
    {
        stPosition.xX = C_xLeft + 2.5f;
        stPosition.xY = C_xFirstLine + C_xLineHeight * gs_iLine;
        stEnd.xX = C_xRight - 2.5f;
        stEnd.xY = stPosition.xY + C_xLineHeight;
    }
    else
        stPosition.xX = stPosition.xY = stEnd.xX = stEnd.xY = -100.0f;
    stPosition.xZ = 50.0f;
    stEnd.xZ = 0.0f;
    AGO_vSetIcon(0, C_iLineIcon, (float *)&stPosition, (float *)&stEnd, 255.0f, &gs_stLineIcon);
}

/* ---- pages ---- */

static void fn_vSetPage(tdeLanPage ePage)
{
    gs_ePage = ePage;
    gs_iLine = 0;
    gs_iNbLinesSeen = 0;
    gs_szTyped = NULL;
}

static void fn_vOpen(void)
{
    MTH3D_tdstVector stTopLeft = { C_xLeft, C_xTop, 0.0f }, stBottomRight = { C_xRight, C_xBottom, 0.0f };

    if (gs_a17_cPlayer[0] == 0)
    {
        GAM_fn_vReadStringInUbiIniFile("LanPlayer", sizeof(gs_a17_cPlayer), gs_a17_cPlayer);
        GAM_fn_vReadStringInUbiIniFile("LanAddresses", sizeof(gs_a40_cAddress), gs_a40_cAddress);
        if (gs_a17_cPlayer[0] == 0)
            strcpy(gs_a17_cPlayer, C_szDefaultName);
        strcpy(gs_a17_cGame, gs_a17_cPlayer);
    }
    ORB_fn_vMenuAddWindow(C_lLanWindow);
    ORB_fn_vWindowSetData("LAN GAME", &stTopLeft, &stBottomRight);
    fn_vSetVariable(gs_p_stBuilder, C_ucBuilderWindow, 1);
    fn_vSetVariable(gs_p_stBuilder, C_ucBuilderWait, 1);
    NET_fn_vSetMode(3);
    NET_fn_vUsePlayerValues();
    NET_fn_vSetPlayerName(gs_a17_cPlayer);
    NET_fn_vSearchGames("RaymanM");
    fn_vSetPage(E_lp_List);
}

static void fn_vClose(void)
{
    fn_vSetPage(E_lp_Closed);
    gs_iNbLines = 0;
    fn_vDrawLines();
    ORB_fn_vMenuRemoveWindow(C_lLanWindow);
    NET_fn_vSetMode(0);
    fn_vSetVariable(gs_p_stBuilder, C_ucBuilderWindow, 0);
    fn_vSetVariable(gs_p_stBuilder, C_ucBuilderWait, 0);
}

/* the text typed is done: it becomes valid */
static void fn_vEndTyping(void)
{
    if (gs_szTyped != gs_a40_cAddress && gs_szTyped[0] == 0)
        strcpy(gs_szTyped, C_szDefaultName);
    if (gs_szTyped == gs_a17_cPlayer)
    {
        GAM_fn_vWriteStringInUbiIniFile("LanPlayer", gs_a17_cPlayer);
        NET_fn_vSetPlayerName(gs_a17_cPlayer);
    }
    else if (gs_szTyped == gs_a40_cAddress)
    {
        GAM_fn_vWriteStringInUbiIniFile("LanAddresses", gs_a40_cAddress);
        NET_fn_vSearchGames("RaymanM");
    }
    gs_szTyped = NULL;
}

static void fn_vBack(void)
{
    fn_vPlaySound(C_lSoundBack);
    if (gs_szTyped != NULL)
        fn_vEndTyping();
    else if (gs_ePage == E_lp_List)
        fn_vClose();
    else
    {
        if (gs_ePage == E_lp_Wait)
        {
            NET_fn_lStopAnnouncingGame();
            NET_fn_vCloseSession();
            NET_fn_vSearchGames("RaymanM");
        }
        fn_vSetPage(E_lp_List);
    }
}

static void fn_vType(char *szText, long lSize)
{
    gs_szTyped = szText;
    gs_lTypedSize = lSize;
}

/* in a session: the others hear which character the own player has */
static void fn_vWait(void)
{
    NET_fn_vSetPlayerValue(gs_iCharacter);
    fn_vSetPage(E_lp_Wait);
}

/* When everybody is there and has told the character, each machine starts the race; there they wait for each other */
static void fn_vStartRace(void)
{
    long a4_lCharacter[C_lMaxPlayers];
    int  a_iNbSame[C_iNbCharacters] = { 0 };
    int  i, iCostume, iPlace, iIndex;

    for (i = 0; i < gs_lNbPlayers; i++)
    {
        if (!NET_fn_cIsPlayerConnected((unsigned char)(i + 1)))
            return;
        a4_lCharacter[i] = NET_fn_lGetPlayerValue(i + 1);
        if (a4_lCharacter[i] < 0 || a4_lCharacter[i] >= C_iNbCharacters)
            return;
    }
    NET_fn_lStopAnnouncingGame();
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchGame, C_lGameRace);
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchMulti, 1);
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchPeople, gs_lNbPlayers);
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchComputers, 0);
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchMode, C_lModeNetwork);
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchLaps, gs_lNbLaps);
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchBonus, 0);
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchKillTime, 0);
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchLevel, gs_a_stLevel[gs_iLevel].lNumber);
    iPlace = 1;
    for (i = 0; i < gs_lNbPlayers; i++)
    {
        iCostume = 1;
        if (gs_a_stCharacter[a4_lCharacter[i]].bCostumes)
            iCostume += a_iNbSame[a4_lCharacter[i]]++;
        iIndex = i + 1 == NET_fn_lGetPlayerID() ? 0 : iPlace++;     /* the race wants the own player first */
        fn_vSetElement(gs_p_stLauncher, C_ucLaunchCharacter, iIndex, a4_lCharacter[i]);
        fn_vSetElement(gs_p_stLauncher, C_ucLaunchCostume, iIndex, iCostume);
        fn_vSetElement(gs_p_stLauncher, C_ucLaunchDevice, iIndex, iIndex == 0 ? 0 : C_lNoDevice);
        fn_vSetElement(gs_p_stLauncher, C_ucLaunchColour, iIndex, i);
    }
    fn_vSetVariable(gs_p_stLauncher, C_ucLaunchGo, 1);
    gs_bRace = 1;
    fn_vSetPage(E_lp_Start);
}

static void fn_vConfirm(void)
{
    char a256_cText[256];
    long lGame = gs_a_stLine[gs_iLine].lGame, lNbPlayers, lNbLaps;
    int  iLevel;

    fn_vPlaySound(C_lSoundConfirm);
    if (gs_szTyped != NULL)
    {
        fn_vEndTyping();
        return;
    }
    switch (gs_a_stLine[gs_iLine].eLine)
    {
    case E_ll_PlayerName:
        fn_vType(gs_a17_cPlayer, sizeof(gs_a17_cPlayer));
        break;
    case E_ll_Character:
        gs_iCharacter = (gs_iCharacter + 1) % C_iNbCharacters;
        break;
    case E_ll_Address:
        fn_vType(gs_a40_cAddress, sizeof(gs_a40_cAddress));
        break;
    case E_ll_GameName:
        fn_vType(gs_a17_cGame, sizeof(gs_a17_cGame));
        break;
    case E_ll_NbPlayers:
        gs_lNbPlayers = gs_lNbPlayers == C_lMaxPlayers ? 2 : gs_lNbPlayers + 1;
        break;
    case E_ll_Level:
        gs_iLevel = (gs_iLevel + 1) % C_iNbLevels;
        break;
    case E_ll_NbLaps:
        gs_lNbLaps = gs_lNbLaps == C_lMaxLaps ? 1 : gs_lNbLaps + 2;
        break;
    case E_ll_ToCreate:
        fn_vSetPage(E_lp_Create);
        break;
    case E_ll_Create:
        if (NET_fn_lCreateGame(gs_a17_cGame, "RaymanM", gs_lNbPlayers))
        {
            NET_fn_vSetGameParameter("MapName", gs_a_stLevel[gs_iLevel].szName);
            SDL_snprintf(a256_cText, sizeof(a256_cText), "%ld", gs_lNbLaps);
            NET_fn_vSetGameParameter("LapNumber", a256_cText);
            fn_vWait();
        }
        break;
    case E_ll_Game:
        iLevel = fn_iFindLevel(lGame);
        if (iLevel < 0)
            break;
        NET_fn_lGetGameParameter(lGame, "NbMaxPlayer", a256_cText);
        lNbPlayers = atoi(a256_cText);
        NET_fn_lGetGameParameter(lGame, "LapNumber", a256_cText);
        lNbLaps = atoi(a256_cText);
        if (lNbPlayers >= 2 && lNbPlayers <= C_lMaxPlayers && lNbLaps >= 1 && lNbLaps <= C_lMaxLaps && NET_fn_lJoinGame(lGame))
        {
            gs_iLevel = iLevel;
            gs_lNbPlayers = lNbPlayers;
            gs_lNbLaps = lNbLaps;
            fn_vWait();
        }
        break;
    default:
        break;
    }
}

/* ---- input ---- */

static unsigned char fn_bIsJustPressed(unsigned char ucKey)
{
    INO_tdstKeyboardState *p_stKeyboard = INO_PC_M_pKeyboardState(IPT_g_hInputStructure.a_stDevice[IPT_E_KeyboardDeviceEvent].hDeviceHandle);

    return p_stKeyboard->a_ucTabKey[p_stKeyboard->wCurrentTab][ucKey] && !p_stKeyboard->a_ucTabKey[1 - p_stKeyboard->wCurrentTab][ucKey];
}

static void fn_vMoveLine(int iStep)
{
    int i;

    for (i = gs_iLine + iStep; i >= 0 && i < gs_iNbLines; i += iStep)
    {
        if (gs_a_stLine[i].eLine != E_ll_Text)
        {
            if (gs_szTyped != NULL)
                fn_vEndTyping();
            gs_iLine = i;
            fn_vPlaySound(C_lSoundMove);
            return;
        }
    }
}

/* the line under the pointer is chosen when the pointer moves or the line is new */
static void fn_vFollowPointer(void)
{
    float xX = (float)fn_xGetVariable(gs_p_stPointer, C_ucPointerX);
    float xY = (float)fn_xGetVariable(gs_p_stPointer, C_ucPointerY);
    int   i = (int)((xY - C_xFirstLine) / C_xLineHeight);

    if ((xY != gs_xPointerY || i >= gs_iNbLinesSeen) && gs_szTyped == NULL && xX > C_xLeft && xX < C_xRight && xY >= C_xFirstLine && i < gs_iNbLines && gs_a_stLine[i].eLine != E_ll_Text)
        gs_iLine = i;
    gs_xPointerY = xY;
    gs_iNbLinesSeen = gs_iNbLines;
}

static void fn_vReadText(void)
{
    unsigned char ucKey = IPT_fn_ucGetLastKeyPressedForChat();
    size_t        ulLength = strlen(gs_szTyped);

    if (ucKey == '\b' && ulLength != 0)
        gs_szTyped[ulLength - 1] = 0;
    else if (ucKey >= ' ' && ucKey < 0x7F && (long)ulLength + 1 < gs_lTypedSize)
    {
        gs_szTyped[ulLength] = ucKey;
        gs_szTyped[ulLength + 1] = 0;
    }
}

/* Before a level is freed. On the way back to the front end the session ends, while the actors it shares are still there */
void GAM_fn_vEndLanRace(void)
{
    tdstGetSetParam stValue;

    if (!gs_bRace || SDL_strcasecmp(fn_p_szGetLevelName(), "menu") == 0 || SDL_strcasecmp(fn_p_szGetNextLevelName(), "menu") != 0)
        return;
    NET_fn_vCloseSession();
    NET_fn_vSetMode(0);
    M_Full_GetSetParam_Integer(&stValue, 1);
    SAV2_fn_vSetValueInPipeline("imenu_rollingdemo", &stValue);     /* the front end begins with its main page, as after its demo */
    gs_bRace = 0;
}

/* Every frame, before the scripts run */
void GAM_fn_vUpdateLanMenu(void)
{
    unsigned char bConfirm;

    if (SDL_strcasecmp(fn_p_szGetLevelName(), "menu") != 0)
    {
        gs_p_stBuilder = NULL;      /* its actors are gone */
        gs_ePage = E_lp_Closed;
        return;
    }
    if (gs_p_stBuilder == NULL)
        return;
    bConfirm = fn_xGetVariable(gs_p_stControls, C_ucControlsConfirm) != 0;
    if (gs_ePage == E_lp_Closed)
    {
        if (bConfirm && ORB_fn_lMenuGetCurrentPage() == C_lMainPage && fn_xGetVariable(gs_p_stBuilder, C_ucBuilderWindow) == 0 &&
            fn_xGetVariable(gs_p_stBuilder, C_ucBuilderButton) == C_lLanButton)
        {
            fn_vSetVariable(gs_p_stControls, C_ucControlsConfirm, 0);
            fn_vOpen();
        }
        return;
    }
    if (gs_ePage == E_lp_Start)
        return;
    fn_vSetVariable(gs_p_stControls, C_ucControlsConfirm, 0);
    fn_vSetVariable(gs_p_stControls, C_ucControlsBack, 0);
    if (gs_ePage == E_lp_Wait && NET_fn_lGetSessionState() != C_lSessionRuns)
        fn_vBack();         /* the host has gone */
    if (gs_szTyped != NULL)
        fn_vReadText();
    if (fn_bIsJustPressed(C_ucKeyUp))
        fn_vMoveLine(-1);
    if (fn_bIsJustPressed(C_ucKeyDown))
        fn_vMoveLine(1);
    fn_vFollowPointer();
    if (fn_bIsJustPressed(C_ucKeyEscape))
        fn_vBack();
    else if (bConfirm)
        fn_vConfirm();
    if (gs_ePage == E_lp_Wait)
        fn_vStartRace();
    if (gs_ePage == E_lp_Closed || gs_ePage == E_lp_Start)
        return;
    fn_vMakeLines();
    fn_vDrawLines();
}
