/* INO/INO.c: input devices through SDL3 (retail: DirectInput 8).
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

#define __ERROR_STRINGS__
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "INO/INO.h"
#include "GEO.h"
#include "GLI.h"
#include "INO/Specif/PC_INO.h"
#include "INO/Keyboard.h"
#include "INO/Joystick.h"
#include "MMG/CpaMmg.h"
#include "MMG/ErrMmg.h"
#define __DeclareGlobalVariableErrINO_h__
#include "INO/errino.h"
#include "GLI/GLD.h"       /* GLD_bIsDeviceHandleValid */
#include "GLD/GLD_Pub.h"
#include "IPT/IPT.h"
#include "IPT/Specif/PC_Anal.h"
#include "app/regress.h"

INO_tdhDevice INO_PC_g_a_hDevices[INO_C_wNbMaxDevice];

#define INO_PC_C_cNbMaxEffect            3
#define INO_PC_C_cNbMaxPrecreatedEffect  20
#define INO_PC_C_wNbMaxPad               16      /* pads that IPT has */
#define INO_PC_C_ucNbPadButton           10
#define INO_PC_C_ucNbPadTrigger          2
#define INO_PC_C_lAxisRange              32767
#define INO_PC_C_lTriggerPressed         0x2000
#define INO_PC_C_ulRumbleTime            250     /* ms: the motors stop by themselves when the engine does */

typedef struct INO_stForceFeedBack_ {
    unsigned long m_ulInUseUntil;           /* 0 = free, 0xFFFFFFFF = no end */
    float         m_xFadeInStartValue;
    float         m_xFadeInTime;
    float         m_xConstantValue;
    float         m_xConstantTime;
    float         m_xFadeOutStopValue;
    float         m_xFadeOutTime;
    int           m_bSmallMotor;
} INO_stForceFeedBack;

typedef struct INO_PC_tdstDeviceSlot_ {
    unsigned short       uwType;            /* 0 = none */
    INO_tdstDevice      *p_stDevice;
    SDL_Joystick        *p_stJoystick;      /* NULL = unplugged */
    SDL_Gamepad         *p_stGamepad;       /* NULL = no gamepad layout */
    INO_stForceFeedBack  m_stForceFeedBack[INO_PC_C_cNbMaxEffect];
    INO_stForceFeedBack  m_stForceFeedBackPrecreated[INO_PC_C_cNbMaxPrecreatedEffect];
    INO_stForceFeedBack *p_stRunningFFB;    /* one at a time (DIES_SOLO) */
    unsigned long        ulStartTime;       /* of the running one */
    unsigned long        ulElapsedTime;
} INO_PC_tdstDeviceSlot;

static INO_PC_tdstDeviceSlot gs_a_stSlot[INO_C_wNbMaxDevice];
static SDL_Window           *gs_p_stWindow;
static float                 gs_xWheel;
static int                   gs_bFFBPaused;

