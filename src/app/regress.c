/* Regression harness: same input, same engine state per frame, in any build.
 *
 *   RM_REGRESS_OUT=FILE     one line per frame: "FRAME HASH name=digest ..", the state the frame before left
 *   RM_REGRESS_FRAMES=N     the run ends after N frames
 *   RM_REGRESS_INPUT=FILE   the script, lines "FIRST LAST KEY[,KEY..]", "FIRST @X_Y" (cursor from there on), "FRAME =X_Y_Z"
 *                           (the own player is placed there, as a script's FixePositionPerso does) or "FRAME END" (the
 *                           program ends at once, as if it had crashed), "FRAME PLUG" and "FRAME UNPLUG" (a virtual gamepad,
 *                           whose buttons are the keys PAD_.., the left stick PAD_LSUP ..; PLUG2 to PLUG4 and PAD2_.. to PAD4_..:
 *                           the further ones); "I:" before a line: only for instance I of a LAN
 *                           game. Frames count from the start of the program; '#' starts a comment
 *   RM_REGRESS_SHOTS=N,N..  frames whose picture is written
 *   RM_REGRESS_LEVEL=A,B..  level A takes the place of the first one the game asks for (same data folder); the others
 *                           follow, each after RM_REGRESS_STAY frames, and the script goes on from the first change again
 *   RM_REGRESS_DUMP=N       that frame's line is followed by "# NUMBER TYPE FLOATS .." with the matrix of each actor, in hex,
 *                           "#c NUMBER COMPORT COMPORT" (its normal and its reflex behaviour),
 *                           "#v NUMBER VARIABLE TYPE BYTES" with each of its designer variables, and
 *                           "#a NUMBER VARIABLE VALUE .." with each array of integers
 *   RM_REGRESS_NET=I/N      a LAN game of N instances on this computer, this one is number I and has the address
 *                           127.G.G.(I+2). At the first change of a level 0 opens a game and the others join it, then
 *                           all start a network race. From there on they run one after the other, a frame each
 *                           With "menu" behind it, the game's own LAN menu does that, and the turns begin with the first frame.
 *                           With "far", the others are on other computers (tests/turnlink.c): each has its real address
 *   RM_REGRESS_GROUP=G      1 to 65535, the same for the N instances and for no others
 *   RM_REGRESS_PACKETS=FILE what the game sends and receives, a line each: "FRAME WHAT ADDRESS:PORT HEX", WHAT is
 *                           sendto, recvfrom, send, recv or connect
 *   RM_REGRESS_LINE="DELAY JITTER LOSS [FIRST LAST]"  what this instance receives by UDP in a LAN game comes DELAY ms later,
 *                           and up to JITTER more, each packet its own; LOSS in 1000 are lost. From frame FIRST to LAST nothing
 *                           comes at all, by TCP neither. Each frame's line is then followed by "#p OWNER X Y Z" of every player
 *   RM_REGRESS_STEP=N       a slower computer: from the start of the LAN game on, this instance makes a frame only every N/60 s,
 *                           and its frames are counted in steps of N, so that the same number is the same time in all instances
 *   RM_REGRESS_REAL=1       no faster than 60 frames a second, for what comes from outside in real time (a server)
 *
 * Time is virtual (1/60 s per frame), rand() has a fixed seed and its state is part of the hash. No pointers, handles
 * or real time counts are hashed. How the platform's clock, input and present reach this file is the platform's side.
 */
#include <SDL3/SDL.h>

#include "FIL/Specif/PC_ByteOrder.h"
#include "app/regress.h"
#include "app/Specif/turns.h"
#include "GAM.h"
#define D_RND_Input_StructureDefine /* the table and the indices are read */
#include "RND/RND.h"
#undef D_RND_Input_StructureDefine
#include "AI.h"
#include "AI/DsgMem.h"
#include "GAM/GamSave2.h"
#include "HMU/HMU_Priv.h"
#include "MEC/MecBase.h"
#include "NET/netsession.h"
#include "GAM/Actions/MSNet.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REGRESS_C_lMaxLines 4096
#define REGRESS_C_lMaxShots 32
#define REGRESS_C_ulPolls   64            /* clock reads in one frame that cost no time */
#define REGRESS_C_ulStart   100000        /* the clock's first value in ms */
#define REGRESS_C_ulGather  30000         /* ms the start of a LAN game takes at most, and counts as */
#define REGRESS_C_ulAbsent  100000        /* ms of real time after which an instance is taken for lost */
#define REGRESS_C_lMaxPackets 512
#define REGRESS_C_ulFnv     0x811C9DC5U

typedef struct REGRESS_tdstLine_
{
    unsigned int  ulFirst, ulLast;
    int           iNbKeys;                /* 0: the cursor, or one of the two below */
    int           bPlace, bEnd, bPlug, bUnplug;
    int           iPad;                   /* plugged in or out */
    MTH3D_tdstVector stPlace;
    int           a_iKey[8];              /* scan code, 256 = left mouse button, from 512 on: button of a gamepad, 32 each */
    int           lX, lY;
} REGRESS_tdstLine;

static float            gs_xPart = 1.0f;
static int              gs_iActive = -1;  /* -1: the environment is not read yet */
static FILE            *gs_p_stOut;
static REGRESS_tdstLine gs_a_stLine[REGRESS_C_lMaxLines];
static int              gs_iNbLines;
static SDL_JoystickID   gs_a_ulPad[REGRESS_C_iMaxPads];     /* 0: not plugged in */
static SDL_Joystick    *gs_a_p_stPad[REGRESS_C_iMaxPads];
static unsigned int     gs_a_ulShot[REGRESS_C_lMaxShots];
static int              gs_iNbShots;
static unsigned int     gs_ulFrame, gs_ulNbFrames = 3600;
static unsigned int     gs_ulStep = 1;                      /* RM_REGRESS_STEP */
static unsigned int     gs_ulPolls, gs_ulWaited;
static unsigned int     gs_ulRand = 1;
static unsigned int     gs_ulDump;
static char            *gs_szLevel;                         /* the levels still to come */
static int              gs_bReal;
static unsigned int     gs_ulStay, gs_ulFirstChange, gs_ulLastChange;

static int              gs_bNetFar;                         /* the other instances are on other computers */
static int              gs_iNet, gs_iNbNet;                 /* RM_REGRESS_NET; 0 instances: no LAN game */
static unsigned int     gs_ulGroup;
static int              gs_bNetMenu;                        /* the menu opens and joins the LAN game: turns from the start */
static int              gs_bSession;                        /* all instances are there */
static SDL_AtomicInt   *gs_p_stInTurn;                      /* shared: instances that take turns, a bit each */

