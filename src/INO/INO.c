/* INO/INO.c: the input devices, their history and force feedback. What asks the system stands in Specif/SDL_INO.c. */

#define __ERROR_STRINGS__
#include <time.h>
#include "INO/INO.h"
#include "GEO.h"
#include "GLI.h"
#include "INO/Specif/PC_INO.h"
#include "INO/Specif/SDL_INO.h"
#include "INO/Keyboard.h"
#include "INO/Joystick.h"
#include "MMG/ErrMmg.h"
#define __DeclareGlobalVariableErrINO_h__
#include "INO/errino.h"
#include <stdlib.h>
#include <string.h>

INO_tdhDevice INO_PC_g_a_hDevices[INO_C_wNbMaxDevice];

INO_PC_tdstDeviceSlot INO_PC_g_a_stSlot[INO_C_wNbMaxDevice];
static int            gs_bFFBPaused;

short INO_PC_wAssignDeviceSlot(INO_tdstDevice *pDevice);
short INO_PC_wRefreshDeviceCaps(INO_tdstDevice *pDevice);
short INO_PC_ReadMouse(INO_tdstDevice *pDevice);
short INO_PC_ReadKeyboard(INO_tdstDevice *pDevice);
short INO_PC_ReadJoystick(INO_tdstDevice *pDevice);
short INO_PC_wReadMouseDemo(INO_tdstDevice *pDevice);
short INO_PC_wReadJoystickDemo(INO_tdstDevice *pDevice);
short INO_PC_wReleaseDeviceSlot(INO_tdstDevice *pDevice);
float INO_PC_xGetMouseAxis(INO_tdstDevice *pDevice);

#define INO_PC_C_wMaxActiveKey    0x80
unsigned short INO_g_a_wActiveKey[INO_PC_C_wMaxActiveKey];

short INO_PC_g_bInited;
unsigned short INO_PC_g_uwActiveKeyCount;
short INO_PC_g_wDeviceCount = 0;
int INO_PC_g_lStoredValue = 0;        /* written by INO_PC_vSetStoredValue, read by INO_PC_lGetStoredValue */
int INO_PC_g_bInputProduced = 0;
int IPT_PC_g_bMouseEnabled = 0;

extern unsigned char g_ucGLDModuleId;

short gs_bErmInited;
short gs_bMmgInited;

/* The slot of a device, NULL if it has none */
INO_PC_tdstDeviceSlot *INO_PC_fn_p_stFindSlot(INO_tdhDevice hDev)
{
    int i;

    if (hDev != NULL)
        for (i = 0; i < INO_C_wNbMaxDevice; i++)
            if (INO_PC_g_a_stSlot[i].p_stDevice == hDev)
                return &INO_PC_g_a_stSlot[i];
    return NULL;
}

/* 0x004C2E10 */
void INO_PC_vSetStoredValue(int lValue)
{
    INO_PC_g_lStoredValue = lValue;
}

/* 0x004C2E20 */
int INO_PC_lGetStoredValue(void)
{
    return INO_PC_g_lStoredValue;
}

/* 0x004C2E30 */
void INO_fn_vUpdateLastError(unsigned short uwErrorCode)
{
    Erm_M_UpdateLastError(INO, C_ucErmDefaultChannel, uwErrorCode, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucAllowStopForDebug, NULL);
}

/* 0x004C2E70 */
void * fn_p_vAlloc(unsigned long ulSize)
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
void fn_vFree(void *p_vMem)
{
    Mmg_M_SetModeAlloc4Ch(INO, E_ucDynamic, 0);
    Mmg_fn_vFree4Ch(p_vMem, 0);
    if (Erm_M_uwCheckError(Mmg, C_ucErmDefaultChannel))
    {
        Erm_M_ClearLastError(C_ucErmDefaultChannel);
    }
}

/* 0x004C2F20 */
short INO_PC_bIsInited(void)
{
    if (INO_PC_g_bInited == 0)
    {
        INO_fn_vUpdateLastError(E_uwINO_NotInitialized);
        return 0;
    }

    return 1;
}

/* 0x004C2F40 */
short INO_fn_wInit(void *_p_vWindow)
{
    int i;

    if (INO_PC_g_bInited == 0)
    {
        if (!gs_bErmInited)
        {
            Erm_M_InitErrMsg(INO)
            gs_bErmInited = 1;
        }
        if (!gs_bMmgInited)
        {
            Mmg_fn_v_InitMmg(g_ucINOModuleId, 4, C_ulDefaultMaxNbDynamicMalloc);
            gs_bMmgInited = 1;
        }
        for (i = 0; i < INO_C_wNbMaxDevice; i++)
            INO_PC_g_a_hDevices[i] = (INO_tdhDevice)0;
        memset(INO_PC_g_a_stSlot, 0, sizeof(INO_PC_g_a_stSlot));
        gs_bFFBPaused = 0;
        INO_PC_g_a_stSlot[0].uwType = INO_C_uwKeyboard;
        INO_PC_g_a_stSlot[1].uwType = INO_C_uwMouse;
        INO_PC_g_bInited = 1;
        INO_SDL_fn_vInit(_p_vWindow);
        RND_fn_vSetRandSeed((unsigned int)time(NULL));
        INO_PC_g_bInputProduced = 0;
    }
    return 1;
}