short __cdecl INO_PC_wAssignDeviceSlot(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wRefreshDeviceCaps(INO_tdstDevice *pDevice);
short __cdecl INO_PC_ReadMouse(INO_tdstDevice *pDevice);
short __cdecl INO_PC_ReadKeyboard(INO_tdstDevice *pDevice);
short __cdecl INO_PC_ReadJoystick(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wReadMouseDemo(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wReadJoystickDemo(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wReleaseDeviceSlot(INO_tdstDevice *pDevice);
float __cdecl INO_PC_xGetMouseAxis(INO_tdstDevice *pDevice);

#define INO_PC_C_wMaxActiveKey    0x80
unsigned short INO_g_a_wActiveKey[INO_PC_C_wMaxActiveKey];

/* One mouse axis scaled by the device sensitivity, in [-255, 255] */
#define INO_PC_M_lClampMouseAxis(pDevice, lAxis) \
    max(-0xff, min(0xff, (long)((double)INO_PC_xGetMouseAxis(pDevice) * (lAxis))))

short INO_PC_g_bInited;
unsigned short INO_PC_g_uwActiveKeyCount;
short INO_PC_g_wDeviceCount = 0;
int INO_PC_g_lStoredValue = 0;        /* written by INO_PC_vSetStoredValue, read by INO_PC_lGetStoredValue */
int INO_PC_g_bInputProduced = 0;
int IPT_PC_g_bMouseEnabled = 0;

extern unsigned char g_ucGLDModuleId;

short DAT_007737D0;
short DAT_00773832;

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

static int fn_bHasFocus(void)
{
    return SDL_GetKeyboardFocus() != NULL;
}

/* The slot of a device, NULL if it has none */
static INO_PC_tdstDeviceSlot *fn_p_stFindSlot(INO_tdhDevice hDev)
{
    int i;

    if (hDev != NULL)
        for (i = 0; i < INO_C_wNbMaxDevice; i++)
            if (gs_a_stSlot[i].p_stDevice == hDev)
                return &gs_a_stSlot[i];
    return NULL;
}

/* 0x004C2E10 */
void __cdecl INO_PC_vSetStoredValue(int lValue)
{
    INO_PC_g_lStoredValue = lValue;
}

/* 0x004C2E20 */
int __cdecl INO_PC_lGetStoredValue(void)
{
    return INO_PC_g_lStoredValue;
}

/* 0x004C2E30 */
void INO_fn_vUpdateLastError(unsigned short uwErrorCode)
{
    Erm_M_UpdateLastError(INO, C_ucErmDefaultChannel, uwErrorCode, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
}

/* 0x004C2E70 */
void * __cdecl FUN_004C2E70(unsigned long ulSize)
{
    void *p_vMem;

    Mmg_M_SetModeAlloc4Ch(INO, E_ucDynamic, 0);
    p_vMem = Mmg_fn_p_vAlloc4Ch(ulSize, 0);
    if (Erm_M_uwCheckError(Mmg, C_ucErmDefaultChannel))
    {
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
        INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
        return NULL;
    }
    return p_vMem;
}

/* 0x004C2ED0 */
void __cdecl FUN_004C2ED0(void *p_vMem)
{
    Mmg_M_SetModeAlloc4Ch(INO, E_ucDynamic, 0);
    Mmg_fn_vFree4Ch(p_vMem, 0);
    if (Erm_M_uwCheckError(Mmg, C_ucErmDefaultChannel))
    {
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
    }
}

/* 0x004C2F20 */
short __cdecl INO_PC_bIsInited(void)
{
    if (INO_PC_g_bInited == 0)
    {
        INO_fn_vUpdateLastError(E_uwINO_NotInitialized);
        return 0;
    }

    return 1;
}

/* 0x004C2F40 */
short __cdecl INO_fn_wInit(struct SDL_Window *_p_stWindow)
{
    int i;

    if (INO_PC_g_bInited == 0)
    {
        if (!DAT_007737D0)
        {
            Erm_M_InitErrMsg(INO)
            DAT_007737D0 = 1;
        }
        if (!DAT_00773832)
        {
            Mmg_fn_v_InitMmg(g_ucINOModuleId, 4, C_ulDefaultMaxNbDynamicMalloc);
            DAT_00773832 = 1;
        }
        for (i = 0; i < INO_C_wNbMaxDevice; i++)
            INO_PC_g_a_hDevices[i] = (INO_tdhDevice)0;
        memset(gs_a_stSlot, 0, sizeof(gs_a_stSlot));
        gs_p_stWindow = _p_stWindow;
        gs_xWheel = 0.0f;
        gs_bFFBPaused = 0;
        gs_a_stSlot[0].uwType = INO_C_uwKeyboard;
        gs_a_stSlot[1].uwType = INO_C_uwMouse;
        INO_PC_g_bInited = 1;
        /* without the gamepads the keyboard and the mouse still work; a test run has none */
        if (!REGRESS_fn_bActive() && SDL_InitSubSystem(SDL_INIT_GAMEPAD))
            INO_fn_vOpenPads();
        srand((unsigned int)time(NULL));
        INO_PC_g_bInputProduced = 0;
    }
    return 1;
}

/* 0x004C3030 */
void __cdecl INO_fn_vRelease(void)
{
    int i;

    if (INO_PC_g_bInited != 0) {
        for (i = 0; i < INO_C_wNbMaxDevice; i++) {
            if (INO_PC_g_a_hDevices[i] != (INO_tdhDevice)0) {
                INO_fn_wReleaseDevice(INO_PC_g_a_hDevices[i]);
            }
        }
        if (SDL_WasInit(SDL_INIT_GAMEPAD))
            SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
    }
    INO_PC_g_bInited = 0;
}

/* 0x004C3070 */
INO_tdhDevice __cdecl INO_fn_hCreateDevice(unsigned short uwType, short wHistoricSize)
{
    INO_tdstDevice *pDevice;
    unsigned int    uCapsSize, uStateSize;
    int             iHistStride;
    long            lSlot;

    if (INO_PC_bIsInited())
    {
        if (INO_PC_g_wDeviceCount == INO_C_wNbMaxDevice)
        {
            INO_fn_vUpdateLastError(E_uwINO_TooManyDevice);
            return (INO_tdhDevice)0;
        }
        pDevice = (INO_tdstDevice *)FUN_004C2E70(sizeof(INO_tdstDevice));
        if (pDevice == (INO_tdstDevice *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            return (INO_tdhDevice)0;
        }
        pDevice->m_uwType = uwType;
        switch (uwType)
        {
        case INO_C_uwMouse:
            uCapsSize = sizeof(INO_PC_tdstAxisDeviceCaps); uStateSize = sizeof(INO_PC_tdstMouseState); iHistStride = sizeof(INO_PC_tdstMouseRecord);
            break;
        case INO_C_uwKeyboard:
            uCapsSize = sizeof(INO_tdstKeyboardCaps); uStateSize = sizeof(INO_tdstKeyboardState); iHistStride = sizeof(INO_tdstKeyboardRecord);
            break;
        case INO_C_uwJoystick:
            uCapsSize = sizeof(INO_PC_tdstAxisDeviceCaps); uStateSize = sizeof(INO_PC_tdstJoyState); iHistStride = sizeof(INO_PC_tdstJoyRecord);
            break;
        default:
            return (INO_tdhDevice)0;
        }

        pDevice->m_p_stCaps = (INO_tdstDevCaps *)FUN_004C2E70(uCapsSize);
        if (pDevice->m_p_stCaps == (INO_tdstDevCaps *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            FUN_004C2ED0(pDevice);
            return (INO_tdhDevice)0;
        }
        memset(pDevice->m_p_stCaps, 0, uCapsSize);

        pDevice->m_p_stState = (INO_tdstDevState *)FUN_004C2E70(uStateSize);
        if (pDevice->m_p_stState == (INO_tdstDevState *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            FUN_004C2ED0(pDevice->m_p_stCaps);
            FUN_004C2ED0(pDevice);
            return (INO_tdhDevice)0;
        }
        memset(pDevice->m_p_stState, 0, uStateSize);

        pDevice->m_pvHistoric = FUN_004C2E70(iHistStride * wHistoricSize);
        if (pDevice->m_pvHistoric == (void *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            FUN_004C2ED0(pDevice->m_p_stState);
            FUN_004C2ED0(pDevice->m_p_stCaps);
            FUN_004C2ED0(pDevice);
            return (INO_tdhDevice)0;
        }
        pDevice->m_wHistoricSize = wHistoricSize;
        pDevice->m_wHistoricHead = 0;
        pDevice->m_wRecordNumber = 0;
        memset(pDevice->m_pvHistoric, 0, iHistStride * wHistoricSize);
        pDevice->m_ulLastTimeCount = 0;

        lSlot = INO_PC_wAssignDeviceSlot(pDevice);
        if (lSlot != -1)
        {
            INO_PC_g_a_hDevices[lSlot] = pDevice;
            INO_PC_g_wDeviceCount++;
            if (uwType & (INO_C_uwMouse | INO_C_uwKeyboard))
                INO_fn_wActivateDevice(pDevice);
            return pDevice;
        }
        FUN_004C2ED0(pDevice->m_p_stState);
        FUN_004C2ED0(pDevice->m_p_stCaps);
        FUN_004C2ED0(pDevice);
    }
    return (INO_tdhDevice)0;
}

/* 0x004C3250 */
short __cdecl INO_fn_wReleaseDevice(INO_tdhDevice hDevice)
{
    int i;

    if (!INO_PC_bIsInited())
        return 0;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
    {
        if (INO_PC_g_a_hDevices[i] == hDevice)
        {
            INO_PC_g_a_hDevices[i] = (INO_tdhDevice)0;
            break;
        }
    }

    if (i == INO_C_wNbMaxDevice)
    {
        INO_fn_vUpdateLastError(E_uwINO_WarningInvalidDevice);
        return 0;
    }
    INO_PC_wReleaseDeviceSlot(hDevice);
    INO_PC_g_a_hDevices[i] = (INO_tdhDevice)0;
    FUN_004C2ED0(hDevice->m_p_stState);
    FUN_004C2ED0(hDevice->m_p_stCaps);
    FUN_004C2ED0(hDevice->m_pvHistoric);
    FUN_004C2ED0(hDevice);
    INO_PC_g_wDeviceCount--;
    return 1;
}

/* 0x004C32E0 */
short __cdecl INO_fn_wIsHandleValid(INO_tdhDevice hDev)
{
    int i;

    if (INO_PC_bIsInited() && hDev != (INO_tdhDevice)0) {
        for (i = 0; i < INO_C_wNbMaxDevice; i++) {
            if (INO_PC_g_a_hDevices[i] == hDev) {
                return 1;
            }
        }
    }
    return 0;
}

void __cdecl INO_PC_fn_vAccumulateMouseAxes(INO_tdstDevice *pDevice);
void __cdecl INO_PC_fn_vPushSampleRecord(INO_tdstDevice *pDevice);

/* 0x004C3310 */
short __cdecl INO_fn_wInvalidateHandle(INO_tdhDevice *hDev)
{
    if (!INO_PC_bIsInited())
        return 0;
    *hDev = (INO_tdhDevice)0;
    return 1;
}

/* 0x004C3330 */
short __cdecl INO_fn_wReadAllDevices(unsigned short uwType, short wMode)
{
    short sResult;
    int   i;

    sResult = 1;
    if (!INO_PC_bIsInited())
        return 0;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
    {
        if (INO_PC_g_a_hDevices[i] != (INO_tdhDevice)0 && INO_PC_g_a_hDevices[i]->m_uwType == uwType &&
            (INO_PC_g_a_hDevices[i]->m_p_stState->m_ucStatus & INO_C_ucActivated) != 0)
        {
            switch (wMode)
            {
            case INO_C_wAllDevices:
                INO_PC_wRefreshDeviceCaps(INO_PC_g_a_hDevices[i]);
                break;
            }
            if ((INO_PC_g_a_hDevices[i]->m_p_stState->m_ucStatus & INO_C_ucConnected) != 0)
                sResult &= INO_M_wReadDevice(INO_PC_g_a_hDevices[i]);
            if (Erm_M_uwCheckError(INO, C_ucErmDefaultChannel)) Erm_M_ClearLastError(C_ucErmDefaultChannel);
        }
    }
    return sResult;
}

static void fn_vClosePad(INO_PC_tdstDeviceSlot *_p_stSlot)
{
    if (_p_stSlot->p_stGamepad != NULL)
        SDL_CloseGamepad(_p_stSlot->p_stGamepad);
    else if (_p_stSlot->p_stJoystick != NULL)
        SDL_CloseJoystick(_p_stSlot->p_stJoystick);
    _p_stSlot->p_stGamepad = NULL;
    _p_stSlot->p_stJoystick = NULL;
}

/* Every gamepad and joystick that has no slot yet, to a slot whose own was unplugged or to a new one */
void INO_fn_vOpenPads(void)
{
    SDL_JoystickID        *a_ulId;
    INO_PC_tdstDeviceSlot *p_stSlot;
    INO_PC_tdstDeviceSlot *p_stFree;
    INO_PC_tdstDeviceSlot *p_stEnd = &gs_a_stSlot[2 + INO_PC_C_wNbMaxPad];
    int                    lCount;
    int                    i;

    if (INO_PC_g_bInited == 0)
        return;
    a_ulId = SDL_GetJoysticks(&lCount);
    if (a_ulId == NULL)
        return;
    for (p_stSlot = &gs_a_stSlot[2]; p_stSlot < p_stEnd; p_stSlot++)
        if (p_stSlot->p_stJoystick != NULL && !SDL_JoystickConnected(p_stSlot->p_stJoystick))
            fn_vClosePad(p_stSlot);
    for (i = 0; i < lCount; i++)
    {
        p_stFree = NULL;
        for (p_stSlot = &gs_a_stSlot[2]; p_stSlot < p_stEnd; p_stSlot++)
        {
            if (p_stSlot->p_stJoystick == NULL)
            {
                if (p_stFree == NULL)
                    p_stFree = p_stSlot;
            }
            else if (SDL_GetJoystickID(p_stSlot->p_stJoystick) == a_ulId[i])
                break;
        }
        if (p_stSlot != p_stEnd || p_stFree == NULL)
            continue;
        if (SDL_IsGamepad(a_ulId[i]))
        {
            p_stFree->p_stGamepad = SDL_OpenGamepad(a_ulId[i]);
            p_stFree->p_stJoystick = SDL_GetGamepadJoystick(p_stFree->p_stGamepad);
        }
        else
            p_stFree->p_stJoystick = SDL_OpenJoystick(a_ulId[i]);
        if (p_stFree->p_stJoystick != NULL)
            p_stFree->uwType = INO_C_uwJoystick;
    }
    SDL_free(a_ulId);
}

/* The wheel comes as events only; added up until the mouse is read */
void INO_fn_vAddWheel(float _xWheel)
{
    gs_xWheel += _xWheel;
}

/* 0x004C3730 */
short __cdecl INO_PC_wReleaseDeviceSlot(INO_tdstDevice *pDevice)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindSlot(pDevice);

    if (p_stSlot == NULL)
        return 0;
    fn_vClosePad(p_stSlot);
    memset(p_stSlot, 0, sizeof(*p_stSlot));
    return 1;
}

/* 0x004C3A40 */
short __cdecl INO_PC_wRefreshDeviceCaps(INO_tdstDevice *pDevice)
{
    if (fn_p_stFindSlot(pDevice) == NULL)
        return 0;
    pDevice->m_p_stState->m_ucStatus |= INO_C_ucConnected;
    return 1;
}

/**** Force feedback: the effects run on the two motors of a gamepad ****/

static INO_PC_tdstDeviceSlot *fn_p_stFindFFBSlot(INO_tdhDevice hDev)
{
    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return NULL;
    return fn_p_stFindSlot(hDev);
}

static void fn_vRumble(INO_PC_tdstDeviceSlot *_p_stSlot, float _xValue, int _bSmallMotor)
{
    Uint16 uwValue = (Uint16)((double)_xValue * 65535.0f);

    if (_p_stSlot->p_stJoystick != NULL)
        SDL_RumbleJoystick(_p_stSlot->p_stJoystick, _bSmallMotor ? 0 : uwValue, _bSmallMotor ? uwValue : 0, INO_PC_C_ulRumbleTime);
}

static void fn_vStartFFB(INO_PC_tdstDeviceSlot *_p_stSlot, INO_stForceFeedBack *_p_stFFB, unsigned long _ulCurrentTime)
{
    _p_stSlot->p_stRunningFFB = _p_stFFB;
    _p_stSlot->ulStartTime = _ulCurrentTime;
    _p_stSlot->ulElapsedTime = 0;
}

static void fn_vStopFFB(INO_PC_tdstDeviceSlot *_p_stSlot, INO_stForceFeedBack *_p_stFFB)
{
    if (_p_stSlot->p_stRunningFFB == _p_stFFB)
    {
        _p_stSlot->p_stRunningFFB = NULL;
        fn_vRumble(_p_stSlot, 0.0f, 0);
    }
}

static float fn_xFFBValue(float _xValue)
{
    if (_xValue >= 2.0f)
        _xValue -= 2.0f;
    return max(0.0f, min(1.0f, _xValue));
}

static void fn_vSetFFB(INO_stForceFeedBack *_p_stFFB, float xFadeInStartValue, float xFadeInTime, float xConstantValue,
    float xConstantTime, float xFadeOutStopValue, float xFadeOutTime)
{
    _p_stFFB->m_xFadeInStartValue = fn_xFFBValue(xFadeInStartValue);
    _p_stFFB->m_xFadeInTime = max(0.0f, xFadeInTime);
    _p_stFFB->m_xConstantValue = fn_xFFBValue(xConstantValue);
    _p_stFFB->m_xConstantTime = xConstantTime;
    _p_stFFB->m_xFadeOutStopValue = fn_xFFBValue(xFadeOutStopValue);
    _p_stFFB->m_xFadeOutTime = max(0.0f, xFadeOutTime);
    _p_stFFB->m_bSmallMotor = xConstantValue >= 2.0f;
}

/* 0x004C3B30 */
signed char __cdecl INO_fn_cPreCreateConstantFFBEffect(INO_tdhDevice hDev, float xFadeInStartValue, float xFadeInTime,
    float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);
    signed char            i;

    if (p_stSlot == NULL)
        return -1;
    for (i = 0; i < INO_PC_C_cNbMaxPrecreatedEffect; i++)
        if (p_stSlot->m_stForceFeedBackPrecreated[i].m_ulInUseUntil == 0)
        {
            fn_vSetFFB(&p_stSlot->m_stForceFeedBackPrecreated[i], xFadeInStartValue, xFadeInTime, xConstantValue,
                       xConstantTime, xFadeOutStopValue, xFadeOutTime);
            p_stSlot->m_stForceFeedBackPrecreated[i].m_ulInUseUntil = 0xFFFFFFFF;
            return i;
        }
    return -1;
}

/* 0x004C3F90 */
void __cdecl INO_fn_vDeletePreCreatedConstantFFBEffect(INO_tdhDevice hDev, signed char cEffectNumber)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);

    if (p_stSlot == NULL || cEffectNumber < 0 || cEffectNumber >= INO_PC_C_cNbMaxPrecreatedEffect)
        return;
    fn_vStopFFB(p_stSlot, &p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber]);
    p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber].m_ulInUseUntil = 0;
}

/* 0x004C4030 */
void __cdecl INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(INO_tdhDevice hDev)
{
    signed char i;

    for (i = 0; i < INO_PC_C_cNbMaxPrecreatedEffect; i++)
        INO_fn_vDeletePreCreatedConstantFFBEffect(hDev, i);
}

/* 0x004C40B0 */
void __cdecl INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void)
{
    int i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(gs_a_stSlot[i].p_stDevice);
}

/* 0x004C4100. An effect that was deleted does not start (retail: its DirectInput effect is gone) */
void __cdecl INO_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);

    if (p_stSlot == NULL || cEffectNumber < 0 || cEffectNumber >= INO_PC_C_cNbMaxPrecreatedEffect)
        return;
    if (p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber].m_ulInUseUntil != 0)
        fn_vStartFFB(p_stSlot, &p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber], ulCurrentTime);
}