typedef struct REGRESS_tdstPacket_
{
    char         *p_cData;                /* NULL: free */
    int           iSize, iAddressSize;
    unsigned int  ulSocket, ulTime;       /* when it arrives */
    char          a_cAddress[32];
} REGRESS_tdstPacket;

static int              gs_bLine;                           /* RM_REGRESS_LINE */
static unsigned int     gs_ulDelay, gs_ulJitter, gs_ulLoss, gs_ulCutFirst, gs_ulCutLast;
static unsigned int     gs_ulLineRand = 1;
static REGRESS_tdstPacket gs_a_stPacket[REGRESS_C_lMaxPackets];

static const struct { const char *szName; int iCode; } gs_a_stKey[] = {
    { "ENTER", 0x1C }, { "ESC", 0x01 }, { "SPACE", 0x39 }, { "UP", 0xC8 }, { "DOWN", 0xD0 }, { "LEFT", 0xCB },
    { "RIGHT", 0xCD }, { "LCTRL", 0x1D }, { "LSHIFT", 0x2A }, { "A", 0x1E }, { "CLICK", 256 },
    { "PAD_UP", 512 + SDL_GAMEPAD_BUTTON_DPAD_UP }, { "PAD_DOWN", 512 + SDL_GAMEPAD_BUTTON_DPAD_DOWN },
    { "PAD_LEFT", 512 + SDL_GAMEPAD_BUTTON_DPAD_LEFT }, { "PAD_RIGHT", 512 + SDL_GAMEPAD_BUTTON_DPAD_RIGHT },
    { "PAD_A", 512 + SDL_GAMEPAD_BUTTON_SOUTH }, { "PAD_B", 512 + SDL_GAMEPAD_BUTTON_EAST },
    { "PAD_X", 512 + SDL_GAMEPAD_BUTTON_WEST }, { "PAD_Y", 512 + SDL_GAMEPAD_BUTTON_NORTH },
    { "PAD_START", 512 + SDL_GAMEPAD_BUTTON_START },
    /* the left stick, bits that no button has */
    { "PAD_LSLEFT", 512 + 28 }, { "PAD_LSRIGHT", 512 + 29 }, { "PAD_LSUP", 512 + 30 }, { "PAD_LSDOWN", 512 + 31 }
};

/* ---- environment and script ---- */

static void fn_vReadLine(char *szLine)
{
    REGRESS_tdstLine *p_stLine = &gs_a_stLine[gs_iNbLines];
    char  szKeys[200];
    char *szTok;
    int   i, iPad;

    if ((szTok = strchr(szLine, '#')) != NULL)
        *szTok = 0;
    if (szLine[0] >= '0' && szLine[0] <= '9' && szLine[1] == ':')
    {
        if (szLine[0] - '0' != gs_iNet)
            return;
        szLine += 2;
    }
    memset(p_stLine, 0, sizeof(*p_stLine));
    if (sscanf(szLine, "%u =%f_%f_%f", &p_stLine->ulFirst, &p_stLine->stPlace.xX, &p_stLine->stPlace.xY, &p_stLine->stPlace.xZ) == 4)
    {
        p_stLine->bPlace = 1;
        gs_iNbLines++;
        return;
    }
    if (sscanf(szLine, "%u %199s", &p_stLine->ulFirst, szKeys) == 2)
    {
        p_stLine->bEnd = strcmp(szKeys, "END") == 0;
        i = (int)strlen(szKeys) - 1;
        if (i > 0 && szKeys[i] >= '2' && szKeys[i] < '1' + REGRESS_C_iMaxPads)
        {
            p_stLine->iPad = szKeys[i] - '1';
            szKeys[i] = 0;
        }
        p_stLine->bPlug = strcmp(szKeys, "PLUG") == 0;
        p_stLine->bUnplug = strcmp(szKeys, "UNPLUG") == 0;
        if (p_stLine->bEnd || p_stLine->bPlug || p_stLine->bUnplug)
        {
            gs_iNbLines++;
            return;
        }
    }
    if (sscanf(szLine, "%u @%d_%d", &p_stLine->ulFirst, &p_stLine->lX, &p_stLine->lY) == 3)
    {
        gs_iNbLines++;
        return;
    }
    if (sscanf(szLine, "%u %u %199s", &p_stLine->ulFirst, &p_stLine->ulLast, szKeys) != 3)
        return;
    for (szTok = strtok(szKeys, ","); szTok != NULL && p_stLine->iNbKeys < 8; szTok = strtok(NULL, ","))
    {
        iPad = 0;
        if (strncmp(szTok, "PAD", 3) == 0 && szTok[3] >= '2' && szTok[3] < '1' + REGRESS_C_iMaxPads)
        {
            iPad = szTok[3] - '1';
            memmove(szTok + 3, szTok + 4, strlen(szTok + 4) + 1);
        }
        for (i = 0; i < (int)(sizeof(gs_a_stKey) / sizeof(gs_a_stKey[0])) && strcmp(szTok, gs_a_stKey[i].szName) != 0; i++)
            ;
        if (i == (int)(sizeof(gs_a_stKey) / sizeof(gs_a_stKey[0])))
        {
            fprintf(gs_p_stOut, "# unknown key %s\n", szTok);
            continue;
        }
        p_stLine->a_iKey[p_stLine->iNbKeys++] = gs_a_stKey[i].iCode + 32 * iPad;
    }
    gs_iNbLines++;
}

int REGRESS_fn_bNetMenu(void)
{
    return gs_bNetMenu;
}