/* 0x004C3030 */
void INO_fn_vRelease(void)
{
    int i;

    if (INO_PC_g_bInited != 0) {
        for (i = 0; i < INO_C_wNbMaxDevice; i++) {
            if (INO_PC_g_a_hDevices[i] != (INO_tdhDevice)0) {
                INO_fn_wReleaseDevice(INO_PC_g_a_hDevices[i]);
            }
        }
        INO_SDL_fn_vRelease();
    }
    INO_PC_g_bInited = 0;
}

/* 0x004C3070 */
INO_tdhDevice INO_fn_hCreateDevice(unsigned short uwType, short wHistoricSize)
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
        pDevice = (INO_tdstDevice *)fn_p_vAlloc(sizeof(INO_tdstDevice));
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

        pDevice->m_p_stCaps = (INO_tdstDevCaps *)fn_p_vAlloc(uCapsSize);
        if (pDevice->m_p_stCaps == (INO_tdstDevCaps *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            fn_vFree(pDevice);
            return (INO_tdhDevice)0;
        }
        memset(pDevice->m_p_stCaps, 0, uCapsSize);

        pDevice->m_p_stState = (INO_tdstDevState *)fn_p_vAlloc(uStateSize);
        if (pDevice->m_p_stState == (INO_tdstDevState *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            fn_vFree(pDevice->m_p_stCaps);
            fn_vFree(pDevice);
            return (INO_tdhDevice)0;
        }
        memset(pDevice->m_p_stState, 0, uStateSize);

        pDevice->m_pvHistoric = fn_p_vAlloc(iHistStride * wHistoricSize);
        if (pDevice->m_pvHistoric == (void *)0)
        {
            INO_fn_vUpdateLastError(E_uwINO_FatalFailedAllocationMem);
            fn_vFree(pDevice->m_p_stState);
            fn_vFree(pDevice->m_p_stCaps);
            fn_vFree(pDevice);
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
        fn_vFree(pDevice->m_p_stState);
        fn_vFree(pDevice->m_p_stCaps);
        fn_vFree(pDevice);
    }
    return (INO_tdhDevice)0;
}

/* 0x004C3250 */
short INO_fn_wReleaseDevice(INO_tdhDevice hDevice)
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
    fn_vFree(hDevice->m_p_stState);
    fn_vFree(hDevice->m_p_stCaps);
    fn_vFree(hDevice->m_pvHistoric);
    fn_vFree(hDevice);
    INO_PC_g_wDeviceCount--;
    return 1;
}

/* 0x004C32E0 */
short INO_fn_wIsHandleValid(INO_tdhDevice hDev)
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

void INO_PC_fn_vPushSampleRecord(INO_tdstDevice *pDevice);

/* 0x004C3310 */
short INO_fn_wInvalidateHandle(INO_tdhDevice *hDev)
{
    if (!INO_PC_bIsInited())
        return 0;
    *hDev = (INO_tdhDevice)0;
    return 1;
}

/* 0x004C3330 */
short INO_fn_wReadAllDevices(unsigned short uwType, short wMode)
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

/* 0x004C3730 */
short INO_PC_wReleaseDeviceSlot(INO_tdstDevice *pDevice)
{
    INO_PC_tdstDeviceSlot *p_stSlot = INO_PC_fn_p_stFindSlot(pDevice);

    if (p_stSlot == NULL)
        return 0;
    INO_SDL_fn_vClosePad(p_stSlot);
    memset(p_stSlot, 0, sizeof(*p_stSlot));
    return 1;
}

/* 0x004C3A40 */
short INO_PC_wRefreshDeviceCaps(INO_tdstDevice *pDevice)
{
    if (INO_PC_fn_p_stFindSlot(pDevice) == NULL)
        return 0;
    pDevice->m_p_stState->m_ucStatus |= INO_C_ucConnected;
    return 1;
}

/**** Force feedback: the effects run on the two motors of a gamepad ****/