/* 0x004C4180 */
void __cdecl INO_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);

    if (p_stSlot == NULL || cEffectNumber < 0 || cEffectNumber >= INO_PC_C_cNbMaxPrecreatedEffect)
        return;
    fn_vStopFFB(p_stSlot, &p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber]);
}

/* 0x004C46B0 */
void __cdecl INO_fn_vStopFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);

    if (p_stSlot == NULL || cEffectNumber < 0 || cEffectNumber >= INO_PC_C_cNbMaxEffect)
        return;
    p_stSlot->m_stForceFeedBack[cEffectNumber].m_ulInUseUntil = 0;
    fn_vStopFFB(p_stSlot, &p_stSlot->m_stForceFeedBack[cEffectNumber]);
}

/* 0x004C4760 */
void __cdecl INO_fn_vStopAllFFBEffectForDevice(unsigned long ulCurrentTime, INO_tdhDevice hDev)
{
    signed char i;

    for (i = 0; i < INO_PC_C_cNbMaxEffect; i++)
        INO_fn_vStopFFBEffect(ulCurrentTime, hDev, i);
}

/* 0x004C47A0 */
void __cdecl INO_fn_vStopAllFFBEffectForAllDevice(unsigned long ulCurrentTime)
{
    int i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        INO_fn_vStopAllFFBEffectForDevice(ulCurrentTime, gs_a_stSlot[i].p_stDevice);
}