int REGRESS_fn_bActive(void)
{
    char *sz, szLine[256];
    FILE *p_stFile;

    if (gs_iActive >= 0)
        return gs_iActive;
    gs_iActive = 0;
    if ((sz = getenv("RM_REGRESS_OUT")) == NULL || (gs_p_stOut = fopen(sz, "wt")) == NULL)
        return 0;
    if ((sz = getenv("RM_REGRESS_FRAMES")) != NULL)
        gs_ulNbFrames = strtoul(sz, NULL, 10);
    if ((sz = getenv("RM_REGRESS_DUMP")) != NULL)
        gs_ulDump = strtoul(sz, NULL, 10);
    if ((sz = getenv("RM_REGRESS_LEVEL")) != NULL && sz[0] != 0)
        gs_szLevel = SDL_strdup(sz);
    if ((sz = getenv("RM_REGRESS_NET")) != NULL
        && (sscanf(sz, "%d/%d", &gs_iNet, &gs_iNbNet) != 2 || gs_iNbNet > REGRESS_C_iMaxNet || gs_iNet >= gs_iNbNet))
        gs_iNbNet = 0;
    gs_bNetMenu = gs_iNbNet != 0 && strstr(sz, "menu") != NULL;
    gs_bNetFar = gs_iNbNet != 0 && strstr(sz, "far") != NULL;
    if ((sz = getenv("RM_REGRESS_GROUP")) != NULL)
        gs_ulGroup = strtoul(sz, NULL, 10) & 0xFFFF;
    if ((sz = getenv("RM_REGRESS_LINE")) != NULL)
    {
        gs_bLine = sscanf(sz, "%u %u %u %u %u", &gs_ulDelay, &gs_ulJitter, &gs_ulLoss, &gs_ulCutFirst, &gs_ulCutLast) >= 3;
        gs_ulLineRand = gs_iNet + 1;
    }
    if ((sz = getenv("RM_REGRESS_STEP")) != NULL)
        gs_ulStep = SDL_max(1, strtoul(sz, NULL, 10));
    gs_bReal = getenv("RM_REGRESS_REAL") != NULL;
    if ((sz = getenv("RM_REGRESS_STAY")) != NULL)
        gs_ulStay = strtoul(sz, NULL, 10);
    if ((sz = getenv("RM_REGRESS_PART")) != NULL)
        gs_xPart = (float)atof(sz);
    if ((sz = getenv("RM_REGRESS_SHOTS")) != NULL)
        while (*sz != 0 && gs_iNbShots < REGRESS_C_lMaxShots)
        {
            gs_a_ulShot[gs_iNbShots++] = strtoul(sz, &sz, 10);
            while (*sz != 0 && (*sz < '0' || *sz > '9'))
                sz++;
        }
    if ((sz = getenv("RM_REGRESS_INPUT")) != NULL)
    {
        if ((p_stFile = fopen(sz, "rt")) == NULL)
            fprintf(gs_p_stOut, "# no script %s\n", sz);
        else
        {
            while (gs_iNbLines < REGRESS_C_lMaxLines && fgets(szLine, sizeof(szLine), p_stFile) != NULL)
                fn_vReadLine(szLine);
            fclose(p_stFile);
        }
    }
    gs_iActive = 1;
    return 1;
}

unsigned int REGRESS_fn_ulFrame(void)
{
    return gs_ulFrame;
}

void REGRESS_fn_vGetInput(REGRESS_tdstInput *p_stInput)
{
    REGRESS_tdstLine *p_stLine;
    unsigned int ulFrame = gs_ulFrame - (gs_ulLastChange - gs_ulFirstChange);
    int i;

    memset(p_stInput, 0, sizeof(*p_stInput));
    p_stInput->lMouseX = 320;
    p_stInput->lMouseY = 240;
    for (p_stLine = gs_a_stLine; p_stLine < gs_a_stLine + gs_iNbLines; p_stLine++)
    {
        if (ulFrame < p_stLine->ulFirst || p_stLine->bPlace || p_stLine->bEnd || p_stLine->bPlug || p_stLine->bUnplug)
            continue;
        if (p_stLine->iNbKeys == 0)
        {
            p_stInput->lMouseX = p_stLine->lX;
            p_stInput->lMouseY = p_stLine->lY;
        }
        else if (ulFrame <= p_stLine->ulLast)
        {
            for (i = 0; i < p_stLine->iNbKeys; i++)
                if (p_stLine->a_iKey[i] >= 512)
                    p_stInput->a_ulPadButtons[(p_stLine->a_iKey[i] - 512) / 32] |= 1U << (p_stLine->a_iKey[i] - 512) % 32;
                else if (p_stLine->a_iKey[i] == 256)
                    p_stInput->bClick = 1;
                else
                    p_stInput->a_ucKey[p_stLine->a_iKey[i]] = 0x80;
        }
    }
}

float REGRESS_fn_xPart(void)
{
    return gs_xPart;
}

int REGRESS_fn_bShot(unsigned int ulPicture)
{
    int i;

    for (i = 0; i < gs_iNbShots; i++)
        if (gs_a_ulShot[i] == ulPicture)
            return 1;
    return 0;
}

/* ---- clock and random numbers ---- */

unsigned int REGRESS_fn_ulClock(int bPoll)
{
    if ((bPoll == 1 || (bPoll == 2 && !gs_bSession)) && ++gs_ulPolls > REGRESS_C_ulPolls)
        gs_ulWaited++;
    return REGRESS_C_ulStart + gs_ulFrame * 50 / 3 + gs_ulWaited; /* 1000 / REGRESS_C_ulFps */
}

int REGRESS_fn_iRand(void)
{
    gs_ulRand = (gs_ulRand * 214013U + 2531011U) & 0xFFFFFFFFU;
    return (int)((gs_ulRand >> 16) & 0x7FFF);
}

/* ---- state hash ---- */

static unsigned int gs_ulHash;

static void fn_vDigest(unsigned int *p_ulDigest, const void *p_vData, unsigned int ulSize)
{
    const unsigned char *p_ucData = (const unsigned char *)p_vData;

    for (; ulSize != 0; ulSize--, p_ucData++)
        *p_ulDigest = ((*p_ulDigest ^ *p_ucData) * 0x01000193U) & 0xFFFFFFFFU;
}

/* 32-bit integers of the engine: the same four bytes on every target */
static void fn_vDigestLong(unsigned int *p_ulDigest, unsigned int ulValue)
{
    unsigned char a_ucValue[4];

    a_ucValue[0] = (unsigned char)ulValue;
    a_ucValue[1] = (unsigned char)(ulValue >> 8);
    a_ucValue[2] = (unsigned char)(ulValue >> 16);
    a_ucValue[3] = (unsigned char)(ulValue >> 24);
    fn_vDigest(p_ulDigest, a_ucValue, 4);
}

/* numbers of ulSize bytes (1, 2 or 4) by their value */
static void fn_vDigestNumbers(unsigned int *p_ulDigest, const void *p_vNumbers, unsigned int ulSize, unsigned int ulCount)
{
    unsigned char a4_ucNumber[4];
    unsigned int i;

    for (i = 0; i < ulCount; i++)
    {
        memcpy(a4_ucNumber, (const unsigned char *)p_vNumbers + i * ulSize, ulSize);
        FIL_fn_vConvertNumbers(a4_ucNumber, ulSize, 1);
        fn_vDigest(p_ulDigest, a4_ucNumber, ulSize);
    }
}

