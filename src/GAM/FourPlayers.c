/* Three and four players on one machine: what the data have for them and nothing leads to (UnusedContent=1 in Ubi.ini). The page where
 * up to four choose their characters takes the place of the one for two, and in races and battles the further pads are connected. */
#include "AI.h"
#include "GAM.h"
#include "GLI.h"
#include "AGO/AGO_pub.h"
#include "AI/DsgMem.h"
#include "GAM/Edition.h"
#include "GAM/FourPlayers.h"
#include "GAM/MenuHidden.h"
#include "GAM/MenuTool.h"
#include "GAM/Specif/PC/LoadGame.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "INO/INO.h"
#include "INO/Specif/PC_INO.h"
#include "IPT/IPT_Str.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Pad.h"
#include "SPO/HieExt.h"
#include "TXT/DisplayText.h"
#include <SDL3/SDL_stdinc.h>
#include <stdio.h>
#include <string.h>

#define C_szCharacterPage   "XTE_CharachterSelectionSingle_I1"
#define C_lTextPointed  50      /* texts of the menu: the name of the button pointed to */
#define C_lTextPlayer   160     /* whose turn it is, Rayman Arena */
#define C_lTextFourth   54      /* of the fourth player on the page for four */
#define C_xWheelX       49.2    /* its middle, in hundredths of the screen */
#define C_xWheelY       53.7
#define C_xWheelScale   5.8     /* 40 is the edge of the button in the middle */
#define C_lTwoPlayers       7       /* behaviours of the page: the first of two players chooses; up to four choose at once */
#define C_lFourPlayers      4
#define C_ucSecondPad       1
#define C_ucThirdPad        4
#define C_ucFourthPad       6
#define C_lSecondPad        2       /* behaviours of a player's control in a battle: reads pad 1; waits for its device */
#define C_lWaitForDevice    10
#define C_lNoReflex         1
#define C_lMaxNodes         256     /* the first of these has 183 in 14 rules */
#define C_lMaxRules         16

static unsigned char gs_bFourthInvited;     /* on the page for four players, where the fourth has not joined yet */

static void fn_vGetPageVector(tdstEngineObject *p_stPage, int iVariable, MTH3D_tdstVector *p_stVector)
{
    tdstGetSetParam stValue;

    fn_ucGetDsgVar((unsigned char)iVariable, 0, p_stPage->h_Brain->p_stMind, &stValue);
    *p_stVector = M_GetSetParam_stVertexValue(&stValue);
}

/* A disc shines behind the character of each player. The scripts make the one of the first player only, for the page for two, and its
 * place is not the one he has here; the others are copies of it. */
static void fn_vMakeDiscs(tdstEngineObject *p_stPage, int iMore)
{
    static const float a_a_xPlace[4][2] = { { -2.0f, 0.2f }, { 2.0f, 0.2f }, { -2.0f, -1.6f }, { 2.0f, -1.6f } };   /* right, up */
    HIE_tdstSuperObject     *p_stFirst, *p_stDisc;
    POS_tdstCompletePosition stMatrix;
    MTH3D_tdstVector         stRight, stUp, stFirst, stPlace;
    tdstGetSetParam          stValue;
    float                    xRight, xUp;
    int                      i;

    fn_ucGetDsgVar((unsigned char)(27 + iMore), 0, p_stPage->h_Brain->p_stMind, &stValue);
    p_stFirst = M_GetSetParam_p_stSupObjValue(&stValue);
    if (p_stFirst == NULL)
        return;
    fn_vGetPageVector(p_stPage, 36 + iMore, &stRight);
    fn_vGetPageVector(p_stPage, 38 + iMore, &stUp);
    stMatrix = *p_stFirst->hGlobalMatrix;
    POS_fn_vGetTranslationVector(&stMatrix, &stFirst);
    for (i = 0; i < 4; i++)
    {
        xRight = a_a_xPlace[i][0] - 1.6f;       /* from where the scripts have put the first */
        xUp = a_a_xPlace[i][1] + 1.3f;
        stPlace.xX = stFirst.xX + stRight.xX * xRight + stUp.xX * xUp;
        stPlace.xY = stFirst.xY + stRight.xY * xRight + stUp.xY * xUp;
        stPlace.xZ = stFirst.xZ + stRight.xZ * xRight + stUp.xZ * xUp;
        POS_fn_vSetTranslationVector(&stMatrix, &stPlace);
        p_stDisc = i == 0 ? p_stFirst : fn_p_stAllocateAlways(M_ObjectGetModelType(M_GetEngineObject(p_stFirst)), gp_stDynamicWorld,
                                                              p_stFirst, 0, &stMatrix);
        if (p_stDisc == NULL)
            continue;
        *p_stDisc->hGlobalMatrix = stMatrix;
        HIE_fn_vComputeNewRelativeMatrix(p_stDisc);
        M_Full_GetSetParam_Perso(&stValue, p_stDisc);
        fn_ucSetDsgVar((unsigned char)(27 + iMore), (unsigned char)i, p_stPage->h_Brain->p_stMind, &stValue);
    }
}