/* 0x004C47E0 */
signed char __cdecl INO_fn_cStopFFBEffectWithFade(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber,
    float xFadeOutStopValue, float xFadeOutTime)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);
    float                  xConstantValue;
    signed char            cNewEffectNumber;

    if (p_stSlot == NULL || cEffectNumber < 0 || cEffectNumber >= INO_PC_C_cNbMaxEffect)
        return -1;
    xConstantValue = p_stSlot->m_stForceFeedBack[cEffectNumber].m_xConstantValue;
    if (p_stSlot->m_stForceFeedBack[cEffectNumber].m_bSmallMotor)
        xConstantValue += 2.0f;
    cNewEffectNumber = INO_fn_cCreateAndLaunchConstantFFBEffect(ulCurrentTime, hDev, xConstantValue, 0.0f,
                                                                xConstantValue, 0.0f, xFadeOutStopValue, xFadeOutTime);
    INO_fn_vStopFFBEffect(ulCurrentTime, hDev, cEffectNumber);
    return cNewEffectNumber;
}

/* 0x004C48B0 */
void __cdecl INO_fn_vPauseAllFFBEffectForAllDevice(unsigned long ulCurrentTime)
{
    gs_bFFBPaused = 1;
}

/* 0x004C4900 */
void __cdecl INO_fn_vResumeAllFFBEffectForAllDevice(void)
{
    gs_bFFBPaused = 0;
}

/* 0x004C4950. Every frame: the value of the running effect to the motor */
void __cdecl INO_fn_vForceFeedBackRunTime(unsigned long ulCurrentTime, INO_tdhDevice hDev)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);
    INO_stForceFeedBack   *p_stFFB;
    float                  xTime;
    float                  xValue;

    if (p_stSlot == NULL || p_stSlot->p_stRunningFFB == NULL)
        return;
    p_stFFB = p_stSlot->p_stRunningFFB;
    if (gs_bFFBPaused)
    {
        p_stSlot->ulStartTime = ulCurrentTime - p_stSlot->ulElapsedTime;
        fn_vRumble(p_stSlot, 0.0f, 0);
        return;
    }
    p_stSlot->ulElapsedTime = ulCurrentTime - p_stSlot->ulStartTime;
    xTime = (double)p_stSlot->ulElapsedTime / 1000.0f;
    xValue = p_stFFB->m_xConstantValue;
    if (xTime < p_stFFB->m_xFadeInTime)
        xValue = p_stFFB->m_xFadeInStartValue + ((double)xValue - p_stFFB->m_xFadeInStartValue) * xTime / p_stFFB->m_xFadeInTime;
    else if (p_stFFB->m_xConstantTime >= 0.0f)
    {
        xTime -= (double)p_stFFB->m_xFadeInTime + p_stFFB->m_xConstantTime;
        if (xTime >= p_stFFB->m_xFadeOutTime)
        {
            fn_vStopFFB(p_stSlot, p_stFFB);
            return;
        }
        if (xTime > 0.0f)
            xValue += ((double)p_stFFB->m_xFadeOutStopValue - xValue) * xTime / p_stFFB->m_xFadeOutTime;
    }
    fn_vRumble(p_stSlot, xValue, p_stFFB->m_bSmallMotor);
}

/* 0x004C37E0 */
short __cdecl INO_fn_wGetNbDevices(unsigned short uwType)
{
    short wCount = 0;
    int   i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (gs_a_stSlot[i].uwType == uwType)
            wCount++;
    return wCount;
}

