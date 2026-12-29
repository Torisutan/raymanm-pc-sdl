/* IPT/Specif/LoadIPT.c -- devices, keys and entry actions from the image of an area */
#include "cpa_std.h"
#include "IPT/IPT_Str.h"
#include "IPT/Specif/LoadIPT.h"

static MNC_tdfnLoad fn_vLoadEntryElement;
static MNC_tdfnLoad fn_vLoadKeyWordElement;
static MNC_tdfnLoad fn_vLoadInput;
static MNC_tdfnLoad fn_vLoadHistoricElement;
static MNC_tdfnLoad fn_vLoadKeyAndPadDefine;

const MNC_tdstLoader IPT_g_stLoadEntryElement = { "IPT_tdstEntryElement", fn_vLoadEntryElement, 0x1C, sizeof(struct IPT_tdstEntryElement_) };
static const MNC_tdstLoader gs_stLoadKeyWordElement = { "IPT_tdstKeyWordElement", fn_vLoadKeyWordElement, 0xC, sizeof(struct IPT_tdstKeyWordElement_) };
const MNC_tdstLoader IPT_g_stLoadInput = { "IPT_tdstInput", fn_vLoadInput, 0x1ADC, sizeof(struct IPT_tdstInput_) };
static const MNC_tdstLoader gs_stLoadHistoricElement = { "IPT_tdstHistoricElement", fn_vLoadHistoricElement, 0x6, sizeof(struct IPT_tdstHistoricElement_) };
const MNC_tdstLoader IPT_g_stLoadKeyAndPadDefine = { "IPT_tdstKeyAndPadDefine", fn_vLoadKeyAndPadDefine, 0xC, sizeof(struct IPT_tdstKeyAndPadDefine_) };

/* IPT_tdstEntryElement, 0x1C bytes */
static void fn_vLoadEntryElement(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct IPT_tdstEntryElement_ *p_stEntryElement = (struct IPT_tdstEntryElement_ *)_p_vObject;

    p_stEntryElement->ulNumberOfKeyWordElement = MNC_fn_ulRead(_xAddress + 0x00);
    MNC_fn_vLoad(&p_stEntryElement->d_stKeyWordElementArray, _xAddress + 0x04, &gs_stLoadKeyWordElement, p_stEntryElement->ulNumberOfKeyWordElement);
    MNC_fn_vLoadString(&p_stEntryElement->p_szActionName, _xAddress + 0x08);
    MNC_fn_vLoadString(&p_stEntryElement->p_szEntryName, _xAddress + 0x0C);
    p_stEntryElement->lState = MNC_fn_lRead(_xAddress + 0x10);
    p_stEntryElement->xAnalogicValue = MNC_fn_xRead(_xAddress + 0x14);
    p_stEntryElement->bIsActivate = MNC_fn_ucRead(_xAddress + 0x18);
    p_stEntryElement->pc_bSaveInOptions = MNC_fn_ucRead(_xAddress + 0x19);
}

/* IPT_tdstKeyWordElement, 0xC bytes */
static void fn_vLoadKeyWordElement(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct IPT_tdstKeyWordElement_ *p_stKeyWordElement = (struct IPT_tdstKeyWordElement_ *)_p_vObject;

    /* a number or another entry action */
    if (MNC_fn_xReadPointer(_xAddress + 0x00) != 0)
        MNC_fn_vLoadReference(&p_stKeyWordElement->u_ElementUnion, _xAddress + 0x00, &IPT_g_stLoadEntryElement);
    else
        p_stKeyWordElement->u_ElementUnion.ulNumberOfSequence = MNC_fn_ulRead(_xAddress + 0x00);
    if (MNC_fn_xReadPointer(_xAddress + 0x04) != 0)
        MNC_fn_vLoadReference(&p_stKeyWordElement->u_ElementUnionDefault, _xAddress + 0x04, &IPT_g_stLoadEntryElement);
    else
        p_stKeyWordElement->u_ElementUnionDefault.ulNumberOfSequence = MNC_fn_ulRead(_xAddress + 0x04);
    p_stKeyWordElement->ucResult = MNC_fn_ucRead(_xAddress + 0x08);
    p_stKeyWordElement->ucMinCounterInput = MNC_fn_ucRead(_xAddress + 0x09);
    p_stKeyWordElement->ucMaxCounterInput = MNC_fn_ucRead(_xAddress + 0x0A);
}