static void fn_vAdd(const char *szName, unsigned int ulDigest)
{
    fn_vDigestLong(&gs_ulHash, ulDigest);
    fprintf(gs_p_stOut, " %s=%08x", szName, ulDigest);
}

static void fn_vDigestMatrix(unsigned int *p_ulDigest, const MAT_tdstTransformation *p_stMatrix)
{
    fn_vDigestLong(p_ulDigest, (unsigned int)p_stMatrix->eType);
    fn_vDigestNumbers(p_ulDigest, &p_stMatrix->stTransformMatrix, 4, sizeof(p_stMatrix->stTransformMatrix) / 4);
}

static AI_tdstMind *fn_p_stMindWithDsgVar(tdstEngineObject *p_stObject)
{
    AI_tdstMind *p_stMind = p_stObject->h_Brain != NULL ? ((MS_tdxHandleToBrain)p_stObject->h_Brain)->p_stMind : NULL;

    if (p_stMind == NULL || M_GetDsgMem(p_stMind) == NULL || M_GetDsgMem(p_stMind)->p_p_stDsgVar == NULL
        || M_GetDsgVar(p_stMind) == NULL || M_GetDsgMemBuffer(p_stMind) == NULL)
        return NULL;
    return p_stMind;
}

/* 0: a type that is not compared (pointers, arrays) */
static unsigned int fn_ulDsgVarSize(AI_tdstMind *p_stMind, unsigned int ulVar)
{
    switch (M_GetDsgVarType(p_stMind, ulVar))
    {
    case eDsgVarType_Boolean:
    case eDsgVarType__128To127:
    case eDsgVarType_0To255:
        return 1;
    case eDsgVarType__32768To32767:
    case eDsgVarType_0To65535:
        return 2;
    case eDsgVarType_Integer:
    case eDsgVarType_PositiveInteger:
    case eDsgVarType_Float:
    case eDsgVarType_Caps:
        return 4;
    case eDsgVarType_Vector:
        return 12;
    default:
        return 0;
    }
}

/* standard game values and the scalar designer variables (no pointers, no arrays) of one actor */
static void fn_vDigestActor(HIE_tdstSuperObject *p_stActor, unsigned int *p_ulGame, unsigned int *p_ulDsg)
{
    tdstEngineObject *p_stObject;
    MS_tdxHandleToStandardGame h_StdGame;
    AI_tdstMind *p_stMind;
    unsigned int i, ulSize;

    if (p_stActor->ulTypeOfLinkedObject != HIE_C_ulActor || p_stActor->hLinkedObject.p_Void == NULL)
        return;
    p_stObject = (tdstEngineObject *)p_stActor->hLinkedObject.p_Void;
    if ((h_StdGame = p_stObject->h_StandardGame) != NULL)
    {
        fn_vDigestLong(p_ulGame, (unsigned int)h_StdGame->otObjectPersonalType);
        fn_vDigestLong(p_ulGame, h_StdGame->ubf32Capabilities);
        fn_vDigestLong(p_ulGame, h_StdGame->ulCustomBits);
        fn_vDigestLong(p_ulGame, h_StdGame->ulAICustomBits);
        fn_vDigest(p_ulGame, &h_StdGame->ucHitPoints, 1);
        fn_vDigest(p_ulGame, &h_StdGame->ucHitPointsMax, 1);
        fn_vDigest(p_ulGame, &h_StdGame->ucMiscFlags, 1);
        fn_vDigestNumbers(p_ulGame, h_StdGame->a_xCustomFloats, 4, sizeof(h_StdGame->a_xCustomFloats) / 4);
        fn_vDigestLong(p_ulGame, (unsigned int)h_StdGame->a_lCustomLongs[0]);
        fn_vDigestLong(p_ulGame, (unsigned int)h_StdGame->a_lCustomLongs[1]);
    }
    if ((p_stMind = fn_p_stMindWithDsgVar(p_stObject)) != NULL)
        for (i = 0; i < M_GetDsgVar(p_stMind)->ucNbDsgVar; i++)
        {
            ulSize = fn_ulDsgVarSize(p_stMind, i);
            if (ulSize != 0)
                fn_vDigestNumbers(p_ulDsg, M_GetDsgVarAddr(p_stMind, i), ulSize == 12 ? 4 : ulSize, ulSize == 12 ? 3 : 1);
        }
}

static void fn_vHashFrame(void)
{
    tdstEngineStructure *p_stEng = &g_stEngineStructure;
    HIE_tdstSuperObject *p_stChild;
    unsigned int i, ulNbActors = 0;
    unsigned int ulEngine = REGRESS_C_ulFnv, ulTimer = REGRESS_C_ulFnv, ulCamera = REGRESS_C_ulFnv;
    unsigned int ulMatrix = REGRESS_C_ulFnv, ulGame = REGRESS_C_ulFnv, ulDsg = REGRESS_C_ulFnv;
    unsigned int ulPlayers = REGRESS_C_ulFnv, ulRandom = REGRESS_C_ulFnv;

    gs_ulHash = REGRESS_C_ulFnv;
    fprintf(gs_p_stOut, "%u mode=%u lvl=%s", gs_ulFrame - 1, (unsigned)p_stEng->eEngineMode,
            p_stEng->szLevelName[0] != 0 ? p_stEng->szLevelName : "-");
    fn_vDigestLong(&ulEngine, (unsigned int)p_stEng->eEngineMode);
    fn_vDigest(&ulEngine, p_stEng->szLevelName, strlen(p_stEng->szLevelName));
    fn_vDigest(&ulEngine, p_stEng->szNextLevelName, strlen(p_stEng->szNextLevelName));
    fn_vDigestLong(&ulEngine, (unsigned int)p_stEng->eInputMode);
    fn_vDigestLong(&ulEngine, p_stEng->ulDisplayMode);
    fn_vDigestLong(&ulEngine, (unsigned int)p_stEng->lSubMapNumber);
    fn_vDigestLong(&ulEngine, p_stEng->ucNumberOfPlayersInMultiMode);
    fn_vDigestLong(&ulEngine, p_stEng->bEngineIsInPaused);
    fn_vDigestLong(&ulEngine, p_stEng->ucCurrentLevel);
    fn_vDigestLong(&ulEngine, p_stEng->bEngineFrozen);
    fn_vAdd("engine", ulEngine);

    fn_vDigestLong(&ulTimer, p_stEng->stEngineTimer.ulTrameNumber);
    fn_vDigestLong(&ulTimer, p_stEng->stEngineTimer.ulDeltaTimerCount);
    fn_vDigestLong(&ulTimer, p_stEng->stEngineTimer.ulUsefulDeltaTime);
    for (i = 0; i < C_NumberOfCounter; i++)
        fn_vDigestLong(&ulTimer, p_stEng->stEngineTimer.a_ulCounter[i]);
    fn_vAdd("timer", ulTimer);

    for (i = 0; i < RND_C_MaxIndex; i++)
        fn_vDigestLong(&ulRandom, RND_g_stRandomStructure.a_ulIndex[i]);
    fn_vAdd("random", ulRandom);
    fn_vAdd("rand", gs_ulRand);

    /* while a level changes the tree is being rebuilt */
    if (p_stEng->eEngineMode == EM_ModePlaying && gp_stDynamicWorld != NULL)
    {
        fn_vDigestMatrix(&ulCamera, &p_stEng->stMainCameraPosition);
        for (i = 0; i < 4; i++)
            if (p_stEng->a_hSO_CurrentMainPlayers[i] != NULL && p_stEng->a_hSO_CurrentMainPlayers[i]->hGlobalMatrix != NULL)
                fn_vDigestMatrix(&ulPlayers, p_stEng->a_hSO_CurrentMainPlayers[i]->hGlobalMatrix);
        for (p_stChild = gp_stDynamicWorld->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn)
        {
            ulNbActors++;
            if (p_stChild->hGlobalMatrix != NULL)
                fn_vDigestMatrix(&ulMatrix, p_stChild->hGlobalMatrix);
            fn_vDigestActor(p_stChild, &ulGame, &ulDsg);
        }
        fn_vAdd("camera", ulCamera);
        fn_vAdd("players", ulPlayers);
        fn_vAdd("actors", ulNbActors);
        fn_vAdd("matrix", ulMatrix);
        fn_vAdd("game", ulGame);
        fn_vAdd("dsg", ulDsg);
    }
    fprintf(gs_p_stOut, " hash=%08x\n", gs_ulHash);
}

