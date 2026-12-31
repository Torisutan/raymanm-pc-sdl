#include <SDL3/SDL_stdinc.h>
#include "FIL/Specif/PC_ByteOrder.h"
#include "GAM/Edition.h"
#include "TMR/Specif/SDL_Timer.h"
#include "AI/GSParam.h"
#include "GAM/GamSave2.h"
#include "GAM/Specif/PC_Basic.h"
#include "MMG/CpaMmg.h"
#include "AI/AITools.h"
#include "FIL/Specif/PC_Directory.h"
#include "GAM/GamOpt.h"
#include "FIL/Specif/PC_File.h"
#include "FIL/Specif/PC_Path.h"
#include <stdio.h>
#include <string.h>

FIL_tdxHandleToFileNameList SAV2_g_hExistSaveOnDisk = NULL;
unsigned char SAV2_ExitCode = 0;
unsigned char g_ucSAV2ModuleId = 0xFF;
unsigned char SAV2_g_ulSizeByType[7];
SAV2_tdstList SAV2_g_stList;

/* 0x00440610 */
void SAV2_fn_vFirstInit(void)
{
    if (g_ucSAV2ModuleId == C_ucModuleNotInitialized)
        g_ucSAV2ModuleId = Erm_fn_ucInitErrMsg();
    Mmg_fn_v_InitMmg(g_ucSAV2ModuleId, 1, 100000);
    Mmg_M_InitSpecificBlock(SAV2, 0, 0x20000, 100000, C_uwAllocSize, 12);
    LST2_M_DynamicInitAnchor(&SAV2_g_stList.SAV2_ListAnchor);
    SAV2_g_ulSizeByType[1] = 1;
    SAV2_g_ulSizeByType[2] = 2;
    SAV2_g_ulSizeByType[3] = 4;
    SAV2_g_ulSizeByType[4] = 4;
    SAV2_g_ulSizeByType[5] = sizeof(MTH3D_tdstVector *);
    SAV2_g_ulSizeByType[6] = sizeof(char *);
}

/* 0x004406A0 */
void* SAV2_fn_p_vMalloc(unsigned int ulSize)
{
    void* p_vPtr;

    Mmg_fn_v_SetModeAlloc(g_ucSAV2ModuleId, 0, 0);
    p_vPtr = fn_p_vGenAlloc(ulSize, 0);
    if (p_vPtr != NULL)
        memset(p_vPtr, 0, ulSize);
    return p_vPtr;
}

/* 0x004406E0 */
void SAV2_fn_vFree(void *p_vData)
{
    if (p_vData != NULL)
    {
        Mmg_fn_v_SetModeAlloc(g_ucSAV2ModuleId, 0, 0);
        fn_vGenFree(p_vData, 0);
    }
}

/* 0x00440710 */
void SAV2_fn_vFindGoodTypeAndOptionsFromString(char* p_szElementOptions, SAV2_tdeDataType* p_ucType, unsigned char* p_bStatic, unsigned char* p_bSave)
{
    *p_ucType = SAV2_eU8;
    *p_bStatic = 0;
    *p_bSave = 0;

    if ((strchr(p_szElementOptions, 'S') != NULL) || (strchr(p_szElementOptions, 's') != NULL))
        *p_bStatic = 1;
    else if ((strchr(p_szElementOptions, 'D') != NULL) || (strchr(p_szElementOptions, 'd') != NULL))
        *p_bStatic = 0;

    if ((strchr(p_szElementOptions, 'O') != NULL) || (strchr(p_szElementOptions, 'o') != NULL))
        *p_bSave = 1;
    else if ((strchr(p_szElementOptions, 'N') != NULL) || (strchr(p_szElementOptions, 'n') != NULL))
        *p_bSave = 0;

    if ((strchr(p_szElementOptions, 'C') != NULL) || (strchr(p_szElementOptions, 'c') != NULL))
        *p_ucType = SAV2_eU8;
    else if ((strchr(p_szElementOptions, 'W') != NULL) || (strchr(p_szElementOptions, 'w') != NULL))
        *p_ucType = SAV2_eU16;
    else if ((strchr(p_szElementOptions, 'L') != NULL) || (strchr(p_szElementOptions, 'l') != NULL))
        *p_ucType = SAV2_eU32;
    else if ((strchr(p_szElementOptions, 'F') != NULL) || (strchr(p_szElementOptions, 'f') != NULL))
        *p_ucType = SAV2_eFloat;
    else if ((strchr(p_szElementOptions, 'V') != NULL) || (strchr(p_szElementOptions, 'v') != NULL))
        *p_ucType = SAV2_eVector;
    else if ((strchr(p_szElementOptions, 'T') != NULL) || (strchr(p_szElementOptions, 't') != NULL))
        *p_ucType = SAV2_eString;
}

