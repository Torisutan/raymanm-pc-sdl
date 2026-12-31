/* SAI/Specif/LoadSAI.c -- the list of the saved values from the image of an area */
#include "SAI/SAI.h"
#include "SAI/Specif/LoadSAI.h"

static MNC_tdfnLoad fn_vLoadInternalStructure;
static MNC_tdfnLoad fn_vLoadListEntry;

const MNC_tdstLoader SAI_g_stLoadInternalStructure = { "SAI_tdstInternalStructure", fn_vLoadInternalStructure, 0x8, sizeof(struct SAI_tdstInternalStructure_) };
static const MNC_tdstLoader gs_stLoadListEntry = { "SAI_tdstListEntry", fn_vLoadListEntry, 0x14, sizeof(struct SAI_tdstListEntry_) };

/* SAI_tdstInternalStructure, 0x8 bytes */
static void fn_vLoadInternalStructure(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SAI_tdstInternalStructure_ *p_stInternalStructure = (struct SAI_tdstInternalStructure_ *)_p_vObject;

    MNC_fn_vLoad(&p_stInternalStructure->p_stFirstEntry, _xAddress + 0x00, &gs_stLoadListEntry, 1);
    MNC_fn_vLoad(&p_stInternalStructure->p_stLastEntry, _xAddress + 0x04, &gs_stLoadListEntry, 1);
}

/* SAI_tdstListEntry, 0x14 bytes */
static void fn_vLoadListEntry(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct SAI_tdstListEntry_ *p_stListEntry = (struct SAI_tdstListEntry_ *)_p_vObject;

    MNC_fn_vLoad(&p_stListEntry->p_stNextEntry, _xAddress + 0x00, &gs_stLoadListEntry, 1);
    MNC_fn_vLoadReference(&p_stListEntry->p_vDataPointer, _xAddress + 0x04, NULL);
    p_stListEntry->eFlags = MNC_fn_uwRead(_xAddress + 0x10);
    p_stListEntry->ucMemoryLevel = MNC_fn_ucRead(_xAddress + 0x12);
    p_stListEntry->ucDummy = MNC_fn_ucRead(_xAddress + 0x13);
    switch (p_stListEntry->eFlags & C_TypesFlags)
    {
    case SAI_eType1:
    case SAI_eType8:
        MNC_fn_vReadBytes(&p_stListEntry->uData, _xAddress + 0x08, 2);
        break;
    case SAI_eType16:
        p_stListEntry->uData.uwShortData = MNC_fn_uwRead(_xAddress + 0x08);
        break;
    case SAI_eType64:
        p_stListEntry->uData.i64Long64Data = (tdLong64)((unsigned long long)MNC_fn_ulRead(_xAddress + 0x0C) << 32 | MNC_fn_ulRead(_xAddress + 0x08));
        break;
    case SAI_eTypePointer:
        MNC_fn_vLoadReference(&p_stListEntry->uData.stPointerData.p_vPointer, _xAddress + 0x08, NULL);
        p_stListEntry->uData.stPointerData.uwBlocAndModuleID = MNC_fn_uwRead(_xAddress + 0x0C);
        break;
    case SAI_eTypeXX:
        /* vectors and matrices */
        p_stListEntry->uData.stArrayData.ulArraySize = MNC_fn_ulRead(_xAddress + 0x0C);
        MNC_fn_vLoad(&p_stListEntry->uData.stArrayData.p_ucPointer, _xAddress + 0x08, &MNC_g_stLoadFloats, p_stListEntry->uData.stArrayData.ulArraySize / 4);
        break;
    default:
        p_stListEntry->uData.ulLongData = MNC_fn_ulRead(_xAddress + 0x08);
        break;
    }
}