static INO_PC_tdstDeviceSlot *fn_p_stFindFFBSlot(INO_tdhDevice hDev)
{
    if (hDev == NULL || !hDev->m_p_stCaps->m_ucForceFeedBack)
        return NULL;
    return INO_PC_fn_p_stFindSlot(hDev);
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
        INO_SDL_fn_vRumble(_p_stSlot, 0.0f, 0);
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
signed char INO_fn_cPreCreateConstantFFBEffect(INO_tdhDevice hDev, float xFadeInStartValue, float xFadeInTime,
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
void INO_fn_vDeletePreCreatedConstantFFBEffect(INO_tdhDevice hDev, signed char cEffectNumber)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);

    if (p_stSlot == NULL || cEffectNumber < 0 || cEffectNumber >= INO_PC_C_cNbMaxPrecreatedEffect)
        return;
    fn_vStopFFB(p_stSlot, &p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber]);
    p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber].m_ulInUseUntil = 0;
}

/* 0x004C4030 */
void INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(INO_tdhDevice hDev)
{
    signed char i;

    for (i = 0; i < INO_PC_C_cNbMaxPrecreatedEffect; i++)
        INO_fn_vDeletePreCreatedConstantFFBEffect(hDev, i);
}

/* 0x004C40B0 */
void INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void)
{
    int i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(INO_PC_g_a_stSlot[i].p_stDevice);
}

/* 0x004C4100. An effect that was deleted does not start (retail: its DirectInput effect is gone) */
void INO_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);

    if (p_stSlot == NULL || cEffectNumber < 0 || cEffectNumber >= INO_PC_C_cNbMaxPrecreatedEffect)
        return;
    if (p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber].m_ulInUseUntil != 0)
        fn_vStartFFB(p_stSlot, &p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber], ulCurrentTime);
}

/* 0x004C4180 */
void INO_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);

    if (p_stSlot == NULL || cEffectNumber < 0 || cEffectNumber >= INO_PC_C_cNbMaxPrecreatedEffect)
        return;
    fn_vStopFFB(p_stSlot, &p_stSlot->m_stForceFeedBackPrecreated[cEffectNumber]);
}

/* 0x004C46B0 */
void INO_fn_vStopFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber)
{
    INO_PC_tdstDeviceSlot *p_stSlot = fn_p_stFindFFBSlot(hDev);

    if (p_stSlot == NULL || cEffectNumber < 0 || cEffectNumber >= INO_PC_C_cNbMaxEffect)
        return;
    p_stSlot->m_stForceFeedBack[cEffectNumber].m_ulInUseUntil = 0;
    fn_vStopFFB(p_stSlot, &p_stSlot->m_stForceFeedBack[cEffectNumber]);
}

/* 0x004C4760 */
void INO_fn_vStopAllFFBEffectForDevice(unsigned long ulCurrentTime, INO_tdhDevice hDev)
{
    signed char i;

    for (i = 0; i < INO_PC_C_cNbMaxEffect; i++)
        INO_fn_vStopFFBEffect(ulCurrentTime, hDev, i);
}

/* 0x004C47A0 */
void INO_fn_vStopAllFFBEffectForAllDevice(unsigned long ulCurrentTime)
{
    int i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        INO_fn_vStopAllFFBEffectForDevice(ulCurrentTime, INO_PC_g_a_stSlot[i].p_stDevice);
}

/* 0x004C47E0 */
signed char INO_fn_cStopFFBEffectWithFade(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber,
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
void INO_fn_vPauseAllFFBEffectForAllDevice(unsigned long ulCurrentTime)
{
    gs_bFFBPaused = 1;
}

/* 0x004C4900 */
void INO_fn_vResumeAllFFBEffectForAllDevice(void)
{
    gs_bFFBPaused = 0;
}

/* 0x004C4950. Every frame: the value of the running effect to the motor */
void INO_fn_vForceFeedBackRunTime(unsigned long ulCurrentTime, INO_tdhDevice hDev)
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
        INO_SDL_fn_vRumble(p_stSlot, 0.0f, 0);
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
    INO_SDL_fn_vRumble(p_stSlot, xValue, p_stFFB->m_bSmallMotor);
}

/* 0x004C37E0 */
short INO_fn_wGetNbDevices(unsigned short uwType)
{
    short wCount = 0;
    int   i;

    for (i = 0; i < INO_C_wNbMaxDevice; i++)
        if (INO_PC_g_a_stSlot[i].uwType == uwType)
            wCount++;
    return wCount;
}

