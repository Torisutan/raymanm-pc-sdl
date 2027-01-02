/* INO/Specif/SDL_INO.c: input devices through SDL3 (retail: DirectInput 8).
 *
 * Keyboard  SDL's keyboard state by key code: the PC scan codes that the game data and the options store.
 * Mouse     motion and wheel since the last read, four buttons in the order left, right, middle, X1.
 * Joystick  one device per gamepad or joystick, in the order they come. A device stays when its gamepad is unplugged,
 *           reads as at rest, and takes the next one that is plugged in. A gamepad has one layout, whatever its make:
 *           buttons A, B, X, Y, left and right shoulder, back, start, left and right stick, left and right trigger;
 *           axes 0 and 1 the left stick, 3 and 4 the right one. The directional pad moves the left stick while that is
 *           at rest. A joystick that SDL has no gamepad layout for gives its own axes and buttons in their order.
 *
 * Without the keyboard focus no device gives input. A test run takes its input from app/regress.c. */

#include <SDL3/SDL.h>
#include "acp_base.h"
#include "GLD/GLD_Pub.h"
#include "GLI/Specif/Render.h"
#include "INO/INO.h"
#include "INO/Keyboard.h"
#include "INO/Specif/PC_INO.h"
#include "INO/Specif/SDL_INO.h"
#include "app/regress.h"
#include <stdlib.h>
#include <string.h>

#define INO_PC_C_ucNbPadButton           10
#define INO_PC_C_ucNbPadTrigger          2
#define INO_PC_C_lTriggerPressed         0x2000
#define INO_PC_C_ulRumbleTime            250     /* ms: the motors stop by themselves when the engine does */

/* The gamepad of a slot; the slots of the keyboard and the mouse have none */
typedef struct INO_SDL_tdstPad_ {
    SDL_Joystick *p_stJoystick;             /* NULL = unplugged */
    SDL_Gamepad  *p_stGamepad;              /* NULL = no gamepad layout */
    int           bPlayStation;             /* the buttons are counted as on a PlayStation pad */
} INO_SDL_tdstPad;

static INO_SDL_tdstPad  gs_a_stPad[INO_C_wNbMaxDevice];
static SDL_Window      *gs_p_stWindow;
static float            gs_xWheel;
static int              gs_bGamepads;                       /* SDL looks after them for this module */

#define INO_SDL_M_p_stPad(p_stSlot) (&gs_a_stPad[(p_stSlot) - INO_PC_g_a_stSlot])

/* One mouse axis scaled by the device sensitivity, in [-255, 255] */
#define INO_PC_M_lClampMouseAxis(pDevice, lAxis) \
    max(-0xff, min(0xff, (int)((double)INO_PC_xGetMouseAxis(pDevice) * (lAxis))))