static int fn_lComport(struct tdstIntelligence_ *p_stIntelligence)
{
    struct tdstScriptAI_ *p_stScript;

    if (p_stIntelligence == NULL || p_stIntelligence->p_stCurrentComport == NULL || p_stIntelligence->p_p_stScriptAI == NULL
        || *p_stIntelligence->p_p_stScriptAI == NULL)
        return -1;
    p_stScript = *p_stIntelligence->p_p_stScriptAI;
    if (p_stIntelligence->p_stCurrentComport < p_stScript->p_stComport || p_stIntelligence->p_stCurrentComport >= p_stScript->p_stComport + p_stScript->ulNbComport)
        return -2;      /* one of the engine's own (GAM/FourPlayers.c) */
    return p_stIntelligence->p_stCurrentComport - p_stScript->p_stComport;
}

/* to find the actor behind a "matrix" or "dsg" that differs */
static void fn_vDumpFrame(void)
{
    HIE_tdstSuperObject *p_stChild;
    tdstEngineObject    *p_stObject;
    const unsigned int  *p_ulValue;
    AI_tdstMind         *p_stMind;
    unsigned int         i, j, ulNumber = 0;

    if (g_stEngineStructure.eEngineMode != EM_ModePlaying || gp_stDynamicWorld == NULL)
        return;
    for (p_stChild = gp_stDynamicWorld->hFirstElementDyn; p_stChild != NULL; p_stChild = p_stChild->hNextBrotherDyn, ulNumber++)
    {
        p_stObject = (tdstEngineObject *)p_stChild->hLinkedObject.p_Void;
        if (p_stChild->ulTypeOfLinkedObject != HIE_C_ulActor || p_stObject == NULL || p_stChild->hGlobalMatrix == NULL)
            continue;
        fprintf(gs_p_stOut, "# %u %d", ulNumber, p_stObject->h_StandardGame != NULL ? (int)p_stObject->h_StandardGame->otObjectPersonalType : -1);
        p_ulValue = (const unsigned int *)&p_stChild->hGlobalMatrix->stTransformMatrix;
        for (i = 0; i < sizeof(p_stChild->hGlobalMatrix->stTransformMatrix) / 4; i++)
            fprintf(gs_p_stOut, " %08x", p_ulValue[i]);
        fprintf(gs_p_stOut, "\n");
        if (p_stObject->h_StandardGame != NULL)
            fprintf(gs_p_stOut, "#g %u %08x %08x %08x %u %u %02x %08x %08x\n", ulNumber,
                    (unsigned int)p_stObject->h_StandardGame->ubf32Capabilities, (unsigned int)p_stObject->h_StandardGame->ulCustomBits,
                    (unsigned int)p_stObject->h_StandardGame->ulAICustomBits,
                    p_stObject->h_StandardGame->ucHitPoints, p_stObject->h_StandardGame->ucHitPointsMax,
                    p_stObject->h_StandardGame->ucMiscFlags, (unsigned int)p_stObject->h_StandardGame->a_lCustomLongs[0],
                    (unsigned int)p_stObject->h_StandardGame->a_lCustomLongs[1]);
        if ((p_stMind = fn_p_stMindWithDsgVar(p_stObject)) == NULL)
            continue;
        fprintf(gs_p_stOut, "#c %u %d %d\n", ulNumber, fn_lComport(p_stMind->p_stIntelligence), fn_lComport(p_stMind->p_stReflex));
        for (i = 0; i < M_GetDsgVar(p_stMind)->ucNbDsgVar; i++)
            if (fn_ulDsgVarSize(p_stMind, i) != 0)
            {
                fprintf(gs_p_stOut, "#v %u %u %u ", ulNumber, i, (unsigned int)M_GetDsgVarType(p_stMind, i));
                for (j = 0; j < fn_ulDsgVarSize(p_stMind, i); j++)
                    fprintf(gs_p_stOut, "%02x", (unsigned char)M_GetDsgVarAddr(p_stMind, i)[j]);
                fprintf(gs_p_stOut, "\n");
            }
            else if (M_GetDsgVarType(p_stMind, i) == eDsgVarType_IntegerArray)
            {
                tdstArray *p_stArray = (tdstArray *)M_GetDsgVarAddr(p_stMind, i);

                fprintf(gs_p_stOut, "#a %u %u", ulNumber, i);
                for (j = 0; j < M_ARRAY_SIZE(p_stArray); j++)
                    fprintf(gs_p_stOut, " %d", *(int *)M_ARRAY_ELEMENT(p_stArray, j));
                fprintf(gs_p_stOut, "\n");
            }
    }
}

/* ---- level sweep ---- */

