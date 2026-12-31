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
M_EndDeclareEnumerate(tdeEngineDisplayMode,unsigned int)

typedef struct tdstPreferences_
{
	char cAsk;
	char cBinary;
	char cSave;
	char szBinaryDirectory[64];

    char cBinaryDsc;
} tdstPreferences;

void fn_vChangeEngineMode(tdeEngineMode eNewMode);
tdeEngineMode fn_eGetEngineMode();

extern void fn_vSetFirstLevelName(char * _szName);
extern char *fn_p_szGetFirstLevelName(void);

extern void fn_vSetLevelName(char * _szName);
extern char *fn_p_szGetLevelName(void);

extern void fn_vSetNextLevelName(char * _szName);
extern char *fn_p_szGetNextLevelName(void);
extern void fn_vFreeNextLevelName(void);
extern unsigned char fn_bIsNextLevelNameValid(void);

extern int fn_lGetSubMapNumber(void);

int fn_lAToI(char *szString);

extern void fn_vSetDisplayFlag(tdeEngineDisplayMode ulFlag,unsigned char ucValue);
extern void fn_vSetGLIDisplayFlag(unsigned int *p_DisplayMode,tdeEngineDisplayMode ulFlag,unsigned char ucValue);

extern void fn_vChangeViewPortPercent
(
	unsigned char	_ucVPIndex,
	unsigned int	_ulMode,
	unsigned int	_ulWhat,
	unsigned int	_ulWidth,
	unsigned int	_ulHeight,
	unsigned int	_ulClipTop,
	unsigned int	_ulClipLeft,
	unsigned int	_ulClipBottom,
	unsigned int	_ulClipRight,
	int				_iPosX,
	int				_iPosY
);
extern void fn_vChangeViewportRatio ( unsigned char _ucVPIndex, unsigned int ulMode, MTH_tdxReal xRatio) ;

extern void GAM_fn_vActualizeAllGameViewportSize(void);
extern void GAM_fn_vCreateGameDeviceAndViewPorts(void);
extern void GAM_fn_vDestroyGameDeviceAndViewPorts(void);
extern void fn_vReputGameViewportCamera(void);
extern void GAM_fn_vAskToChangeLevel(char *szNewLevelName, ACP_tdxBool _bAskForAutosave ) ;

extern void GAM_fn_vCreateListOfLevel(void);

extern void GAM_fn_vSetEngineInFixMode(void);
extern void GAM_fn_vSetEngineInLevelMode(void);

extern void GAM_fn_vTreatExeParameters(void);
extern void GAM_fn_vReadUbiIniFileForGame(void);

extern void fn_vSetEngineInPaused(void);
extern void fn_vResetEngineFromPaused(void);
extern unsigned char fn_bIsEngineInPause(void);

#if defined(__cplusplus)
}
#endif

struct MTH3D_tdstVector_;
unsigned char GAM_fn_bLoadBitmapForAGO(int NumeroBitmap, char *p_ucFilenameOrMemoryAddress, unsigned char ucType, int NumeroVp, struct MTH3D_tdstVector_ *p_stVect1, struct MTH3D_tdstVector_ *p_stVect2);
void GAM_fn_vGetRandomMapAndDemoName(char **pp_cMapName, char **pp_cDemoName);
void GAM_fn_vSetLoadingLevel(char *_szLevelTag);

void fn_vInitFontOfGame(void);
unsigned char GAM_fn_vGetLoadingLevel(unsigned int _uiLevelTag);
void GAM_fn_vAskToChangeLevelWithTransition(char* szNewLevelName, ACP_tdxBool _bAskForAutosave);

#endif