/* Key code -> SDL scancode; NumLock is 0x45 and Pause 0xC5 */
static const unsigned short gs_a_uwKeyToScancode[256] =
{
    [0x01] = SDL_SCANCODE_ESCAPE,       [0x02] = SDL_SCANCODE_1,
    [0x03] = SDL_SCANCODE_2,            [0x04] = SDL_SCANCODE_3,
    [0x05] = SDL_SCANCODE_4,            [0x06] = SDL_SCANCODE_5,
    [0x07] = SDL_SCANCODE_6,            [0x08] = SDL_SCANCODE_7,
    [0x09] = SDL_SCANCODE_8,            [0x0A] = SDL_SCANCODE_9,
    [0x0B] = SDL_SCANCODE_0,            [0x0C] = SDL_SCANCODE_MINUS,
    [0x0D] = SDL_SCANCODE_EQUALS,       [0x0E] = SDL_SCANCODE_BACKSPACE,
    [0x0F] = SDL_SCANCODE_TAB,          [0x10] = SDL_SCANCODE_Q,
    [0x11] = SDL_SCANCODE_W,            [0x12] = SDL_SCANCODE_E,
    [0x13] = SDL_SCANCODE_R,            [0x14] = SDL_SCANCODE_T,
    [0x15] = SDL_SCANCODE_Y,            [0x16] = SDL_SCANCODE_U,
    [0x17] = SDL_SCANCODE_I,            [0x18] = SDL_SCANCODE_O,
    [0x19] = SDL_SCANCODE_P,            [0x1A] = SDL_SCANCODE_LEFTBRACKET,
    [0x1B] = SDL_SCANCODE_RIGHTBRACKET, [0x1C] = SDL_SCANCODE_RETURN,
    [0x1D] = SDL_SCANCODE_LCTRL,        [0x1E] = SDL_SCANCODE_A,
    [0x1F] = SDL_SCANCODE_S,            [0x20] = SDL_SCANCODE_D,
    [0x21] = SDL_SCANCODE_F,            [0x22] = SDL_SCANCODE_G,
    [0x23] = SDL_SCANCODE_H,            [0x24] = SDL_SCANCODE_J,
    [0x25] = SDL_SCANCODE_K,            [0x26] = SDL_SCANCODE_L,
    [0x27] = SDL_SCANCODE_SEMICOLON,    [0x28] = SDL_SCANCODE_APOSTROPHE,
    [0x29] = SDL_SCANCODE_GRAVE,        [0x2A] = SDL_SCANCODE_LSHIFT,
    [0x2B] = SDL_SCANCODE_BACKSLASH,    [0x2C] = SDL_SCANCODE_Z,
    [0x2D] = SDL_SCANCODE_X,            [0x2E] = SDL_SCANCODE_C,
    [0x2F] = SDL_SCANCODE_V,            [0x30] = SDL_SCANCODE_B,
    [0x31] = SDL_SCANCODE_N,            [0x32] = SDL_SCANCODE_M,
    [0x33] = SDL_SCANCODE_COMMA,        [0x34] = SDL_SCANCODE_PERIOD,
    [0x35] = SDL_SCANCODE_SLASH,        [0x36] = SDL_SCANCODE_RSHIFT,
    [0x37] = SDL_SCANCODE_KP_MULTIPLY,  [0x38] = SDL_SCANCODE_LALT,
    [0x39] = SDL_SCANCODE_SPACE,        [0x3A] = SDL_SCANCODE_CAPSLOCK,
    [0x3B] = SDL_SCANCODE_F1,           [0x3C] = SDL_SCANCODE_F2,
    [0x3D] = SDL_SCANCODE_F3,           [0x3E] = SDL_SCANCODE_F4,
    [0x3F] = SDL_SCANCODE_F5,           [0x40] = SDL_SCANCODE_F6,
    [0x41] = SDL_SCANCODE_F7,           [0x42] = SDL_SCANCODE_F8,
    [0x43] = SDL_SCANCODE_F9,           [0x44] = SDL_SCANCODE_F10,
    [0x45] = SDL_SCANCODE_NUMLOCKCLEAR, [0x46] = SDL_SCANCODE_SCROLLLOCK,
    [0x47] = SDL_SCANCODE_KP_7,         [0x48] = SDL_SCANCODE_KP_8,
    [0x49] = SDL_SCANCODE_KP_9,         [0x4A] = SDL_SCANCODE_KP_MINUS,
    [0x4B] = SDL_SCANCODE_KP_4,         [0x4C] = SDL_SCANCODE_KP_5,
    [0x4D] = SDL_SCANCODE_KP_6,         [0x4E] = SDL_SCANCODE_KP_PLUS,
    [0x4F] = SDL_SCANCODE_KP_1,         [0x50] = SDL_SCANCODE_KP_2,
    [0x51] = SDL_SCANCODE_KP_3,         [0x52] = SDL_SCANCODE_KP_0,
    [0x53] = SDL_SCANCODE_KP_PERIOD,    [0x56] = SDL_SCANCODE_NONUSBACKSLASH,
    [0x57] = SDL_SCANCODE_F11,          [0x58] = SDL_SCANCODE_F12,
    [0x9C] = SDL_SCANCODE_KP_ENTER,     [0x9D] = SDL_SCANCODE_RCTRL,
    [0xB5] = SDL_SCANCODE_KP_DIVIDE,    [0xB7] = SDL_SCANCODE_PRINTSCREEN,
    [0xB8] = SDL_SCANCODE_RALT,         [0xC5] = SDL_SCANCODE_PAUSE,
    [0xC7] = SDL_SCANCODE_HOME,         [0xC8] = SDL_SCANCODE_UP,
    [0xC9] = SDL_SCANCODE_PAGEUP,       [0xCB] = SDL_SCANCODE_LEFT,
    [0xCD] = SDL_SCANCODE_RIGHT,        [0xCF] = SDL_SCANCODE_END,
    [0xD0] = SDL_SCANCODE_DOWN,         [0xD1] = SDL_SCANCODE_PAGEDOWN,
    [0xD2] = SDL_SCANCODE_INSERT,       [0xD3] = SDL_SCANCODE_DELETE,
    [0xDB] = SDL_SCANCODE_LGUI,         [0xDC] = SDL_SCANCODE_RGUI,
    [0xDD] = SDL_SCANCODE_APPLICATION,
};