/* called at the present: the engine presents once more after a level was asked for, and reads its name after that */
static void fn_vNextLevel(void)
{
    char *szName = gs_szLevel, *szEnd;

    if (gs_ulFirstChange == 0 ? g_stEngineStructure.eEngineMode != EM_ModeChangeLevel
                              : g_stEngineStructure.eEngineMode != EM_ModePlaying || gs_ulFrame < gs_ulLastChange + gs_ulStay)
        return;
    gs_szLevel = NULL;
    if ((szEnd = strchr(szName, ',')) != NULL)
    {
        *szEnd = 0;
        gs_szLevel = szEnd + 1;
    }
    gs_ulLastChange = gs_ulFrame;
    if (gs_ulFirstChange == 0)
    {
        gs_ulFirstChange = gs_ulFrame;
        strcpy(g_stEngineStructure.szNextLevelName, szName);
    }
    else
        GAM_fn_vAskToChangeLevel(szName, FALSE);
}

/* ---- LAN game ---- */

unsigned int REGRESS_fn_ulNetAddress(void)
{
    return gs_iNbNet != 0 && !gs_bNetFar ? SDL_Swap32BE(0x7F000000 | (gs_ulGroup >> 8 << 16) | ((gs_ulGroup & 0xFF) << 8) | (unsigned int)(gs_iNet + 2)) : 0;
}

static void fn_vNetFail(const char *szText)
{
    fprintf(gs_p_stOut, "# net: %s\n", szText);
    fclose(gs_p_stOut);
    _Exit(4);
}

/* gives the turn to the next instance that is still there */
static void fn_vPassTurn(void)
{
    int i;

    for (i = (gs_iNet + 1) % gs_iNbNet; i != gs_iNet && !(SDL_GetAtomicInt(gs_p_stInTurn) & (1 << i)); i = (i + 1) % gs_iNbNet)
        ;
    REGRESS_fn_vGiveTurn(i);
}

static void fn_vWaitTurn(void)
{
    if (!REGRESS_fn_bWaitTurn(gs_iNet, REGRESS_C_ulAbsent))
        fn_vNetFail("the turn did not come");
}

void REGRESS_fn_vWaitForOthers(void)
{
    if (!gs_bSession) /* the turns have not begun */
        return;
    gs_ulWaited += 1000 / REGRESS_C_ulFps;
    fn_vPassTurn();
    fn_vWaitTurn();
}

int REGRESS_fn_bOtherGroup(unsigned int ulAddress)
{
    unsigned int ulNet = SDL_Swap32BE(ulAddress) >> 8, ulOwn = SDL_Swap32BE(REGRESS_fn_ulNetAddress()) >> 8;

    return ulOwn != 0 && ulNet != 0x7F0000 && ulNet != ulOwn;
}

int REGRESS_fn_bLine(void)
{
    return gs_bLine && gs_bSession;
}

int REGRESS_fn_bLineCut(void)
{
    return REGRESS_fn_bLine() && gs_ulFrame >= gs_ulCutFirst && gs_ulFrame < gs_ulCutLast;
}

/* numbers of its own: the game's do not change with the line */
static unsigned int fn_ulLineRand(unsigned int ulNb)
{
    gs_ulLineRand = (gs_ulLineRand * 1103515245U + 12345U) & 0x7FFFFFFFU;
    return (gs_ulLineRand >> 8) % ulNb;
}

void REGRESS_fn_vPutPacket(unsigned int ulSocket, const char *p_cData, int iSize, const void *p_vAddress, int iAddressSize)
{
    unsigned int        ulLost = fn_ulLineRand(1000), ulLate = fn_ulLineRand(gs_ulJitter + 1);
    REGRESS_tdstPacket *p_stPacket;

    if (REGRESS_fn_bLineCut() || ulLost < gs_ulLoss)
        return;
    for (p_stPacket = gs_a_stPacket; p_stPacket < gs_a_stPacket + REGRESS_C_lMaxPackets && p_stPacket->p_cData != NULL; p_stPacket++)
        ;
    if (p_stPacket == gs_a_stPacket + REGRESS_C_lMaxPackets || iAddressSize > (int)sizeof(p_stPacket->a_cAddress))
        fn_vNetFail("too many packets on the line");
    p_stPacket->p_cData = SDL_malloc(iSize + 1);
    memcpy(p_stPacket->p_cData, p_cData, iSize);
    memcpy(p_stPacket->a_cAddress, p_vAddress, iAddressSize);
    p_stPacket->iSize = iSize;
    p_stPacket->iAddressSize = iAddressSize;
    p_stPacket->ulSocket = ulSocket;
    p_stPacket->ulTime = REGRESS_fn_ulClock(0) + gs_ulDelay + ulLate;
}

int REGRESS_fn_iGetPacket(unsigned int ulSocket, char *p_cData, int iSize, void *p_vAddress)
{
    REGRESS_tdstPacket *p_stPacket, *p_stFirst = NULL;

    for (p_stPacket = gs_a_stPacket; p_stPacket < gs_a_stPacket + REGRESS_C_lMaxPackets; p_stPacket++)
        if (p_stPacket->p_cData != NULL && p_stPacket->ulSocket == ulSocket && p_stPacket->ulTime <= REGRESS_fn_ulClock(0)
            && (p_stFirst == NULL || p_stPacket->ulTime < p_stFirst->ulTime))
            p_stFirst = p_stPacket;
    if (p_stFirst == NULL)
        return -1;
    if (iSize > p_stFirst->iSize)
        iSize = p_stFirst->iSize;
    memcpy(p_cData, p_stFirst->p_cData, iSize);
    memcpy(p_vAddress, p_stFirst->a_cAddress, p_stFirst->iAddressSize);
    SDL_free(p_stFirst->p_cData);
    p_stFirst->p_cData = NULL;
    return iSize;
}

static void fn_vLeaveTurns(void)
{
    if (gs_p_stInTurn == NULL || !(SDL_GetAtomicInt(gs_p_stInTurn) & (1 << gs_iNet)))
        return;
    SDL_AddAtomicInt(gs_p_stInTurn, -(1 << gs_iNet));
    fn_vPassTurn();
}

static void fn_vPipelineInteger(char *szName, int lValue)
{
    tdstGetSetParam stParam;

    memset(&stParam, 0, sizeof(stParam));
    stParam.eType = E_vt_Integer;
    stParam.uParam.lValue = lValue;
    SAV2_fn_vSetValueInPipeline(szName, &stParam);
}