/* 0x004408B0 */
void SAV2_fn_vSetDataInformation(SAV2_tdstElement *p_stElement, unsigned char bStatic, unsigned char bSave, unsigned char ucType)
{
    p_stElement->ucDataInformation = (unsigned char)((bStatic * 0x10) | (bSave * 0x30) | ucType);
}

/* 0x004408D0 */
unsigned char SAV2_fn_ucIsToSave(SAV2_tdstElement *p_stElement)
{
    return (unsigned char)(p_stElement->ucDataInformation & 0x20);
}

/* 0x004409D0 */
void SAV2_fn_vFreeAnElement(SAV2_tdstElement* p_stElement)
{
    unsigned int ulIndex;

    if (p_stElement->hNextBrotherDyn != NULL)
        p_stElement->hNextBrotherDyn->hPrevBrotherDyn = p_stElement->hPrevBrotherDyn;
    if (p_stElement->hPrevBrotherDyn != NULL)
        p_stElement->hPrevBrotherDyn->hNextBrotherDyn = p_stElement->hNextBrotherDyn;
    if (p_stElement->hFatherDyn != NULL)
    {
        p_stElement->hFatherDyn->lNumberOfElementsDyn--;
        if (p_stElement->hFatherDyn->hFirstElementDyn == p_stElement)
            p_stElement->hFatherDyn->hFirstElementDyn = p_stElement->hNextBrotherDyn;
        if (p_stElement->hFatherDyn->hLastElementDyn == p_stElement)
            p_stElement->hFatherDyn->hLastElementDyn = p_stElement->hPrevBrotherDyn;
    }
    p_stElement->hNextBrotherDyn = NULL;
    p_stElement->hPrevBrotherDyn = NULL;
    p_stElement->hFatherDyn = NULL;

    if (p_stElement->ucNumberOfData != 1)
    {
        if ((p_stElement->ucDataInformation & 0xF) == SAV2_eVector)
        {
            for (ulIndex = 0; ulIndex < p_stElement->ucNumberOfData; ulIndex++)
                SAV2_fn_vFree(((void **)p_stElement->uData.p_vArray)[ulIndex]);
        }
        else if ((p_stElement->ucDataInformation & 0xF) == SAV2_eString)
        {
            for (ulIndex = 0; ulIndex < p_stElement->ucNumberOfData; ulIndex++)
                SAV2_fn_vFree(((void **)p_stElement->uData.p_vArray)[ulIndex]);
        }
        SAV2_fn_vFree(p_stElement->uData.p_vArray);
    }
    else
    {
        if ((p_stElement->ucDataInformation & 0xF) == SAV2_eVector)
            SAV2_fn_vFree(p_stElement->uData.p_stVector);
        else if ((p_stElement->ucDataInformation & 0xF) == SAV2_eString)
            SAV2_fn_vFree(p_stElement->uData.p_szString);
    }
    SAV2_fn_vFree(p_stElement->p_szElementName);
    SAV2_fn_vFree(p_stElement);
}

/* 0x00440970 */
SAV2_tdstElement *SAV2_fn_p_stCreateElement(char *p_szElementName, unsigned char bStatic, unsigned char bSave, unsigned char ucType)
{
    SAV2_tdstElement *p_stElement;

    p_stElement = (SAV2_tdstElement *)SAV2_fn_p_vMalloc(sizeof(SAV2_tdstElement));
    p_stElement->p_szElementName = (char *)SAV2_fn_p_vMalloc(strlen(p_szElementName) + 1);
    strcpy(p_stElement->p_szElementName, p_szElementName);
    p_stElement->uData.p_vArray = 0;
    SAV2_fn_vSetDataInformation(p_stElement, bStatic, bSave, ucType);
    return p_stElement;
}

/* 0x00440AC0 */
SAV2_tdstElement* SAV2_fn_p_stFindElementByName(char* p_szElementName)
{
    SAV2_tdstElement* p_stElement;

    for (p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn; p_stElement != NULL; p_stElement = p_stElement->hNextBrotherDyn)
    {
        if (SDL_strcasecmp(p_stElement->p_szElementName, p_szElementName) == 0)
            return p_stElement;
    }

    return NULL;
}

/* 0x004408E0 */
SAV2_tdeDataType SAV2_fn_eGiveElementTypeFromAIType(tdeVariableType _eIAType)
{
    SAV2_tdeDataType eDataType = 0;

    if ((_eIAType == E_vt_Boolean) || (_eIAType == E_vt__128To127) || (_eIAType == E_vt_0To255))
        eDataType = SAV2_eU8;
    else if ((_eIAType == E_vt__32768To32767) || (_eIAType == E_vt_0To65535))
        eDataType = SAV2_eU16;
    else if ((_eIAType == E_vt_Integer) || (_eIAType == 7))
        eDataType = SAV2_eU32;
    else if (_eIAType == E_vt_Float)
        eDataType = SAV2_eFloat;
    else if (_eIAType == E_vt_Vector)
        eDataType = SAV2_eVector;
    else if ((_eIAType == 9) || (_eIAType == E_vt_Text))
        eDataType = SAV2_eString;

    return eDataType;
}