/* 0x004C4200 */
signed char INO_fn_cCreateAndLaunchConstantFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev,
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
short INO_PC_wAssignDeviceSlot(INO_tdstDevice *pDevice)
{
    INO_PC_tdstAxisDeviceCaps *pCaps;
    short                      wSlot;
    short                      i;

    for (wSlot = 0; wSlot < INO_C_wNbMaxDevice; wSlot++)
        if (INO_PC_g_a_stSlot[wSlot].p_stDevice == NULL && INO_PC_g_a_stSlot[wSlot].uwType == pDevice->m_uwType)
            break;
    if (wSlot == INO_C_wNbMaxDevice)
        return -1;
    INO_PC_g_a_stSlot[wSlot].p_stDevice = pDevice;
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
INO_tdhDevice INO_PC_hCreateMouseDevice(unsigned short uwHistoricSize)
{
    if (IPT_PC_g_bMouseEnabled != 0)
        return INO_fn_hCreateDevice(INO_C_uwMouse, (short)uwHistoricSize);
    return (INO_tdhDevice)0;
}

/* 0x004C49F0 */
short INO_PC_wInitMouseState(INO_tdstDevice *pDevice, short hDev)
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
        INO_SDL_fn_vResetMousePosition();
        return 1;
    }
    if (Erm_M_uwCheckError(GLD, C_ucErmDefaultChannel)) Erm_M_ClearLastError(C_ucErmDefaultChannel);
    INO_fn_vUpdateLastError(E_uwINO_Mouse_FailedGettingDeviceAttributes);
    return 0;
}

/* 0x004C4C40 */
short INO_PC_ReadMouse(INO_tdstDevice *pDevice)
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
    ((lMin) + ((double)RND_fn_iRand() * (float)(1.0f / RND_C_iMaxRand)) * ((lMax) - (lMin)))

#define INO_PC_M_vDemoInput(lInput, lMin, lMax)                                             \
    ucDraw = (unsigned char)INO_PC_M_xRangedRandom(0, 130);                                 \
    if (ucDraw > 125)                                                                       \
        (lInput) = (long)INO_PC_M_xRangedRandom(lMin, lMax);                                \
    else if (ucDraw > 122)                                                                  \
        (lInput) = 0;

/* 0x004C4CB0 */
short INO_PC_wReadMouseDemo(INO_tdstDevice *pDevice)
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

/* 0x004C5220 */
void INO_PC_fn_vPushSampleRecord(INO_tdstDevice *pDevice)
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
float INO_PC_xGetMouseAxis(INO_tdstDevice *pDevice)
{
    return ((INO_PC_tdstMouseState *)pDevice->m_p_stState)->fAxis;
}

/* 0x004C52A0 */
unsigned short INO_PC_uwGetHistoricRecordSecondWord(INO_tdstDevice *pDevice, short wHistoryNum)
{
    return ((INO_PC_tdstJoyRecord *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].uwDirection;
}

/* 0x004C52D0 */
unsigned long INO_PC_ulGetHistoricRecordFirstDword(INO_tdstDevice *pDevice, short wHistoryNum)
{
    return ((INO_PC_tdstJoyRecord *)pDevice->m_pvHistoric)
        [((pDevice->m_wHistoricHead - wHistoryNum) + pDevice->m_wHistoricSize) % pDevice->m_wHistoricSize].ulButtons;
}

/* 0x004C5460 */
short INO_fn_wAddActiveKey(short wKey)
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

short INO_PC_fn_wReadKeyboardFrame(INO_tdstDevice *pDevice);
short INO_PC_wFlipBufferIndex(INO_tdstDevice *pDevice);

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
short INO_PC_ReadKeyboard(INO_tdstDevice *pDevice)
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
short INO_PC_wFlipBufferIndex(INO_tdstDevice *pDevice)
{
    INO_tdstKeyboardState *pstKbd;

    pstKbd = INO_PC_M_pKeyboardState(pDevice);
    pDevice->m_p_stState->m_ucStatus |= INO_C_ucAcquired;
    pDevice->m_p_stState->m_ucStatus &= ~INO_C_ucAccessError;
    pDevice->m_ulLastTimeCount++;
    pstKbd->wCurrentTab = 1 - pstKbd->wCurrentTab;
    return 1;
}

/* 0x004C58A0 */
short INO_PC_fn_wReadKeyboardFrame(INO_tdstDevice *pDevice)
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

void INO_PC_fn_vUpdateAxisFlags(INO_tdstDevice *pDevice);
void INO_PC_fn_vPushTripleRecord(INO_tdstDevice *pDevice);

/* 0x004C5C70 */
short INO_PC_ReadJoystick(INO_tdstDevice *pDevice)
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

/* 0x004C5CB0 */
short INO_PC_wReadJoystickDemo(INO_tdstDevice *pDevice)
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
void INO_PC_fn_vUpdateAxisFlags(INO_tdstDevice *pDevice)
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
void INO_PC_fn_vPushTripleRecord(INO_tdstDevice *pDevice)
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
short INO_fn_wActivateDevice(INO_tdhDevice hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus |= INO_C_ucActivated;
        return 1;
    }
    return 0;
}

/* 0x004C3410 */
short INO_fn_wDeactivateDevice(INO_tdhDevice hDev)
{
    if (INO_PC_bIsInited() && INO_fn_wIsHandleValid(hDev)) {
        hDev->m_p_stState->m_ucStatus &= (unsigned char)~INO_C_ucActivated;
        return 1;
    }
    return 0;
}
