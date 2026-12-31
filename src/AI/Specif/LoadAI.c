/* AI/Specif/LoadAI.c -- minds, scripts and their variables from the image of an area */
#include "AI/ActTable.h"
#include "AI/DsgMem.h"
#include "AI/List.h"
#include "AI/Specif/ConvEdit.h"
#include "AI/Specif/LoadAI.h"
#include "AI/Specif/LoadWP.h"
#include "GAM/Specif/LoadFam.h"
#include "GAM/Specif/LoadObj.h"
#include "GLI/Specif/LoadGli.h"
#include "HIE/Specif/LoadHie.h"
#include "IPT/Specif/LoadIPT.h"
#include "SND/Specif/LoadSnd.h"

static MNC_tdfnLoad fn_vLoadMind;
static MNC_tdfnLoad fn_vLoadAIModel;
static MNC_tdfnLoad fn_vLoadIntelligence;
static MNC_tdfnLoad fn_vLoadActionTable;
static MNC_tdfnLoad fn_vLoadActionTableEntry;
static MNC_tdfnLoad fn_vLoadScriptAI;
static MNC_tdfnLoad fn_vLoadComport;
static MNC_tdfnLoad fn_vLoadListOfMacro;
static MNC_tdfnLoad fn_vLoadMacro;
static MNC_tdfnLoad fn_vLoadTreeInterpret;
static MNC_tdfnLoad fn_vLoadNodeInterpret;
static MNC_tdfnLoad fn_vLoadDsgVar;
static MNC_tdfnLoad fn_vLoadDsgVarInfo;
static MNC_tdfnLoad fn_vLoadDsgMem;

const MNC_tdstLoader AI_g_stLoadMind = { "AI_tdstMind", fn_vLoadMind, 0x14, sizeof(struct AI_tdstMind_) };
static const MNC_tdstLoader gs_stLoadAIModel = { "AI_tdstAIModel", fn_vLoadAIModel, 0x14, sizeof(struct AI_tdstAIModel_) };
static const MNC_tdstLoader gs_stLoadIntelligence = { "tdstIntelligence", fn_vLoadIntelligence, 0x18, sizeof(struct tdstIntelligence_) };
static const MNC_tdstLoader gs_stLoadActionTable = { "tdstActionTable", fn_vLoadActionTable, 0x8, sizeof(struct tdstActionTable_) };
static const MNC_tdstLoader gs_stLoadActionTableEntry = { "tdstActionTableEntry", fn_vLoadActionTableEntry, 0x68, sizeof(struct tdstActionTableEntry_) };
static const MNC_tdstLoader gs_stLoadScriptAI = { "tdstScriptAI", fn_vLoadScriptAI, 0x10, sizeof(struct tdstScriptAI_) };
static const MNC_tdstLoader gs_stLoadComport = { "tdstComport", fn_vLoadComport, 0xC, sizeof(struct tdstComport_) };
static const MNC_tdstLoader gs_stLoadListOfMacro = { "tdstListOfMacro", fn_vLoadListOfMacro, 0x8, sizeof(struct tdstListOfMacro_) };
static const MNC_tdstLoader gs_stLoadMacro = { "tdstMacro", fn_vLoadMacro, 0x8, sizeof(struct tdstMacro_) };
static const MNC_tdstLoader gs_stLoadTreeInterpret = { "tdstTreeInterpret", fn_vLoadTreeInterpret, 0x4, sizeof(struct tdstTreeInterpret_) };
static const MNC_tdstLoader gs_stLoadNodeInterpret = { "tdstNodeInterpret", fn_vLoadNodeInterpret, 0x8, sizeof(struct tdstNodeInterpret_) };
static const MNC_tdstLoader gs_stLoadDsgVar = { "tdstDsgVar", fn_vLoadDsgVar, 0x10, sizeof(struct tdstDsgVar_) };
static const MNC_tdstLoader gs_stLoadDsgVarInfo = { "tdstDsgVarInfo", fn_vLoadDsgVarInfo, 0x10, sizeof(struct tdstDsgVarInfo_) };
static const MNC_tdstLoader gs_stLoadDsgMem = { "tdstDsgMem", fn_vLoadDsgMem, 0xC, sizeof(struct tdstDsgMem_) };

