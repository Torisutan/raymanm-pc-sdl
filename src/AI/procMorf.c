#include "AI.h"

#define AI_M_ucGetProcedureUltra(eProcedureId)   (a_stProcedureTable[eProcedureId].bUltraProcedureFlag)

#define AI_MAGNET_ON           1
#define AI_MAGNET_GROWING      2
#define AI_MAGNET_RECOVERING   3

#define AI_C_ACTION_CHANGE_COMPORT            8

#include "GAM/PlayAnim/PlayAnim.h"

#define AI_C_EM_ModeStoppingProgram  2

#define AI_C_VALID_GET  1
#include "AI/DsgMem.h"

#include "MOR/MOR.h"

#define C_Pad_DefaultXMinCalibration -50
#define C_Pad_DefaultXMaxCalibration 50
#define C_Pad_DefaultYMinCalibration -50
#define C_Pad_DefaultYMaxCalibration 50

/* 0x004FF630 */
tdstNodeInterpret* fn_p_stPrepareMorph(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stValue[5];
    tdeProcedureId eProcedureId;
    float xEnd;
    float xStart;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    short xEndIndexInObjectTable;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[0]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[1]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[2]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[3]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[4]);

    xEndIndexInObjectTable = stValue[1].uParam.wValue;

    xStart = 0.0f;
    xEnd = 1.0f;

    if (MOR_fn_xPrepareMorph(p_SuperObjPerso, stValue[0].uParam.wValue, &xEndIndexInObjectTable, 1, stValue[2].uParam.lValue, &xStart, &xEnd, stValue[3].uParam.cValue, stValue[4].uParam.wValue) == -1)
    {
        Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, E_uwAIWarningScriptError, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucNeverStopForDebug, "Morphing requires two objects with the same number of points"); Erm_M_ClearLastError(C_ucErmDefaultChannel);
    }

    return p_stTree;
}

/* 0x004FF720 */
tdstNodeInterpret* fn_p_stPrepareMorphMT(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    short xStartIndexInObjectTable;
    int iNbMillisecond;
    unsigned char ucMorphType;
    short xChannelIndex;
    short axEndIndexInObjectTable[10];
    float axStart[10];
    float axEnd[10];
    tdstGetSetParam stValue[4];
    tdstGetSetParam stParam;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    unsigned char iMaxArraySize;
    tdeProcedureId eProcedureId;
    short i;
    AI_tdstMind* p_stMind;
    unsigned char ucArrayId_EndObject;
    unsigned char ucArrayId_Ratios;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[0]);

    M_vEvalNextVarId(p_stMind, ucArrayId_EndObject);
    M_vEvalNextVarId(p_stMind, ucArrayId_Ratios);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[1]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[2]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[3]);

    xStartIndexInObjectTable = stValue[0].uParam.wValue;
    iNbMillisecond = stValue[1].uParam.lValue;
    ucMorphType = stValue[2].uParam.ucValue;
    xChannelIndex = stValue[3].uParam.wValue;

    iMaxArraySize = (unsigned char)(((tdstArray *)((char *)p_stMind->p_stDsgMem->p_cDsgMemBuffer + p_stMind->p_stDsgMem->p_p_stDsgVar[0]->p_stDsgVarInfo[ucArrayId_EndObject].ulOffsetInDsgMem))->ucMaxSize);

    if (iMaxArraySize > 10)
    {
        iMaxArraySize = 10;
    }

    for (i = 0; i < iMaxArraySize; i++)
    {
        ((float *)axStart)[i] = 0.0f;

        if (fn_ucGetDsgVar(ucArrayId_EndObject, i, p_stMind, &stParam) == 1)
        {
            ((short *)axEndIndexInObjectTable)[i] = stParam.uParam.wValue;
        }

        if (fn_ucGetDsgVar(ucArrayId_Ratios, i, p_stMind, &stParam) == 1)
        {
            ((float *)axEnd)[i] = (double)0.01f * stParam.uParam.lValue;
        }
    }

    if (MOR_fn_xPrepareMorph(p_SuperObjPerso, xStartIndexInObjectTable, &axEndIndexInObjectTable[0], iMaxArraySize, iNbMillisecond, &axStart[0], &axEnd[0], ucMorphType, xChannelIndex) == -1)
    {
        Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, E_uwAIWarningScriptError, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucNeverStopForDebug, "Multi target Morphing failed"); Erm_M_ClearLastError(C_ucErmDefaultChannel);
    }

    return p_stTree;
}

/* 0x004FF950 */
tdstNodeInterpret *fn_p_stStopMorph(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcId = M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam    stParam;
    HIE_tdstSuperObject  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);
    M_EvalNextParameter(&stParam);
    MOR_fn_xStopMorph(p_SuperObjPerso, (ACP_tdxIndex)M_GetSetParam_lModuleValue(&stParam));
    return p_stTree;
}

