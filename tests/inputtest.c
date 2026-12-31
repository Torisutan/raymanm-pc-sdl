/* The input devices (src/INO/Specif/SDL_INO.c) on SDL's own keyboard, mouse and joystick state: keys, text, mouse, gamepads plugged in
 * and out, rumble. Runs on SDL's dummy video driver with virtual joysticks: no window, no real device. */
#define SDL_MAIN_HANDLED
#include "cpa_std.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <string.h>
#include "ERM/CpaError.h"
#include "MMG/CpaMmg.h"
#include "MMG/ErrMmg.h"
#include "HMU.h"
#include "INO/INO.h"
#include "INO/Specif/PC_INO.h"
#include "INO/Joystick.h"
#include "IPT/IPT.h"
#include "IPT/IPT_Main.h"
#include "IPT/IPT_Pad.h"
#include "IPT/IPT_Anal.h"
#include "IPT/Specif/PC_Anal.h"

/* SDL's side of its drivers: SDL is linked statically */
extern bool SDL_SendKeyboardKey(Uint64 timestamp, SDL_KeyboardID keyboardID, int rawcode, SDL_Scancode scancode, bool down);
extern void SDL_SendMouseMotion(Uint64 timestamp, SDL_Window *window, SDL_MouseID mouseID, bool relative, float x, float y);
extern void SDL_SendMouseButton(Uint64 timestamp, SDL_Window *window, SDL_MouseID mouseID, Uint8 button, bool down);
extern void SDL_SendMouseWheel(Uint64 timestamp, SDL_Window *window, SDL_MouseID mouseID, float x, float y, SDL_MouseWheelDirection direction);

static SDL_Window *gs_p_stWindow;
static int         gs_iChecks, gs_iErrors;
static Uint16      gs_uwLow, gs_uwHigh;

#define CHECK(lValue, lWanted) fn_vCheck(__LINE__, #lValue, (int)(lValue), (int)(lWanted))

static void fn_vCheck(int _iLine, const char *_sz, int _lValue, int _lWanted)
{
    gs_iChecks++;
    if (_lValue != _lWanted)
    {
        gs_iErrors++;
        printf("line %d: %s is %d, not %d\n", _iLine, _sz, _lValue, _lWanted);
    }
}

static void fn_vEvents(void)
{
    SDL_Event stEvent;

    while (SDL_PollEvent(&stEvent))
        if (stEvent.type == SDL_EVENT_JOYSTICK_ADDED || stEvent.type == SDL_EVENT_JOYSTICK_REMOVED)
            IPT_fn_vUpdatePads();
        else if (stEvent.type == SDL_EVENT_MOUSE_WHEEL)
            INO_fn_vAddWheel(stEvent.wheel.y);
}

/**** Keyboard ****/

static INO_tdhDevice gs_hKeyboard;

static void fn_vKey(SDL_Scancode _eKey, bool _bDown)
{
    SDL_SendKeyboardKey(0, 1, 0, _eKey, _bDown);
    fn_vEvents();
}

/* the character that the key gives when it goes down */
static int fn_iType(SDL_Scancode _eKey)
{
    int iChar;

    fn_vKey(_eKey, true);
    CHECK(INO_M_wReadDevice(gs_hKeyboard), 1);
    iChar = INO_PC_M_pKeyboardState(gs_hKeyboard)->wLastASCII;
    fn_vKey(_eKey, false);
    INO_M_wReadDevice(gs_hKeyboard);
    return iChar;
}

