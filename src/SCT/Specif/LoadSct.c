/* SCT/Specif/LoadSct.c -- sectors from the image of an area */
#include "cpa_std.h"
#include "SCT/Sector.h"
#include "GLI/Specif/LoadGli.h"
#include "HIE/Specif/LoadHie.h"
#include "SCT/Specif/LoadSct.h"

static MNC_tdfnLoad fn_vLoadSector;
static MNC_tdfnLoad fn_vLoadCharacterInList;
static MNC_tdfnLoad fn_vLoadDNMLightInList;
static MNC_tdfnLoad fn_vLoadStaticLight;
static MNC_tdfnLoad fn_vLoadGraphicInteraction;
static MNC_tdfnLoad fn_vLoadCollisionInteraction;
static MNC_tdfnLoad fn_vLoadActivityInteraction;
static MNC_tdfnLoad fn_vLoadSoundInteraction;

const MNC_tdstLoader SECT_g_stLoadSector = { "SECT_tdstSector", fn_vLoadSector, 0x9C, sizeof(struct SECT_tdstSector_) };
const MNC_tdstLoader SECT_g_stLoadCharacterInList = { "SECT_tdstListOfSOCharacters", fn_vLoadCharacterInList, 0x10, sizeof(struct SECT_tdstListOfSOCharacters_) };
const MNC_tdstLoader SECT_g_stLoadDNMLightInList = { "SECT_tdstListOfDNMLights", fn_vLoadDNMLightInList, 0x10, sizeof(struct SECT_tdstListOfDNMLights_) };
static const MNC_tdstLoader gs_stLoadStaticLight = { "SECT_tdstListOfStaticLights", fn_vLoadStaticLight, 0x8, sizeof(struct SECT_tdstListOfStaticLights_) };
static const MNC_tdstLoader gs_stLoadGraphicInteraction = { "SECT_tdstListOfSOSectorsInGraphicInteraction", fn_vLoadGraphicInteraction, 0xC, sizeof(struct SECT_tdstListOfSOSectorsInGraphicInteraction_) };
static const MNC_tdstLoader gs_stLoadCollisionInteraction = { "SECT_tdstListOfSOSectorsInCollisionInteraction", fn_vLoadCollisionInteraction, 0x8, sizeof(struct SECT_tdstListOfSOSectorsInCollisionInteraction_) };
static const MNC_tdstLoader gs_stLoadActivityInteraction = { "SECT_tdstListOfSOSectorsInActivityInteraction", fn_vLoadActivityInteraction, 0x8, sizeof(struct SECT_tdstListOfSOSectorsInActivityInteraction_) };
static const MNC_tdstLoader gs_stLoadSoundInteraction = { "SECT_tdstListOfSOSectorsInSoundInteraction", fn_vLoadSoundInteraction, 0xC, sizeof(struct SECT_tdstListOfSOSectorsInSoundInteraction_) };