static const SDL_GamepadButton gs_a_ePadButton[INO_PC_C_ucNbPadButton] =
{
    SDL_GAMEPAD_BUTTON_SOUTH,         SDL_GAMEPAD_BUTTON_EAST,
    SDL_GAMEPAD_BUTTON_WEST,          SDL_GAMEPAD_BUTTON_NORTH,
    SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,
    SDL_GAMEPAD_BUTTON_BACK,          SDL_GAMEPAD_BUTTON_START,
    SDL_GAMEPAD_BUTTON_LEFT_STICK,    SDL_GAMEPAD_BUTTON_RIGHT_STICK,
};

/* Cross, circle, square, triangle, L1, R1, select, start, L3, R3, L2, R2 */
static const unsigned char gs_a_ucPlayStation[INO_PC_C_ucNbPadButton + INO_PC_C_ucNbPadTrigger] = { 2, 1, 3, 0, 6, 7, 8, 11, 9, 10, 4, 5 };

static unsigned int fn_ulToPlayStation(unsigned int _ulButtons)
{
    unsigned int ulResult = 0;
    int          i;

    for (i = 0; i < (int)sizeof(gs_a_ucPlayStation); i++)
        if (_ulButtons & (1U << i))
            ulResult |= 1U << gs_a_ucPlayStation[i];
    return ulResult;
}

static int fn_bHasFocus(void)
{
    return SDL_GetKeyboardFocus() != NULL;
}

/* without the gamepads the keyboard and the mouse still work; a test run has only the one it plugs in itself */
void INO_SDL_fn_vInit(void *_p_vWindow)
{
    memset(gs_a_stPad, 0, sizeof(gs_a_stPad));
    gs_p_stWindow = (SDL_Window *)_p_vWindow;
    gs_xWheel = 0.0f;
    gs_bGamepads = (!REGRESS_fn_bActive() || SDL_WasInit(SDL_INIT_GAMEPAD)) && SDL_InitSubSystem(SDL_INIT_GAMEPAD);
    if (gs_bGamepads)
        INO_fn_vOpenPads();
}

void INO_SDL_fn_vRelease(void)
{
    if (gs_bGamepads)
        SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
    gs_bGamepads = 0;
}

void INO_SDL_fn_vClosePad(INO_PC_tdstDeviceSlot *_p_stSlot)
{
    INO_SDL_tdstPad *p_stPad = INO_SDL_M_p_stPad(_p_stSlot);

    if (p_stPad->p_stGamepad != NULL)
        SDL_CloseGamepad(p_stPad->p_stGamepad);
    else if (p_stPad->p_stJoystick != NULL)
        SDL_CloseJoystick(p_stPad->p_stJoystick);
    p_stPad->p_stGamepad = NULL;
    p_stPad->p_stJoystick = NULL;
}