/* IPT_tdstInput, 0x1ADC bytes */
static void fn_vLoadInput(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct IPT_tdstInput_ *p_stInput = (struct IPT_tdstInput_ *)_p_vObject;
    long i, j;

    /* never in the files: a_stDevice[i].hDeviceHandle, a_stDevice[i].hJoystickAxeX, a_stDevice[i].hJoystickAxeY,
       a_stDevice[i].hJoystickAxeZ, a_stDevice[i].hJoystickAxeR, a_stDevice[i].hKeyUp, a_stDevice[i].hKeyDown,
       a_stDevice[i].hKeyLeft, a_stDevice[i].hKeyRight, a_stDevice[i].hKeySpeedUp, d_stCommandElementArray, hSearchedCommand,
       hSwapCommandMode, hClearCommandMode */
    p_stInput->ucOnePadActivate = MNC_fn_ucRead(_xAddress + 0x00);
    for (i = 0; i < 19; i++)
    {
        p_stInput->a_stDevice[i].ucValideAndActiveDevice = MNC_fn_ucRead(_xAddress + i * 0x124 + 0x04);
        MNC_fn_vReadBytes(p_stInput->a_stDevice[i].ucPadAndJoyCounter, _xAddress + i * 0x124 + 0x0C, 76);
        p_stInput->a_stDevice[i].cJoystickXmin = (signed char)MNC_fn_ucRead(_xAddress + i * 0x124 + 0x58);
        p_stInput->a_stDevice[i].cJoystickXmax = (signed char)MNC_fn_ucRead(_xAddress + i * 0x124 + 0x59);
        p_stInput->a_stDevice[i].cJoystickYmin = (signed char)MNC_fn_ucRead(_xAddress + i * 0x124 + 0x5A);
        p_stInput->a_stDevice[i].cJoystickYmax = (signed char)MNC_fn_ucRead(_xAddress + i * 0x124 + 0x5B);
        p_stInput->a_stDevice[i].cJoystickXcenter = (signed char)MNC_fn_ucRead(_xAddress + i * 0x124 + 0x5C);
        p_stInput->a_stDevice[i].cJoystickYcenter = (signed char)MNC_fn_ucRead(_xAddress + i * 0x124 + 0x5D);
        p_stInput->a_stDevice[i].bCancelKeyboardInertia = MNC_fn_ucRead(_xAddress + i * 0x124 + 0x84);
        for (j = 0; j < 16; j++)
            p_stInput->a_stDevice[i].hJoystickButtons[j] = MNC_fn_lRead(_xAddress + i * 0x124 + j * 0x04 + 0x88);
        for (j = 0; j < 16; j++)
            p_stInput->a_stDevice[i].hKeyButtons[j] = MNC_fn_lRead(_xAddress + i * 0x124 + j * 0x04 + 0xC8);
        MNC_fn_vReadFloats(&p_stInput->a_stDevice[i].stPadReadingOutput.stGlobalVector, _xAddress + i * 0x124 + 0x108, 3);
        p_stInput->a_stDevice[i].stPadReadingOutput.wHorizontalAxis = (short)MNC_fn_uwRead(_xAddress + i * 0x124 + 0x114);
        p_stInput->a_stDevice[i].stPadReadingOutput.wVerticalAxis = (short)MNC_fn_uwRead(_xAddress + i * 0x124 + 0x116);
        p_stInput->a_stDevice[i].stPadReadingOutput.xAnalogForce = MNC_fn_xRead(_xAddress + i * 0x124 + 0x118);
        p_stInput->a_stDevice[i].stPadReadingOutput.xTrueAnalogForce = MNC_fn_xRead(_xAddress + i * 0x124 + 0x11C);
        p_stInput->a_stDevice[i].stPadReadingOutput.xRotationAngle = MNC_fn_xRead(_xAddress + i * 0x124 + 0x120);
        p_stInput->a_stDevice[i].stPadReadingOutput.lSector = MNC_fn_lRead(_xAddress + i * 0x124 + 0x124);
    }
    MNC_fn_vReadBytes(p_stInput->p_ucKeyboardCounter, _xAddress + 0x15B0, 256);
    p_stInput->ucKeyboardType = MNC_fn_ucRead(_xAddress + 0x16B0);
    MNC_fn_vReadBytes(p_stInput->p_ucMouseButtonsCounter, _xAddress + 0x16B1, 9);
    p_stInput->ulNumberOfEntryElement = MNC_fn_ulRead(_xAddress + 0x16BC);
    MNC_fn_vLoad(&p_stInput->d_stEntryElementArray, _xAddress + 0x16C0, &IPT_g_stLoadEntryElement, p_stInput->ulNumberOfEntryElement);
    p_stInput->ulNumberOfCommandElement = MNC_fn_ulRead(_xAddress + 0x16C4);
    p_stInput->sEventHistoricSize = (short)MNC_fn_uwRead(_xAddress + 0x16CC);
    MNC_fn_vLoad(&p_stInput->hEventHistoric, _xAddress + 0x16D0, &gs_stLoadHistoricElement, p_stInput->sEventHistoricSize);
    p_stInput->bAtLeastOneActionIsValidated = MNC_fn_ucRead(_xAddress + 0x16D4);
    MNC_fn_vReadBytes(p_stInput->szLineCommand, _xAddress + 0x16D5, 78);
    MNC_fn_vReadBytes(p_stInput->szInternLineCommand, _xAddress + 0x1723, 78);
    MNC_fn_vReadBytes(p_stInput->szSearchedLineCommand, _xAddress + 0x1771, 78);
    MNC_fn_vReadBytes(p_stInput->szLastLineCommand, _xAddress + 0x17BF, 780);
    p_stInput->lIndexInHistoricCommand = MNC_fn_lRead(_xAddress + 0x1ACC);
}

/* IPT_tdstHistoricElement, 0x6 bytes */
static void fn_vLoadHistoricElement(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct IPT_tdstHistoricElement_ *p_stHistoricElement = (struct IPT_tdstHistoricElement_ *)_p_vObject;

    p_stHistoricElement->bf2State = MNC_fn_ucRead(_xAddress + 0x00);
    p_stHistoricElement->bf6DeviceType = MNC_fn_ucRead(_xAddress + 0x01);
    p_stHistoricElement->ucCounter = MNC_fn_ucRead(_xAddress + 0x02);
    p_stHistoricElement->swDeviceValue = (short)MNC_fn_uwRead(_xAddress + 0x04);
}

/* IPT_tdstKeyAndPadDefine, 0xC bytes */
static void fn_vLoadKeyAndPadDefine(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct IPT_tdstKeyAndPadDefine_ *p_stKeyAndPadDefine = (struct IPT_tdstKeyAndPadDefine_ *)_p_vObject;

    p_stKeyAndPadDefine->uwBasedKey = MNC_fn_uwRead(_xAddress + 0x00);
    MNC_fn_vLoadString(&p_stKeyAndPadDefine->p_szFrenchKey, _xAddress + 0x04);
    MNC_fn_vLoadString(&p_stKeyAndPadDefine->p_szAmericanKey, _xAddress + 0x08);
}