/* SECT_tdstSector, 0x9C bytes */
static void fn_vLoadSector(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SECT_tdstSector_ *p_stSector = (struct SECT_tdstSector_ *)_p_vObject;

    /* never in the files: stListOfCharacters.hFirstElementDyn, stListOfCharacters.hLastElementDyn,
       stListOfDNMLights.hFirstElementDyn, stListOfDNMLights.hLastElementDyn, stListOfSoundEvent.hFirstElementSLk,
       stListOfSoundEvent.hLastElementSLk, pSkyVisualMaterial, h_PreviousSectorInList, h_NextSectorInList */
    p_stSector->stListOfCharacters.lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x08);
    MNC_fn_vLoad(&p_stSector->stListOfStaticLights.hFirstElementSLk, _xAddress + 0x0C, &gs_stLoadStaticLight, 1);
    MNC_fn_vLoad(&p_stSector->stListOfStaticLights.hLastElementSLk, _xAddress + 0x10, &gs_stLoadStaticLight, 1);
    p_stSector->stListOfStaticLights.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x14);
    p_stSector->stListOfDNMLights.lNumberOfElementsDyn = MNC_fn_lRead(_xAddress + 0x20);
    MNC_fn_vLoad(&p_stSector->stListOfSectorsInGraphicInteraction.hFirstElementSLk, _xAddress + 0x24, &gs_stLoadGraphicInteraction, 1);
    MNC_fn_vLoad(&p_stSector->stListOfSectorsInGraphicInteraction.hLastElementSLk, _xAddress + 0x28, &gs_stLoadGraphicInteraction, 1);
    p_stSector->stListOfSectorsInGraphicInteraction.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x2C);
    MNC_fn_vLoad(&p_stSector->stListOfSectorsInCollisionInteraction.hFirstElementSLk, _xAddress + 0x30, &gs_stLoadCollisionInteraction, 1);
    MNC_fn_vLoad(&p_stSector->stListOfSectorsInCollisionInteraction.hLastElementSLk, _xAddress + 0x34, &gs_stLoadCollisionInteraction, 1);
    p_stSector->stListOfSectorsInCollisionInteraction.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x38);
    MNC_fn_vLoad(&p_stSector->stListOfSectorsInActivityInteraction.hFirstElementSLk, _xAddress + 0x3C, &gs_stLoadActivityInteraction, 1);
    MNC_fn_vLoad(&p_stSector->stListOfSectorsInActivityInteraction.hLastElementSLk, _xAddress + 0x40, &gs_stLoadActivityInteraction, 1);
    p_stSector->stListOfSectorsInActivityInteraction.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x44);
    MNC_fn_vLoad(&p_stSector->stListOfSectorsInSoundInteraction.hFirstElementSLk, _xAddress + 0x48, &gs_stLoadSoundInteraction, 1);
    MNC_fn_vLoad(&p_stSector->stListOfSectorsInSoundInteraction.hLastElementSLk, _xAddress + 0x4C, &gs_stLoadSoundInteraction, 1);
    p_stSector->stListOfSectorsInSoundInteraction.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x50);
    p_stSector->stListOfSoundEvent.lNumberOfElementsSLk = MNC_fn_lRead(_xAddress + 0x5C);
    MNC_fn_vReadFloats(&p_stSector->stMinMaxPoints, _xAddress + 0x60, 6);
    p_stSector->xZFar = MNC_fn_xRead(_xAddress + 0x78);
    p_stSector->xVirtual = MNC_fn_ucRead(_xAddress + 0x7C);
    p_stSector->cCameraType = (char)MNC_fn_ucRead(_xAddress + 0x7D);
    p_stSector->cCounter = (char)MNC_fn_ucRead(_xAddress + 0x7E);
    p_stSector->cPriority = (char)MNC_fn_ucRead(_xAddress + 0x7F);
    p_stSector->FogIntensity = MNC_fn_ucRead(_xAddress + 0x84);
    p_stSector->lModifierMulIntensity = MNC_fn_lRead(_xAddress + 0x90);
    p_stSector->lModifierAddIntensity = MNC_fn_lRead(_xAddress + 0x94);
    p_stSector->cCurrentActivity = (char)MNC_fn_ucRead(_xAddress + 0x98);
    p_stSector->cWantedActivity = (char)MNC_fn_ucRead(_xAddress + 0x99);
    p_stSector->ucInList = MNC_fn_ucRead(_xAddress + 0x9A);
}

/* SECT_tdstListOfSOCharacters, 0x10 bytes */
static void fn_vLoadCharacterInList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SECT_tdstListOfSOCharacters_ *p_stCharacterInList = (struct SECT_tdstListOfSOCharacters_ *)_p_vObject;

    /* never in the files: hPointerOfCharacter, hNextBrotherDyn, hPrevBrotherDyn, hFatherDyn */
}