/* 0x00440950 */
unsigned char SAV2_fn_ucIsTypeCompatible(SAV2_tdeDataType eType, tdeVariableType _eIAType)
{
    unsigned char bOk = 0;

    if (eType == SAV2_fn_eGiveElementTypeFromAIType(_eIAType))
        bOk = 1;
    return bOk;
}

/* 0x00440B00 */
unsigned char SAV2_fn_bIsExist(char* p_szElementName)
{
    return (SAV2_fn_p_stFindElementByName(p_szElementName) != NULL) ? 1 : 0;
}

/* 0x00440B20 */
void SAV2_fn_vDeclareAField(char* p_szElementName, int ucType, unsigned int ulNumberOfElement, unsigned char bStatic, unsigned char bSave)
{
    SAV2_tdstElement* p_stElement;

    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement != NULL)
        SAV2_fn_vFreeAnElement(p_stElement);

    p_stElement = SAV2_fn_p_stCreateElement(p_szElementName, bStatic, bSave, ucType);
    p_stElement->ucNumberOfData = (unsigned char)ulNumberOfElement;
    if (ulNumberOfElement != 1)
        p_stElement->uData.p_vArray = SAV2_fn_p_vMalloc(SAV2_g_ulSizeByType[ucType] * ulNumberOfElement);

    if (p_stElement->hNextBrotherDyn != NULL)
        p_stElement->hNextBrotherDyn->hPrevBrotherDyn = p_stElement->hPrevBrotherDyn;
    if (p_stElement->hPrevBrotherDyn != NULL)
        p_stElement->hPrevBrotherDyn->hNextBrotherDyn = p_stElement->hNextBrotherDyn;
    if (p_stElement->hFatherDyn != NULL)
    {
        p_stElement->hFatherDyn->lNumberOfElementsDyn--;
        if (p_stElement->hFatherDyn->hFirstElementDyn == p_stElement)
            p_stElement->hFatherDyn->hFirstElementDyn = p_stElement->hNextBrotherDyn;
        if (p_stElement->hFatherDyn->hLastElementDyn == p_stElement)
            p_stElement->hFatherDyn->hLastElementDyn = p_stElement->hPrevBrotherDyn;
    }
    p_stElement->hNextBrotherDyn = NULL;
    p_stElement->hPrevBrotherDyn = NULL;
    p_stElement->hFatherDyn = NULL;

    p_stElement->hNextBrotherDyn = NULL;
    p_stElement->hPrevBrotherDyn = SAV2_g_stList.SAV2_ListAnchor.hLastElementDyn;
    p_stElement->hFatherDyn = &SAV2_g_stList.SAV2_ListAnchor;
    if (SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn == NULL)
        SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn = p_stElement;
    else
        SAV2_g_stList.SAV2_ListAnchor.hLastElementDyn->hNextBrotherDyn = p_stElement;
    SAV2_g_stList.SAV2_ListAnchor.hLastElementDyn = p_stElement;
    SAV2_g_stList.SAV2_ListAnchor.lNumberOfElementsDyn++;
}

/* 0x00440C20 */
void SAV2_fn_vDeleteAField(char* p_szElementName)
{
    struct SAV2_tdstElement_* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement != NULL)
        SAV2_fn_vFreeAnElement(p_stElement);
}

/* 0x00440C40 */
void SAV2_fn_vDeleteAllPipeline(void)
{
    SAV2_tdstElement* p_stNextElement;
    SAV2_tdstElement* p_stElement;

    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn;
    p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    while (p_stElement != NULL)
    {
        SAV2_fn_vDeletePipelineElement(p_stElement->p_szElementName);
        p_stElement = p_stNextElement;
        p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    }
}

/* 0x00440C70 */
void SAV2_fn_vDeletePipelineElement(char* p_szElementName)
{
    SAV2_tdstElement* p_stElement;
    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if ((p_stElement != NULL) && ((p_stElement->ucDataInformation & 0x10) == 0))
        SAV2_fn_vFreeAnElement(p_stElement);
}

/* 0x00440CF0 */
void SAV2_fn_vDeleteAllList(void)
{
    SAV2_tdstElement* p_stNextElement;
    SAV2_tdstElement* p_stElement;
    memset(&SAV2_g_stList.stListHeader, 0, sizeof(SAV2_tdstHeader));
    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn; p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL; while (p_stElement != NULL)
    {
        SAV2_fn_vFreeAnElement(p_stElement);
        p_stElement = p_stNextElement; p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL; }
}