/* 0x004C4200 */
signed char __cdecl INO_fn_cCreateAndLaunchConstantFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev,
    float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime,
    float xFadeOutStopValue, float xFadeOutTime)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);
    INO_stForceFeedBack   *p_stFFB;
    signed char            i;

    if (p_stSlot == NULL)
        return -1;
    for (i = 0; i < INO_PC_C_cNbMaxEffect; i++)
    {
        p_stFFB = &p_stSlot->m_stForceFeedBack[i];
        if (p_stFFB->m_ulInUseUntil < ulCurrentTime)
        {
            fn_vSetFFB(p_stFFB, xFadeInStartValue, xFadeInTime, xConstantValue, xConstantTime, xFadeOutStopValue, xFadeOutTime);
            if (xConstantTime < 0.0f)
                p_stFFB->m_ulInUseUntil = 0xFFFFFFFF;
            else
                p_stFFB->m_ulInUseUntil = (unsigned long)(ulCurrentTime + ((double)p_stFFB->m_xFadeInTime + xConstantTime + p_stFFB->m_xFadeOutTime) * 1000.0f);
            fn_vStartFFB(p_stSlot, p_stFFB, ulCurrentTime);
            return i;
        }
    }
    return -1;
}

static void fn_vSetupKeyboard(INO_tdstDevice *pDevice);

/* 0x004C3600 */
short __cdecl INO_PC_wAssignDeviceSlot(INO_tdstDevice *pDevice)
{
    INO_PC_tdstAxisDeviceCaps *pCaps;
    short                      wSlot;
    short                      i;

    for (wSlot = 0; wSlot < INO_C_wNbMaxDevice; wSlot++)
        if (gs_a_stSlot[wSlot].p_stDevice == NULL && gs_a_stSlot[wSlot].uwType == pDevice->m_uwType)
            break;
    if (wSlot == INO_C_wNbMaxDevice)
        return -1;
    gs_a_stSlot[wSlot].p_stDevice = pDevice;
    pDevice->m_p_stState->m_ucStatus |= INO_C_ucConnected;
    switch (pDevice->m_uwType)
    {
    case INO_C_uwMouse:
        pDevice->m_pfnRead = INO_PC_ReadMouse;
        break;
    case INO_C_uwKeyboard:
        pDevice->m_pfnRead = INO_PC_ReadKeyboard;
        fn_vSetupKeyboard(pDevice);
        break;
    case INO_C_uwJoystick:
        pDevice->m_pfnRead = INO_PC_ReadJoystick;
        pCaps = (INO_PC_tdstAxisDeviceCaps *)pDevice->m_p_stCaps;
        pCaps->m_ucForceFeedBack = 1;       /* on a gamepad without motors nothing happens */
        for (i = 0; i < INO_C_wNbMaxAxis; i++)
        {
            pCaps->a_stAxis[i].m_lRange = INO_PC_C_lAxisRange;
            pCaps->a_stAxis[i].m_lThreshold = INO_PC_C_lAxisRange >> 1;
        }
        break;
    }
    return wSlot;
}

/* 0x004C49D0 */
INO_tdhDevice __cdecl INO_PC_hCreateMouseDevice(unsigned short uwHistoricSize)
{
    if (IPT_PC_g_bMouseEnabled != 0)
        return INO_fn_hCreateDevice(INO_C_uwMouse, (short)uwHistoricSize);
    return (INO_tdhDevice)0;
}

/* 0x004C49F0 */
short __cdecl INO_PC_wInitMouseState(INO_tdstDevice *pDevice, short hDev)
{
    INO_PC_tdstMouseState   *pstMouse;
    GLD_tdstDeviceAttributes stDevAttrib;

    pstMouse = (INO_PC_tdstMouseState *)pDevice->m_p_stState;
    if (!GLD_bIsDeviceHandleValid(hDev))
    {
        INO_fn_vUpdateLastError(E_uwINO_Mouse_InvalidGLDDeviceHandle);
        return 0;
    }
    if (GLD_bGetDeviceAttributes(hDev, &stDevAttrib))
    {
        pDevice->m_p_stState->m_ucStatus |= INO_C_ucGLDLink;
        pstMouse->hGLDDevice = hDev;
        pstMouse->fScale = 1.0f;
        pstMouse->fAxis = 1.0f;
        pstMouse->fPosX = 0.0f;
        pstMouse->fPosY = 0.0f;
        if (fn_bHasFocus())
            SDL_WarpMouseInWindow(gs_p_stWindow, 0.0f, 0.0f);
        return 1;
    }
    if (Erm_M_uwCheckError(GLD, C_ucErmDefaultChannel)) Erm_M_ClearLastError(C_ucErmDefaultChannel);
    INO_fn_vUpdateLastError(E_uwINO_Mouse_FailedGettingDeviceAttributes);
    return 0;
}

/* 0x004C4C40 */
short __cdecl INO_PC_ReadMouse(INO_tdstDevice *pDevice)
{
    short sRead;

    if (INO_PC_lGetStoredValue() != 0 && INO_PC_lGetStoredValue() != 1) {
        INO_PC_wReadMouseSDL(pDevice);
        if (((INO_PC_tdstMouseState *)pDevice->m_p_stState)->ulButtons != 0UL) {
            INO_PC_vSetStoredValue(1);
        }
    }

    if ((INO_PC_lGetStoredValue() & 0x3) == 0x3) {
        sRead = INO_PC_wReadMouseDemo(pDevice);
    } else {
        sRead = INO_PC_wReadMouseSDL(pDevice);
    }
    if (sRead != 0) {
        INO_PC_fn_vAccumulateMouseAxes(pDevice);
        INO_PC_fn_vPushSampleRecord(pDevice);
    }
    return sRead;
}

#define INO_PC_M_xRangedRandom(lMin, lMax)                                                  \
    ((lMin) + ((double)rand() * (float)(1.0f / RAND_MAX)) * ((lMax) - (lMin)))

#define INO_PC_M_vDemoInput(lInput, lMin, lMax)                                             \
    ucDraw = (unsigned char)INO_PC_M_xRangedRandom(0, 130);                                 \
    if (ucDraw > 125)                                                                       \
        (lInput) = (long)INO_PC_M_xRangedRandom(lMin, lMax);                                \
    else if (ucDraw > 122)                                                                  \
        (lInput) = 0;


/* 0x004C4CB0 */
short __cdecl INO_PC_wReadMouseDemo(INO_tdstDevice *pDevice)
{
    INO_PC_tdstMouseState *pstMouse;
    unsigned char          ucDraw;

    pstMouse = (INO_PC_tdstMouseState *)pDevice->m_p_stState;
    pstMouse->m_ucStatus = (unsigned char)((pstMouse->m_ucStatus & (unsigned char)~INO_C_ucAccessError) | INO_C_ucAcquired);

    INO_PC_M_vDemoInput(pstMouse->lRawX, -63, 63)
    INO_PC_M_vDemoInput(pstMouse->lRawY, -63, 63)
    INO_PC_M_vDemoInput(pstMouse->lRawZ, -63, 63)
    INO_PC_M_vDemoInput(pstMouse->ulButtons, 0, 255)

    return 1;
}

