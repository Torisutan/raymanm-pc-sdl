/* IPT/Specif/LoadIPT.c -- entry actions from the image of an area */
#include "cpa_std.h"
#include "IPT/IPT_Str.h"
#include "IPT/Specif/LoadIPT.h"

static MNC_tdfnLoad fn_vLoadEntryElement;
static MNC_tdfnLoad fn_vLoadKeyWordElement;

const MNC_tdstLoader IPT_g_stLoadEntryElement = { "IPT_tdstEntryElement", fn_vLoadEntryElement, 0x1C, sizeof(struct IPT_tdstEntryElement_) };
static const MNC_tdstLoader gs_stLoadKeyWordElement = { "IPT_tdstKeyWordElement", fn_vLoadKeyWordElement, 0xC, sizeof(struct IPT_tdstKeyWordElement_) };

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
        MNC_fn_vLoad(&p_stKeyWordElement->u_ElementUnion, _xAddress + 0x00, &IPT_g_stLoadEntryElement, 1);
    else
        p_stKeyWordElement->u_ElementUnion.ulNumberOfSequence = MNC_fn_ulRead(_xAddress + 0x00);
    if (MNC_fn_xReadPointer(_xAddress + 0x04) != 0)
        MNC_fn_vLoad(&p_stKeyWordElement->u_ElementUnionDefault, _xAddress + 0x04, &IPT_g_stLoadEntryElement, 1);
    else
        p_stKeyWordElement->u_ElementUnionDefault.ulNumberOfSequence = MNC_fn_ulRead(_xAddress + 0x04);
    p_stKeyWordElement->ucResult = MNC_fn_ucRead(_xAddress + 0x08);
    p_stKeyWordElement->ucMinCounterInput = MNC_fn_ucRead(_xAddress + 0x09);
    p_stKeyWordElement->ucMaxCounterInput = MNC_fn_ucRead(_xAddress + 0x0A);
}