/* 0x00440CA0 */
void SAV2_fn_vDeleteSavedElements(void)
{
    SAV2_tdstElement* p_stNextElement;
    SAV2_tdstElement* p_stElement;

    p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn;
    p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    while (p_stElement != NULL)
    {
        if (SAV2_fn_ucIsToSave(p_stElement))
            SAV2_fn_vFreeAnElement(p_stElement);
        else
            printf("\nVar name: %s", p_stElement->p_szElementName);
        p_stElement = p_stNextElement;
        p_stNextElement = (p_stElement != NULL) ? p_stElement->hNextBrotherDyn : NULL;
    }
}

/* 0x00440D30 */
void SAV2_fn_vSetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam)
{
    char* p_szString;
    tdstGetSetParam* p_stParamAI = (tdstGetSetParam*)p_stParam;
    SAV2_tdstElement* p_stElement;

    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement == NULL)
        return;

    if (SAV2_fn_ucIsTypeCompatible((SAV2_tdeDataType)(p_stElement->ucDataInformation & 0x0F), p_stParamAI->eType))
    {
        if (ulElementNumber < p_stElement->ucNumberOfData)
        {
            if (p_stElement->ucNumberOfData == 1)
            {
                switch (p_stElement->ucDataInformation & 0x0F)
                {
                case SAV2_eU8:
                    p_stElement->uData.u8Data = p_stParamAI->uParam.ucValue;
                    break;
                case SAV2_eU16:
                    p_stElement->uData.u16Data = p_stParamAI->uParam.uwValue;
                    break;
                case SAV2_eU32:
                    p_stElement->uData.u32Data = p_stParamAI->uParam.ulValue;
                    break;
                case SAV2_eFloat:
                    p_stElement->uData.fFloat = p_stParamAI->uParam.xValue;
                    break;
                case SAV2_eVector:
                    if (p_stElement->uData.p_stVector != NULL) SAV2_fn_vFree(p_stElement->uData.p_stVector);
                    p_stElement->uData.p_stVector = (MTH3D_tdstVector*)SAV2_fn_p_vMalloc(sizeof(MTH3D_tdstVector));
                    *p_stElement->uData.p_stVector = *(MTH3D_tdstVector*)&p_stParamAI->uParam;
                    break;
                case SAV2_eString:
                    p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                    if (p_stElement->uData.p_szString != 0)
                        SAV2_fn_vFree(p_stElement->uData.p_szString);
                    p_stElement->uData.p_szString = (char *)SAV2_fn_p_vMalloc(strlen(p_szString) + 1);
                    strcpy(p_stElement->uData.p_szString, p_szString);

                    if (strstr(p_szElementName, "sg_names") || strstr(p_szElementName, "currentgamename"))
                    {
                        if (strchr(p_stElement->uData.p_szString, '\\') != NULL)
                            *strchr(p_stElement->uData.p_szString, '\\') = 0;
                    }
                    break;
                }
            }
            else
            {
                switch (p_stElement->ucDataInformation & 0x0F)
                {
                case SAV2_eU8:
                    ((unsigned char*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uParam.ucValue;
                    break;
                case SAV2_eU16:
                    ((unsigned short*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uParam.uwValue;
                    break;
                case SAV2_eU32:
                    ((unsigned int*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uParam.ulValue;
                    break;
                case SAV2_eFloat:
                    ((float*)p_stElement->uData.p_vArray)[ulElementNumber] = p_stParamAI->uParam.xValue;
                    break;
                case SAV2_eVector:
                    if (((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ulElementNumber] != NULL) SAV2_fn_vFree(((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ulElementNumber]);
                    ((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ulElementNumber] = (MTH3D_tdstVector*)SAV2_fn_p_vMalloc(sizeof(MTH3D_tdstVector));
                    *((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ulElementNumber] = *(MTH3D_tdstVector*)&p_stParamAI->uParam;
                    break;
                case SAV2_eString:
                    p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                    if (((char**)p_stElement->uData.p_vArray)[ulElementNumber] != NULL)
                        SAV2_fn_vFree(((char**)p_stElement->uData.p_vArray)[ulElementNumber]);
                    ((char**)p_stElement->uData.p_vArray)[ulElementNumber] = (char*)SAV2_fn_p_vMalloc(strlen(p_szString) + 1);
                    strcpy(((char**)p_stElement->uData.p_vArray)[ulElementNumber], p_szString);

                    if (strstr(p_szElementName, "sg_names") || strstr(p_szElementName, "currentgamename"))
                    {
                        if (strchr(((char**)p_stElement->uData.p_vArray)[ulElementNumber], '\\') != NULL)
                            *strchr(((char**)p_stElement->uData.p_vArray)[ulElementNumber], '\\') = 0;
                    }
                    break;
                }
            }
        }
    }
}

/* 0x00440FF0 */
void SAV2_fn_xGetAValueAtIndex(char* p_szElementName, unsigned int ulElementNumber, void* p_stParam)
{
    char *p_szString;
    SAV2_tdstElement *p_stElement;
    tdstGetSetParam *p_stParamAI = (tdstGetSetParam *)p_stParam;

    p_stElement = SAV2_fn_p_stFindElementByName(p_szElementName);
    if (p_stElement != NULL)
    {
        if (ulElementNumber < p_stElement->ucNumberOfData)
        {
            if (p_stElement->ucNumberOfData == 1)
            {
                switch (p_stElement->ucDataInformation & 0xF)
                {
                case SAV2_eU8:
                    p_stParamAI->uParam.ucValue = p_stElement->uData.u8Data;
                    p_stParamAI->eType = E_vt_0To255;
                    return;
                case SAV2_eU16:
                    p_stParamAI->uParam.uwValue = p_stElement->uData.u16Data;
                    p_stParamAI->eType = E_vt_0To65535;
                    return;
                case SAV2_eU32:
                    p_stParamAI->uParam.ulValue = p_stElement->uData.u32Data;
                    p_stParamAI->eType = E_vt_Integer;
                    return;
                case SAV2_eFloat:
                    p_stParamAI->uParam.xValue = p_stElement->uData.fFloat;
                    p_stParamAI->eType = E_vt_Float;
                    return;
                case SAV2_eVector:
                    p_stParamAI->uParam.stVectorValue = *p_stElement->uData.p_stVector;
                    p_stParamAI->eType = E_vt_Vector;
                    return;
                case SAV2_eString:
                    if (p_stParamAI->eType == E_vt_Text)
                    {
                        if (p_stElement->uData.p_szString != 0)
                        {
                            p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                            strcpy(p_szString, p_stElement->uData.p_szString);
                        }
                    }
                    break;
                default:
                    break;
                }
            }
            else
            {
                switch (p_stElement->ucDataInformation & 0xF)
                {
                case SAV2_eU8:
                    p_stParamAI->uParam.ucValue = ((unsigned char *)p_stElement->uData.p_vArray)[ulElementNumber];
                    p_stParamAI->eType = E_vt_0To255;
                    return;
                case SAV2_eU16:
                    p_stParamAI->uParam.uwValue = ((unsigned short *)p_stElement->uData.p_vArray)[ulElementNumber];
                    p_stParamAI->eType = E_vt_0To65535;
                    return;
                case SAV2_eU32:
                    p_stParamAI->uParam.ulValue = ((unsigned int *)p_stElement->uData.p_vArray)[ulElementNumber];
                    p_stParamAI->eType = E_vt_Integer;
                    return;
                case SAV2_eFloat:
                    p_stParamAI->uParam.xValue = ((float *)p_stElement->uData.p_vArray)[ulElementNumber];
                    p_stParamAI->eType = E_vt_Float;
                    return;
                case SAV2_eVector:
                    p_stParamAI->uParam.stVectorValue = *((MTH3D_tdstVector **)p_stElement->uData.p_vArray)[ulElementNumber];
                    p_stParamAI->eType = E_vt_Vector;
                    return;
                case SAV2_eString:
                    if (p_stParamAI->eType == E_vt_Text)
                    {
                        if (((char **)p_stElement->uData.p_vArray)[ulElementNumber] != NULL)
                        {
                            p_szString = fn_szGetStringFromTextOrStringParam(p_stParamAI);
                            strcpy(p_szString, ((char **)p_stElement->uData.p_vArray)[ulElementNumber]);
                        }
                    }
                    break;
                default:
                    break;
                }
            }
        }
    }
}

/* 0x004411C0 */
void SAV2_fn_vSetASingleValue(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_vSetAValueAtIndex(p_szElementName, 0, p_stParam);
}

/* 0x004411E0 */
void SAV2_fn_xGetASingleValue(char* p_szElementName, void* p_stParam)
{
    SAV2_fn_xGetAValueAtIndex(p_szElementName, 0, p_stParam);
}

/* 0x00441240 */
void SAV2_fn_vSetValueForSave(char* p_szElementName, void* p_stParam)
{

    SAV2_fn_vDeclareAField(p_szElementName, (unsigned char)SAV2_fn_eGiveElementTypeFromAIType(((tdstGetSetParam*)p_stParam)->eType), 1, 1, 1);
    SAV2_fn_vSetASingleValue(p_szElementName, p_stParam);
}

/* 0x00441200 */
void SAV2_fn_vSetValueInPipeline(char* p_szElementName, void* p_stParam)
{
    /* Arena (0x00443AC0) keeps the value when it has been read */
    SAV2_fn_vDeclareAField(p_szElementName, (unsigned char)SAV2_fn_eGiveElementTypeFromAIType(((tdstGetSetParam*)p_stParam)->eType), 1, GAM_g_eEdition == GAM_eRaymanArena, 0);
    SAV2_fn_vSetASingleValue(p_szElementName, p_stParam);
}

/* 0x00441280 */
unsigned char SAV2_fn_bSaveAllOnDisk(char* p_szSaveName)
{
    char szPath[260];
    TMR_tdstDateTime stTime;
    SAV2_tdstElement* p_stElement;
    unsigned char ucTempU8;
    unsigned char ucElementNumber;
    FILE* hFile;

    sprintf(szPath, "%s\\%s.sav", fn_szGetSaveDataPath(), p_szSaveName);
    TMR_fn_vGetLocalTime(&stTime);
    if (strlen(p_szSaveName) < 10)
    {
        FIL_fn_bValidatePath(szPath);
        hFile = FIL_fn_p_stOpenFile(szPath, "wb");
        if (hFile != NULL)
        {
            strcpy(SAV2_g_stList.stListHeader.szSaveName, p_szSaveName);
            SAV2_g_stList.stListHeader.ulDate = (stTime.lYear * 12 + stTime.lMonth) * 31 + stTime.lDay;
            SAV2_g_stList.stListHeader.ulTime = ((stTime.lHour * 60 + stTime.lMinute) * 60 + stTime.lSecond) * 1000 + stTime.lMillisecond;
            fwrite(SAV2_g_stList.stListHeader.szSaveName, 1, sizeof(SAV2_g_stList.stListHeader.szSaveName), hFile);
            FIL_fn_vWriteNumbers(&SAV2_g_stList.stListHeader.ulDate, 4, 2, hFile);
            FIL_fn_vWriteNumbers(&g_stGameOptions, 4, sizeof(tdstGameOptions) / 4, hFile);

            for (p_stElement = SAV2_g_stList.SAV2_ListAnchor.hFirstElementDyn; p_stElement != NULL; p_stElement = p_stElement->hNextBrotherDyn)
            {
                if (p_stElement->ucDataInformation & 0x20)
                {
                    ucElementNumber = (unsigned char)(strlen(p_stElement->p_szElementName) + 1);
                    fwrite(&ucElementNumber, 1, 1, hFile);
                    fwrite(p_stElement->p_szElementName, ucElementNumber, 1, hFile);
                    fwrite(&p_stElement->ucDataInformation, 1, 1, hFile);
                    fwrite(&p_stElement->ucNumberOfData, 1, 1, hFile);
            if (p_stElement->ucNumberOfData == 1)
            {
                switch (p_stElement->ucDataInformation & 0x0F)
                {
                case SAV2_eU8:
                    fwrite(&p_stElement->uData.u8Data, 1, 1, hFile);
                    break;
                case SAV2_eU16:
                    FIL_fn_vWriteNumbers(&p_stElement->uData.u16Data, 2, 1, hFile);
                    break;
                case SAV2_eU32:
                    FIL_fn_vWriteNumbers(&p_stElement->uData.u32Data, 4, 1, hFile);
                    break;
                case SAV2_eFloat:
                    FIL_fn_vWriteNumbers(&p_stElement->uData.fFloat, 4, 1, hFile);
                    break;
                case SAV2_eVector:
                    FIL_fn_vWriteNumbers(p_stElement->uData.p_stVector, 4, 3, hFile);
                    break;
                case SAV2_eString:
                    ucElementNumber = (unsigned char)(strlen(p_stElement->uData.p_szString) + 1);
                    fwrite(&ucElementNumber, 1, 1, hFile);
                    fwrite(p_stElement->uData.p_szString, ucElementNumber, 1, hFile);
                    break;
                }
            }
            else
            {
                switch (p_stElement->ucDataInformation & 0x0F)
                {
                case SAV2_eU8:
                    fwrite(p_stElement->uData.p_vArray, 1, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eU16:
                    FIL_fn_vWriteNumbers(p_stElement->uData.p_vArray, 2, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eU32:
                    FIL_fn_vWriteNumbers(p_stElement->uData.p_vArray, 4, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eFloat:
                    FIL_fn_vWriteNumbers(p_stElement->uData.p_vArray, 4, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eVector:
                    for (ucTempU8 = 0; ucTempU8 < p_stElement->ucNumberOfData; ucTempU8++)
                    {
                        FIL_fn_vWriteNumbers(((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ucTempU8], 4, 3, hFile);
                    }
                    break;
                case SAV2_eString:
                    for (ucTempU8 = 0; ucTempU8 < p_stElement->ucNumberOfData; ucTempU8++)
                    {
                        ucElementNumber = (unsigned char)(strlen(((char**)p_stElement->uData.p_vArray)[ucTempU8]) + 1);
                        fwrite(&ucElementNumber, 1, 1, hFile);
                        fwrite(((char**)p_stElement->uData.p_vArray)[ucTempU8], ucElementNumber, 1, hFile);
                    }
                    break;
                }
            }
                }
            }

            ucElementNumber = 0;
            fwrite(&ucElementNumber, 1, 1, hFile);
            fclose(hFile);
            SAV2_ExitCode = 1;
            return 1;
        }
    }

    SAV2_ExitCode = 0;
    return 0;
}

/* 0x00441660 */
unsigned char SAV2_fn_bReadHeader(char* p_szSaveName, SAV2_tdstHeader* p_stHeader)
{
    char szPath[260];
    FILE* hFile;

    sprintf(szPath, "%s\\%s.sav", fn_szGetSaveDataPath(), p_szSaveName);
    hFile = FIL_fn_p_stOpenFile(szPath, "rb");
    if (hFile != NULL)
    {
        fread(p_stHeader->szSaveName, 1, sizeof(p_stHeader->szSaveName), hFile);
        FIL_fn_ulReadNumbers(&p_stHeader->ulDate, 4, 2, hFile);
        fclose(hFile);
        return 1;
    }

    return 0;
}

/* 0x004416D0 */
unsigned char SAV2_fn_bReadAllFromDisk(char* p_szSaveName)
{
    char szPath[260];
    char szElementName[256];
    unsigned char ucElementNumber;
    unsigned char ucDataInformation;
    unsigned char ucTempU8;
    SAV2_tdstElement* p_stElement;
    FILE* hFile;

    ucElementNumber = 0;
    ucDataInformation = 0;
    ucTempU8 = 0;
    sprintf(szPath, "%s\\%s.sav", fn_szGetSaveDataPath(), p_szSaveName);
    hFile = FIL_fn_p_stOpenFile(szPath, "rb");
    if (hFile != NULL)
    {
        SAV2_fn_vDeleteSavedElements();
        fread(SAV2_g_stList.stListHeader.szSaveName, 1, sizeof(SAV2_g_stList.stListHeader.szSaveName), hFile);
        FIL_fn_ulReadNumbers(&SAV2_g_stList.stListHeader.ulDate, 4, 2, hFile);
        FIL_fn_ulReadNumbers(&g_stGameOptions, 4, sizeof(tdstGameOptions) / 4, hFile);
        fread(&ucElementNumber, 1, 1, hFile);
        while (ucElementNumber != 0)
        {
            fread(szElementName, ucElementNumber, 1, hFile);
            fread(&ucDataInformation, 1, 1, hFile);
            fread(&ucTempU8, 1, 1, hFile);
            SAV2_fn_vDeclareAField(szElementName, ucDataInformation & 0x0F, ucTempU8, 1, 1);
            p_stElement = SAV2_fn_p_stFindElementByName(szElementName);
            if (p_stElement->ucNumberOfData == 1)
            {
                switch (p_stElement->ucDataInformation & 0x0F)
                {
                case SAV2_eU8:
                    fread(&p_stElement->uData.u8Data, 1, 1, hFile);
                    break;
                case SAV2_eU16:
                    FIL_fn_ulReadNumbers(&p_stElement->uData.u16Data, 2, 1, hFile);
                    break;
                case SAV2_eU32:
                    FIL_fn_ulReadNumbers(&p_stElement->uData.u32Data, 4, 1, hFile);
                    break;
                case SAV2_eFloat:
                    FIL_fn_ulReadNumbers(&p_stElement->uData.fFloat, 4, 1, hFile);
                    break;
                case SAV2_eVector:
                    p_stElement->uData.p_stVector = (MTH3D_tdstVector*)SAV2_fn_p_vMalloc(sizeof(MTH3D_tdstVector));
                    FIL_fn_ulReadNumbers(p_stElement->uData.p_stVector, 4, 3, hFile);
                    break;
                case SAV2_eString:
                    fread(&ucElementNumber, 1, 1, hFile);
                    p_stElement->uData.p_szString = (char *)SAV2_fn_p_vMalloc(ucElementNumber);
                    fread(p_stElement->uData.p_szString, ucElementNumber, 1, hFile);
                    break;
                }
            }
            else
            {
                switch (p_stElement->ucDataInformation & 0x0F)
                {
                case SAV2_eU8:
                    fread(p_stElement->uData.p_vArray, 1, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eU16:
                    FIL_fn_ulReadNumbers(p_stElement->uData.p_vArray, 2, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eU32:
                    FIL_fn_ulReadNumbers(p_stElement->uData.p_vArray, 4, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eFloat:
                    FIL_fn_ulReadNumbers(p_stElement->uData.p_vArray, 4, p_stElement->ucNumberOfData, hFile);
                    break;
                case SAV2_eVector:
                    for (ucTempU8 = 0; ucTempU8 < p_stElement->ucNumberOfData; ucTempU8++)
                    {
                        ((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ucTempU8] = (MTH3D_tdstVector*)SAV2_fn_p_vMalloc(sizeof(MTH3D_tdstVector));
                        FIL_fn_ulReadNumbers(((MTH3D_tdstVector**)p_stElement->uData.p_vArray)[ucTempU8], 4, 3, hFile);
                    }
                    break;
                case SAV2_eString:
                    for (ucTempU8 = 0; ucTempU8 < p_stElement->ucNumberOfData; ucTempU8++)
                    {
                        fread(&ucElementNumber, 1, 1, hFile);
                        ((char**)p_stElement->uData.p_vArray)[ucTempU8] = (char*)SAV2_fn_p_vMalloc(ucElementNumber);
                        fread(((char**)p_stElement->uData.p_vArray)[ucTempU8], ucElementNumber, 1, hFile);
                    }
                    break;
                }
            }

            fread(&ucElementNumber, 1, 1, hFile);
        }
        fclose(hFile);
        SAV2_ExitCode = 1;
        return 1;
    }

    SAV2_ExitCode = 0;
    return 0;
}

/* 0x00441A30 */
unsigned char SAV2_fn_bRemoveSaveFromDisk(char* p_szSaveName)
{
    char szPath[260];

    sprintf(szPath, "%s\\%s.sav", fn_szGetSaveDataPath(), p_szSaveName);
    if (FIL_fn_bRemoveFile(szPath))
    {
        SAV2_ExitCode = 1;
        return 1;
    }

    SAV2_ExitCode = 0;
    return 0;
}

/* 0x00441A90 */
void SAV2_fn_vCloseSearchOfSaves(void)
{
    if (SAV2_g_hExistSaveOnDisk != NULL)
        FIL_fn_vDestroySearchedFile(SAV2_g_hExistSaveOnDisk);
    SAV2_g_hExistSaveOnDisk = NULL;
}

/* 0x00441AB0 */
unsigned char SAV2_fn_bActualizeExistingSave(void)
{
    char szPath[260];
    FIL_tdxHandleToFileNameListElement hElement;
    int i;

    if (SAV2_g_hExistSaveOnDisk != NULL)
        FIL_fn_vDestroySearchedFile(SAV2_g_hExistSaveOnDisk);

    sprintf(szPath, "%s\\*.sav", fn_szGetSaveDataPath());
    SAV2_g_hExistSaveOnDisk = FIL_fn_hSearchFile(szPath, 0);
    LST2_M_DynamicForEachElementOf(&SAV2_g_hExistSaveOnDisk->hFileNameListAnchor, hElement, i)
    {
        *strrchr(hElement->szFileName, '.') = 0;
    }

    return 1;
}

/* 0x00441B20 */
unsigned char SAV2_fn_ucGetNumberOfExistingSave(void)
{
    if (SAV2_g_hExistSaveOnDisk)
    {
        return FIL_fn_ulGetNumberOfFiles((FIL_tdstFileNameList*)SAV2_g_hExistSaveOnDisk);
    }
    return 0;
}

/* 0x00441B40 */
char* SAV2_fn_p_szGetSaveNameOfSaveNumber(unsigned char ucNumber)
{
    FIL_tdxHandleToFileNameListElement hElement;
    unsigned int i;

    if (ucNumber < SAV2_fn_ucGetNumberOfExistingSave())
    {
        LST2_M_DynamicGetElementNumber(&SAV2_g_hExistSaveOnDisk->hFileNameListAnchor, hElement, ucNumber, i);
        return hElement->szFileName;
    }

    return NULL;
}

/* 0x00441B70 */
int SAV2_LastError(void)
{
    return !SAV2_ExitCode;
}

extern unsigned char g_ucFONModuleId;
/* 0x00441B80 */
void FON_fn_vFirstInit(void)
{
    if (g_ucFONModuleId == 0xFF)
        g_ucFONModuleId = Erm_fn_ucInitErrMsg();
}

/* 0x00441BA0 */
void GAM_fn_vInitLoadingLevelProperties(void)
{
    GAM_g_a_stLoadingLevel_Properties[0].uwMaskValue = 1;
    strcpy(GAM_g_a_stLoadingLevel_Properties[0].szScriptTag, "S");
    GAM_g_a_stLoadingLevel_Properties[1].uwMaskValue = 2;
    strcpy(GAM_g_a_stLoadingLevel_Properties[1].szScriptTag, "M");
}