/* The scripts of the page for four count the buttons as on a PlayStation pad */
static void fn_vSetLayout(unsigned char bPlayStation)
{
    INO_fn_vSetPadLayout(IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + C_ucSecondPad].hDeviceHandle, bPlayStation);
    INO_fn_vSetPadLayout(IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + C_ucThirdPad].hDeviceHandle, bPlayStation);
    INO_fn_vSetPadLayout(IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + C_ucFourthPad].hDeviceHandle, bPlayStation);
}

/* The first player has the mouse, as everywhere in the menu: its way from the middle of the wheel does for the stick. The second pad has
 * neither a stick nor the scripts' buttons in the menu. */
static void fn_vSetPointers(void)
{
    static IPT_tdstEntryElement a2_stAxis[2];
    tdstEngineObject           *p_stMouse = GAM_fn_p_stFindMenuActor("FRA_MouseController_I1");
    double                      xX, xY;

    xX = (GAM_fn_xGetMenuVariable(p_stMouse, 0) - C_xWheelX) * C_xWheelScale * GLI_fn_lDisplayModeWidth() / GLI_fn_lDisplayModeHeight();
    xY = (GAM_fn_xGetMenuVariable(p_stMouse, 1) - C_xWheelY) * C_xWheelScale;
    a2_stAxis[0].xAnalogicValue = (float)SDL_clamp(xX, -100.0, 100.0);
    a2_stAxis[1].xAnalogicValue = (float)SDL_clamp(xY, -100.0, 100.0);
    IPT_fn_vSetJoystickAxesForPadNumber(0, &a2_stAxis[0], &a2_stAxis[1]);
    IPT_fn_vSetJoystickAxesForPadNumber(1, IPT_fn_hGetEntryActionHandle("Action_Pad1_LeftAnalog_X"), IPT_fn_hGetEntryActionHandle("Action_Pad1_LeftAnalog_Y"));
}

/* The others may join when their pads are there; who has joined stays when the second player goes, whose going switches them off */
static void fn_vListenToPad(const char *szControl, unsigned char ucPad, int bJoined)
{
    tdstEngineObject *p_stControl = GAM_fn_p_stFindMenuActor(szControl);

    GAM_fn_vSetMenuVariable(p_stControl, 42, IPT_fn_bIsValidJoystick(ucPad));
    GAM_fn_vSetMenuVariable(p_stControl, 47, bJoined);
}

/* The page where up to four players join with START. No script leads to it: it takes the place of the one for two, who choose one after
 * the other, when a third pad is there. Its variables are three numbers further on in Rayman Arena. */