/* Every gamepad and joystick that has no slot yet, to a slot whose own was unplugged or to a new one */
void INO_fn_vOpenPads(void)
{
    SDL_JoystickID        *a_ulId;
    INO_PC_tdstDeviceSlot *p_stSlot;
    INO_PC_tdstDeviceSlot *p_stFree;
    INO_PC_tdstDeviceSlot *p_stEnd = &INO_PC_g_a_stSlot[2 + INO_PC_C_wNbMaxPad];
    INO_SDL_tdstPad       *p_stPad;
    int                    lCount;
    int                    i;

    if (INO_PC_g_bInited == 0)
        return;
    a_ulId = SDL_GetJoysticks(&lCount);
    if (a_ulId == NULL)
        return;
    for (p_stSlot = &INO_PC_g_a_stSlot[2]; p_stSlot < p_stEnd; p_stSlot++)
        if (INO_SDL_M_p_stPad(p_stSlot)->p_stJoystick != NULL && !SDL_JoystickConnected(INO_SDL_M_p_stPad(p_stSlot)->p_stJoystick))
            INO_SDL_fn_vClosePad(p_stSlot);
    for (i = 0; i < lCount; i++)
    {
        p_stFree = NULL;
        for (p_stSlot = &INO_PC_g_a_stSlot[2]; p_stSlot < p_stEnd; p_stSlot++)
        {
            if (INO_SDL_M_p_stPad(p_stSlot)->p_stJoystick == NULL)
            {
                if (p_stFree == NULL)
                    p_stFree = p_stSlot;
            }
            else if (SDL_GetJoystickID(INO_SDL_M_p_stPad(p_stSlot)->p_stJoystick) == a_ulId[i])
                break;
        }
        if (p_stSlot != p_stEnd || p_stFree == NULL)
            continue;
        p_stPad = INO_SDL_M_p_stPad(p_stFree);
        if (SDL_IsGamepad(a_ulId[i]))
        {
            p_stPad->p_stGamepad = SDL_OpenGamepad(a_ulId[i]);
            p_stPad->p_stJoystick = SDL_GetGamepadJoystick(p_stPad->p_stGamepad);
        }
        else
            p_stPad->p_stJoystick = SDL_OpenJoystick(a_ulId[i]);
        if (p_stPad->p_stJoystick != NULL)
            p_stFree->uwType = INO_C_uwJoystick;
    }
    SDL_free(a_ulId);
}

int INO_fn_bIsPadThere(INO_tdhDevice _hDevice)
{
    INO_PC_tdstDeviceSlot *p_stSlot = INO_PC_fn_p_stFindSlot(_hDevice);

    return p_stSlot != NULL && INO_SDL_M_p_stPad(p_stSlot)->p_stJoystick != NULL;
}

/* The scripts have actions for the pads of four players ("Action_Pad4_Start"), which count the buttons as a PlayStation pad does on an
 * adapter for the PC */
void INO_fn_vSetPadLayout(INO_tdhDevice _hDevice, int _bPlayStation)
{
    INO_PC_tdstDeviceSlot *p_stSlot = INO_PC_fn_p_stFindSlot(_hDevice);

    if (p_stSlot != NULL)
        INO_SDL_M_p_stPad(p_stSlot)->bPlayStation = _bPlayStation;
}

/* The wheel comes as events only; added up until the mouse is read */
void INO_fn_vAddWheel(float _xWheel)
{
    gs_xWheel += _xWheel;
}

void INO_SDL_fn_vRumble(INO_PC_tdstDeviceSlot *_p_stSlot, float _xValue, int _bSmallMotor)
{
    INO_SDL_tdstPad *p_stPad = INO_SDL_M_p_stPad(_p_stSlot);
    Uint16           uwValue = (Uint16)((double)_xValue * 65535.0f);

    if (p_stPad->p_stJoystick != NULL)
        SDL_RumbleJoystick(p_stPad->p_stJoystick, _bSmallMotor ? 0 : uwValue, _bSmallMotor ? uwValue : 0, INO_PC_C_ulRumbleTime);
}

void INO_SDL_fn_vResetMousePosition(void)
{
    if (fn_bHasFocus())
        SDL_WarpMouseInWindow(gs_p_stWindow, 0.0f, 0.0f);
}

/* Whether a device may be read now; its status says so too */
static int fn_bAcquire(INO_tdstDevice *pDevice)
{
    if (!INO_M_bIsConnected(pDevice))
        return 0;
    if (!fn_bHasFocus() && !REGRESS_fn_bActive())
    {
        pDevice->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucAcquired;
        return 0;
    }
    pDevice->m_p_stState->m_ucStatus |= INO_C_ucAcquired;
    return 1;
}