/* 0x004C50D0 */
void __cdecl INO_PC_fn_vAccumulateMouseAxes(INO_tdstDevice *pDevice)
{
    INO_PC_tdstMouseState *pstMouse;
    REGRESS_tdstInput      stInput;
    float                  xX, xY;
    int                    lWidth, lHeight;

    pstMouse = (INO_PC_tdstMouseState *)pDevice->m_p_stState;
    if ((pstMouse->m_ucStatus & INO_C_ucGLDLink) == 0 || !SDL_GetWindowSize(gs_p_stWindow, &lWidth, &lHeight))
        return;
    SDL_GetMouseState(&xX, &xY);
    if (REGRESS_fn_bActive())
    {
        REGRESS_fn_vGetInput(&stInput);
        xX = (float)stInput.lMouseX;
        xY = (float)stInput.lMouseY;
    }
    pstMouse->fPosX = (float)((double)xX / (double)(lWidth - 1));
    pstMouse->fPosX = max(0.0f, min(1.0f, pstMouse->fPosX));
    pstMouse->fPosY = (float)((double)xY / (double)(lHeight - 1));
    pstMouse->fPosY = max(0.0f, min(1.0f, pstMouse->fPosY));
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

/* 0x004C4E10 */
short __cdecl INO_PC_wReadMouseSDL(INO_tdstDevice *hDevice)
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

/* 0x004C5220 */
void __cdecl INO_PC_fn_vPushSampleRecord(INO_tdstDevice *pDevice)
{
    short                   wState;
    INO_PC_tdstMouseRecord *p_stDest;
    INO_PC_tdstMouseState  *pstMouse;

    wState = pDevice->m_wRecordNumber;
    pstMouse = (INO_PC_tdstMouseState *)pDevice->m_p_stState;
    p_stDest = (INO_PC_tdstMouseRecord *)pDevice->m_pvHistoric;
    if (wState == 0)
    {
        p_stDest[0].ulTimeCount = pDevice->m_ulLastTimeCount;
        p_stDest[0].ulButtons = pstMouse->ulButtons;
        pDevice->m_wRecordNumber = 1;
        return;
    }
    pDevice->m_wHistoricHead = (short)(pDevice->m_wHistoricHead + 1);
    if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize)
        pDevice->m_wHistoricHead = 0;
    if (wState != pDevice->m_wHistoricSize)
        pDevice->m_wRecordNumber = (short)(wState + 1);
    p_stDest[pDevice->m_wHistoricHead].ulTimeCount = pDevice->m_ulLastTimeCount;
    p_stDest[pDevice->m_wHistoricHead].ulButtons = pstMouse->ulButtons;
}

/* 0x004C5290 */
float __cdecl INO_PC_xGetMouseAxis(INO_tdstDevice *pDevice)
{
    return ((INO_PC_tdstMouseState *)pDevice->m_p_stState)->fAxis;
}