/* AI_tdstMind, 0x14 bytes */
static void fn_vLoadMind(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct AI_tdstMind_ *p_stMind = (struct AI_tdstMind_ *)_p_vObject;

    MNC_fn_vLoad(&p_stMind->p_stAIModel, _xAddress + 0x00, &gs_stLoadAIModel, 1);
    MNC_fn_vLoad(&p_stMind->p_stIntelligence, _xAddress + 0x04, &gs_stLoadIntelligence, 1);
    MNC_fn_vLoad(&p_stMind->p_stReflex, _xAddress + 0x08, &gs_stLoadIntelligence, 1);
    MNC_fn_vLoad(&p_stMind->p_stDsgMem, _xAddress + 0x0C, &gs_stLoadDsgMem, 1);
    p_stMind->bDoingIntel = MNC_fn_ucRead(_xAddress + 0x10);
}

/* AI_tdstAIModel, 0x14 bytes */
static void fn_vLoadAIModel(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct AI_tdstAIModel_ *p_stAIModel = (struct AI_tdstAIModel_ *)_p_vObject;

    /* the actors have pointers to these three pointers */
    MNC_fn_vLoadInside(&p_stAIModel->p_stScriptAIIntell, _xAddress + 0x00, &MNC_g_stLoadPointers, 1);
    MNC_fn_vLoad(&p_stAIModel->p_stScriptAIIntell, _xAddress + 0x00, &gs_stLoadScriptAI, 1);
    MNC_fn_vLoadInside(&p_stAIModel->p_stScriptAIReflex, _xAddress + 0x04, &MNC_g_stLoadPointers, 1);
    MNC_fn_vLoad(&p_stAIModel->p_stScriptAIReflex, _xAddress + 0x04, &gs_stLoadScriptAI, 1);
    MNC_fn_vLoadInside(&p_stAIModel->p_stDsgVar, _xAddress + 0x08, &MNC_g_stLoadPointers, 1);
    MNC_fn_vLoad(&p_stAIModel->p_stDsgVar, _xAddress + 0x08, &gs_stLoadDsgVar, 1);
    MNC_fn_vLoad(&p_stAIModel->p_stListOfMacro, _xAddress + 0x0C, &gs_stLoadListOfMacro, 1);
    p_stAIModel->ucSecondPassDone = MNC_fn_ucRead(_xAddress + 0x10);
}

/* tdstIntelligence, 0x18 bytes */
static void fn_vLoadIntelligence(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstIntelligence_ *p_stIntelligence = (struct tdstIntelligence_ *)_p_vObject;

    MNC_fn_vLoadReference(&p_stIntelligence->p_p_stScriptAI, _xAddress + 0x00, &MNC_g_stLoadPointers);
    MNC_fn_vLoadReference(&p_stIntelligence->p_stCurrentSchedule, _xAddress + 0x04, &gs_stLoadNodeInterpret);
    MNC_fn_vLoadReference(&p_stIntelligence->p_stCurrentComport, _xAddress + 0x08, &gs_stLoadComport);
    MNC_fn_vLoadReference(&p_stIntelligence->p_stPrevComport, _xAddress + 0x0C, &gs_stLoadComport);
    MNC_fn_vLoad(&p_stIntelligence->p_stActionTable, _xAddress + 0x10, &gs_stLoadActionTable, 1);
    MNC_fn_vLoadReference(&p_stIntelligence->ulNoComportInit, _xAddress + 0x14, &gs_stLoadComport);
}