static void fn_vOpenFourPlayers(void)
{
    tdstEngineObject *p_stPage;
    tdstIntelligence *p_stIntelligence;
    tdstScriptAI     *p_stScript;
    MTH3D_tdstVector  stNowhere = { 0.0f, 0.0f, 0.0f };
    int               iMore = GAM_g_eEdition == GAM_eRaymanArena ? 3 : 0;

    p_stPage = GAM_fn_p_stFindMenuActor(C_szCharacterPage);
    if (p_stPage == NULL)
        return;
    p_stIntelligence = AI_M_p_stGetIntelligence(p_stPage->h_Brain->p_stMind);
    p_stScript = *p_stIntelligence->p_p_stScriptAI;
    if (p_stIntelligence->p_stCurrentComport == &p_stScript->p_stComport[C_lTwoPlayers])
    {
        fn_ucChangeComportIntell(p_stIntelligence, &p_stScript->p_stComport[C_lFourPlayers]);
        fn_vMakeDiscs(p_stPage, iMore);
        GAM_fn_vSetMenuVariable(GAM_fn_p_stFindMenuActor("FRA_Menu_Target_I1"), 44, 1); /* the wheel in the middle, further away */
        GAM_fn_vSetMenuVariable(GAM_fn_p_stFindMenuActor("FRA_Menu_Target_I1"), 50, 0); /* each points with his own stick */
        GAM_fn_vSetMenuVariable(GAM_fn_p_stFindMenuActor("FRA_Menu_Target_I1"), 51, 1); /* the first too */
        GAM_fn_vSetMenuVariable(p_stPage, (unsigned char)(2 + iMore), 1);       /* players */
        GAM_fn_vSetMenuVariable(p_stPage, (unsigned char)(22 + iMore), 0);      /* the second has joined */
    }
    if (p_stIntelligence->p_stCurrentComport != &p_stScript->p_stComport[C_lFourPlayers])
        return;
    gs_bFourthInvited = GAM_fn_xGetMenuVariable(p_stPage, (unsigned char)(24 + iMore)) == 0.0;
    fn_vSetLayout(1);
    fn_vSetPointers();
    JFFTXT_vAddText(C_lTextPointed, &stNowhere, (unsigned char *)" ", 0.0f);      /* of the page for two, which took them away itself */
    JFFTXT_vAddText(C_lTextPlayer, &stNowhere, (unsigned char *)" ", 0.0f);
    if (GAM_fn_xGetMenuVariable(p_stPage, (unsigned char)(22 + iMore)) != 0.0)
    {
        GAM_fn_vSetMenuVariable(p_stPage, (unsigned char)(33 + iMore), 1);      /* an adapter is there: the others may join */
        fn_vListenToPad("PAO_MultiControl_I3", C_ucThirdPad, GAM_fn_xGetMenuVariable(p_stPage, (unsigned char)(23 + iMore)) != 0.0);
        fn_vListenToPad("DSO_MultiControl_I4", C_ucFourthPad, GAM_fn_xGetMenuVariable(p_stPage, (unsigned char)(24 + iMore)) != 0.0);
    }
}

/* The buttons of a further pad do what the same ones of the second pad do, also after they have been chosen anew in the options */
static void fn_vTakeButtons(unsigned char ucPad)
{
    static const char *const a_szButton[] =
    {
        "Triangle", "Circle", "Cross", "Square", "L2", "R2", "L1", "R1", "Select", "Start"
    };
    char szName[40], szOfSecond[40];
    int  i;

    for (i = 0; i < (int)(sizeof(a_szButton) / sizeof(a_szButton[0])); i++)
    {
        sprintf(szName, "Action_Pad%d_%s", ucPad, a_szButton[i]);
        sprintf(szOfSecond, "Action_Pad1_%s", a_szButton[i]);
        IPT_fn_vSetUniqueValueForHandle(IPT_fn_hGetEntryActionHandle(szName),
                                        IPT_fn_ulGetUniqueValueForHandle(IPT_fn_hGetEntryActionHandle(szOfSecond)));
    }
}

static IPT_tdstEntryElement *fn_hGetPadAction(unsigned char ucPad, const char *szAction)
{
    char szName[40];

    sprintf(szName, "Action_Pad%d_%s", ucPad, szAction);
    return IPT_fn_hGetEntryActionHandle(szName);
}

/* The scripts of a race know two pads and give every other player the keyboard */
static void fn_vConnectPadInRace(unsigned char ucPad)
{
    static const char *const a_szButton[] =
    {
        "Triangle", "Circle", "Cross", "Square", "L2", "R2", "L1", "R1",
        "Select", "Start", "Triangle", "Cross", "Up", "Right", "Down", "Left"       /* the third and fourth of these: back and confirm */
    };
    IPT_tdstDevice       *p_stPad = &IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + ucPad];
    IPT_tdstEntryElement *hNothing;
    int                   i;

    if (p_stPad->hKeyUp == NULL || p_stPad->hKeyUp->p_szActionName == NULL || strcmp(p_stPad->hKeyUp->p_szActionName, "Action_Clavier_Haut") != 0)
        return;
    for (i = 0; i < (int)(sizeof(a_szButton) / sizeof(a_szButton[0])); i++)
        p_stPad->hJoystickButtons[i] = fn_hGetPadAction(ucPad, a_szButton[i]);
    hNothing = IPT_fn_hGetEntryActionHandle("Action_Vide");
    IPT_fn_vSetKeyboardAxesForPadNumber(ucPad, hNothing, hNothing, hNothing, hNothing, hNothing);
    IPT_fn_vSetJoystickAxesForPadNumber(ucPad, fn_hGetPadAction(ucPad, "AxeX"), fn_hGetPadAction(ucPad, "AxeY"));
    fn_vTakeButtons(ucPad);
}

/* In a battle the control of a player waits for one of the devices its scripts know: pad 0, pad 1, network, keyboard. For a further pad it
 * gets a copy of the behaviour for pad 1 with the buttons of that pad; the stick is read by the number of the pad there already. */
