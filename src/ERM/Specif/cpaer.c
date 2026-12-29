#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include "app/regress.h"
#include "ERM/CpaError.h"
#include "ERM/Specif/cpaer.h"

/* 0x00402E70. In a test run nobody closes the box: the text goes into the output, and the run ends. */
int Erm_fn_iMessageBox(char *_szText, char *_szTitle, unsigned int _uiStyle)
{
    if (REGRESS_fn_bActive())
    {
        fprintf(stderr, "message box: %s: %s\n", _szTitle, _szText);
        fflush(stderr);
        _Exit(3); /* at once: the sound still plays */
    }
    return SDL_ShowSimpleMessageBox((_uiStyle & ERM_C_uiWarning) ? SDL_MESSAGEBOX_WARNING : SDL_MESSAGEBOX_INFORMATION, _szTitle, _szText, NULL);
}

/* 0x00402EA0 */
void Erm_fn_v_PrintErrMsg(char *p_cTxt1, char *p_cTxt2)
{
}

void Erm_fn_v_PrintErrMsgWithPersonalMsg(char *p_cTxt1, char *p_cTxt2, char *p_cTxt3)
{
}

void FUN_00402EA0(void)
{
}