/* tdstActionTable, 0x8 bytes */
static void fn_vLoadActionTable(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstActionTable_ *p_stActionTable = (struct tdstActionTable_ *)_p_vObject;

    p_stActionTable->ucNbEntries = MNC_fn_ucRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stActionTable->p_stEntry, _xAddress + 0x00, &gs_stLoadActionTableEntry, p_stActionTable->ucNbEntries);
    p_stActionTable->ucNbEntriesUsed = MNC_fn_ucRead(_xAddress + 0x05);
    p_stActionTable->ucCurrentEntry = MNC_fn_ucRead(_xAddress + 0x06);
}

/* tdstActionTableEntry, 0x68 bytes */
static void fn_vLoadActionTableEntry(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstActionTableEntry_ *p_stActionTableEntry = (struct tdstActionTableEntry_ *)_p_vObject;

    /* 0x00: stActionParam and p_stNode, empty in the files */
    p_stActionTableEntry->bUsed = MNC_fn_ucRead(_xAddress + 0x64);
    p_stActionTableEntry->ucNumRule = MNC_fn_ucRead(_xAddress + 0x65);
    p_stActionTableEntry->bUseDefaultActionReturn = MNC_fn_ucRead(_xAddress + 0x66);
    p_stActionTableEntry->ucNewActionReturn = MNC_fn_ucRead(_xAddress + 0x67);
}

/* tdstScriptAI, 0x10 bytes */
static void fn_vLoadScriptAI(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstScriptAI_ *p_stScriptAI = (struct tdstScriptAI_ *)_p_vObject;

    p_stScriptAI->ulNbComport = MNC_fn_ulRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stScriptAI->p_stComport, _xAddress + 0x00, &gs_stLoadComport, p_stScriptAI->ulNbComport);
    MNC_fn_vLoadReference(&p_stScriptAI->ulNoComportInitDefault, _xAddress + 0x08, &gs_stLoadComport);
    p_stScriptAI->ucActionTableNbEntry = MNC_fn_ucRead(_xAddress + 0x0C);
}

/* tdstComport, 0xC bytes */
static void fn_vLoadComport(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstComport_ *p_stComport = (struct tdstComport_ *)_p_vObject;

    p_stComport->ucNbRules = MNC_fn_ucRead(_xAddress + 0x08);
    MNC_fn_vLoad(&p_stComport->p_stRules, _xAddress + 0x00, &gs_stLoadTreeInterpret, p_stComport->ucNbRules);
    MNC_fn_vLoad(&p_stComport->p_stSchedule, _xAddress + 0x04, &gs_stLoadTreeInterpret, 1);
}

/* tdstListOfMacro, 0x8 bytes */
static void fn_vLoadListOfMacro(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstListOfMacro_ *p_stListOfMacro = (struct tdstListOfMacro_ *)_p_vObject;

    p_stListOfMacro->ucNbMacro = MNC_fn_ucRead(_xAddress + 0x04);
    MNC_fn_vLoad(&p_stListOfMacro->p_stMacro, _xAddress + 0x00, &gs_stLoadMacro, p_stListOfMacro->ucNbMacro);
}

/* tdstMacro, 0x8 bytes */
static void fn_vLoadMacro(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstMacro_ *p_stMacro = (struct tdstMacro_ *)_p_vObject;

    MNC_fn_vLoad(&p_stMacro->p_stInitTree, _xAddress + 0x00, &gs_stLoadTreeInterpret, 1);
    MNC_fn_vLoad(&p_stMacro->p_stCurrentTree, _xAddress + 0x04, &gs_stLoadTreeInterpret, 1);
}

/* tdstTreeInterpret, 0x4 bytes */
static void fn_vLoadTreeInterpret(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstTreeInterpret_ *p_stTreeInterpret = (struct tdstTreeInterpret_ *)_p_vObject;
    MNC_tdxAddress xNode;
    int lNbNodes = 0;

    /* the last node is the one of depth 0 */
    xNode = MNC_fn_xReadPointer(_xAddress + 0x00);
    if (xNode != 0)
    {
        while (MNC_fn_ucRead(xNode + 8 * lNbNodes++ + 0x06) != 0)
            ;
    }
    MNC_fn_vLoad(&p_stTreeInterpret->p_stNodeInterpret, _xAddress + 0x00, &gs_stLoadNodeInterpret, lNbNodes);
}

