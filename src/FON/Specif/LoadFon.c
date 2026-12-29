/* FON/Specif/LoadFon.c -- texts from the image of an area */
#include "cpa_std.h"
#include "FON/FonPub.h"
#include "FON/fonfont.h"
#include "FON/Specif/LoadFon.h"

static MNC_tdfnLoad fn_vLoadGeneral;
static MNC_tdfnLoad fn_vLoadLanguage;

const MNC_tdstLoader FON_g_stLoadGeneral = { "FON_tdstGeneral", fn_vLoadGeneral, 0x14, sizeof(struct FON_tdstGeneral_) };
static const MNC_tdstLoader gs_stLoadLanguage = { "stLanguage", fn_vLoadLanguage, 0x8, sizeof(struct stLanguage_) };

/* FON_tdstGeneral, 0x14 bytes */
static void fn_vLoadGeneral(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct FON_tdstGeneral_ *p_stGeneral = (struct FON_tdstGeneral_ *)_p_vObject;

    p_stGeneral->ulElapsedTime = MNC_fn_ulRead(_xAddress + 0x00);
    p_stGeneral->hRandomHandle = MNC_fn_ulRead(_xAddress + 0x04);
    p_stGeneral->uwNumberOfLanguages = MNC_fn_uwRead(_xAddress + 0x08);
    MNC_fn_vLoad(&p_stGeneral->d_sLanguageArray, _xAddress + 0x0C, &gs_stLoadLanguage, p_stGeneral->uwNumberOfLanguages);
    MNC_fn_vLoad(&p_stGeneral->p_stCommonLanguage, _xAddress + 0x10, &gs_stLoadLanguage, 1);
}

/* stLanguage, 0x8 bytes */
static void fn_vLoadLanguage(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct stLanguage_ *p_stLanguage = (struct stLanguage_ *)_p_vObject;
    MNC_tdxAddress xTexts;
    long i;

    p_stLanguage->uwNumberOfTexts = MNC_fn_uwRead(_xAddress + 0x06);
    xTexts = MNC_fn_xLoadPointers(&p_stLanguage->d_pTextsArray, _xAddress + 0x00, p_stLanguage->uwNumberOfTexts);
    for (i = 0; xTexts != 0 && i < p_stLanguage->uwNumberOfTexts; i++)
        MNC_fn_vLoadText(&p_stLanguage->d_pTextsArray[i], xTexts + 4 * i, FON_C_ulSizeOfText);
    p_stLanguage->uwMaxNumberOfTexts = MNC_fn_uwRead(_xAddress + 0x04);
}