static void fn_vTestKeyboard(void)
{
    static const struct { SDL_Scancode eKey; int iCode; } a_stKey[] =
    {
        { SDL_SCANCODE_ESCAPE, 0x01 }, { SDL_SCANCODE_Q, 0x10 }, { SDL_SCANCODE_RETURN, 0x1C }, { SDL_SCANCODE_LCTRL, 0x1D },
        { SDL_SCANCODE_SPACE, 0x39 }, { SDL_SCANCODE_F1, 0x3B }, { SDL_SCANCODE_NUMLOCKCLEAR, 0x45 }, { SDL_SCANCODE_KP_ENTER, 0x9C },
        { SDL_SCANCODE_RCTRL, 0x9D }, { SDL_SCANCODE_UP, 0xC8 }, { SDL_SCANCODE_LEFT, 0xCB }, { SDL_SCANCODE_RIGHT, 0xCD },
        { SDL_SCANCODE_DOWN, 0xD0 }, { SDL_SCANCODE_DELETE, 0xD3 },
    };
    INO_tdstKeyboardState *p_stState;
    int                    i;

    gs_hKeyboard = INO_fn_hCreateDevice(INO_C_uwKeyboard, 2);
    p_stState = INO_PC_M_pKeyboardState(gs_hKeyboard);
    CHECK(INO_PC_M_pKeyboardCaps(gs_hKeyboard)->wIsAzerty, 0);
    for (i = 0; i < (int)SDL_arraysize(a_stKey); i++)
    {
        INO_M_wReadDevice(gs_hKeyboard);
        fn_vKey(a_stKey[i].eKey, true);
        INO_M_wReadDevice(gs_hKeyboard);
        CHECK(p_stState->a_ucTabKey[p_stState->wCurrentTab][a_stKey[i].iCode], 0x80);
        CHECK(INO_PC_M_bKeyJustPressed(p_stState, a_stKey[i].iCode), 1);
        CHECK(p_stState->wLastKey, a_stKey[i].iCode);
        fn_vKey(a_stKey[i].eKey, false);
        INO_M_wReadDevice(gs_hKeyboard);
        CHECK(INO_PC_M_bKeyJustReleased(p_stState, a_stKey[i].iCode), 1);
    }
    SDL_SetModState(SDL_KMOD_NONE);
    CHECK(fn_iType(SDL_SCANCODE_A), 'a');
    CHECK(fn_iType(SDL_SCANCODE_1), '1');
    CHECK(fn_iType(SDL_SCANCODE_BACKSPACE), 8);
    CHECK(fn_iType(SDL_SCANCODE_RETURN), 13);
    CHECK(fn_iType(SDL_SCANCODE_ESCAPE), 27);
    CHECK(fn_iType(SDL_SCANCODE_DELETE), 0);
    CHECK(fn_iType(SDL_SCANCODE_UP), 0);
    CHECK(fn_iType(SDL_SCANCODE_KP_7), 0);
    CHECK(fn_iType(SDL_SCANCODE_KP_PLUS), '+');
    SDL_SetModState(SDL_KMOD_NUM);
    CHECK(fn_iType(SDL_SCANCODE_KP_7), '7');
    CHECK(fn_iType(SDL_SCANCODE_KP_0), '0');
    SDL_SetModState(SDL_KMOD_CAPS);
    CHECK(fn_iType(SDL_SCANCODE_A), 'A');
    CHECK(fn_iType(SDL_SCANCODE_1), '1');
    SDL_SetModState(SDL_KMOD_NONE);
    fn_vKey(SDL_SCANCODE_LSHIFT, true);
    INO_M_wReadDevice(gs_hKeyboard);     /* of two keys in one read only one gives its character */
    CHECK(fn_iType(SDL_SCANCODE_A), 'A');
    CHECK(fn_iType(SDL_SCANCODE_1), '!');
    fn_vKey(SDL_SCANCODE_LSHIFT, false);
    fn_vKey(SDL_SCANCODE_LCTRL, true);
    INO_M_wReadDevice(gs_hKeyboard);
    CHECK(fn_iType(SDL_SCANCODE_C), 3);
    fn_vKey(SDL_SCANCODE_LCTRL, false);
}

/**** Mouse ****/

