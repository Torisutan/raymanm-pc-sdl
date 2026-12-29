#if !defined (__IPT_Main_H__)
#define __IPT_Main_H__

#if _MSC_VER >= 1000
#pragma once
#endif

#include "acp_base.h"
#include "IPT/IPT_Hdl.h"
#include "MTH/MTH3D.h"


#undef EXTERN
#undef extern
#if !defined(D_IPT_Input_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

#if defined (__cplusplus)
extern "C"
{
#endif

extern void IPT_fn_vFirstInitInput();
extern void IPT_fn_vInitMemory(unsigned long _ulMemSize);

extern void IPT_fn_vDesinitInputWhenLoadSnapshot();
extern void IPT_fn_vDesinitInput(void);
extern void IPT_fn_vResetInputEntry(void);

extern IPT_tdxHandleToEntryElement IPT_fn_hGetEntryActionHandleForOptions(char *_szKeyActionName);
extern char *IPT_fn_szGetEntryActionName(IPT_tdxHandleToEntryElement hKeyActionHandle);
extern unsigned char IPT_fn_bIsAValidEntryActionHandle(IPT_tdxHandleToEntryElement hKeyActionHandle);

extern unsigned long IPT_fn_ulNumberOfEntryAction(void);
extern char *IPT_fn_szEntryActionNumber(unsigned long _ulEntryAction);

extern void IPT_fn_vActivateAllEntryElements ( void ) ;
extern void IPT_fn_vActivateEntryElement(IPT_tdxHandleToEntryElement _hEntryElement);
extern void IPT_fn_vDesactivateEntryElement(IPT_tdxHandleToEntryElement _hEntryElement);
extern unsigned char IPT_fn_bGetActivationFlagOfEntryElement(IPT_tdxHandleToEntryElement _hEntryElement);

extern char IPT_fn_cGetValidAsciiKey(char *p_szValideKey);

extern void IPT_PrintUsedStaticMemory(void);

extern unsigned char IPT_fn_bIsKeyboardControlAvailable(void);
extern unsigned char IPT_fn_bIsJoystickControlAvailable(void);
extern unsigned char IPT_fn_bIsPaddleControlAvailable(void);

extern void IPT_fn_vDesactiveJoystickAndPadControl(void);
extern void IPT_fn_vActiveJoystickControl(void);
extern void IPT_fn_vActivePaddleControl(void);

extern unsigned char IPT_fn_bChangeIPTValue(IPT_tdxHandleToEntryElement _hElement,unsigned char ucWhichTest);
extern unsigned char IPT_fn_bModifyIPTAction ( IPT_tdxHandleToEntryElement _hElementToChange, IPT_tdxHandleToEntryElement _hReplacingElement ) ;

extern char *IPT_fn_szGetStringOf(IPT_tdxHandleToEntryElement _hElement);

extern void IPT_fn_vReadInputScript(char *_szName);
extern void IPT_fn_vEndReadInputScript(void);
extern IPT_tdxHandleToEntryElement IPT_fn_hGetEntryActionHandle(char *_szKeyActionName);

ACP_tdxBool IPT_fn_bAJoypadConnected();
ACP_tdxBool IPT_fn_bAKeyJustPressed();
ACP_tdxBool IPT_fn_bAButtonPadJustPressed();

void *IPT_fn_p_vAlloc(unsigned long lSize);
void IPT_fn_vFree(void **p_vPointer);



#if defined (__cplusplus)
}
#endif

#undef EXTERN
#undef extern

unsigned char IPT_fn_bIsEnabled(void);

struct IPT_tdstEntryElement_;
void IPT_fn_vForceFeedBackRunTime(unsigned int ulCurrentTime);
void IPT_fn_vResetIPTValueToDefault(struct IPT_tdstEntryElement_ *_hElement);
void IPT_fn_vSetUniqueValueForHandle(struct IPT_tdstEntryElement_ *_hElement, unsigned long _ulValue);

void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForAllDevices(void);
struct SDL_Window;
void FUN_00403A50(struct SDL_Window *_p_stWindow, long lParam);
void IPT_fn_vAddPads(void);
void IPT_fn_vEnableInput(unsigned char bEnable);
unsigned long IPT_fn_ulGetUniqueValueForHandle(IPT_tdxHandleToEntryElement _hElement);
unsigned char IPT_fn_ucScanForAnASCIIKey(void);
unsigned char IPT_fn_ucGetLastKeyPressedForChat(void);
signed char IPT_fn_cPreCreateConstantFFBEffect(unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime);
void IPT_fn_vDeletePreCreatedConstantFFBEffect(unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vDeleteAllPreCreatedConstantFFBEffectForDevice(unsigned char ucPadNumber);
void IPT_fn_vStartPreCreatedFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vStopPreCreatedFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
signed char IPT_fn_cCreateAndLaunchConstantFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, float xFadeInStartValue, float xFadeInTime, float xConstantValue, float xConstantTime, float xFadeOutStopValue, float xFadeOutTime);
void IPT_fn_vStopFFBEffect(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber);
void IPT_fn_vStopAllConstantFFBEffectForDevice(unsigned long ulCurrentTime, unsigned char ucPadNumber);
void IPT_fn_vStopAllConstantFFBEffectForAllDevices(unsigned long ulCurrentTime);
signed char IPT_fn_cStopFFBEffectWithFade(unsigned long ulCurrentTime, unsigned char ucPadNumber, signed char cEffectNumber, float xFadeOutStopValue, float xFadeOutTime);
void IPT_fn_vPauseAllConstantFFBEffectForAllDevices(unsigned long ulCurrentTime);
void IPT_fn_vResumeAllConstantFFBEffectForAllDevices(unsigned long ulCurrentTime);

#endif