/* 0x004C52A0 */
unsigned short __cdecl INO_PC_uwGetHistoricRecordSecondWord(INO_tdstDevice *pDevice, short wHistoryNum)
{
    return ((INO_PC_tdstJoyRecord *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].uwDirection;
}

/* 0x004C52D0 */
unsigned long __cdecl INO_PC_ulGetHistoricRecordFirstDword(INO_tdstDevice *pDevice, short wHistoryNum)
{
    return ((INO_PC_tdstJoyRecord *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].ulButtons;
}

/* 0x004C5300 */
short __cdecl INO_PC_wTranslateScanCodeToAscii(short sScan, INO_tdstDevice *pDevice)
{
    const unsigned char *a_ucKey = INO_PC_M_pKeyboardState(pDevice)->a_ucTabKey[INO_PC_M_pKeyboardState(pDevice)->wCurrentTab];
    SDL_Scancode         eScancode = (SDL_Scancode)gs_a_uwKeyToScancode[sScan];
    SDL_Keymod           uwLocks = SDL_GetModState();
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
    ulKey = SDL_GetKeyFromScancode(eScancode, uwMod, false);
    if (ulKey >= 0x100 || ulKey == SDLK_DELETE)
        return 0;
    if (bCtrl && !bAlt && ulKey >= '@' && ulKey < 0x7F)
        ulKey &= 0x1F;                      /* control characters, as Windows gives them */
    return (short)ulKey;
}

/* 0x004C5460 */
short __cdecl INO_fn_wAddActiveKey(short wKey)
{
    int uCount;
    short i;

    if (INO_PC_g_uwActiveKeyCount <= (INO_PC_C_wMaxActiveKey - 1)) {
        uCount = (int)INO_PC_g_uwActiveKeyCount;
        for (i = 0; i < uCount; i++) {
            if ((unsigned int)INO_g_a_wActiveKey[i] == (unsigned int)(int)wKey) {
                return 0;
            }
        }
        INO_PC_g_uwActiveKeyCount = (unsigned short)(INO_PC_g_uwActiveKeyCount + 1);
        INO_g_a_wActiveKey[uCount] = (unsigned short)wKey;
    }
    return 0;
}


short __cdecl INO_PC_fn_wReadKeyboardFrame(INO_tdstDevice *pDevice);
short __cdecl INO_PC_wFlipBufferIndex(INO_tdstDevice *pDevice);

/* 0x004C54C0 */
static void fn_vSetupKeyboard(INO_tdstDevice *pDevice)
{
    static const short a_wKey[] =
    {
        0x69, 0x9C, 0x9D, 0xB5, 0xB7, 0xB8, 0xC7, 0xC5, 0xC8, 0xC9, 0xCB, 0xCD, 0xCF, 0xD0, 0xD1, 0xD2, 0xD3, 0xDB, 0xDC, 0xDD
    };
    short wKey;
    short wProbe;

    memset(INO_g_a_wActiveKey, 0, sizeof(INO_g_a_wActiveKey));
    INO_PC_g_uwActiveKeyCount = 0;
    for (wKey = 1; wKey < 0x58; wKey++)     /* retail stops before F12 */
        INO_fn_wAddActiveKey(wKey);
    for (wKey = 0; wKey < (short)(sizeof(a_wKey) / sizeof(a_wKey[0])); wKey++)
        INO_fn_wAddActiveKey(a_wKey[wKey]);

    /* AZERTY if the key at the place of the English Q gives an A */
    wProbe = INO_PC_wTranslateScanCodeToAscii(0x10, pDevice);
    INO_PC_M_pKeyboardCaps(pDevice)->wIsAzerty = (wProbe == 'a' || wProbe == 'A');
}

/* 0x004C56C0 */
short __cdecl INO_PC_ReadKeyboard(INO_tdstDevice *pDevice)
{
    short sRead;

    if ((INO_PC_lGetStoredValue() & 0x9) == 0x9) {
        sRead = INO_PC_wFlipBufferIndex(pDevice);
    } else {
        sRead = INO_fn_wReadKeyboard(pDevice);
    }
    if (sRead != 0) {
        INO_PC_fn_wReadKeyboardFrame(pDevice);
    }
    return sRead;
}


/* 0x004C5700 */
short __cdecl INO_PC_wFlipBufferIndex(INO_tdstDevice *pDevice)
{
    INO_tdstKeyboardState *pstKbd;

    pstKbd = INO_PC_M_pKeyboardState(pDevice);
    pDevice->m_p_stState->m_ucStatus |= INO_C_ucAcquired;
    pDevice->m_p_stState->m_ucStatus &= ~INO_C_ucAccessError;
    pDevice->m_ulLastTimeCount++;
    pstKbd->wCurrentTab = 1 - pstKbd->wCurrentTab;
    return 1;
}


/* 0x004C5740 */
short __cdecl INO_fn_wReadKeyboard(INO_tdstDevice *hDevice)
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

/* 0x004C58A0 */
short __cdecl INO_PC_fn_wReadKeyboardFrame(INO_tdstDevice *pDevice)
{
    INO_tdstKeyboardState  *pState;
    INO_tdstKeyboardRecord *pRec;
    unsigned char          *pbCur;
    unsigned char          *pbOther;
    unsigned short          auPressed[INO_C_wMaxKeyDown];
    unsigned short          uwKey;
    unsigned short          uwIndex;
    short                   sChanged;
    short                   sPressed;
    short                   sCount;
    short                   sRecord;

    pState = INO_PC_M_pKeyboardState(pDevice);
    pRec = (INO_tdstKeyboardRecord *)pDevice->m_pvHistoric;
    pbCur = pState->a_ucTabKey[pState->wCurrentTab];
    pbOther = pState->a_ucTabKey[1 - pState->wCurrentTab];

    sChanged = 0;
    sPressed = 0;
    sCount = 0;
    for (uwIndex = 0; uwIndex < INO_PC_g_uwActiveKeyCount; uwIndex++) {
        uwKey = INO_g_a_wActiveKey[uwIndex];
        if (pbCur[uwKey] != pbOther[uwKey]) {
            sChanged = 1;
            if (pbCur[uwKey] != 0) {
                sPressed = 1;
                pState->wLastKey = uwKey;
            }
        }
        if (sCount < INO_C_wMaxKeyDown && pbCur[uwKey] != 0) {
            auPressed[sCount++] = uwKey;
        }
    }

    if (sPressed) {
        pState->wLastASCII = INO_PC_wTranslateScanCodeToAscii(pState->wLastKey, pDevice);
        if (pState->wLastASCII != 0) {
            if (pState->wCurrentStringLength == INO_C_wStringMaxLength) {
                for (uwIndex = 0; uwIndex < INO_C_wStringMaxLength - 1; uwIndex++) {
                    pState->szCurrentString[uwIndex] = pState->szCurrentString[uwIndex + 1];
                }
                pState->szCurrentString[INO_C_wStringMaxLength - 1] = (char)pState->wLastASCII;
            } else {
                pState->szCurrentString[pState->wCurrentStringLength] = (char)pState->wLastASCII;
                pState->wCurrentStringLength++;
            }
        }
    } else {
        pState->wLastASCII = 0;
    }

    sRecord = pDevice->m_wRecordNumber;
    if (sRecord == 0) {
        pRec[0].ulDate = pDevice->m_ulLastTimeCount;
        pRec[0].wNbKeyDown = 0;
        pDevice->m_wRecordNumber = 1;
        sChanged = 0;
    } else if (sChanged) {
        pDevice->m_wHistoricHead++;
        if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize) {
            pDevice->m_wHistoricHead = 0;
        }
        if (sRecord != pDevice->m_wHistoricSize) {
            pDevice->m_wRecordNumber = sRecord + 1;
        }
        pRec[pDevice->m_wHistoricHead].ulDate = pDevice->m_ulLastTimeCount;
        pRec[pDevice->m_wHistoricHead].wNbKeyDown = 0;
        for (uwIndex = 0; uwIndex < sCount; uwIndex++) {
            pRec[pDevice->m_wHistoricHead].a_wKeyDown[uwIndex] = auPressed[uwIndex];
        }
        pRec[pDevice->m_wHistoricHead].wNbKeyDown = sCount;
    }
    pState->wStateHasChanged = sChanged;
    return 1;
}

void __cdecl INO_PC_fn_vUpdateAxisFlags(INO_tdstDevice *pDevice);
void __cdecl INO_PC_fn_vPushTripleRecord(INO_tdstDevice *pDevice);

/* 0x004C5C70 */
short __cdecl INO_PC_ReadJoystick(INO_tdstDevice *pDevice)
{
    short sRead;

    if ((INO_PC_lGetStoredValue() & 0x5) == 0x5) {
        sRead = INO_PC_wReadJoystickDemo(pDevice);
    } else {
        sRead = INO_PC_wReadJoystickSDL(pDevice);
    }
    if (sRead != 0) {
        INO_PC_fn_vUpdateAxisFlags(pDevice);
        INO_PC_fn_vPushTripleRecord(pDevice);
    }
    return sRead;
}

/* The directional pad or the first hat, as the ends of the axes X and Y */
static void fn_vReadPadDirections(INO_PC_tdstDeviceSlot *_p_stSlot, long *_a_lAxis)
{
    Uint8 ucHat = 0;

    if (_p_stSlot->p_stGamepad == NULL)
        ucHat = SDL_GetJoystickHat(_p_stSlot->p_stJoystick, 0);
    else
    {
        if (SDL_GetGamepadButton(_p_stSlot->p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_LEFT))
            ucHat |= SDL_HAT_LEFT;
        if (SDL_GetGamepadButton(_p_stSlot->p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT))
            ucHat |= SDL_HAT_RIGHT;
        if (SDL_GetGamepadButton(_p_stSlot->p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_UP))
            ucHat |= SDL_HAT_UP;
        if (SDL_GetGamepadButton(_p_stSlot->p_stGamepad, SDL_GAMEPAD_BUTTON_DPAD_DOWN))
            ucHat |= SDL_HAT_DOWN;
    }
    if (ucHat & (SDL_HAT_LEFT | SDL_HAT_RIGHT))
        _a_lAxis[0] = (ucHat & SDL_HAT_LEFT) ? -INO_PC_C_lAxisRange : INO_PC_C_lAxisRange;
    if (ucHat & (SDL_HAT_UP | SDL_HAT_DOWN))
        _a_lAxis[1] = (ucHat & SDL_HAT_UP) ? -INO_PC_C_lAxisRange : INO_PC_C_lAxisRange;
}

/* 0x004C5F50 */
short __cdecl INO_PC_wReadJoystickSDL(INO_tdstDevice *pDevice)
{
    INO_PC_tdstJoyState   *pstJoy;
    INO_PC_tdstDeviceSlot *p_stSlot;
    int                    i;

    pstJoy = (INO_PC_tdstJoyState *)pDevice->m_p_stState;
    p_stSlot = fn_p_stFindSlot(pDevice);
    if (p_stSlot == NULL || !fn_bAcquire(pDevice))
        return 0;

    memset(pstJoy->a_lAxis, 0, sizeof(pstJoy->a_lAxis));
    pstJoy->ulButtons = 0;
    if (p_stSlot->p_stJoystick != NULL && !SDL_JoystickConnected(p_stSlot->p_stJoystick))
        fn_vClosePad(p_stSlot);
    if (p_stSlot->p_stJoystick == NULL)
        return 1;                           /* unplugged: at rest */

    if (p_stSlot->p_stGamepad != NULL)
    {
        pDevice->m_p_stCaps->m_ucNbButtons = INO_PC_C_ucNbPadButton + INO_PC_C_ucNbPadTrigger;
        pstJoy->a_lAxis[0] = SDL_GetGamepadAxis(p_stSlot->p_stGamepad, SDL_GAMEPAD_AXIS_LEFTX);
        pstJoy->a_lAxis[1] = SDL_GetGamepadAxis(p_stSlot->p_stGamepad, SDL_GAMEPAD_AXIS_LEFTY);
        pstJoy->a_lAxis[3] = SDL_GetGamepadAxis(p_stSlot->p_stGamepad, SDL_GAMEPAD_AXIS_RIGHTX);
        pstJoy->a_lAxis[4] = SDL_GetGamepadAxis(p_stSlot->p_stGamepad, SDL_GAMEPAD_AXIS_RIGHTY);
        for (i = 0; i < INO_PC_C_ucNbPadButton; i++)
            if (SDL_GetGamepadButton(p_stSlot->p_stGamepad, gs_a_ePadButton[i]))
                pstJoy->ulButtons |= 1 << i;
        if (SDL_GetGamepadAxis(p_stSlot->p_stGamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > INO_PC_C_lTriggerPressed)
            pstJoy->ulButtons |= 1 << INO_PC_C_ucNbPadButton;
        if (SDL_GetGamepadAxis(p_stSlot->p_stGamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > INO_PC_C_lTriggerPressed)
            pstJoy->ulButtons |= 1 << (INO_PC_C_ucNbPadButton + 1);
    }
    else
    {
        pDevice->m_p_stCaps->m_ucNbButtons = (unsigned char)max(0, min(32, SDL_GetNumJoystickButtons(p_stSlot->p_stJoystick)));
        for (i = 0; i < INO_C_wNbMaxAxis && i < SDL_GetNumJoystickAxes(p_stSlot->p_stJoystick); i++)
            pstJoy->a_lAxis[i] = SDL_GetJoystickAxis(p_stSlot->p_stJoystick, i);
        for (i = 0; i < pDevice->m_p_stCaps->m_ucNbButtons; i++)
            if (SDL_GetJoystickButton(p_stSlot->p_stJoystick, i))
                pstJoy->ulButtons |= 1UL << i;
    }
    if (labs(pstJoy->a_lAxis[0]) <= INO_PC_C_lAxisRange >> 1 && labs(pstJoy->a_lAxis[1]) <= INO_PC_C_lAxisRange >> 1)
        fn_vReadPadDirections(p_stSlot, pstJoy->a_lAxis);
    return 1;
}

/* 0x004C5CB0 */
short __cdecl INO_PC_wReadJoystickDemo(INO_tdstDevice *pDevice)
{
    INO_PC_tdstJoyState *pstJoy;
    INO_tdstAxisCaps *pstAxis;
    unsigned char  ucDraw;

    pstJoy = (INO_PC_tdstJoyState *)pDevice->m_p_stState;
    pstAxis = ((INO_PC_tdstAxisDeviceCaps *)pDevice->m_p_stCaps)->a_stAxis;
    pstJoy->m_ucStatus = (unsigned char)((pstJoy->m_ucStatus & (unsigned char)~INO_C_ucAccessError) | INO_C_ucAcquired);

    INO_PC_M_vDemoInput(pstJoy->a_lAxis[0], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[1], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[2], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[3], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[4], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->a_lAxis[5], -pstAxis->m_lRange, pstAxis->m_lRange)
    INO_PC_M_vDemoInput(pstJoy->ulButtons, 0, 255)

    return 1;
}

/* 0x004C6150 */
void __cdecl INO_PC_fn_vUpdateAxisFlags(INO_tdstDevice *pDevice)
{
    INO_tdstAxisCaps    *pstAxis;
    INO_PC_tdstJoyState *pstJoy;

    pstJoy = (INO_PC_tdstJoyState *)pDevice->m_p_stState;
    pstAxis = ((INO_PC_tdstAxisDeviceCaps *)pDevice->m_p_stCaps)->a_stAxis;
    pstJoy->uwDirection = 0;
    if (pstJoy->a_lAxis[0] < -pstAxis[0].m_lThreshold)
    {
        pstJoy->uwDirection = C_ulJoyLeft;
    }
    else if (pstJoy->a_lAxis[0] > pstAxis[0].m_lThreshold)
    {
        pstJoy->uwDirection = C_ulJoyRight;
    }

    if (pstJoy->a_lAxis[1] > pstAxis[1].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyDown;
    }
    else if (pstJoy->a_lAxis[1] < -pstAxis[1].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyUp;
    }
    if (pstJoy->a_lAxis[2] < -pstAxis[2].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyZDown;
        return;
    }
    if (pstJoy->a_lAxis[2] > pstAxis[2].m_lThreshold)
    {
        pstJoy->uwDirection |= C_ulJoyZUp;
    }
}

/* 0x004C61C0 */
void __cdecl INO_PC_fn_vPushTripleRecord(INO_tdstDevice *pDevice)
{
    short                 wState;
    INO_PC_tdstJoyRecord *p_stDest;
    INO_PC_tdstJoyState  *pstJoy;

    wState = pDevice->m_wRecordNumber;
    pstJoy = (INO_PC_tdstJoyState *)pDevice->m_p_stState;
    p_stDest = (INO_PC_tdstJoyRecord *)pDevice->m_pvHistoric;
    if (wState == 0)
    {
        p_stDest[0].ulTimeCount = pDevice->m_ulLastTimeCount;
        p_stDest[0].ulButtons = pstJoy->ulButtons;
        p_stDest[0].uwDirection = pstJoy->uwDirection;
        pDevice->m_wRecordNumber = 1;
        return;
    }
    pDevice->m_wHistoricHead = (short)(pDevice->m_wHistoricHead + 1);
    if (pDevice->m_wHistoricHead == pDevice->m_wHistoricSize)
        pDevice->m_wHistoricHead = 0;
    if (wState != pDevice->m_wHistoricSize)
        pDevice->m_wRecordNumber = (short)(wState + 1);
    p_stDest[pDevice->m_wHistoricHead].ulTimeCount = pDevice->m_ulLastTimeCount;
    p_stDest[pDevice->m_wHistoricHead].ulButtons = pstJoy->ulButtons;
    p_stDest[pDevice->m_wHistoricHead].uwDirection = pstJoy->uwDirection;
}

/* 0x004C33D0 */
short __cdecl INO_fn_wActivateDevice(INO_tdhDevice hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus |= INO_C_ucActivated;
        return 1;
    }
    return 0;
}

/* 0x004C3410 */
short __cdecl INO_fn_wDeactivateDevice(INO_tdhDevice hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucActivated;
        return 1;
    }
    return 0;
}
