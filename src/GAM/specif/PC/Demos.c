#include "FIL/Specif/PC_ByteOrder.h"
#include "FIL/Specif/PC_Path.h"
#include "GAM/PlayAnim.h"
#include "GAM/MainChar.h"
#include "SPO/HieExt.h"
#include "AGO/AGO.h"
#include "FON/fontext.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/SOL.h"
#include "GAM/GameITF.h"
#include "GAM/Specif/PC/Demos.h"
#include "GLI/Specif/PC_TextureFormat.h"
#include "IPT/IPT_Anal.h"
#include "IPT/IPT_Main.h"
#include "Mat/MatPriv.h"
#include "TXT/DisplayText.h"

char *gp_DEMO_AllocatedMemory = NULL;
char *gp_DEMO_CurrentPosInMemory = NULL;
unsigned int g_ulDEMO_StartDEMO_EngineTimerCount;
int g_iNbFramesToWaitBeforePlaying = 0;
unsigned short g_DEMO_KeybTest = 0;
unsigned short g_DEMO_AutoPlay = 0;
int g_bTestInputDuringDemo = 0;
char g_szMapNameToLoadWhenDemoFinished[20];

LST2_M_StaticAnchorDeclaration(DEMO_tdxHandleToDemoSOElement) *g_hDemoSOList = NULL;

#include "GAM/Family.h"
extern int g_bAnimConstantSpeed;
char *g_aRemindedMoveModule[20];
int g_iNbMoveModule = 0;
int gl_DEMO_ConstantSpeed = 0;
unsigned int gl_DEMO_NumberOfFrames = 0;
unsigned int gl_DEMO_CurrentFrame = 0;
unsigned int g_ulDEMO_ElapsedDemoTimerCount = 0;
extern void DEMO_fn_vStopKeybTest(void);
tdstDemoSOList *DEMO_p_stFindSO(HIE_tdstSuperObject *hSO);
#include "GLI/watrplan.h"
#include "SND/SND.h"
#include "SCT/SectExt.h"
#include "SND/sndbank.h"
#include <stdio.h>
#include <string.h>
static __inline float fn_fUncompressNumber(short sValue);

/* 0x00438D40 */
static __inline short fn_sCompressNumber(float xValue)
{
    char szBuffer[80];
    unsigned int ulValue;
    unsigned int sign_bit;
    int expf;
    unsigned int mantissa;
    short sValue;

    ulValue = *(unsigned int *)&xValue;
    sign_bit = ulValue & 0x80000000;
    mantissa = ulValue & 0x7FFFFF;
    expf = (ulValue >> 23) & 0xFF;
    if (expf != 0)
    {
        expf -= 0x7F;
        if (expf < -15)
        {
            sprintf(szBuffer, "float abs val too small to be compressed %f -> 0\n", xValue);
            expf = -15;
            mantissa = 1;
        }
        else if (expf > 16)
        {
            expf = 16;
            mantissa = 0x3FF;
        }
        expf += 15;
        expf <<= 10;
    }
    sign_bit >>= 16;
    mantissa >>= 13;
    ulValue = 0;
    ulValue |= sign_bit;
    ulValue |= expf;
    ulValue |= mantissa;
    sValue = (short)ulValue;
    return sValue;
}