/* 0x004C50D0 */
void INO_PC_fn_vAccumulateMouseAxes(INO_tdstDevice *pDevice)
{
    INO_PC_tdstMouseState *pstMouse;
    REGRESS_tdstInput      stInput;
    float                  xX, xY;
    int                    lWidth, lHeight, lLeft, lTop, lPictureLeft, lPictureTop, lPictureWidth, lPictureHeight;

    pstMouse = (INO_PC_tdstMouseState *)pDevice->m_p_stState;
    if ((pstMouse->m_ucStatus & INO_C_ucGLDLink) == 0 || !SDL_GetWindowSize(gs_p_stWindow, &lWidth, &lHeight))
        return;
    /* the cursor belongs to the interface, which has its place in the picture, and the picture its place in the window */
    GLI_fn_vGetPictureInWindow(lWidth, lHeight, &lPictureLeft, &lPictureTop, &lPictureWidth, &lPictureHeight);
    lLeft = lTop = 0;
    lWidth = lPictureWidth;
    lHeight = lPictureHeight;
    GLD_fn_vGetInterfacePlace(lPictureWidth, lPictureHeight, &lLeft, &lTop, &lWidth, &lHeight);
    lLeft += lPictureLeft;
    lTop += lPictureTop;
    SDL_GetMouseState(&xX, &xY);
    if (REGRESS_fn_bActive())
    {
        REGRESS_fn_vGetInput(&stInput);
        xX = (float)(lLeft + stInput.lMouseX * (lWidth - 1) / 639.0);
        xY = (float)(lTop + stInput.lMouseY * (lHeight - 1) / 479.0);
    }
    pstMouse->fPosX = (float)(((double)xX - lLeft) / (double)(lWidth - 1));
    pstMouse->fPosX = max(0.0f, min(1.0f, pstMouse->fPosX));
    pstMouse->fPosY = (float)(((double)xY - lTop) / (double)(lHeight - 1));
    pstMouse->fPosY = max(0.0f, min(1.0f, pstMouse->fPosY));
}

/* 0x004C4E10 */
short INO_PC_wReadMouseSDL(INO_tdstDevice *hDevice)
{
    INO_PC_tdstMouseState *pstMouse;
    REGRESS_tdstInput      stInput;
    SDL_MouseButtonFlags   ulButtons;
    float                  xX, xY, xWheel;

    pstMouse = (INO_PC_tdstMouseState *)hDevice->m_p_stState;
    /* read in any case: what moved without the focus must not come later */
    ulButtons = SDL_GetRelativeMouseState(&xX, &xY);
    xWheel = gs_xWheel * 120.0f;        /* a notch, as Windows counts it */
    gs_xWheel = 0.0f;
    if (!fn_bAcquire(hDevice))
        return 0;
    if (REGRESS_fn_bActive())
    {
        REGRESS_fn_vGetInput(&stInput);
        xX = xY = xWheel = 0.0f;
        ulButtons = stInput.bClick ? SDL_BUTTON_LMASK : 0;
    }

    pstMouse->lRawX = INO_PC_M_lClampMouseAxis(hDevice, xX);
    pstMouse->lRawY = INO_PC_M_lClampMouseAxis(hDevice, xY);
    pstMouse->lRawZ = INO_PC_M_lClampMouseAxis(hDevice, xWheel);

    pstMouse->ulButtons = 0;
    if (ulButtons & SDL_BUTTON_LMASK)
        pstMouse->ulButtons |= 1 << 0;
    if (ulButtons & SDL_BUTTON_RMASK)
        pstMouse->ulButtons |= 1 << 1;
    if (ulButtons & SDL_BUTTON_MMASK)
        pstMouse->ulButtons |= 1 << 2;
    if (ulButtons & SDL_BUTTON_X1MASK)
        pstMouse->ulButtons |= 1 << 3;
    return 1;
}

/* a key in a test run: from its name on an English keyboard. SDL's table depends on the layout of this computer, and an accent
   that is pressed in another program while the table is made leaves a wrong entry in it. */
static SDL_Keycode fn_ulTestKey(SDL_Scancode eScancode, SDL_Keymod uwMod)
{
    const char *szName = SDL_GetScancodeName(eScancode);

    switch (eScancode)
    {
    case SDL_SCANCODE_RETURN:
    case SDL_SCANCODE_KP_ENTER:  return SDLK_RETURN;
    case SDL_SCANCODE_ESCAPE:    return SDLK_ESCAPE;
    case SDL_SCANCODE_BACKSPACE: return SDLK_BACKSPACE;
    case SDL_SCANCODE_TAB:       return SDLK_TAB;
    case SDL_SCANCODE_SPACE:     return SDLK_SPACE;
    }
    if (szName[0] == 0 || szName[1] != 0)
        return SDLK_UNKNOWN;
    return (uwMod & SDL_KMOD_SHIFT) ? szName[0] : SDL_tolower(szName[0]);
}

