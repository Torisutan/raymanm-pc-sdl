#pragma once


#include "INO/inomain.h"

#define INO_C_wMaxKeyDown        8
#define INO_C_wStringMaxLength  32

typedef struct INO_tdstKeyboardCaps_ {
    unsigned char  m_ucNbButtons;
    unsigned long  m_ulCapsFlags;
    unsigned char  m_ucForceFeedBack;
    unsigned short wIsAzerty;
} INO_tdstKeyboardCaps;

typedef struct INO_tdstKeyboardState_ {
    unsigned char  m_ucStatus;
    unsigned char  a_ucTabKey[2][256];
    short          wCurrentTab;
    unsigned short wLastKey;
    unsigned short wLastASCII;
    unsigned short wStateHasChanged;
    char           szCurrentString[INO_C_wStringMaxLength];
    short          wCurrentStringLength;
} INO_tdstKeyboardState;

#define INO_PC_M_pKeyboardCaps(hDev)   ((INO_tdstKeyboardCaps *)(hDev)->m_p_stCaps)

typedef struct INO_tdstKeyboardRecord_ {
    unsigned short wNbKeyDown;
    unsigned short a_wKeyDown[INO_C_wMaxKeyDown];
    unsigned int   ulDate;
} INO_tdstKeyboardRecord;

struct stDevice;

void INO_fn_vForceFeedBackRunTime(unsigned long ulCurrentTime, INO_tdhDevice hDev);

signed char __cdecl INO_fn_cCreateAndLaunchConstantFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime);
void __cdecl INO_fn_vStopFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber);
void __cdecl INO_fn_vStopAllFFBEffectForDevice(unsigned long ulCurrentTime, INO_tdhDevice hDev);
void __cdecl INO_fn_vStopAllFFBEffectForAllDevice(unsigned long ulCurrentTime);
signed char __cdecl INO_fn_cPreCreateConstantFFBEffect(INO_tdhDevice hDev, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime);
void __cdecl INO_fn_vDeletePreCreatedConstantFFBEffect(INO_tdhDevice hDev, signed char cEffectNumber);
void __cdecl INO_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(INO_tdhDevice hDev);
void __cdecl INO_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void);
void __cdecl INO_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber);
void __cdecl INO_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber);
signed char __cdecl INO_fn_cStopFFBEffectWithFade(unsigned long ulCurrentTime, INO_tdhDevice hDev, signed char cEffectNumber, float xFadeOutStopValue, float xFadeOutTime);
void __cdecl INO_fn_vPauseAllFFBEffectForAllDevice(unsigned long ulCurrentTime);
void __cdecl INO_fn_vResumeAllFFBEffectForAllDevice(void);
