/* VID/Specif/LoadVid.c -- names of the videos from the image of an area */
#include "cpa_std.h"
#include "VID/VID_Pub.h"
#include "VID/Specif/LoadVid.h"

static MNC_tdfnLoad fn_vLoadGeneral;
static MNC_tdfnLoad fn_vLoadVideoDescription;

const MNC_tdstLoader VID_g_stLoadGeneral = { "VID_tdstGeneral", fn_vLoadGeneral, 0x18, sizeof(struct VID_tdstGeneral_) };
static const MNC_tdstLoader gs_stLoadVideoDescription = { "VID_tdstVideoDescription", fn_vLoadVideoDescription, 0x8, sizeof(struct VID_tdstVideoDescription_) };

/* VID_tdstGeneral, 0x18 bytes */
static void fn_vLoadGeneral(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct VID_tdstGeneral_ *p_stGeneral = (struct VID_tdstGeneral_ *)_p_vObject;
    MNC_tdxAddress xLanguages;
    long i;

    p_stGeneral->ulTrueNumberOfVideos = MNC_fn_ulRead(_xAddress + 0x00);
    p_stGeneral->ulNumberOfVideos = MNC_fn_ulRead(_xAddress + 0x04);
    p_stGeneral->ulNumberOfLanguages = MNC_fn_ulRead(_xAddress + 0x08);
    MNC_fn_vLoad(&p_stGeneral->p_stVideos, _xAddress + 0x0C, &gs_stLoadVideoDescription, p_stGeneral->ulNumberOfVideos);
    xLanguages = MNC_fn_xLoadPointers(&p_stGeneral->a_stVideoLanguages, _xAddress + 0x10, p_stGeneral->ulNumberOfLanguages);
    for (i = 0; xLanguages != 0 && i < (long)p_stGeneral->ulNumberOfLanguages; i++)
        MNC_fn_vLoadString((char **)p_stGeneral->a_stVideoLanguages + i, xLanguages + 4 * i);
    p_stGeneral->stNextVideoToPlay.ucVideoNumber = MNC_fn_ucRead(_xAddress + 0x14);
    p_stGeneral->stNextVideoToPlay.bCanBeInterrupt = MNC_fn_ucRead(_xAddress + 0x15);
    p_stGeneral->stNextVideoToPlay.bLoop = MNC_fn_ucRead(_xAddress + 0x16);
    p_stGeneral->stNextVideoToPlay.bPlayAfterLevel = MNC_fn_ucRead(_xAddress + 0x17);
}

/* VID_tdstVideoDescription, 0x8 bytes */
static void fn_vLoadVideoDescription(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct VID_tdstVideoDescription_ *p_stVideoDescription = (struct VID_tdstVideoDescription_ *)_p_vObject;

    MNC_fn_vLoadString(&p_stVideoDescription->p_szVideoName, _xAddress + 0x00);
    MNC_fn_vLoadString(&p_stVideoDescription->p_szVideoFileName, _xAddress + 0x04);
}