/* 0x00438DC0 */
void fn_vDecompressTransform(MAT_tdstTransformation *_p_stMatrix, tdstDemoCompressedTransform *_p_stCompressedTransform)
{
    short *p_coef;
    MTH4D_tdstVector *p_stVector;

    _p_stMatrix->eType = _p_stCompressedTransform->uwType;
    p_coef = _p_stCompressedTransform->a_sCoef;
    p_stVector = &_p_stMatrix->stTransformMatrix.stCol_0;
    MTH4D_vSetVectorElements(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
    p_coef += 4;
    p_stVector = &_p_stMatrix->stTransformMatrix.stCol_1;
    MTH4D_vSetVectorElements(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
    p_coef += 4;
    p_stVector = &_p_stMatrix->stTransformMatrix.stCol_2;
    MTH4D_vSetVectorElements(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
    p_coef += 4;
    p_stVector = &_p_stMatrix->stTransformMatrix.stCol_3;
    MTH4D_vSetVectorElements(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
    p_coef += 4;
    p_stVector = &_p_stMatrix->stScaleVector;
    MTH4D_vSetVectorElements(p_stVector, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
}

/* 0x004390D0 */
static __inline float fn_fUncompressNumber(short sValue)
{
    unsigned int ulValue;
    unsigned int sign_bit;
    int expf;
    unsigned int mantissa;

    sign_bit = sValue & 0xFFFF8000;
    expf = (sValue >> 10) & 0x1F;
    mantissa = sValue & 0x3FF;
    sign_bit <<= 16;
    if (expf != 0)
    {
        expf += 0x70;
        expf <<= 23;
    }
    ulValue = (mantissa << 13);
    ulValue |= expf;
    ulValue |= sign_bit;
    return *(float *)&ulValue;
}

/* 0x00439110 */
void fn_vDemoReadCompressedTransform(tdstDemoCompressedTransform *_p_stCompressedTransform)
{
    short *p_coef;

    memset(_p_stCompressedTransform, 0, 42);
    p_coef = _p_stCompressedTransform->a_sCoef;
    memcpy(&_p_stCompressedTransform->uwType, gp_DEMO_CurrentPosInMemory, 2);
    FIL_fn_vConvertNumbers(&_p_stCompressedTransform->uwType, 2, 1);
    gp_DEMO_CurrentPosInMemory += 2;
    switch (_p_stCompressedTransform->uwType)
    {
    case 1:
        p_coef[19] = 0x3C00;
        p_coef[18] = 0x3C00;
        p_coef[17] = 0x3C00;
        p_coef[16] = 0x3C00;
        p_coef[15] = 0x3C00;
        p_coef[10] = 0x3C00;
        p_coef[5] = 0x3C00;
        p_coef[0] = 0x3C00;
        break;
    case 2:
        p_coef[19] = 0x3C00;
        p_coef[18] = 0x3C00;
        p_coef[17] = 0x3C00;
        p_coef[16] = 0x3C00;
        p_coef[15] = 0x3C00;
        p_coef[10] = 0x3C00;
        p_coef[5] = 0x3C00;
        p_coef[0] = 0x3C00;
        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        FIL_fn_vConvertNumbers(&_p_stCompressedTransform->a_sCoef[12], 2, 3);
        gp_DEMO_CurrentPosInMemory += 6;
        break;
    case 3:
        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        FIL_fn_vConvertNumbers(&_p_stCompressedTransform->a_sCoef[12], 2, 3);
        gp_DEMO_CurrentPosInMemory += 6;
        _p_stCompressedTransform->a_sCoef[15] = 0x3C00;
        memcpy(p_coef, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(p_coef, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        p_coef[0] = p_coef[5] = p_coef[10] = p_coef[15] = p_coef[16] = p_coef[17] = p_coef[18] = p_coef[19] = p_coef[0];
        break;
    case 4:
        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        FIL_fn_vConvertNumbers(&_p_stCompressedTransform->a_sCoef[12], 2, 3);
        gp_DEMO_CurrentPosInMemory += 6;
        _p_stCompressedTransform->a_sCoef[15] = 0x3C00;
        memcpy(&p_coef[16], gp_DEMO_CurrentPosInMemory, 6);
        FIL_fn_vConvertNumbers(&p_coef[16], 2, 3);
        gp_DEMO_CurrentPosInMemory += 6;
        p_coef[0] = p_coef[16];
        p_coef[5] = p_coef[17];
        p_coef[10] = p_coef[18];
        break;
    case 5:
    {
        MTH4D_tdstMatrix stMatrix;
        MTH4D_tdstVector *p_stVector;
        double xTemp;
        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        FIL_fn_vConvertNumbers(&_p_stCompressedTransform->a_sCoef[12], 2, 3);
        gp_DEMO_CurrentPosInMemory += 6;
        _p_stCompressedTransform->a_sCoef[15] = 0x3C00;
        memcpy(p_coef, gp_DEMO_CurrentPosInMemory, 8);
        FIL_fn_vConvertNumbers(p_coef, 2, 4);
        gp_DEMO_CurrentPosInMemory += 8;
        MAT_fn_vQuatToMatrix(&stMatrix, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
        p_coef = _p_stCompressedTransform->a_sCoef;
        p_stVector = &stMatrix.stCol_0;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_stVector = &stMatrix.stCol_1;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_stVector = &stMatrix.stCol_2;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_coef = _p_stCompressedTransform->a_sCoef;
        p_coef[19] = 0x3C00;
        p_coef[18] = 0x3C00;
        p_coef[17] = 0x3C00;
        p_coef[16] = 0x3C00;
        break;
    }
    case 6:
    {
        MTH4D_tdstMatrix stMatrix;
        double xScale;
        MTH4D_tdstVector *p_stVector;
        double xTemp;
        memcpy(&_p_stCompressedTransform->a_sCoef[12], gp_DEMO_CurrentPosInMemory, 6);
        FIL_fn_vConvertNumbers(&_p_stCompressedTransform->a_sCoef[12], 2, 3);
        gp_DEMO_CurrentPosInMemory += 6;
        _p_stCompressedTransform->a_sCoef[15] = 0x3C00;
        memcpy(&_p_stCompressedTransform->a_sCoef[16], gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&_p_stCompressedTransform->a_sCoef[16], 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(p_coef, gp_DEMO_CurrentPosInMemory, 8);
        FIL_fn_vConvertNumbers(p_coef, 2, 4);
        gp_DEMO_CurrentPosInMemory += 8;
        MAT_fn_vQuatToMatrix(&stMatrix, fn_fUncompressNumber(p_coef[0]), fn_fUncompressNumber(p_coef[1]), fn_fUncompressNumber(p_coef[2]), fn_fUncompressNumber(p_coef[3]));
        xScale = fn_fUncompressNumber(_p_stCompressedTransform->a_sCoef[16]);
        MTH4D_vMulScalarVector(&stMatrix.stCol_0, xScale, &stMatrix.stCol_0);
        stMatrix.stCol_0.xW = 0.0f;
        MTH4D_vMulScalarVector(&stMatrix.stCol_1, xScale, &stMatrix.stCol_1);
        stMatrix.stCol_1.xW = 0.0f;
        MTH4D_vMulScalarVector(&stMatrix.stCol_2, xScale, &stMatrix.stCol_2);
        stMatrix.stCol_2.xW = 0.0f;
        p_coef = _p_stCompressedTransform->a_sCoef;
        p_stVector = &stMatrix.stCol_0;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_stVector = &stMatrix.stCol_1;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_stVector = &stMatrix.stCol_2;
        xTemp = p_stVector->xX;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xY;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xZ;
        *p_coef++ = fn_sCompressNumber(xTemp);
        xTemp = p_stVector->xW;
        *p_coef++ = fn_sCompressNumber(xTemp);
        p_coef = _p_stCompressedTransform->a_sCoef;
        p_coef[17] = p_coef[18] = p_coef[16];
        p_coef[19] = 0x3C00;
        break;
    }
    case 7:
        memcpy(_p_stCompressedTransform, gp_DEMO_CurrentPosInMemory, 42);
        FIL_fn_vConvertNumbers(_p_stCompressedTransform, 2, 21);
        gp_DEMO_CurrentPosInMemory += 42;
        break;
    case 8:
        memcpy(_p_stCompressedTransform, gp_DEMO_CurrentPosInMemory, 42);
        FIL_fn_vConvertNumbers(_p_stCompressedTransform, 2, 21);
        gp_DEMO_CurrentPosInMemory += 42;
        break;
    }
}

/* 0x00439C70 */
void fn_vDecompressVector(MTH3D_tdstVector *_p_stVector, signed char *_p_cCompressedVector, MTH3D_tdstVector *_p_stPreviousVector)
{
    _p_stVector->xX = _p_stPreviousVector->xX + (double)_p_cCompressedVector[0] / 128.0f;
    _p_stVector->xY = _p_stPreviousVector->xY + (double)_p_cCompressedVector[1] / 128.0f;
    _p_stVector->xZ = _p_stPreviousVector->xZ + (double)_p_cCompressedVector[2] / 128.0f;
}

/* 0x00439CD0 */
void DEMO_fn_vAllocateMemory(void)
{
    gp_DEMO_AllocatedMemory = HMU_fn_p_vMalloc(0x1F4000, 1);
    if (gp_DEMO_AllocatedMemory == NULL)
    {
        abort();
    }
    g_szMapNameToLoadWhenDemoFinished[0] = 0;
}

/* 0x00439D00 */
void DEMO_fn_vPrepareForReadNow(void)
{
    gp_DEMO_CurrentPosInMemory = gp_DEMO_AllocatedMemory;
    gl_DEMO_CurrentFrame = 0;
    g_ulDEMO_ElapsedDemoTimerCount = 0;
    g_ulDEMO_StartDEMO_EngineTimerCount = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
}

/* 0x00439D30 */
void DEMO_fn_vPrepareForRead(int _iNbFramesToWait)
{
    g_DEMO_KeybTest = 2;
    if (_iNbFramesToWait == 0)
        DEMO_fn_vPrepareForReadNow();
    else
        g_iNbFramesToWaitBeforePlaying = _iNbFramesToWait;
}

/* 0x00439D60 */
void DEMO_fn_vAskToLoadDemo(char *szDemoName)
{
    unsigned int ulSize;
    FILE *p_stFile;

    p_stFile = FIL_fn_p_stOpenFile(szDemoName, "rb");
    if (p_stFile == NULL)
        fn_vFileNotFound(szDemoName);
    FIL_fn_ulReadNumbers(&gl_DEMO_NumberOfFrames, 4, 1, p_stFile);
    FIL_fn_ulReadNumbers(&ulSize, 4, 1, p_stFile);
    fread(gp_DEMO_AllocatedMemory, ulSize, 1, p_stFile);
    fclose(p_stFile);
}

/* 0x00439E60 */
void DEMO_fn_vStopAutoPlay(void)
{
    g_DEMO_AutoPlay = 0;
    fn_vChangeEngineMode(2);
}

/* 0x00439E80 */
void DEMO_fn_vSetTestInputDuringDemo(int _bTestInput)
{
    g_bTestInputDuringDemo = _bTestInput;
}

/* 0x00439E90 */
void DEMO_fn_vSetMapToLoadWhenDemoFinished(char *_szMapName)
{
    strncpy(g_szMapNameToLoadWhenDemoFinished, _szMapName, 20);
    g_szMapNameToLoadWhenDemoFinished[19] = 0;
}

/* 0x00439EB0 */
void DEMO_fn_vReadAndTreatAllExtendedFlag(unsigned short Demo_Flag)
{

    if (g_DEMO_KeybTest != 2)
        return;
    memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
    FIL_fn_vConvertNumbers(&Demo_Flag, 2, 1);
    gp_DEMO_CurrentPosInMemory += 2;
    Demo_Flag &= 0x7FFF;
    switch (Demo_Flag)
    {
    case 4:
    {
        unsigned char a10_ucParam[10];

        memcpy(a10_ucParam, gp_DEMO_CurrentPosInMemory, 10);
        gp_DEMO_CurrentPosInMemory += 10;
        fn_vChangeViewPortPercent(0, a10_ucParam[0], a10_ucParam[1], a10_ucParam[2], a10_ucParam[3], a10_ucParam[4], a10_ucParam[5], a10_ucParam[6], a10_ucParam[7], (char)a10_ucParam[8], (char)a10_ucParam[9]);
        break;
    }
    case 5:
    {
        unsigned short wSO_Number;
        unsigned char ucChannelNumber;
        unsigned char ucTransparencyValue;
        HIE_tdstSuperObject *hModuleSuperObject;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        memcpy(&ucTransparencyValue, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        if (p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels)
        {
            hModuleSuperObject = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject;
            if (hModuleSuperObject)
            {
                hModuleSuperObject->ulFlags |= 0x10000;
                hModuleSuperObject->fTransparenceLevel = ucTransparencyValue;
            }
        }
        break;
    }
    case 6:
    case 7:
    {
        unsigned short wSO_Number;
        unsigned char ucChannelNumber;
        HIE_tdstSuperObject *hModuleSuperObject;
        int lValue;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        if (p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels)
        {
            hModuleSuperObject = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject;
            if (hModuleSuperObject)
            {
                lValue = hModuleSuperObject->lDrawModeMask;
                if (Demo_Flag == 6)
                    lValue &= ~8;
                else
                {
                    lValue |= 8;
                    hModuleSuperObject->ulFlags &= ~0x10000;
                }
                hModuleSuperObject->lDrawModeMask = lValue;
            }
        }
        break;
    }
    case 8:
    case 9:
    case 26:
    {
        unsigned short wSO_Number;
        unsigned char ucChannelNumber;
        MTH3D_tdstVector stTranslationVector;
        tdstDemoCompressedTransform stCompressedTransform;

        g_aRemindedMoveModule[g_iNbMoveModule] = gp_DEMO_CurrentPosInMemory - 2;
        g_iNbMoveModule++;
        if (g_iNbMoveModule >= 20)
            g_iNbMoveModule--;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        if (Demo_Flag == 8)
        {
            memcpy(&stTranslationVector, gp_DEMO_CurrentPosInMemory, 12);
            FIL_fn_vConvertNumbers(&stTranslationVector, 4, 3);
            gp_DEMO_CurrentPosInMemory += 12;
        }
        else if (Demo_Flag == 26)
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
        break;
    }
    case 10:
    {
        unsigned short uwMaterialIndex;
        unsigned short uwShort;
        unsigned int PartType;
        MTH3D_tdstVector stPosition;
        MTH3D_tdstVector stDirection;
        short a3_fCompressedVector[3];
        float xParameter;
        void *hVisualMaterial;

        memcpy(&uwShort, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&uwShort, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        PartType = uwShort;
        memcpy(a3_fCompressedVector, gp_DEMO_CurrentPosInMemory, 6);
        FIL_fn_vConvertNumbers(a3_fCompressedVector, 2, 3);
        gp_DEMO_CurrentPosInMemory += 6;
        MTH3D_M_vSetVectorElements(&stPosition, fn_fUncompressNumber(a3_fCompressedVector[0]), fn_fUncompressNumber(a3_fCompressedVector[1]), fn_fUncompressNumber(a3_fCompressedVector[2]));
        memcpy(a3_fCompressedVector, gp_DEMO_CurrentPosInMemory, 6);
        FIL_fn_vConvertNumbers(a3_fCompressedVector, 2, 3);
        gp_DEMO_CurrentPosInMemory += 6;
        MTH3D_M_vSetVectorElements(&stDirection, fn_fUncompressNumber(a3_fCompressedVector[0]), fn_fUncompressNumber(a3_fCompressedVector[1]), fn_fUncompressNumber(a3_fCompressedVector[2]));
        memcpy(&uwMaterialIndex, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&uwMaterialIndex, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&uwShort, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&uwShort, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        xParameter = fn_fUncompressNumber(uwShort);
        hVisualMaterial = fn_hGetVisualMaterialFromIndex(uwMaterialIndex);
        if (PartType != 110)
        {
            if (PartType == 125 && !(stPosition.xY < 50.0))
            {
                stPosition.xY += 100.0;
                stDirection.xY += 100.0;
                AGO_vAddParticle(PartType, &stPosition, &stDirection, hVisualMaterial, xParameter);
            }
            else
                AGO_vAddParticle(PartType, &stPosition, &stDirection, hVisualMaterial, xParameter);
        }
        break;
    }
    case 11:
    {
        short wSO_Number;
        SND_tduRefEvt uRefEvt;
        int lSoundObjetType;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&lSoundObjetType, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&lSoundObjetType, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&uRefEvt, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&uRefEvt, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        uRefEvt.pstPtr = SND_fn_pstGetBlockEventFromId(uRefEvt.Id);
        if (wSO_Number == -1)
            SND_fn_s32SendRequestSound(-1, -1, lSoundObjetType, uRefEvt, 0, NULL);
        else
        {
            LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
            SND_fn_s32SendRequestSound((SND_tdxObjectId)p_stListElement->hCharacterSupObject, -1, lSoundObjetType, uRefEvt, 0, NULL);
        }
        break;
    }
    case 12:
    {
        unsigned char ucSubCommand;
        char cChar;
        int l1;
        int l2;
        int l3;
        MTH3D_tdstVector stV;
        float x1;
        float x2;
        float x3;

        memcpy(&ucSubCommand, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        switch (ucSubCommand)
        {
        case 1:
            memcpy(&l1, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&l1, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&l2, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&l2, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&l3, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&l3, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            GLI_fn_SinusEffect_vSetFreq(l1, l2, l3);
            GLI_fn_SinusEffect_vSetFreqRLI(l1, l2, l3);
            break;
        case 2:
            memcpy(&stV, gp_DEMO_CurrentPosInMemory, 12);
            FIL_fn_vConvertNumbers(&stV, 4, 3);
            gp_DEMO_CurrentPosInMemory += 12;
            GLI_fn_SinusEffect_vSetAmplitude(&stV);
            break;
        case 3:
            memcpy(&x1, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&x1, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&x2, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&x2, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&x3, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&x3, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            GLI_vSetSinusEffectOnRLIAmp(x1, x2, x3);
            break;
        case 4:
            memcpy(&x1, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&x1, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&x2, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&x2, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&x3, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&x3, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            GLI_vSetSinusEffectOnRLIBase(x1, x2, x3);
            break;
        case 5:
            memcpy(&cChar, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            GLI_fn_SinusEffect_vSetState(cChar);
            break;
        case 6:
            memcpy(&cChar, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            GLI_fn_SinusEffect_vSetFlag(cChar);
            break;
        }
        break;
    }
    case 13:
    {
        short wSO_Number;
        unsigned int ulFlagId;
        unsigned char ucSet;
        unsigned int ulFlag;
        unsigned int ulFlags;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ulFlagId, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&ulFlagId, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ucSet, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        ulFlags = p_stListElement->hCharacterSupObject->ulFlags;
        ulFlag = 1 << ulFlagId;
        if (ucSet)
            ulFlags |= ulFlag;
        else
            ulFlags &= ~ulFlag;
        p_stListElement->hCharacterSupObject->ulFlags = ulFlags;
        break;
    }
    case 14:
    {
        short wSO_Number;
        int lDrawMask;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&lDrawMask, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&lDrawMask, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        p_stListElement->hCharacterSupObject->lDrawModeMask = lDrawMask;
        if (p_stListElement->hCharacterSupObject->ulTypeOfLinkedObject == 2)
            p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->lDrawMask = lDrawMask;
        break;
    }
    case 15:
    {
        short wSO_Number;
        unsigned short uwModuleBlockId;
        unsigned int ulOffset;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        memcpy(&uwModuleBlockId, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&uwModuleBlockId, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ulOffset, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&ulOffset, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentObjectsTable = (tdxHandleToObjectsTablesList)((char *)Mmg_fn_p_vGiveTheBeginingAddress(uwModuleBlockId) + ulOffset);
        break;
    }
    case 16:
    case 27:
    case 28:
    {
        int NumeroVp;
        int iStringNumber;
        unsigned int ulStringLen;
        float xParameter;
        int hText;
        MTH3D_tdstVector stPosition;
        char *p_szString;
        char *szTableString;

        p_szString = NULL;
        hText = -1;
        memcpy(&NumeroVp, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&NumeroVp, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&iStringNumber, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&stPosition, gp_DEMO_CurrentPosInMemory, 12);
        FIL_fn_vConvertNumbers(&stPosition, 4, 3);
        gp_DEMO_CurrentPosInMemory += 12;
        memcpy(&xParameter, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&xParameter, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        if (Demo_Flag == 27)
        {
            memcpy(&ulStringLen, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&ulStringLen, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            p_szString = gp_DEMO_CurrentPosInMemory;
            gp_DEMO_CurrentPosInMemory += ulStringLen;
        }
        else if (Demo_Flag == 16)
        {
            memcpy(&hText, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&hText, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            p_szString = FON_fn_szGetTextPointerForHandle(hText);
        }
        else if (Demo_Flag == 28)
        {
            memcpy(&hText, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&hText, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&ulStringLen, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&ulStringLen, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            szTableString = gp_DEMO_CurrentPosInMemory;
            gp_DEMO_CurrentPosInMemory += ulStringLen;
            p_szString = FON_fn_szGetTextPointerForHandle(hText);
            strcpy(p_szString, szTableString);
        }
        if ((hText == -1 || hText >= 20000) && strcmp(p_szString, "\\f3:a") != 0)
            JFFTXT_vAddText(iStringNumber, &stPosition, p_szString, xParameter);
        break;
    }
    case 17:
    {
        int iStringNumber;
        unsigned int ulRed;
        unsigned int ulGreen;
        unsigned int ulBlue;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&iStringNumber, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ulRed, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&ulRed, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ulGreen, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&ulGreen, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ulBlue, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&ulBlue, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vSetColor(iStringNumber, ulRed, ulGreen, ulBlue);
        break;
    }
    case 18:
    {
        int iStringNumber;
        unsigned int ulTransparence;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&iStringNumber, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&ulTransparence, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&ulTransparence, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vSetTransparence(iStringNumber, ulTransparence);
        break;
    }
    case 19:
    {
        int iStringNumber;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&iStringNumber, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vDoFadeIn(iStringNumber);
        break;
    }
    case 20:
    {
        int iStringNumber;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&iStringNumber, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vDoFadeOut(iStringNumber);
        break;
    }
    case 21:
    {
        int iStringNumber;
        int bFrameMode;

        memcpy(&iStringNumber, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&iStringNumber, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        memcpy(&bFrameMode, gp_DEMO_CurrentPosInMemory, 4);
        FIL_fn_vConvertNumbers(&bFrameMode, 4, 1);
        gp_DEMO_CurrentPosInMemory += 4;
        TXT_vSetFrameMode(iStringNumber, bFrameMode);
        break;
    }
    case 22:
    {
        short wSO_Number;
        GEO_tdstColor stColor;
        MS_tdxHandleToMSLight h_MSLight;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&stColor, gp_DEMO_CurrentPosInMemory, 16);
        FIL_fn_vConvertNumbers(&stColor, 4, 4);
        gp_DEMO_CurrentPosInMemory += 16;
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        h_MSLight = M_GetEngineObject(p_stListElement->hCharacterSupObject)->h_MSLight;
        fn_vMSLightSetColorRGBA(h_MSLight, stColor.xR, stColor.xG, stColor.xB, stColor.xA);
        break;
    }
    case 23:
    {
        short wSO_Number;
        short bOnOff;
        MS_tdxHandleToMSLight h_MSLight;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&bOnOff, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&bOnOff, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        h_MSLight = M_GetEngineObject(p_stListElement->hCharacterSupObject)->h_MSLight;
        fn_vMSLightSetOnOff(h_MSLight, (unsigned char)bOnOff);
        break;
    }
    case 24:
    {
        short wSO_Number;
        short bLocal;
        short bOnlyLocal;
        MS_tdxHandleToMSLight h_MSLight;
        HIE_tdstSuperObject *p_SuperObjPersoTreated;
        HIE_tdstSuperObject *hSector;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&bLocal, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&bLocal, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&bOnlyLocal, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&bOnlyLocal, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        p_SuperObjPersoTreated = p_stListElement->hCharacterSupObject;
        h_MSLight = M_GetEngineObject(p_SuperObjPersoTreated)->h_MSLight;
        if (bLocal)
        {
            SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(h_MSLight));
            if (bOnlyLocal)
                p_SuperObjPersoTreated->ulFlags |= 0x20000;
            else
                p_SuperObjPersoTreated->ulFlags &= ~0x20000;
            fn_vMSLightSetLocalLight(h_MSLight, TRUE);
            fn_vMSLightSetOnlyLocalLight(h_MSLight, (unsigned char)bOnlyLocal);
        }
        else
        {
            hSector = GAM_fn_hGetCurrentSector(p_SuperObjPersoTreated);
            if (bOnlyLocal)
                p_SuperObjPersoTreated->ulFlags |= 0x20000;
            else
                p_SuperObjPersoTreated->ulFlags &= ~0x20000;
            if (hSector)
            {
                SECT_fn_vIsolateDNMLightsListNode(fn_hMSLightGetLightNodeInSector(h_MSLight));
                SECT_fn_vAddTailDNMLightsListNode(hSector, fn_hMSLightGetLightNodeInSector(h_MSLight));
            }
            fn_vMSLightSetLocalLight(h_MSLight, FALSE);
            fn_vMSLightSetOnlyLocalLight(h_MSLight, (unsigned char)bOnlyLocal);
        }
        break;
    }
    case 25:
    {
        short wSO_Number;
        MTH3D_tdstVector stTranslationVector;
        tdstDemoSOList *p_stListElement;
        int i;

        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&stTranslationVector, gp_DEMO_CurrentPosInMemory, 12);
        FIL_fn_vConvertNumbers(&stTranslationVector, 4, 3);
        gp_DEMO_CurrentPosInMemory += 12;
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        fn_v_TranslateOneSpoImmediateTeleportation(p_stListElement->hCharacterSupObject, &stTranslationVector);
        break;
    }
    default:
        printf("unknown extended demo flag:0x%04x\n", Demo_Flag);
        break;
    }
}

/* 0x0043AAA0 */
void DEMO_fn_vReadAndChangeActivationDesactivation(HIE_tdstSuperObject *hSO)
{
    unsigned short wSO_Number;
    unsigned short Demo_Flag;
    tdstEngineObject *p_stObj;
    unsigned char ucChannelNumber;
    HIE_tdstSuperObject *hChannelSO;

    wSO_Number = 0;
    Demo_Flag = 0;
    if (g_DEMO_KeybTest == 2)
    {
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&Demo_Flag, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        p_stObj = (tdstEngineObject *)hSO->hLinkedObject.p_stCharacter;
        if ((Demo_Flag & 0x100) == 0x100)
        {
            p_stObj->h_StandardGame->ucMiscFlags |= 4;
            PLA_fn_bDoAnimPlayerForCharacter(hSO, 0, 0);
        }
        if ((Demo_Flag & 0x200) == 0x200)
        {
            p_stObj->h_StandardGame->ucMiscFlags &= ~4;
            PLA_fn_vDesInitAllChildOfCharacter(hSO, p_stObj);
        }
        if ((Demo_Flag & 0x400) == 0x400)
        {
            memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            hChannelSO = ((tdstEngineObject *)hSO->hLinkedObject.p_stCharacter)->h_3dData->hArrayOfChannels ? ((tdstEngineObject *)hSO->hLinkedObject.p_stCharacter)->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject : NULL;
            if (hChannelSO)
                hChannelSO->ulFlags &= ~0x83;
        }
        if ((Demo_Flag & 0x800) == 0x800)
        {
            memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            hChannelSO = ((tdstEngineObject *)hSO->hLinkedObject.p_stCharacter)->h_3dData->hArrayOfChannels ? ((tdstEngineObject *)hSO->hLinkedObject.p_stCharacter)->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject : NULL;
            if (hChannelSO)
                hChannelSO->ulFlags |= 0x83;
        }
    }
}

/* 0x0043ABB0 */
void DEMO_fn_vReadAlwaysActivationDesactivation(HIE_tdstSuperObject *hSO)
{
    unsigned short wSO_Number;
    unsigned short Demo_Flag;
    short wAlwaysNumber;
    int otObjectModelType;
    MTH3D_tdstVector stTempVector;
    MAT_tdstTransformation p_stPosMatrix;

    wSO_Number = 0;
    Demo_Flag = 0;
    MAT_fn_vSetIdentity(&p_stPosMatrix);
    printf("DEMO_fn_vReadAlwaysActivationDesactivation(%p)\n", (void *)hSO);
    if (g_DEMO_KeybTest == 2)
    {
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&Demo_Flag, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&wAlwaysNumber, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wAlwaysNumber, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        if ((Demo_Flag & 0x100) == 0x100)
        {
            memcpy(&otObjectModelType, gp_DEMO_CurrentPosInMemory, 4);
            FIL_fn_vConvertNumbers(&otObjectModelType, 4, 1);
            gp_DEMO_CurrentPosInMemory += 4;
            memcpy(&stTempVector, gp_DEMO_CurrentPosInMemory, 12);
            FIL_fn_vConvertNumbers(&stTempVector, 4, 3);
            gp_DEMO_CurrentPosInMemory += 12;
            printf("activate\n");
            POS_fn_vSetTranslationVector(&p_stPosMatrix, &stTempVector);
            fn_p_stDemoAllocateAlways(otObjectModelType, gp_stDynamicWorld, MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), 0, &p_stPosMatrix, wAlwaysNumber);
            hSO->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags |= 2;
        }
        if ((Demo_Flag & 0x200) == 0x200)
        {
            printf("desactivate\n");
            fn_vKillEngineObjectOrAlwaysByPointer(hSO->hLinkedObject.p_stCharacter);
        }
    }
}

/* 0x0043ACE0 */
void DEMO_fn_vGetACompleteCharacterPosition(HIE_tdstSuperObject *hSO)
{
    unsigned short wSO_Number;
    unsigned short Demo_Flag;
    unsigned char ucSO_Number;
    unsigned short uwDelta;
    short wStateNumber;
    unsigned short uwForcedFrame;
    signed char a3_cCoef[3];
    MTH3D_tdstVector stTranslation;
    tdstDemoCompressedTransform stCompressedTransform;
    tdstDemoSOList *p_stListElement;
    tdst3dData *h3dData;
    MAT_tdstTransformation *hMatrix;
    tdxHandleToState p_stTmpState;
    unsigned char bNoDisplay;
    int lOldConstantSpeed;
    int i;

    h3dData = hSO->hLinkedObject.p_stCharacter->h_3dData;
    if (g_DEMO_KeybTest == 2 && g_iNbFramesToWaitBeforePlaying == 0)
    {
        p_stListElement = DEMO_p_stFindSO(hSO);
        hMatrix = hSO->hLocalMatrix;
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&Demo_Flag, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        if ((Demo_Flag & 0x2000) == 0x2000)
        {
            memcpy(&ucSO_Number, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            wSO_Number = ucSO_Number;
        }
        else
        {
            memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
            FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
            gp_DEMO_CurrentPosInMemory += 2;
        }
        if ((Demo_Flag & 1) == 1)
        {
            memcpy(&uwDelta, gp_DEMO_CurrentPosInMemory, 2);
            FIL_fn_vConvertNumbers(&uwDelta, 2, 1);
            gp_DEMO_CurrentPosInMemory += 2;
            g_ulDEMO_ElapsedDemoTimerCount += uwDelta;
            gl_DEMO_CurrentFrame++;
        }
        if ((Demo_Flag & 0x10) == 0x10)
        {
            memcpy(&p_stListElement->_stTrs, gp_DEMO_CurrentPosInMemory, 12);
            FIL_fn_vConvertNumbers(&p_stListElement->_stTrs, 4, 3);
            gp_DEMO_CurrentPosInMemory += 12;
            POS_fn_vSetTranslationVector(hMatrix, &p_stListElement->_stTrs);
        }
        if ((Demo_Flag & 0x20) == 0x20)
        {
            memcpy(a3_cCoef, gp_DEMO_CurrentPosInMemory, 3);
            gp_DEMO_CurrentPosInMemory += 3;
            fn_vDecompressVector(&p_stListElement->_stTrs, a3_cCoef, &p_stListElement->_stTrs);
            POS_fn_vSetTranslationVector(hMatrix, &p_stListElement->_stTrs);
        }
        if ((Demo_Flag & 0x40) == 0x40)
        {
            memcpy(&stTranslation, gp_DEMO_CurrentPosInMemory, 12);
            FIL_fn_vConvertNumbers(&stTranslation, 4, 3);
            gp_DEMO_CurrentPosInMemory += 12;
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
            memcpy(&p_stListElement->stCompressedTransform, &stCompressedTransform, 42);
            fn_vDecompressTransform(hMatrix, &stCompressedTransform);
            POS_fn_vSetTranslationVector(hMatrix, &stTranslation);
            MTH3D_M_vCopyVector(&p_stListElement->_stTrs, &stTranslation);
        }
        if ((Demo_Flag & 0x80) == 0x80)
        {
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
            memcpy(&p_stListElement->stCompressedTransform, &stCompressedTransform, 42);
            fn_vDecompressTransform(hMatrix, &stCompressedTransform);
            MAT_fn_vTranslate(hMatrix, &p_stListElement->_stTrs);
            p_stListElement->_stTrs.xX = hMatrix->stTransformMatrix.stCol_3.xX;
            p_stListElement->_stTrs.xY = hMatrix->stTransformMatrix.stCol_3.xY;
            p_stListElement->_stTrs.xZ = hMatrix->stTransformMatrix.stCol_3.xZ;
        }
        if ((Demo_Flag & 2) == 2)
        {
            memcpy(&wStateNumber, gp_DEMO_CurrentPosInMemory, 2);
            FIL_fn_vConvertNumbers(&wStateNumber, 2, 1);
            gp_DEMO_CurrentPosInMemory += 2;
            p_stListElement->wStateNumber = wStateNumber;
        }
        else
            wStateNumber = p_stListElement->wStateNumber;
        if ((Demo_Flag & 4) == 4)
        {
            memcpy(&uwForcedFrame, gp_DEMO_CurrentPosInMemory, 2);
            FIL_fn_vConvertNumbers(&uwForcedFrame, 2, 1);
            gp_DEMO_CurrentPosInMemory += 2;
            p_stListElement->uwCurrentFrame = uwForcedFrame;
        }
        else
            uwForcedFrame = p_stListElement->uwCurrentFrame;
        *hSO->hGlobalMatrix = *hSO->hLocalMatrix;
        if ((Demo_Flag & 4) == 4 || (Demo_Flag & 2) == 2)
        {
            bNoDisplay = FALSE;
            LST2_M_StaticGetNthBrother(LST2_M_StaticGetFirstElement(&h3dData->h_Family->hForStateArray), p_stTmpState, (unsigned short)wStateNumber, i);
            if (p_stTmpState != h3dData->h_CurrentState || uwForcedFrame == 0)
            {
                PLA_fn_bSetNewState(hSO, p_stTmpState, TRUE, FALSE, TRUE, FALSE, FALSE);
                if (hSO->hLinkedObject.p_stCharacter->h_Micro == NULL)
                    PLA_fn_vSetCurrFrame(hSO, uwForcedFrame);
            }
            else
            {
                lOldConstantSpeed = g_bAnimConstantSpeed;
                if (h3dData->h_CurrentState->p_stAnim)
                {
                    if (uwForcedFrame > *(unsigned short *)h3dData->h_CurrentState->p_stAnim)
                    {
                        uwForcedFrame = 1;
                        printf("forcing to %d\n", uwForcedFrame);
                        bNoDisplay = TRUE;
                    }
                }
                h3dData->xCurrentFrame = (double)(unsigned short)(uwForcedFrame - 1);
                g_bAnimConstantSpeed = 1;
                PLA_fn_bDoAnimPlayerForCharacter(hSO, bNoDisplay, FALSE);
                g_bAnimConstantSpeed = lOldConstantSpeed;
            }
        }
        if ((Demo_Flag & 8) == 8)
        {
            memcpy(&p_stListElement->ucTransparence, gp_DEMO_CurrentPosInMemory, 1);
            gp_DEMO_CurrentPosInMemory += 1;
            hSO->fTransparenceLevel = p_stListElement->ucTransparence;
            if (p_stListElement->ucTransparence == 0xFF)
                hSO->lDrawModeMask |= 8;
            else
            {
                hSO->lDrawModeMask &= ~8;
                PLA_fn_vUpdateTransparencyForModules(hSO);
            }
        }
    }
}

/* 0x0043B110 */
tdstDemoSOList *DEMO_p_stFindSO(HIE_tdstSuperObject *hSO)
{
    tdstDemoSOList *p_stElement;

    for (p_stElement = g_hDemoSOList->hFirstElementSLk; p_stElement != NULL; p_stElement = p_stElement->hNextBrotherSLk)
    {
        if (p_stElement->hCharacterSupObject == hSO)
            return p_stElement;
    }
    return NULL;
}

static __inline void DEMO_fn_vMoveModuleDelayedHandling(void)
{
    unsigned short Demo_Flag;
    unsigned short wSO_Number;
    unsigned char ucChannelNumber;
    tdstDemoSOList *p_stListElement;
    tdstDemoCompressedTransform stCompressedTransform;
    MTH3D_tdstVector stTranslationVector;
    int ii;
    int i;
    char *p_cCurrentDemoPosition;
    HIE_tdstSuperObject *hChild;
    MAT_tdstTransformation *hMatrix;

    memset(&stTranslationVector, 0, 12);
    p_cCurrentDemoPosition = gp_DEMO_CurrentPosInMemory;
    for (ii = 0; ii < g_iNbMoveModule; ii++)
    {
        gp_DEMO_CurrentPosInMemory = g_aRemindedMoveModule[ii];
        memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&Demo_Flag, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        Demo_Flag &= 0x7FFF;
        memcpy(&wSO_Number, gp_DEMO_CurrentPosInMemory, 2);
        FIL_fn_vConvertNumbers(&wSO_Number, 2, 1);
        gp_DEMO_CurrentPosInMemory += 2;
        memcpy(&ucChannelNumber, gp_DEMO_CurrentPosInMemory, 1);
        gp_DEMO_CurrentPosInMemory += 1;
        if (Demo_Flag == 8)
        {
            memcpy(&stTranslationVector, gp_DEMO_CurrentPosInMemory, 12);
            FIL_fn_vConvertNumbers(&stTranslationVector, 4, 3);
            gp_DEMO_CurrentPosInMemory += 12;
        }
        else if (Demo_Flag == 0x1A)
            fn_vDemoReadCompressedTransform(&stCompressedTransform);
        LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wSO_Number, i);
        if (p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels)
        {
            hChild = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels[ucChannelNumber].hSupObject;
            if (hChild)
            {
                hMatrix = hChild->hLocalMatrix;
                if (Demo_Flag != 9)
                {
                    if (Demo_Flag == 0x1A)
                        fn_vDecompressTransform(hMatrix, &stCompressedTransform);
                    else
                        POS_fn_vSetTranslationVector(hMatrix, &stTranslationVector);
                }
                HIE_fn_vInvalidateOneGlobalMatrix(hChild);
                for (hChild = p_stListElement->hCharacterSupObject->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
                    HIE_fn_vInvalidateHierarchy(hChild);
                HIE_fn_vRefreshHierarchy(p_stListElement->hCharacterSupObject);
            }
        }
    }
    gp_DEMO_CurrentPosInMemory = p_cCurrentDemoPosition;
    g_iNbMoveModule = 0;
}

/* 0x0043B130 */
unsigned char DEMO_fn_bUpdateDynamicHierarchy(void)
{
    unsigned int ulDEMO_ElapsedEngineTimerCount;
    unsigned short Demo_Flag;
    unsigned short wCurrentSO_Number;
    unsigned char ucCurrentSO_Number;
    int bSuperimposedSO;
    tdstDemoSOList *p_stListElement;
    tdstEngineObject *p_stObj;
    int i;
    int bNewFrame;
    int bLate;
    int bEnd;

    if (g_iNbFramesToWaitBeforePlaying)
    {
        if (--g_iNbFramesToWaitBeforePlaying == 0)
            DEMO_fn_vPrepareForReadNow();
        return TRUE;
    }
    if (gl_DEMO_CurrentFrame < gl_DEMO_NumberOfFrames && !(g_bTestInputDuringDemo && gl_DEMO_CurrentFrame > 60 && IPT_fn_bIsJustValidated(IPT_fn_hGetEntryActionHandle("StopVideo"))))
    {
        ulDEMO_ElapsedEngineTimerCount = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - g_ulDEMO_StartDEMO_EngineTimerCount;
        if (!gl_DEMO_ConstantSpeed && g_ulDEMO_ElapsedDemoTimerCount > ulDEMO_ElapsedEngineTimerCount)
            TMR_fn_wWait(g_ulDEMO_ElapsedDemoTimerCount - ulDEMO_ElapsedEngineTimerCount);
        do
        {
            memcpy(&Demo_Flag, gp_DEMO_CurrentPosInMemory, 2);
            FIL_fn_vConvertNumbers(&Demo_Flag, 2, 1);
            if ((Demo_Flag & 0x8000) == 0x8000)
                DEMO_fn_vReadAndTreatAllExtendedFlag(Demo_Flag);
            else
            {
                if ((Demo_Flag & 0x2000) == 0x2000)
                {
                    memcpy(&ucCurrentSO_Number, gp_DEMO_CurrentPosInMemory + 2, 1);
                    wCurrentSO_Number = ucCurrentSO_Number;
                }
                else
                {
                    memcpy(&wCurrentSO_Number, gp_DEMO_CurrentPosInMemory + 2, 2);
                    FIL_fn_vConvertNumbers(&wCurrentSO_Number, 2, 1);
                }
                if (wCurrentSO_Number < 0x4000)
                    bSuperimposedSO = FALSE;
                else
                {
                    bSuperimposedSO = TRUE;
                    wCurrentSO_Number -= 0x4000;
                }
                LST2_M_StaticGetNthBrother(g_hDemoSOList->hFirstElementSLk, p_stListElement, wCurrentSO_Number, i);
                if (bSuperimposedSO)
                    HIE_fn_SO_vSetSuperimposedFlag(p_stListElement->hCharacterSupObject);
                if ((Demo_Flag & 0x100) == 0x100 || (Demo_Flag & 0x200) == 0x200 || (Demo_Flag & 0x400) == 0x400 || (Demo_Flag & 0x800) == 0x800)
                {
                    if ((Demo_Flag & 0x1000) == 0x1000)
                        DEMO_fn_vReadAlwaysActivationDesactivation(p_stListElement->hCharacterSupObject);
                    else
                        DEMO_fn_vReadAndChangeActivationDesactivation(p_stListElement->hCharacterSupObject);
                }
                else if (p_stListElement->hCharacterSupObject->ulTypeOfLinkedObject == 2)
                {
                    p_stObj = p_stListElement->hCharacterSupObject->hLinkedObject.p_stCharacter;
                    p_stObj->h_StandardGame->ucMiscFlags |= 4;
                    p_stObj->h_StandardGame->ulLastTrame = g_stEngineStructure.stEngineTimer.ulTrameNumber - 1;
                    fn_vTreatCharactersInSector(p_stListElement->hCharacterSupObject);
                }
            }
            if (gl_DEMO_CurrentFrame >= gl_DEMO_NumberOfFrames)
                break;
            bNewFrame = (Demo_Flag & 0x8000) != 0x8000 && (Demo_Flag & 1) == 1;
            bLate = !gl_DEMO_ConstantSpeed && g_ulDEMO_ElapsedDemoTimerCount < ulDEMO_ElapsedEngineTimerCount;
            bEnd = bNewFrame && !bLate;
            if (bNewFrame && !bEnd)
            {
                AGO_vClearUnwanted110AGOsForDemos();
                SND_fn_vSynchroSound();
                g_iNbMoveModule = 0;
            }
        } while (!bEnd);
        DEMO_fn_vMoveModuleDelayedHandling();
        return TRUE;
    }
    DEMO_fn_vStopKeybTest();
    if (g_szMapNameToLoadWhenDemoFinished[0])
    {
        GAM_fn_vAskToChangeLevel(g_szMapNameToLoadWhenDemoFinished, FALSE);
        g_szMapNameToLoadWhenDemoFinished[0] = 0;
    }
    return FALSE;
}

/* 0x0043B4F0 */
void DEMO_fn_vStopKeybTest(void)
{
    g_DEMO_KeybTest = 0;
    if (g_DEMO_AutoPlay == 1)
        DEMO_fn_vStopAutoPlay();
}

/* 0x0043B510 */
void DEMO_fn_vForgetSOList(void)
{
    g_hDemoSOList = NULL;
}

/* 0x0043B520 */
void DEMO_fn_vDesInitGame(void)
{
    DEMO_fn_vForgetSOList();
}
