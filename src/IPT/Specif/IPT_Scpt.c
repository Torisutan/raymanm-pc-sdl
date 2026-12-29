#define __ERROR_STRINGS__
#include <SDL3/SDL_stdinc.h>
#include "cpa_std.h"
#include <string.h>
#include "IPT/IPT.h"
#include "IPT/IPT_KDef.h"
#include "IPT/ErrIPT.h"

/* 0x00407700 */
signed short IPT_fn_swConvertAZERTYtoQWERTY(signed short _swKeyValue)
{
    long i;

    for (i = 0; IPT_g_ConvertAZERTYtoQWERTY[i].swAZERTYKeyValue != -1 && IPT_g_ConvertAZERTYtoQWERTY[i].swAZERTYKeyValue != _swKeyValue; i++);
    if (IPT_g_ConvertAZERTYtoQWERTY[i].swAZERTYKeyValue != -1)
        return IPT_g_ConvertAZERTYtoQWERTY[i].swQWERTYKeyValue;
    return _swKeyValue;
}

/* 0x004077F0 */
char *IPT_fn_szGetKeyName(signed short _swKeyValue, IPT_tdxHandleToScriptValue _hScriptValue)
{
    char *szName = NULL;
    long  i;

    for (i = 0; _hScriptValue[i].swKeyValue != -1 && _hScriptValue[i].swKeyValue != _swKeyValue; i++);
    if (_hScriptValue[i].swKeyValue == -1)
    {
        M_IPTFatalError(E_uwIPT_UnknownKeyValue);
    }
    else
        szName = _hScriptValue[i].zsKeyName;
    return szName;
}

/* 0x00407880 */
char *IPT_fn_p_szGetKeyPointerOfName(char *_szKeyName, IPT_tdxHandleToScriptValue _hScriptValue)
{
    char *szName = NULL;
    long i;

    for (i = 0; _hScriptValue[i].swKeyValue != -1 && strcmp(_szKeyName, _hScriptValue[i].zsKeyName); i++);
    if (_hScriptValue[i].swKeyValue != -1)
        szName = _hScriptValue[i].zsKeyName;
    return szName;
}

/* 0x004078F0 */
IPT_tdxHandleToEntryElement IPT_fn_hGetEntryActionHandle(char *_szKeyActionName)
{
    IPT_tdxHandleToEntryElement hEntryElement = NULL;
    unsigned long               i;

    for (i = 0; hEntryElement == NULL && i < IPT_g_hInputStructure.ulNumberOfEntryElement; i++)
        if (IPT_g_hInputStructure.d_stEntryElementArray[i].p_szActionName != NULL
            && SDL_strcasecmp(IPT_g_hInputStructure.d_stEntryElementArray[i].p_szActionName, _szKeyActionName) == 0)
            hEntryElement = &IPT_g_hInputStructure.d_stEntryElementArray[i];
    return hEntryElement;
}

/* 0x00407740 */
signed short IPT_fn_swGetKeyValue(char *_szKeyName, IPT_tdxHandleToScriptValue _hScriptValue)
{
    long i;
    signed short swReturn = -1;

    for (i = 0; _hScriptValue[i].swKeyValue != -1 && strcmp(_szKeyName, _hScriptValue[i].zsKeyName); i++);
    if (_hScriptValue[i].swKeyValue == -1)
    {
        M_IPTFatalError(E_uwIPT_UnknownKeyValue);
    }
    else
        swReturn = _hScriptValue[i].swKeyValue;
    return swReturn;
}