/* tdstNodeInterpret, 0x8 bytes */
static void fn_vLoadNodeInterpret(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstNodeInterpret_ *p_stNodeInterpret = (struct tdstNodeInterpret_ *)_p_vObject;

    p_stNodeInterpret->uwNodeToSkip = MNC_fn_uwRead(_xAddress + 0x04);
    p_stNodeInterpret->ucDepth = MNC_fn_ucRead(_xAddress + 0x06);
    p_stNodeInterpret->eType = MNC_fn_ucRead(_xAddress + 0x07);
    switch (p_stNodeInterpret->eType)
    {
    case E_ti_Condition:
        p_stNodeInterpret->uId.eCondId = fn_eGetConditionOfEdition(MNC_fn_ulRead(_xAddress + 0x00));
        break;
    case E_ti_Function:
        p_stNodeInterpret->uId.eFuncId = fn_eGetFunctionOfEdition(MNC_fn_ulRead(_xAddress + 0x00));
        break;
    case E_ti_Procedure:
        p_stNodeInterpret->uId.eProcedureId = fn_eGetProcedureOfEdition(MNC_fn_ulRead(_xAddress + 0x00));
        break;
    case E_ti_Button:
        MNC_fn_vLoadReference(&p_stNodeInterpret->uParam, _xAddress + 0x00, &IPT_g_stLoadEntryElement);
        break;
    case E_ti_String:
        MNC_fn_vLoadString(&p_stNodeInterpret->uParam, _xAddress + 0x00);
        break;
    case E_ti_FamilyRef:
        MNC_fn_vLoad(&p_stNodeInterpret->uParam, _xAddress + 0x00, &GAM_g_stLoadFamily, 1);
        break;
    case E_ti_PersoRef:
        MNC_fn_vLoad(&p_stNodeInterpret->uParam, _xAddress + 0x00, &GAM_g_stLoadEngineObject, 1);
        break;
    case E_ti_ActionRef:
        MNC_fn_vLoad(&p_stNodeInterpret->uParam, _xAddress + 0x00, &GAM_g_stLoadState, 1);
        break;
    case E_ti_SuperObjectRef:
        MNC_fn_vLoad(&p_stNodeInterpret->uParam, _xAddress + 0x00, &HIE_g_stLoadSuperObject, 1);
        break;
    case E_ti_WayPointRef:
        MNC_fn_vLoad(&p_stNodeInterpret->uParam, _xAddress + 0x00, &WP_g_stLoadWayPoint, 1);
        break;
    case E_ti_ComportRef:
        MNC_fn_vLoadReference(&p_stNodeInterpret->uParam, _xAddress + 0x00, &gs_stLoadComport);
        break;
    case E_ti_VisualMaterialRef:
        MNC_fn_vLoad(&p_stNodeInterpret->uParam, _xAddress + 0x00, &GLI_g_stLoadMaterial, 1);
        break;
    case E_ti_ModelRef:
        MNC_fn_vLoad(&p_stNodeInterpret->uParam, _xAddress + 0x00, &gs_stLoadAIModel, 1);
        break;
    case E_ti_Graph:
        MNC_fn_vLoad(&p_stNodeInterpret->uParam, _xAddress + 0x00, &WP_g_stLoadGraph, 1);
        break;
    case E_ti_MacroRef:
        MNC_fn_vLoadReference(&p_stNodeInterpret->uParam, _xAddress + 0x00, &gs_stLoadMacro);
        break;
    case E_ti_SoundEventRef:
        MNC_fn_vLoadInside(&p_stNodeInterpret->uParam, _xAddress + 0x00, &SND_g_stLoadBlockEvent, 1);
        break;
    default:
        p_stNodeInterpret->uParam.lValue = MNC_fn_lRead(_xAddress + 0x00);
        break;
    }
}