/* the turns begin when everybody is there; until then each one goes on answering the others */
static void fn_vWaitForAll(int bUpdate)
{
    unsigned int ulWait;

    SDL_AddAtomicInt(gs_p_stInTurn, 1 << gs_iNet);
    for (ulWait = 0; SDL_GetAtomicInt(gs_p_stInTurn) != (1 << gs_iNbNet) - 1; ulWait += 10)
    {
        if (ulWait == REGRESS_C_ulAbsent)
            fn_vNetFail("not everybody came");
        SDL_Delay(10);
        if (bUpdate)
            NET_fn_vUpdate();
    }
}

static void fn_vStartNetMenu(void)
{
    gs_p_stInTurn = REGRESS_fn_p_stOpenTurns(gs_ulGroup, gs_iNbNet);
    if (gs_p_stInTurn == NULL)
        fn_vNetFail("no shared memory");
    fn_vWaitForAll(0);
    gs_bSession = 1;
    if (gs_iNet != 0)
        fn_vWaitTurn();
}

/* the steps of the developers' menu in the race levels: NetSetMode, NetSetPlayerName, then NetCreateGame, or NetSearchGames,
 * NetGetNumberOfGames and NetJoinGame.
 * In the memory that stays */
static void fn_vStartNet(void)
{
    char   szName[40], szGame[40];
    int    i, iWait;
    unsigned char ucBlock = HMU_fn_ucGetActualTempMemoryBlockUsed();

    gs_p_stInTurn = REGRESS_fn_p_stOpenTurns(gs_ulGroup, gs_iNbNet);
    if (gs_p_stInTurn == NULL)
        fn_vNetFail("no shared memory");

    HMU_fn_vSetActualTempMemoryBlock(E_ucHMUFixTempMemoryBlock);
    NET_fn_vSetMode(3);
    sprintf(szGame, "Regress%u", gs_ulGroup); /* a broadcast reaches the other groups too */
    sprintf(szName, "Player%d", gs_iNet + 1);
    NET_fn_vSetPlayerName(szName);
    if (gs_iNet == 0)
    {
        if (!NET_fn_lCreateGame("Game", szGame, gs_iNbNet))
            fn_vNetFail("no game opened");
    }
    else
    {
        /* another computer may be much slower: its game first */
        for (iWait = 0; gs_bNetFar && !(SDL_GetAtomicInt(gs_p_stInTurn) & 1); iWait += 10)
        {
            if (iWait == REGRESS_C_ulAbsent)
                fn_vNetFail("the host did not come");
            SDL_Delay(10);
        }
        for (iWait = 0; NET_fn_lGetNumberOfGames() == 0; iWait++)
        {
            if (iWait == 1500)
                fn_vNetFail("no game found");
            if (iWait % 100 == 0)
                NET_fn_vSearchGames(szGame);
            SDL_Delay(10);
            NET_fn_vUpdate();
        }
        if (!NET_fn_lJoinGame(0))
            fn_vNetFail("not joined");
    }
    fn_vWaitForAll(1);
    fprintf(gs_p_stOut, "# net: player %d at frame %u, after %u ms\n", NET_fn_lGetClientID(), gs_ulFrame, gs_ulWaited);
    if (gs_ulWaited > REGRESS_C_ulGather)
        fn_vNetFail("finding each other took too long");
    /* that took a different time in every run and instance. From here on all have the same; a second of packets lets the
     * session find its clock offset again */
    gs_bSession = 1;
    gs_ulWaited = REGRESS_C_ulGather;
    if (gs_iNet != 0)
        fn_vWaitTurn();
    for (i = 0; i < REGRESS_C_ulFps; i++)
    {
        gs_ulWaited += 17;
        gs_ulPolls = 0;
        NET_fn_vUpdate();
        fn_vPassTurn();
        fn_vWaitTurn();
    }
    HMU_fn_vSetActualTempMemoryBlock(ucBlock);
    fn_vPipelineInteger("itribe_gamemode", 6);
    fn_vPipelineInteger("iplayernumber", gs_iNbNet);
}

/* ---- per frame ---- */

static unsigned int fn_ulStep(void)
{
    return gs_bSession ? gs_ulStep : 1;
}

/* a frame of the script that has come since the last frame made */
static int fn_bIsNow(unsigned int ulFrame)
{
    return ulFrame <= gs_ulFrame && gs_ulFrame - ulFrame < fn_ulStep();
}

/* the main actor is the first player's in every instance: the own player is the actor of the same model with the own number */
static HIE_tdstSuperObject *fn_p_stOwnPlayer(void)
{
    HIE_tdstSuperObject *p_stFirst = g_stEngineStructure.a_hSO_CurrentMainPlayers[0], *p_stActor;

    if (gs_iNbNet == 0 || p_stFirst == NULL)
        return p_stFirst;
    for (p_stActor = gp_stDynamicWorld->hFirstElementDyn; p_stActor != NULL; p_stActor = p_stActor->hNextBrotherDyn)
    {
        if (p_stActor->ulTypeOfLinkedObject == HIE_C_ulActor && M_GetEngineObject(p_stActor)->h_Net != NULL
            && (unsigned char)M_GetEngineObject(p_stActor)->h_Net->cOwner == NET_fn_lGetPlayerID()
            && M_ObjectGetModelType(M_GetEngineObject(p_stActor)) == M_ObjectGetModelType(M_GetEngineObject(p_stFirst)))
            return p_stActor;
    }
    return p_stFirst;
}

static void fn_vWritePlayers(void)
{
    HIE_tdstSuperObject *p_stFirst = g_stEngineStructure.a_hSO_CurrentMainPlayers[0], *p_stActor;
    tdstEngineObject    *p_stObject;
    MTH3D_tdstVector     stPlace;

    if (g_stEngineStructure.eEngineMode != EM_ModePlaying || p_stFirst == NULL || gp_stDynamicWorld == NULL)
        return;
    for (p_stActor = gp_stDynamicWorld->hFirstElementDyn; p_stActor != NULL; p_stActor = p_stActor->hNextBrotherDyn)
    {
        if (p_stActor->ulTypeOfLinkedObject != HIE_C_ulActor || p_stActor->hGlobalMatrix == NULL)
            continue;
        p_stObject = M_GetEngineObject(p_stActor);
        if (p_stObject->h_Net == NULL || p_stObject->h_Net->cOwner < 1 || p_stObject->h_Net->cOwner > 4
            || M_ObjectGetModelType(p_stObject) != M_ObjectGetModelType(M_GetEngineObject(p_stFirst)))
            continue;
        POS_fn_vGetTranslationVector(p_stActor->hGlobalMatrix, &stPlace);
        fprintf(gs_p_stOut, "#p %d %.3f %.3f %.3f\n", p_stObject->h_Net->cOwner, stPlace.xX, stPlace.xY, stPlace.xZ);
    }
}

