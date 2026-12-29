#if !defined(__BASIC_H__)
#define __BASIC_H__

#if _MSC_VER >= 1000
#pragma once
#endif
#include "GAM/Options/Options.h"
#include "GAM/Header.h"
#include "GLI/GLD.h"
#include "acp_base.h"
#if defined(__cplusplus)
extern "C"
{
#endif

M_BeginDeclareEnumerate(tdeEngineDisplayMode)
 edmDisplayModeAll                  = 0x00000000,
 edmDisplayModeGouraud              = 0x00000001,
 edmDisplayModeTexture              = 0x00000002,
 edmDisplayModeUseStaticLight       = 0x00000003,
 edmDisplayModeUseRLI               = 0x00000004,
 edmDisplayModeWired                = 0x00000005,
 edmDisplayModeChromed              = 0x00000006,
 edmNumberOfDisplayMode
M_EndDeclareEnumerate(tdeEngineDisplayMode,unsigned long)

#if !defined(U64) && !defined(NITRO)
typedef struct tdstPreferences_
{
	char cAsk;
	char cBinary;
	char cSave;
	char szBinaryDirectory[64];

    char cBinaryDsc;
} tdstPreferences;
extern void GAM_fn_vSavePreferences(void);
#endif

void fn_vChangeEngineMode(tdeEngineMode eNewMode);
tdeEngineMode fn_eGetEngineMode();

extern char *fn_zsGetCharaterFilenameByEngineObject(char *_szFilename,struct tdstEngineObject_ *_stEngineObject,unsigned char _bCommon);
extern char *fn_zsGetCharaterFilenameByTypeName(char *_szFilename,char *_szFamily,char *_szModel,char *_szPersonnal,unsigned char _bCommon);
extern char *fn_zsGetLevelFilename(char *_szFilename,char *_szLevelName,char *_szExtension);
extern char *fn_zsGetActualLevelFilename(char *_szFilename,char *_szExtension);

extern unsigned char fn_bIsLevelExist(char *_szLevelName);

extern void fn_vSetFirstLevelName(char * _szName);
extern char *fn_p_szGetFirstLevelName(void);

extern void fn_vSetLevelName(char * _szName);
extern char *fn_p_szGetLevelName(void);

extern void fn_vSetNextLevelName(char * _szName);
extern char *fn_p_szGetNextLevelName(void);
extern void fn_vFreeNextLevelName(void);
extern unsigned char fn_bIsNextLevelNameValid(void);

extern long fn_lGetSubMapNumber(void);

extern void GAM_fn_vSetSlotName(short _wSlotdId, char *_szSlotName);
extern char *GAM_fn_szGetSlotName(short _wSlotId);
extern unsigned char GAM_fn_bIsSlotNameValid(const char *_szName);
unsigned char GAM_fn_bIsSlotValid(short _wSlotdId);



extern void fn_vRecurseSetDisplayBoudingVolumeFlag(HIE_tdxHandleToSuperObject _hSuperObject,unsigned char _bOnOff);

long fn_lAToI(char *szString);
MTH_tdxReal fn_fAToF(char *szString);
void fn_vInitAndRegisterAllScriptSections(void);

extern void fn_vSetDisplayFlag(tdeEngineDisplayMode ulFlag,unsigned char ucValue);
extern void fn_vSetGLIDisplayFlag(unsigned long *p_DisplayMode,tdeEngineDisplayMode ulFlag,unsigned char ucValue);

extern void fn_vChangeViewPortPercent
(
	unsigned char	_ucVPIndex,
	unsigned long	_ulMode,
	unsigned long	_ulWhat,
	unsigned long	_ulWidth,
	unsigned long	_ulHeight,
	unsigned long	_ulClipTop,
	unsigned long	_ulClipLeft,
	unsigned long	_ulClipBottom,
	unsigned long	_ulClipRight,
	int				_iPosX,
	int				_iPosY
);
extern void fn_vChangeViewportRatio ( unsigned char _ucVPIndex, unsigned long ulMode, MTH_tdxReal xRatio) ;

extern void GAM_fn_vActualizeAllGameViewportSize(void);
extern void GAM_fn_vCreateGameDeviceAndViewPorts(void);
extern void GAM_fn_vDestroyGameDeviceAndViewPorts(void);
extern void fn_vCreateFixViewPort(GLD_tdhDevice _hDevice);
extern void fn_vDestroyFixViewPort(GLD_tdhDevice _hDevice);
extern void fn_vChangeFixViewPortSize(unsigned long _ulXMin,unsigned long _ulYMin,unsigned long _ulXMax,unsigned long _ulYMax);
extern void fn_vCreateFixCamera(void);
extern void fn_vCreateGameViewPortCamera(void);
extern void fn_vReputGameViewportCamera(void);
extern void GAM_fn_vAskToChangeLevel(char *szNewLevelName, ACP_tdxBool _bAskForAutosave ) ;

extern void GAM_fn_vCreateListOfLevel(void);

extern unsigned char GAM_fn_bIsEngineInFixMode(void);
extern unsigned char GAM_fn_bIsEngineInLevelMode(void);

extern void GAM_fn_vSetEngineInFixMode(void);
extern void GAM_fn_vSetEngineInLevelMode(void);

extern void GAM_fn_vTreatExeParameters(void);
extern void GAM_fn_vReadUbiIniFileForGame(void);
extern void GAM_fn_vReadStringInUbiIniFile( char *_szKey, char *_szID, unsigned long _ulSize, char *_szBuffer );

extern void fn_vSetEngineInPaused(void);
extern void fn_vResetEngineFromPaused(void);
extern unsigned char fn_bIsEngineInPause(void);

extern void fn_vSetDisplayFixFlag(enum tdeDisplayFixMode_ _eValue);

extern void GAM_fn_vInitDemoTimer();
extern void GAM_fn_vTestDemoTimer();
extern void GAM_fn_vReturnToMenuLevel();
extern void GAM_fn_vLaunchDemoMode();

#if defined(__cplusplus)
}
#endif

struct MTH3D_tdstVector_;
unsigned char GAM_fn_bLoadBitmapForAGO(long NumeroBitmap, char *p_ucFilenameOrMemoryAddress, unsigned char ucType, long NumeroVp, struct MTH3D_tdstVector_ *p_stVect1, struct MTH3D_tdstVector_ *p_stVect2);
void GAM_fn_vGetRandomMapAndDemoName(char **pp_cMapName, char **pp_cDemoName);
void GAM_fn_vSetLoadingLevel(char *_szLevelTag);

void FUN_0042D360(void);
unsigned char GAM_fn_vGetLoadingLevel(unsigned int _uiLevelTag);
void GAM_fn_vAskToChangeLevelWithTransition(char* szNewLevelName, ACP_tdxBool _bAskForAutosave);

#endif