static void fn_vTestMouse(void)
{
    static const int       a_iButton[4] = { SDL_BUTTON_LEFT, SDL_BUTTON_RIGHT, SDL_BUTTON_MIDDLE, SDL_BUTTON_X1 };
    INO_tdhDevice          hMouse;
    INO_PC_tdstMouseState *p_stState;
    int                    i;

    IPT_PC_g_bMouseEnabled = 1;
    hMouse = INO_PC_hCreateMouseDevice(2);
    p_stState = (INO_PC_tdstMouseState *)hMouse->m_p_stState;
    /* INO_PC_wInitMouseState needs a Direct3D device */
    p_stState->m_ucStatus |= INO_C_ucGLDLink;
    p_stState->fAxis = 1.0f;

    SDL_SendMouseMotion(0, gs_p_stWindow, 1, false, 100.0f, 100.0f);
    fn_vEvents();
    INO_M_wReadDevice(hMouse);
    SDL_SendMouseMotion(0, gs_p_stWindow, 1, false, 130.0f, 80.0f);
    SDL_SendMouseWheel(0, gs_p_stWindow, 1, 0.0f, -1.0f, SDL_MOUSEWHEEL_NORMAL);
    fn_vEvents();
    CHECK(INO_M_wReadDevice(hMouse), 1);
    CHECK(p_stState->lRawX, 30);
    CHECK(p_stState->lRawY, -20);
    CHECK(p_stState->lRawZ, -120);
    CHECK(p_stState->fPosX * 639.0f + 0.5f, 130);
    CHECK(p_stState->fPosY * 479.0f + 0.5f, 80);
    INO_M_wReadDevice(hMouse);
    CHECK(p_stState->lRawX | p_stState->lRawY | p_stState->lRawZ, 0);
    for (i = 0; i < 4; i++)
    {
        SDL_SendMouseButton(0, gs_p_stWindow, 1, (Uint8)a_iButton[i], true);
        fn_vEvents();
        INO_M_wReadDevice(hMouse);
        CHECK(p_stState->ulButtons, 1 << i);
        SDL_SendMouseButton(0, gs_p_stWindow, 1, (Uint8)a_iButton[i], false);
        fn_vEvents();
        INO_M_wReadDevice(hMouse);
        CHECK(p_stState->ulButtons, 0);
    }
}

/**** Gamepads ****/

static bool SDLCALL fn_bRumble(void *_p_v, Uint16 _uwLow, Uint16 _uwHigh)
{
    gs_uwLow = _uwLow;
    gs_uwHigh = _uwHigh;
    return true;
}

static SDL_JoystickID fn_ulPlugIn(bool _bGamepad, SDL_Joystick **_pp_stJoystick)
{
    SDL_VirtualJoystickDesc stDesc;
    SDL_JoystickID          ulId;

    SDL_INIT_INTERFACE(&stDesc);
    stDesc.type = _bGamepad ? SDL_JOYSTICK_TYPE_GAMEPAD : SDL_JOYSTICK_TYPE_FLIGHT_STICK;
    stDesc.naxes = _bGamepad ? SDL_GAMEPAD_AXIS_COUNT : 3;
    stDesc.nbuttons = _bGamepad ? SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1 : 4;
    stDesc.nhats = _bGamepad ? 0 : 1;
    stDesc.name = "test";
    stDesc.Rumble = fn_bRumble;
    ulId = SDL_AttachVirtualJoystick(&stDesc);
    *_pp_stJoystick = SDL_OpenJoystick(ulId);
    fn_vEvents();
    return ulId;
}

static INO_tdhDevice fn_hPad(int _i)
{
    return IPT_g_hInputStructure.a_stDevice[IPT_E_Pad00DeviceEvent + _i].hDeviceHandle;
}

static void fn_vReadPads(void)
{
    SDL_UpdateJoysticks();
    fn_vEvents();
    INO_fn_wReadAllDevices(INO_C_uwJoystick, INO_C_wConnectedDevices);
}