/* a variable of the designers, or an element of an array */
static void fn_vLoadVariable(char *p_cVariable, MNC_tdxAddress xAddress, tdeDsgVarTypeId eType)
{
    tdstList *p_stList = (tdstList *)p_cVariable;
    tdstArray *p_stArray = (tdstArray *)p_cVariable;
    int i;

    switch (eType)
    {
    case eDsgVarType_Boolean:
    case eDsgVarType__128To127:
    case eDsgVarType_0To255:
        *(unsigned char *)p_cVariable = MNC_fn_ucRead(xAddress);
        break;
    case eDsgVarType__32768To32767:
    case eDsgVarType_0To65535:
        *(unsigned short *)p_cVariable = MNC_fn_uwRead(xAddress);
        break;
    case eDsgVarType_Vector:
        MNC_fn_vReadFloats(p_cVariable, xAddress, 3);
        break;
    case eDsgVarType_List:
        /* the table is empty; in the file all actors of a model have the same one */
        p_stList->ucNbElt = MNC_fn_ucRead(xAddress);
        p_stList->ucMaxSize = MNC_fn_ucRead(xAddress + 0x01);
        MNC_fn_vLoadOwn(&p_stList->p_hTabElt, xAddress + 0x04, p_stList->ucMaxSize * sizeof(*p_stList->p_hTabElt));
        break;
    case eDsgVarType_IntegerArray:
    case eDsgVarType_FloatArray:
    case eDsgVarType_VectorArray:
    case eDsgVarType_PersoArray:
    case eDsgVarType_WayPointArray:
    case eDsgVarType_GraphArray:
    case eDsgVarType_TextArray:
    case eDsgVarType_SuperObjectArray:
    case eDsgVarType_SOLinksArray:
    case eDsgVarType_SoundEventArray:
        p_stArray->eType = (tdeDsgVarTypeId)MNC_fn_lRead(xAddress);
        p_stArray->ucMaxSize = MNC_fn_ucRead(xAddress + 0x04);
        for (i = 0; i < p_stArray->ucMaxSize; i++)
            fn_vLoadVariable((char *)M_ARRAY_ELEMENT(p_stArray, i), xAddress + 0x08 + i * (p_stArray->eType == eDsgVarType_Vector ? 12 : 4), p_stArray->eType);
        break;
    case eDsgVarType_Comport:
        MNC_fn_vLoadReference(p_cVariable, xAddress, &gs_stLoadComport);
        break;
    case eDsgVarType_SoundEvent:
        MNC_fn_vLoadInside(p_cVariable, xAddress, &SND_g_stLoadBlockEvent, 1);
        break;
    case eDsgVarType_Action:
        MNC_fn_vLoad(p_cVariable, xAddress, &GAM_g_stLoadState, 1);
        break;
    case eDsgVarType_VisualMaterial:
        MNC_fn_vLoad(p_cVariable, xAddress, &GLI_g_stLoadMaterial, 1);
        break;
    case eDsgVarType_Perso:
    case eDsgVarType_SuperObject:
        MNC_fn_vLoad(p_cVariable, xAddress, &HIE_g_stLoadSuperObject, 1);
        break;
    case eDsgVarType_WayPoint:
        MNC_fn_vLoad(p_cVariable, xAddress, &WP_g_stLoadWayPoint, 1);
        break;
    case eDsgVarType_Graph:
        MNC_fn_vLoad(p_cVariable, xAddress, &WP_g_stLoadGraph, 1);
        break;
    default:
        MNC_fn_vReadFloats(p_cVariable, xAddress, 1);
        break;
    }
}

