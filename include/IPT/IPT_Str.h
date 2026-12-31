#if !defined(__IPT_Str_H__)
#define __IPT_Str_H__

#include "FIL/Specif/PC_ByteOrder.h"
#include "IPT/IPT_Hdl.h"
#include "IPT/IPT_KDef.h"
#include "LST/LstDef2.h"
#include "MTH/MTH3D.h"

struct stDevice;

LST2_M_DynamicUseListOf(IPT_tdxHandleToEntryElement);
LST2_M_DynamicUseListOf(IPT_tdxHandleToKeyWordElement);

typedef struct IPT_tdstHistoricElement_
{
 unsigned char bf2State;
 unsigned char bf6DeviceType;
 unsigned char ucCounter;
 signed short  swDeviceValue;
}IPT_tdstHistoricElement;

union tdu_KeyWordElementUnion_
{
 FIL_M_LowPart(signed short, swJoyNumber);
 FIL_M_LowPart(signed short, swJoyAction);
 FIL_M_LowPart(signed short, swJoyValueMin);
 FIL_M_LowPart(signed short, swJoyValueMax);
 FIL_M_LowPart(signed short, swPadNumber);
 FIL_M_LowPart(signed short, swPadAction);
 FIL_M_LowPart(signed short, swKey);
 FIL_M_LowPart(signed short, swKeyWord);
 IPT_tdxHandleToEntryElement hEntryElement;
 unsigned int ulNumberOfSequence;
};

typedef struct IPT_tdstKeyWordElement_
{
 union tdu_KeyWordElementUnion_ u_ElementUnion;
 union tdu_KeyWordElementUnion_ u_ElementUnionDefault;

 unsigned char ucResult;
 unsigned char ucMinCounterInput;
 unsigned char ucMaxCounterInput;
}IPT_tdstKeyWordElement;

typedef struct IPT_tdstEntryElement_
{
 unsigned int ulNumberOfKeyWordElement;
 struct IPT_tdstKeyWordElement_ *d_stKeyWordElementArray;

 char *p_szActionName;
 char *p_szEntryName;
 signed int lState;
 MTH_tdxReal	xAnalogicValue;
 unsigned char bIsActivate;
 unsigned char pc_bSaveInOptions;
}IPT_tdstEntryElement;

typedef struct IPT_tdstPadReadingOutput_
{
 MTH3D_tdstVector stGlobalVector;
 short wHorizontalAxis;
 short wVerticalAxis;
 MTH_tdxReal xAnalogForce;
 MTH_tdxReal xTrueAnalogForce;
 MTH_tdxReal xRotationAngle;
 int lSector;
} IPT_tdstPadReadingOutput;

#define IPT_C_NumberOfPadAndJoyCounter 76

typedef struct IPT_tdstDevice_
{
 unsigned char ucValideAndActiveDevice;
 struct stDevice *hDeviceHandle;
 unsigned char ucPadAndJoyCounter[IPT_C_NumberOfPadAndJoyCounter];
 signed char cJoystickXmin;
 signed char cJoystickXmax;
 signed char cJoystickYmin;
 signed char cJoystickYmax;
 signed char cJoystickXcenter;
 signed char cJoystickYcenter;
 struct IPT_tdstEntryElement_ *hJoystickAxeX;
 struct IPT_tdstEntryElement_ *hJoystickAxeY;
 struct IPT_tdstEntryElement_ *hJoystickAxeZ;
 struct IPT_tdstEntryElement_ *hJoystickAxeR;
 struct IPT_tdstEntryElement_ *hKeyUp;
 struct IPT_tdstEntryElement_ *hKeyDown;
 struct IPT_tdstEntryElement_ *hKeyLeft;
 struct IPT_tdstEntryElement_ *hKeyRight;
 struct IPT_tdstEntryElement_ *hKeySpeedUp;
 unsigned char bCancelKeyboardInertia;
 struct IPT_tdstEntryElement_ *hJoystickButtons[16];
 struct IPT_tdstEntryElement_ *hKeyButtons[16];
 IPT_tdstPadReadingOutput stPadReadingOutput;
} IPT_tdstDevice;

typedef struct IPT_tdstCommandElement_
{
 char *p_szCommandName;
 char *p_szCommand;
 char *p_szHelpLine;
 unsigned char ucNumberOfParamMin;
 unsigned char ucNumberOfParamMax;
 unsigned char ucState;
} IPT_tdstCommandElement;

typedef struct IPT_tdstInput_
{
 unsigned char ucOnePadActivate;
 IPT_tdstDevice a_stDevice[IPT_E_NumberOfDeviceEvent];
 unsigned char p_ucKeyboardCounter[256];
 unsigned char ucKeyboardType;
 unsigned char p_ucMouseButtonsCounter[9];
 unsigned int ulNumberOfEntryElement;
 struct IPT_tdstEntryElement_ *d_stEntryElementArray;
 unsigned int ulNumberOfCommandElement;
 struct IPT_tdstCommandElement_ *d_stCommandElementArray;
 short sEventHistoricSize;
 IPT_tdxHandleToHistoricElement hEventHistoric;
 unsigned char bAtLeastOneActionIsValidated;
 char szLineCommand[78];
 char szInternLineCommand[78];
 char szSearchedLineCommand[78];
 char szLastLineCommand[10][78];
 int lIndexInHistoricCommand;
 struct IPT_tdstCommandElement_ *hSearchedCommand;
 struct IPT_tdstEntryElement_ *hSwapCommandMode;
 struct IPT_tdstEntryElement_ *hClearCommandMode;
} IPT_tdstInput;

typedef struct IPT_tdstKeyAndPadDefine_
{
 unsigned short uwBasedKey;
 char *p_szFrenchKey;
 char *p_szAmericanKey;
} IPT_tdstKeyAndPadDefine;

#undef EXTERN
#undef extern
#if !defined(D_IPT_Input_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

EXTERN struct IPT_tdstKeyAndPadDefine_ *IPT_gd_hKeyAndPadDefine;
EXTERN struct IPT_tdstInput_ IPT_g_hInputStructure;

#undef EXTERN
#undef extern

#endif