/* 0x004FF9A0 */
tdstNodeInterpret *fn_p_stIsMorphing(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *p_lValue)
{
    enum tdeCondId_      eCondId = M_eCondIdInterpret(p_stTree - 1);
    HIE_tdstSuperObject *hNewSuperObjPerso;
    tdstGetSetParam   stValue;

    fn_vGetUltraOperatorPerso(
        fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stValue);
    *p_lValue = (long)MOR_fn_bIsChannelMorphed(
                           p_SuperObjPerso, M_GetSetParam_lValue(&stValue));

    return p_stTree;
}

/* 0x004FFA00 */
tdstNodeInterpret *fn_p_stMorphing(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
    enum tdeProcedureId_  eProcId = M_eProcedureIdInterpret(p_stTree-1);
    tdstGetSetParam       stValue[4];
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    long                  xStartIndexInObjectTable, xChannelIndex;
    ACP_tdxIndex          xEndIndexInObjectTable;
    MTH_tdxReal           xRatio;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[0]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[1]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[2]);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[3]);
    xStartIndexInObjectTable = M_GetSetParam_lValue(&stValue[0]) - 1;
    xEndIndexInObjectTable   = M_GetSetParam_lValue(&stValue[1]);
    xRatio                   = M_GetSetParam_lValue(&stValue[2]);
    xChannelIndex            = M_GetSetParam_lModuleValue(&stValue[3]);

    xEndIndexInObjectTable = xEndIndexInObjectTable - 1;
    xRatio = xRatio * (float)(1.0f / 100.0f);
    if (!PLA_bCheckDistForMorph(p_SuperObjPerso))
        MOR_fn_xStopMorph(p_SuperObjPerso, xChannelIndex);

    if (MOR_fn_xMorphing(p_SuperObjPerso, xStartIndexInObjectTable, &xEndIndexInObjectTable,
                         1, &xRatio, xChannelIndex, 2) == -1)
    {
        M_AIWarningErrorAndNeverStopForDebug(E_uwAIWarningScriptError, C_ucErmOpenInfoWindow,
                                             "Morphing requires two objects with the same number of points");
    }
    return p_stTree;
}

/* 0x004FFAF0 */
tdstNodeInterpret* fn_p_stMorphingMT(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    short xStartIndexInObjectTable;
    short axEndIndexInObjectTable[10];
    float axRatio[10];
    short xChannelIndex;
    tdstGetSetParam stValue[2];
    unsigned char ucArrayId1;
    unsigned char ucArrayId2;
    unsigned char iMaxArraySize;
    unsigned char i;
    AI_tdstMind* p_stMind1;
    AI_tdstMind* p_stMind2;
    tdstGetSetParam stParam;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    tdeProcedureId eProcedureId;

    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[0]);
    M_vEvalNextVarId(p_stMind1, ucArrayId1);
    M_vEvalNextVarId(p_stMind2, ucArrayId2);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue[1]);
    xStartIndexInObjectTable = (short)(stValue[0].uParam.lValue - 1);
    xChannelIndex = stValue[1].uParam.wValue;
    iMaxArraySize = (unsigned char)(((tdstArray *)((char *)p_stMind1->p_stDsgMem->p_cDsgMemBuffer + p_stMind1->p_stDsgMem->p_p_stDsgVar[0]->p_stDsgVarInfo[ucArrayId1].ulOffsetInDsgMem))->ucMaxSize);
    if (iMaxArraySize > 10)
        iMaxArraySize = 10;

    for (i = 0; i < iMaxArraySize; i++)
    {
        if (fn_ucGetDsgVar(ucArrayId1, i, p_stMind1, &stParam) == 1)
            axEndIndexInObjectTable[i] = (short)(stParam.uParam.lValue - 1);
        if (fn_ucGetDsgVar(ucArrayId2, i, p_stMind2, &stParam) == 1)
            axRatio[i] = (double)0.01f * stParam.uParam.lValue;
    }
    if (MOR_fn_xMorphing(p_SuperObjPerso, xStartIndexInObjectTable, &axEndIndexInObjectTable[0], iMaxArraySize, &axRatio[0], xChannelIndex, 2) == -1)
    {
        Erm_M_UpdateLastError(AI, C_ucErmDefaultChannel, E_uwAIWarningScriptError, C_lErmNoDebugData, C_ucErmOpenInfoWindow, C_ucNeverStopForDebug, "Morphing requires objects with the same number of points"); Erm_M_ClearLastError(C_ucErmDefaultChannel);
    }
    return p_stTree;
}