static void fn_vTestPads(void)
{
    static const SDL_GamepadButton a_eButton[10] =
    {
        SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST, SDL_GAMEPAD_BUTTON_NORTH,
        SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_BACK, SDL_GAMEPAD_BUTTON_START,
        SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_BUTTON_RIGHT_STICK,
    };
    SDL_Joystick        *p_stPad, *p_stStick, *p_stOther;
    SDL_JoystickID       ulPad;
    INO_tdhDevice        hPad;
    INO_PC_tdstJoyState *p_stState;
    IPT_tdstEntryElement stKey;
    IPT_tdstEntryElement *p_stLeft, *p_stRight, *p_stUp, *p_stDown, *p_stSpeedUp;
    int                  i;

    CHECK(INO_fn_wGetNbDevices(INO_C_uwJoystick), 0);
    CHECK(IPT_fn_bIsJoystickControlAvailable(), 0);
    IPT_fn_vSetKeyboardAxesForPadNumber(0, &stKey, &stKey, &stKey, &stKey, &stKey);     /* as a level's scripts do */
    ulPad = fn_ulPlugIn(true, &p_stPad);
    IPT_fn_vGetKeyboardAxesForPadNumber(0, &p_stLeft, &p_stRight, &p_stUp, &p_stDown, &p_stSpeedUp);
    CHECK(p_stLeft == &stKey && p_stRight == &stKey && p_stUp == &stKey && p_stDown == &stKey && p_stSpeedUp == &stKey, 1);
    CHECK(INO_fn_wGetNbDevices(INO_C_uwJoystick), 1);
    CHECK(IPT_fn_bIsJoystickControlAvailable(), 1);
    hPad = fn_hPad(0);
    if (hPad == NULL)
        return;
    CHECK(IPT_fn_bIsValidJoystick(0), 1);
    CHECK(IPT_fn_bIsValidJoystick(1), 0);
    p_stState = INO_PC_M_pJoyState(hPad);
    for (i = SDL_GAMEPAD_AXIS_LEFT_TRIGGER; i <= SDL_GAMEPAD_AXIS_RIGHT_TRIGGER; i++)
        SDL_SetJoystickVirtualAxis(p_stPad, i, -32768);     /* at rest */
    fn_vReadPads();
    CHECK(p_stState->ulButtons, 0);
    CHECK(p_stState->uwDirection, 0);
    for (i = 0; i < 10; i++)
    {
        SDL_SetJoystickVirtualButton(p_stPad, a_eButton[i], true);
        fn_vReadPads();
        CHECK(p_stState->ulButtons, 1 << i);
        CHECK(INO_PC_M_bJoystickButtonJustPressed(hPad, 1U << i), 1);
        CHECK(IPT_fn_bAButtonPadJustPressed(), 1);
        SDL_SetJoystickVirtualButton(p_stPad, a_eButton[i], false);
        fn_vReadPads();
        CHECK(p_stState->ulButtons, 0);
    }
    for (i = 0; i < 2; i++)
    {
        SDL_SetJoystickVirtualAxis(p_stPad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER + i, 32767);
        fn_vReadPads();
        CHECK(p_stState->ulButtons, 1 << (10 + i));
        SDL_SetJoystickVirtualAxis(p_stPad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER + i, -32768);
    }
    SDL_SetJoystickVirtualAxis(p_stPad, SDL_GAMEPAD_AXIS_LEFTX, 32767);
    SDL_SetJoystickVirtualAxis(p_stPad, SDL_GAMEPAD_AXIS_RIGHTY, -20000);
    fn_vReadPads();
    CHECK(p_stState->a_lAxis[0], 32767);
    CHECK(p_stState->a_lAxis[1], 0);
    CHECK(p_stState->a_lAxis[4], -20000);
    CHECK(p_stState->uwDirection, C_ulJoyRight);
    SDL_SetJoystickVirtualAxis(p_stPad, SDL_GAMEPAD_AXIS_LEFTX, 0);
    SDL_SetJoystickVirtualButton(p_stPad, SDL_GAMEPAD_BUTTON_DPAD_UP, true);
    SDL_SetJoystickVirtualButton(p_stPad, SDL_GAMEPAD_BUTTON_DPAD_LEFT, true);
    fn_vReadPads();
    CHECK(p_stState->uwDirection, (C_ulJoyLeft) | (C_ulJoyUp));
    SDL_SetJoystickVirtualButton(p_stPad, SDL_GAMEPAD_BUTTON_DPAD_UP, false);
    SDL_SetJoystickVirtualButton(p_stPad, SDL_GAMEPAD_BUTTON_DPAD_LEFT, false);

    /* a joystick without a gamepad layout is the second one */
    fn_ulPlugIn(false, &p_stStick);
    CHECK(INO_fn_wGetNbDevices(INO_C_uwJoystick), 2);
    CHECK(fn_hPad(0) == hPad, 1);
    CHECK(fn_hPad(1) != NULL, 1);
    if (fn_hPad(1) != NULL)
    {
        SDL_SetJoystickVirtualAxis(p_stStick, 2, 1234);
        SDL_SetJoystickVirtualButton(p_stStick, 3, true);
        SDL_SetJoystickVirtualHat(p_stStick, 0, SDL_HAT_DOWN);
        fn_vReadPads();
        CHECK(INO_PC_M_pJoyState(fn_hPad(1))->a_lAxis[2], 1234);
        CHECK(INO_PC_M_pJoyState(fn_hPad(1))->ulButtons, 1 << 3);
        CHECK(INO_PC_M_pJoyState(fn_hPad(1))->uwDirection, C_ulJoyDown);
        CHECK(p_stState->ulButtons, 0);
    }

    /* unplugged with a button down: at rest; the next gamepad takes its place */
    SDL_SetJoystickVirtualButton(p_stPad, SDL_GAMEPAD_BUTTON_SOUTH, true);
    fn_vReadPads();
    CHECK(p_stState->ulButtons, 1);
    SDL_DetachVirtualJoystick(ulPad);
    fn_vReadPads();
    CHECK(p_stState->ulButtons, 0);
    CHECK(IPT_fn_bIsValidJoystick(0), 0);
    CHECK(IPT_fn_ucGetFirstValidJoystick(), 1);
    CHECK(INO_fn_wGetNbDevices(INO_C_uwJoystick), 2);
    fn_ulPlugIn(true, &p_stOther);
    CHECK(IPT_fn_bIsValidJoystick(0), 1);
    CHECK(INO_fn_wGetNbDevices(INO_C_uwJoystick), 2);
    SDL_SetJoystickVirtualButton(p_stOther, SDL_GAMEPAD_BUTTON_EAST, true);
    fn_vReadPads();
    CHECK(p_stState->ulButtons & 0x3FF, 2);
}