/* the place of a variable in memory: pointers have 4 bytes in the files, and no variable grows by more than they do */
static unsigned int fn_ulGetVariablePlace(unsigned int ulOffset)
{
    return ulOffset * (unsigned int)(sizeof(tduGetSetParamForNode) / 4);
}

/* the memory that holds the variables, as the list of the model describes them */
static void fn_vLoadVariables(char **p_p_cDsgMem, MNC_tdxAddress xAddress, MNC_tdxAddress xDsgVar)
{
    MNC_tdxAddress xDsgMem = MNC_fn_xLoadPointers(p_p_cDsgMem, xAddress, (MNC_fn_lRead(xDsgVar + 0x08) + 3) / 4);
    MNC_tdxAddress xInfo = MNC_fn_xReadPointer(xDsgVar + 0x04);
    unsigned int ulOffset;
    int i;

    for (i = 0; xDsgMem != 0 && i < MNC_fn_ucRead(xDsgVar + 0x0C); i++)
    {
        ulOffset = MNC_fn_ulRead(xInfo + i * 0x10);
        fn_vLoadVariable(*p_p_cDsgMem + fn_ulGetVariablePlace(ulOffset), xDsgMem + ulOffset, (tdeDsgVarTypeId)MNC_fn_lRead(xInfo + i * 0x10 + 0x04));
    }
}

/* tdstDsgVar, 0x10 bytes */
static void fn_vLoadDsgVar(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstDsgVar_ *p_stDsgVar = (struct tdstDsgVar_ *)_p_vObject;

    fn_vLoadVariables(&p_stDsgVar->p_cDsgMemDefaultInit, _xAddress + 0x00, _xAddress);
    p_stDsgVar->ucNbDsgVar = MNC_fn_ucRead(_xAddress + 0x0C);
    MNC_fn_vLoad(&p_stDsgVar->p_stDsgVarInfo, _xAddress + 0x04, &gs_stLoadDsgVarInfo, p_stDsgVar->ucNbDsgVar);
    p_stDsgVar->ulSize = fn_ulGetVariablePlace(MNC_fn_ulRead(_xAddress + 0x08));
}

/* tdstDsgVarInfo, 0x10 bytes */
static void fn_vLoadDsgVarInfo(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstDsgVarInfo_ *p_stDsgVarInfo = (struct tdstDsgVarInfo_ *)_p_vObject;

    p_stDsgVarInfo->ulOffsetInDsgMem = fn_ulGetVariablePlace(MNC_fn_ulRead(_xAddress + 0x00));
    p_stDsgVarInfo->eDsgVarTypeId = (enum tdeDsgVarTypeId_)MNC_fn_lRead(_xAddress + 0x04);
    p_stDsgVarInfo->eSaveType = MNC_fn_ulRead(_xAddress + 0x08);
    p_stDsgVarInfo->eInitType = (enum tdeObjectTreeInit_)MNC_fn_lRead(_xAddress + 0x0C);
}

/* tdstDsgMem, 0xC bytes */
static void fn_vLoadDsgMem(void *_p_vObject, MNC_tdxAddress _xAddress)
{
    struct tdstDsgMem_ *p_stDsgMem = (struct tdstDsgMem_ *)_p_vObject;
    MNC_tdxAddress xDsgVar;

    xDsgVar = MNC_fn_xReadPointer(_xAddress + 0x00);
    MNC_fn_vLoadReference(&p_stDsgMem->p_p_stDsgVar, _xAddress + 0x00, &MNC_g_stLoadPointers);
    if (xDsgVar != 0)
        xDsgVar = MNC_fn_xReadPointer(xDsgVar);
    if (xDsgVar != 0)
    {
        fn_vLoadVariables(&p_stDsgMem->p_cDsgMemBufferInit, _xAddress + 0x04, xDsgVar);
        fn_vLoadVariables(&p_stDsgMem->p_cDsgMemBuffer, _xAddress + 0x08, xDsgVar);
    }
}
