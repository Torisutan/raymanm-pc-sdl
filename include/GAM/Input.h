#if !defined(__INPUT_H__)
#define __INPUT_H__

#if _MSC_VER >= 1000
#pragma once
#endif

#include "GAM/Header.h"

#define C_Section_IPTLink                "IptLink"
#define C_Entry_IPTLink                  "AddRef"

#define				PRF_C_lMaxNbCheatCodeVariable 4
#define				CHEAT_CODE0	0
#define				CHEAT_CODE_DELTA_TIME	1
#define				CHEAT_CODE_INVERT_PAD	2
#define				CHEAT_CODE_RANDOM_PAD 3


void fn_vInit3DOSSpecialKey();

void fn_vAnalyse3DOSSpecialInputActions();

void fn_vEngineReadInput(void);
void fn_vCommandsMode(void);

#if defined(__cplusplus)
extern "C"
{
#endif
    extern unsigned char g_ucDisplayCenters;
    extern int a_lCheatCodeVariable[PRF_C_lMaxNbCheatCodeVariable];
    extern void (*a_p_fnCheatCodeFonction[PRF_C_lMaxNbCheatCodeVariable])(void);
#if defined(__cplusplus)
}
#endif

#endif