/* the system closes the connections of a program that ends: the others would lose this player at a moment of their own */
static void fn_vWaitForLast(void)
{
    unsigned int ulWait;

    for (ulWait = 0; gs_p_stInTurn != NULL && SDL_GetAtomicInt(gs_p_stInTurn) != 0 && ulWait < REGRESS_C_ulAbsent; ulWait += 10)
        SDL_Delay(10);
}

/* The gamepad of the test. SDL gets no other: the real ones of this computer stay out of the run */
static void fn_vPlugPad(int iPad)
{
    static const char *const a_szDriver[] =
    {
        SDL_HINT_JOYSTICK_HIDAPI, SDL_HINT_XINPUT_ENABLED, SDL_HINT_JOYSTICK_DIRECTINPUT, SDL_HINT_JOYSTICK_RAWINPUT,
        SDL_HINT_JOYSTICK_WGI, SDL_HINT_JOYSTICK_GAMEINPUT,
    };
    SDL_VirtualJoystickDesc stDesc;
    int                     i;

    if (gs_a_ulPad[iPad] != 0)
        return;
    for (i = 0; i < (int)(sizeof(a_szDriver) / sizeof(a_szDriver[0])); i++)
        SDL_SetHint(a_szDriver[i], "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    SDL_InitSubSystem(SDL_INIT_GAMEPAD);
    SDL_INIT_INTERFACE(&stDesc);
    stDesc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    stDesc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    stDesc.nbuttons = SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1;
    stDesc.name = "test";
    gs_a_ulPad[iPad] = SDL_AttachVirtualJoystick(&stDesc);
    gs_a_p_stPad[iPad] = SDL_OpenJoystick(gs_a_ulPad[iPad]);
    SDL_SetJoystickVirtualAxis(gs_a_p_stPad[iPad], SDL_GAMEPAD_AXIS_LEFT_TRIGGER, -32768);
    SDL_SetJoystickVirtualAxis(gs_a_p_stPad[iPad], SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, -32768);
}

static void fn_vPad(void)
{
    REGRESS_tdstInput stInput;
    int               i, iPad;

    for (i = 0; i < gs_iNbLines; i++)
        if (fn_bIsNow(gs_a_stLine[i].ulFirst) && gs_a_stLine[i].bPlug)
            fn_vPlugPad(gs_a_stLine[i].iPad);
        else if (fn_bIsNow(gs_a_stLine[i].ulFirst) && gs_a_stLine[i].bUnplug && gs_a_ulPad[gs_a_stLine[i].iPad] != 0)
        {
            SDL_CloseJoystick(gs_a_p_stPad[gs_a_stLine[i].iPad]);
            SDL_DetachVirtualJoystick(gs_a_ulPad[gs_a_stLine[i].iPad]);
            gs_a_ulPad[gs_a_stLine[i].iPad] = 0;
        }
    REGRESS_fn_vGetInput(&stInput);
    for (iPad = 0; iPad < REGRESS_C_iMaxPads; iPad++)
    {
        if (gs_a_ulPad[iPad] == 0)
            continue;
        for (i = 0; i <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT; i++)
            SDL_SetJoystickVirtualButton(gs_a_p_stPad[iPad], i, (stInput.a_ulPadButtons[iPad] >> i) & 1);
        for (i = 0; i < 2; i++)
            SDL_SetJoystickVirtualAxis(gs_a_p_stPad[iPad], SDL_GAMEPAD_AXIS_LEFTX + i,
                                       (Sint16)((int)((stInput.a_ulPadButtons[iPad] >> (29 + 2 * i) & 1) - (stInput.a_ulPadButtons[iPad] >> (28 + 2 * i) & 1)) * 32767));
    }
    if (SDL_WasInit(SDL_INIT_GAMEPAD))
        SDL_UpdateJoysticks();
}

static void fn_vPlaceAndEnd(void)
{
    REGRESS_tdstLine    *p_stLine;
    HIE_tdstSuperObject *p_stPlayer;

    for (p_stLine = gs_a_stLine; p_stLine < gs_a_stLine + gs_iNbLines; p_stLine++)
    {
        if (!fn_bIsNow(p_stLine->ulFirst))
            continue;
        if (p_stLine->bPlace && g_stEngineStructure.eEngineMode == EM_ModePlaying && (p_stPlayer = fn_p_stOwnPlayer()) != NULL)
            MEC_vInitTranslation(fn_p_stDynamGetDynamics(M_GetMSHandle(p_stPlayer, Dynam)), p_stPlayer, &p_stLine->stPlace);
        if (p_stLine->bEnd)
        {
            REGRESS_fn_vResetSockets(); /* as the system does, but before the next instance has its turn */
            fn_vLeaveTurns();
            fprintf(gs_p_stOut, "# end\n");
            fclose(gs_p_stOut);
            REGRESS_fn_vDie();
        }
    }
}

void REGRESS_fn_vFrame(void)
{
    static Uint64 s_ullNext;
    unsigned int  i;

    while (gs_bReal && SDL_GetTicks() < s_ullNext)
        SDL_Delay(1);
    s_ullNext = SDL_GetTicks() + 16;
    if (gs_ulFrame > 0)
        fn_vHashFrame();
    if (gs_ulFrame > 0 && REGRESS_fn_bLine())
        fn_vWritePlayers();
    if (gs_ulDump != 0 && gs_ulFrame == gs_ulDump + 1)
        fn_vDumpFrame();
    if (gs_p_stInTurn != NULL)
    {
        for (i = 0; i < fn_ulStep(); i++)
        {
            fn_vPassTurn();
            fn_vWaitTurn();
        }
    }
    else if (gs_bNetMenu)
        fn_vStartNetMenu();
    else if (gs_iNbNet != 0 && g_stEngineStructure.eEngineMode == EM_ModeChangeLevel)
        fn_vStartNet();
    if (gs_szLevel != NULL)
        fn_vNextLevel();
    fn_vPlaceAndEnd();
    fn_vPad();
    if (gs_ulFrame >= gs_ulNbFrames)
    {
        fn_vLeaveTurns();
        fprintf(gs_p_stOut, "# end\n");
        fclose(gs_p_stOut);
        fn_vWaitForLast();
        _Exit(0);
    }
    if (gs_ulFrame % 64 == 0)
        fflush(gs_p_stOut); /* a run that hangs or crashes keeps its lines */
    gs_ulFrame += fn_ulStep();
    gs_ulPolls = 0;
}