/* 0x004C5300 */
short INO_PC_wTranslateScanCodeToAscii(short sScan, INO_tdstDevice *pDevice)
{
    const unsigned char *a_ucKey = INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab];
    SDL_Scancode         eScancode = (SDL_Scancode)gs_a_uwKeyToScancode[sScan];
    SDL_Keymod           uwLocks = REGRESS_fn_bActive() ? SDL_KMOD_NONE : SDL_GetModState();
    SDL_Keymod           uwMod = uwLocks & SDL_KMOD_CAPS;
    SDL_Keycode          ulKey;
    int                  bCtrl = a_ucKey[0x1D] | a_ucKey[0x9D];
    int                  bAlt = a_ucKey[0x38] | a_ucKey[0xB8];

    switch (eScancode)
    {
    case SDL_SCANCODE_KP_DIVIDE:   return '/';
    case SDL_SCANCODE_KP_MULTIPLY: return '*';
    case SDL_SCANCODE_KP_MINUS:    return '-';
    case SDL_SCANCODE_KP_PLUS:     return '+';
    case SDL_SCANCODE_KP_PERIOD:   return (uwLocks & SDL_KMOD_NUM) ? '.' : 0;
    case SDL_SCANCODE_KP_0:        return (uwLocks & SDL_KMOD_NUM) ? '0' : 0;
    }
    if (eScancode >= SDL_SCANCODE_KP_1 && eScancode <= SDL_SCANCODE_KP_9)
        return (uwLocks & SDL_KMOD_NUM) ? (short)('1' + (eScancode - SDL_SCANCODE_KP_1)) : 0;

    if (a_ucKey[0x2A] | a_ucKey[0x36])
        uwMod |= SDL_KMOD_SHIFT;
    if (a_ucKey[0xB8] || (bCtrl && bAlt))
        uwMod |= SDL_KMOD_MODE;             /* AltGr */
    ulKey = REGRESS_fn_bActive() ? fn_ulTestKey(eScancode, uwMod) : SDL_GetKeyFromScancode(eScancode, uwMod, false);
    if (ulKey >= 0x100 || ulKey == SDLK_DELETE)
        return 0;
    if (bCtrl && !bAlt && ulKey >= '@' && ulKey < 0x7F)
        ulKey &= 0x1F;                      /* control characters, as Windows gives them */
    return (short)ulKey;
}

/* 0x004C5740 */
short INO_fn_wReadKeyboard(INO_tdstDevice *hDevice)
{
    INO_tdstKeyboardState *pState;
    REGRESS_tdstInput      stInput;
    const bool            *a_bKey;
    unsigned char         *pBuf;
    int                    i;

    pState = INO_PC_M_pKeyboardState(hDevice);
    hDevice->m_ulLastTimeCount++;
    pState->wCurrentTab = 1 - pState->wCurrentTab;
    pBuf = pState->a_ucTabKey[pState->wCurrentTab];
    if (!fn_bAcquire(hDevice))
        return 0;

    if (REGRESS_fn_bActive())
    {
        REGRESS_fn_vFrame();                /* a frame of a test run starts with the read of the keyboard */
        REGRESS_fn_vGetInput(&stInput);
        memcpy(pBuf, stInput.a_ucKey, sizeof(stInput.a_ucKey));
        return 1;
    }
    a_bKey = SDL_GetKeyboardState(NULL);
    for (i = 0; i < 256; i++)
        pBuf[i] = a_bKey[gs_a_uwKeyToScancode[i]] ? INO_C_ucKeyDown : 0;
    return 1;
}

/* The directional pad or the first hat, as the ends of the axes X and Y */
static void fn_vReadPadDirections(INO_SDL_tdstPad *_p_stPad, int *_a_lAxis)
{
    Uint8 ucHat = 0;

    if (_p_stPad->p_stGamepad == NULL)
        ucHat = SDL_GetJoystickHat(_p_stPad->p_stJoystick, 0);
    else
    {
        if (SDL_GetGamepadButton(_p_stPad->p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_LEFT))
            ucHat |= SDL_HAT_LEFT;
        if (SDL_GetGamepadButton(_p_stPad->p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT))
            ucHat |= SDL_HAT_RIGHT;
        if (SDL_GetGamepadButton(_p_stPad->p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_UP))
            ucHat |= SDL_HAT_UP;
        if (SDL_GetGamepadButton(_p_stPad->p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_DOWN))
            ucHat |= SDL_HAT_DOWN;
    }
    if (ucHat & (SDL_HAT_LEFT | SDL_HAT_RIGHT))
        _a_lAxis[0] = (ucHat & SDL_HAT_LEFT) ? -INO_PC_C_lAxisRange : INO_PC_C_lAxisRange;
    if (ucHat & (SDL_HAT_UP | SDL_HAT_DOWN))
        _a_lAxis[1] = (ucHat & SDL_HAT_UP) ? -INO_PC_C_lAxisRange : INO_PC_C_lAxisRange;
}