/* SECT_tdstListOfDNMLights, 0x10 bytes */
static void fn_vLoadDNMLightInList(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SECT_tdstListOfDNMLights_ *p_stDNMLightInList = (struct SECT_tdstListOfDNMLights_ *)_p_vObject;

    /* never in the files: hDNMLights, hNextBrotherDyn, hPrevBrotherDyn, hFatherDyn */
}

/* SECT_tdstListOfStaticLights, 0x8 bytes */
static void fn_vLoadStaticLight(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SECT_tdstListOfStaticLights_ *p_stStaticLight = (struct SECT_tdstListOfStaticLights_ *)_p_vObject;

    MNC_fn_vLoad(&p_stStaticLight->hStaticLights, _xAddress + 0x00, &GLI_g_stLoadLight, 1);
    MNC_fn_vLoad(&p_stStaticLight->hNextBrotherSLk, _xAddress + 0x04, &gs_stLoadStaticLight, 1);
}

/* SECT_tdstListOfSOSectorsInGraphicInteraction, 0xC bytes */
static void fn_vLoadGraphicInteraction(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_ *p_stGraphicInteraction = (struct SECT_tdstListOfSOSectorsInGraphicInteraction_ *)_p_vObject;

    p_stGraphicInteraction->wLevelOfDetail = (short)MNC_fn_uwRead(_xAddress + 0x00);
    p_stGraphicInteraction->cDisplayMode = (char)MNC_fn_ucRead(_xAddress + 0x02);
    MNC_fn_vLoad(&p_stGraphicInteraction->hPointerOfSectorSO, _xAddress + 0x04, &HIE_g_stLoadSuperObject, 1);
    MNC_fn_vLoad(&p_stGraphicInteraction->hNextBrotherSLk, _xAddress + 0x08, &gs_stLoadGraphicInteraction, 1);
}

/* SECT_tdstListOfSOSectorsInCollisionInteraction, 0x8 bytes */
static void fn_vLoadCollisionInteraction(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SECT_tdstListOfSOSectorsInCollisionInteraction_ *p_stCollisionInteraction = (struct SECT_tdstListOfSOSectorsInCollisionInteraction_ *)_p_vObject;

    MNC_fn_vLoad(&p_stCollisionInteraction->hPointerOfSectorSO, _xAddress + 0x00, &HIE_g_stLoadSuperObject, 1);
    MNC_fn_vLoad(&p_stCollisionInteraction->hNextBrotherSLk, _xAddress + 0x04, &gs_stLoadCollisionInteraction, 1);
}

/* SECT_tdstListOfSOSectorsInActivityInteraction, 0x8 bytes */
static void fn_vLoadActivityInteraction(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SECT_tdstListOfSOSectorsInActivityInteraction_ *p_stActivityInteraction = (struct SECT_tdstListOfSOSectorsInActivityInteraction_ *)_p_vObject;

    MNC_fn_vLoad(&p_stActivityInteraction->hPointerOfSectorSO, _xAddress + 0x00, &HIE_g_stLoadSuperObject, 1);
    MNC_fn_vLoad(&p_stActivityInteraction->hNextBrotherSLk, _xAddress + 0x04, &gs_stLoadActivityInteraction, 1);
}

/* SECT_tdstListOfSOSectorsInSoundInteraction, 0xC bytes */
static void fn_vLoadSoundInteraction(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SECT_tdstListOfSOSectorsInSoundInteraction_ *p_stSoundInteraction = (struct SECT_tdstListOfSOSectorsInSoundInteraction_ *)_p_vObject;

    MNC_fn_vLoad(&p_stSoundInteraction->hPointerOfSectorSO, _xAddress + 0x00, &HIE_g_stLoadSuperObject, 1);
    p_stSoundInteraction->lVolume = MNC_fn_lRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stSoundInteraction->hNextBrotherSLk, _xAddress + 0x08, &gs_stLoadSoundInteraction, 1);
}