/**** Force feedback ****/

/* the motors at a time of the engine, in per cent */
static void fn_vMotors(unsigned int _ulTime, int _iLow, int _iHigh, int _iLine)
{
    INO_fn_vForceFeedBackRunTime(_ulTime, fn_hPad(0));
    fn_vCheck(_iLine, "low motor", (gs_uwLow * 100 + 32767) / 65535, _iLow);
    fn_vCheck(_iLine, "high motor", (gs_uwHigh * 100 + 32767) / 65535, _iHigh);
}
#define MOTORS(ulTime, iLow, iHigh) fn_vMotors(ulTime, iLow, iHigh, __LINE__)

static void fn_vTestRumble(void)
{
    INO_tdhDevice hPad = fn_hPad(0);
    signed char   c, d;

    if (hPad == NULL)
        return;
    /* in from 0 to 80% in 1 s, 1 s long, out to 20% in 2 s */
    c = INO_fn_cPreCreateConstantFFBEffect(hPad, 0.0f, 1.0f, 0.8f, 1.0f, 0.2f, 2.0f);
    CHECK(c, 0);
    MOTORS(500, 0, 0);
    INO_fn_vStartPreCreatedFFBEffect(1000, hPad, c);
    MOTORS(1500, 40, 0);
    MOTORS(2500, 80, 0);
    INO_fn_vPauseAllFFBEffectForAllDevice(2500);
    MOTORS(9500, 0, 0);
    INO_fn_vResumeAllFFBEffectForAllDevice();
    MOTORS(9600, 80, 0);
    MOTORS(11000, 50, 0);
    MOTORS(12100, 0, 0);
    MOTORS(12200, 0, 0);
    /* the small motor, no end */
    d = INO_fn_cPreCreateConstantFFBEffect(hPad, 2.0f, 0.0f, 2.5f, -1.0f, 2.0f, 0.0f);
    CHECK(d, 1);
    INO_fn_vStartPreCreatedFFBEffect(20000, hPad, d);
    MOTORS(90000, 0, 50);
    INO_fn_vStopPreCreatedFFBEffect(90000, hPad, d);
    MOTORS(90100, 0, 0);
    INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices();
    INO_fn_vStartPreCreatedFFBEffect(91000, hPad, d);
    MOTORS(91100, 0, 0);
    /* three at once are held, the last one is felt */
    CHECK(INO_fn_cCreateAndLaunchConstantFFBEffect(92000, hPad, 0.0f, 0.0f, 0.3f, 1.0f, 0.0f, 0.0f), 0);
    CHECK(INO_fn_cCreateAndLaunchConstantFFBEffect(92000, hPad, 0.0f, 0.0f, 0.6f, 5.0f, 0.0f, 0.0f), 1);
    CHECK(INO_fn_cCreateAndLaunchConstantFFBEffect(92000, hPad, 0.0f, 0.0f, 0.9f, 5.0f, 0.0f, 0.0f), 2);
    CHECK(INO_fn_cCreateAndLaunchConstantFFBEffect(92000, hPad, 0.0f, 0.0f, 0.9f, 5.0f, 0.0f, 0.0f), -1);
    MOTORS(92100, 90, 0);
    CHECK(INO_fn_cStopFFBEffectWithFade(93500, hPad, 2, 0.0f, 1.0f), 0);
    MOTORS(94000, 45, 0);
    INO_fn_vStopAllFFBEffectForAllDevice(94000);
    MOTORS(94100, 0, 0);
}