/* 0x004C5F50 */
short INO_PC_wReadJoystickSDL(INO_tdstDevice *pDevice)
{
    INO_PC_tdstJoyState   *pstJoy;
    INO_PC_tdstDeviceSlot *p_stSlot;
    INO_SDL_tdstPad       *p_stPad;
    int                    i;

    pstJoy = (INO_PC_tdstJoyState *)pDevice->m_p_stState;
    p_stSlot = INO_PC_fn_p_stFindSlot(pDevice);
    if (p_stSlot == NULL || !fn_bAcquire(pDevice))
        return 0;
    p_stPad = INO_SDL_M_p_stPad(p_stSlot);

    memset(pstJoy->a_lAxis, 0, sizeof(pstJoy->a_lAxis));
    pstJoy->ulButtons = 0;
    if (p_stPad->p_stJoystick != NULL && !SDL_JoystickConnected(p_stPad->p_stJoystick))
        INO_SDL_fn_vClosePad(p_stSlot);
    if (p_stPad->p_stJoystick == NULL)
        return 1;                           /* unplugged: at rest */

    if (p_stPad->p_stGamepad != NULL)
    {
        pDevice->m_p_stCaps->m_ucNbButtons = INO_PC_C_ucNbPadButton + INO_PC_C_ucNbPadTrigger;
        pstJoy->a_lAxis[0] = SDL_GetGamepadAxis(p_stPad->p_stGamepad, SDL_GAMEPAD_AXIS_LEFTX);
        pstJoy->a_lAxis[1] = SDL_GetGamepadAxis(p_stPad->p_stGamepad, SDL_GAMEPAD_AXIS_LEFTY);
        pstJoy->a_lAxis[3] = SDL_GetGamepadAxis(p_stPad->p_stGamepad, SDL_GAMEPAD_AXIS_RIGHTX);
        pstJoy->a_lAxis[4] = SDL_GetGamepadAxis(p_stPad->p_stGamepad, SDL_GAMEPAD_AXIS_RIGHTY);
        for (i = 0; i < INO_PC_C_ucNbPadButton; i++)
            if (SDL_GetGamepadButton(p_stPad->p_stGamepad, gs_a_ePadButton[i]))
                pstJoy->ulButtons |= 1 << i;
        if (SDL_GetGamepadAxis(p_stPad->p_stGamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > INO_PC_C_lTriggerPressed)
            pstJoy->ulButtons |= 1 << INO_PC_C_ucNbPadButton;
        if (SDL_GetGamepadAxis(p_stPad->p_stGamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > INO_PC_C_lTriggerPressed)
            pstJoy->ulButtons |= 1 << (INO_PC_C_ucNbPadButton + 1);
        if (p_stPad->bPlayStation)
            pstJoy->ulButtons = fn_ulToPlayStation(pstJoy->ulButtons);
    }
    else
    {
        pDevice->m_p_stCaps->m_ucNbButtons = (unsigned char)max(0, min(32, SDL_GetNumJoystickButtons(p_stPad->p_stJoystick)));
        for (i = 0; i < INO_C_wNbMaxAxis && i < SDL_GetNumJoystickAxes(p_stPad->p_stJoystick); i++)
            pstJoy->a_lAxis[i] = SDL_GetJoystickAxis(p_stPad->p_stJoystick, i);
        for (i = 0; i < pDevice->m_p_stCaps->m_ucNbButtons; i++)
            if (SDL_GetJoystickButton(p_stPad->p_stJoystick, i))
                pstJoy->ulButtons |= 1U << i;
    }
    if (labs(pstJoy->a_lAxis[0]) <= INO_PC_C_lAxisRange >> 1 && labs(pstJoy->a_lAxis[1]) <= INO_PC_C_lAxisRange >> 1)
        fn_vReadPadDirections(p_stPad, pstJoy->a_lAxis);
    return 1;
}

/* the key now, without a device that reads it */
int INO_fn_bIsKeyDown(short _wKey)
{
    return SDL_GetKeyboardState(NULL)[gs_a_uwKeyToScancode[_wKey]];
}