static void fn_vConnectPadInBattle(const char *szControl)
{
    static tdstNodeInterpret a2_stNode[2][C_lMaxNodes];
    static tdstTreeInterpret a2_stRule[2][C_lMaxRules];
    static tdstComport       a_stComport[2];
    tdstEngineObject        *p_stControl = GAM_fn_p_stFindMenuActor(szControl);
    tdstIntelligence        *p_stIntelligence;
    tdstComport             *p_stFirst, *p_stCopy;
    tdstNodeInterpret       *p_stNode, *p_stFrom;
    unsigned char            ucPad;
    int                      i, iPad;

    if (p_stControl == NULL || p_stControl->h_Brain == NULL)
        return;
    p_stIntelligence = AI_M_p_stGetIntelligence(p_stControl->h_Brain->p_stMind);
    p_stFirst = (*p_stIntelligence->p_p_stScriptAI)->p_stComport;
    ucPad = (unsigned char)GAM_fn_xGetMenuVariable(p_stControl, 0);
    if (p_stIntelligence->p_stCurrentComport != &p_stFirst[C_lWaitForDevice] || (ucPad != C_ucThirdPad && ucPad != C_ucFourthPad))
        return;
    iPad = ucPad == C_ucFourthPad;
    p_stCopy = &a_stComport[iPad];
    *p_stCopy = p_stFirst[C_lSecondPad];
    p_stCopy->ucNbRules--;      /* the last: many buttons at once, for the programmers */
    p_stCopy->p_stRules = a2_stRule[iPad];
    p_stNode = a2_stNode[iPad];
    for (i = 0; i < p_stCopy->ucNbRules && i < C_lMaxRules; i++)
    {
        p_stCopy->p_stRules[i] = p_stFirst[C_lSecondPad].p_stRules[i];
        p_stCopy->p_stRules[i].p_stNodeInterpret = p_stNode;
        p_stFrom = p_stFirst[C_lSecondPad].p_stRules[i].p_stNodeInterpret;
        do
        {
            if (p_stNode == &a2_stNode[iPad][C_lMaxNodes])
                return;
            *p_stNode = *p_stFrom;
            if (p_stFrom->eType == E_ti_Button)
                p_stNode->uId.hInputAction = fn_hGetPadAction(ucPad, p_stFrom->uId.hInputAction->p_szActionName + sizeof("Action_Pad1_") - 1);
            p_stNode++;
        } while (!M_IsTheEndOfTree(p_stFrom++));
    }
    IPT_fn_vSetJoystickAxesForPadNumber2(ucPad, fn_hGetPadAction(ucPad, "AxeX"), fn_hGetPadAction(ucPad, "AxeY"),
                                         fn_hGetPadAction(ucPad, "AxeV"), fn_hGetPadAction(ucPad, "AxeZ"));
    fn_vTakeButtons(ucPad);
    fn_ucChangeComportIntell(p_stIntelligence, p_stCopy);
    p_stIntelligence = AI_M_p_stGetReflex(p_stControl->h_Brain->p_stMind);
    fn_ucChangeComportIntell(p_stIntelligence, &(*p_stIntelligence->p_p_stScriptAI)->p_stComport[C_lNoReflex]);
}

/* After the scripts: they write to the third and the fourth player on one line, which both do not fit, and that a controller is missing */
void GAM_fn_vPlaceTextsOfFourPlayers(void)
{
    if (!gs_bFourthInvited)
        return;
    g_JFFTXT[C_lTextFourth].a3_Pos[1] += 50.0f;
    if (!IPT_fn_bIsValidJoystick(C_ucFourthPad))
        TXT_vSetTransparence(C_lTextFourth, 0);
}

/* Every frame, before the scripts run */
void GAM_fn_vUpdateFourPlayers(void)
{
    if (!GAM_g_ucUnusedContent)
        return;
    gs_bFourthInvited = 0;
    fn_vSetLayout(0);
    if (g_stEngineStructure.eEngineMode == EM_ModePlaying && IPT_fn_bIsValidJoystick(C_ucThirdPad))
    {
        if (SDL_strcasecmp(fn_p_szGetLevelName(), "menu") == 0)
            fn_vOpenFourPlayers();
        else
        {
            fn_vConnectPadInRace(C_ucThirdPad);
            fn_vConnectPadInRace(C_ucFourthPad);
            fn_vConnectPadInBattle("PAO_MultiControl_I3");
            fn_vConnectPadInBattle("DSO_MultiControl_I4");
        }
    }
}