int main(void)
{
    /* only the virtual joysticks */
    static const char *const a_szHint[] =
    {
        SDL_HINT_JOYSTICK_HIDAPI, SDL_HINT_XINPUT_ENABLED, SDL_HINT_JOYSTICK_DIRECTINPUT, SDL_HINT_JOYSTICK_RAWINPUT,
        SDL_HINT_JOYSTICK_WGI, SDL_HINT_JOYSTICK_GAMEINPUT,
    };
    int i;

    for (i = 0; i < (int)SDL_arraysize(a_szHint); i++)
        SDL_SetHint(a_szHint[i], "0");
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    SDL_SetMainReady();
    if (!SDL_Init(SDL_INIT_VIDEO) || (gs_p_stWindow = SDL_CreateWindow("test", 640, 480, 0)) == NULL)
    {
        printf("SDL: %s\n", SDL_GetError());
        return 1;
    }
    g_ucErmModuleId = Erm_fn_ucInitErrMsg();
    g_ucMmgModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_vFirstInitMmgModule(10);
    HMU_fn_vFirstInit();
    HMU_fn_vInitTempFixMemory(15000000);
    fn_vEvents();
    CHECK(INO_fn_wInit(gs_p_stWindow), 1);
    fn_vTestKeyboard();
    fn_vTestMouse();
    fn_vTestPads();
    fn_vTestRumble();

    /* without the focus: nothing */
    SDL_HideWindow(gs_p_stWindow);
    CHECK(INO_M_wReadDevice(gs_hKeyboard), 0);
    CHECK(INO_M_bIsFocused(gs_hKeyboard), 0);
    INO_fn_vRelease();
    CHECK(INO_fn_wGetNbDevices(INO_C_uwJoystick), 0);
    printf("%d checks\n%d errors\n", gs_iChecks, gs_iErrors);
    return gs_iErrors != 0;
}
