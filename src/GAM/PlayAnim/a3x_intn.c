#include "cpa_std.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "POS.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH_flt.h"
#include "GAM/PlayAnim/Interpol/a3x_int.h"
#include "GAM/PlayAnim/Interpol/a3x_cach.h"
#include "HMU.h"
#include "GAM/PlayAnim/a3x_intn.h"
#include "GAM/PlayAnim/Interpol/a3x_glob.h"
#include "GAM/Edition.h"
#include "GAM/PlayAnim.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "Mat/MatPriv.h"
#include "Mat/matsp.h"

extern void fn_vUpdateFrameForInterAnim(void* _p_stSuperObject, tdstFrame3d* _p_stFrame, tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame);
extern MTH3D_tdstVector* fn_p_stGetLinearSpeedVectorForInterAnim(tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame);
extern unsigned char g_bNoSpeedForIntermAnim;
extern void fn_v_InterpolBetweenKeys(tdstKeyFrame *, tdstKeyFrame *, tdstChannel *, POS_tdxHandleToPosition, unsigned short, float);
extern void fn_vUpdateFrameMatrixForInterAnim(void *, tdstFrame3d *, tdstAnim3d *, float, unsigned char, tdstAChannel *);
extern SEB_xReal xEps;
extern signed short ax_SinTab[];

/* Rayman Arena 0x00448260 and 0x00449FC0, for one pose: the key frames as tdstFileKeyFrame has them. The pivot taken away is the one of the
   main animation, for a sub-animation too */
static void fn_v_InterpolBetweenFileKeys(tdstKeyFrame *_p_stKey1, tdstKeyFrame *_p_stKey2, tdstChannel *_p_stChannel, tdstChannel *_p_stMainChannel, POS_tdxHandleToPosition _p_stCompletePosition, float _xT)
{
    MTH3D_tdstVector stPosition;
    MTH3D_tdstVector stScale;
    MTH3D_tdstVector stPivot;
    MTH3D_tdstVector *p_stLocalPivot = &gp_a3_xVectors[_p_stChannel->uwNumOfLocalPivotPos];
    tdxQuater4 a4_xQuatI;
    tdxQuater4 a4_xQuatS1;
    tdxQuater4 a4_xQuatS2;
    MAT_tdstTransformation stScaleTransform;

    if (_xT != xZero)
    {
        fn_v_ExpandQuat(a4_xQuatS1, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatOri]);
        fn_v_ExpandQuat(a4_xQuatS2, gp_a4_xQuaternions[_p_stKey2->uwNumOfQuatOri]);
        fn_v_InterpolQuat(a4_xQuatI, a4_xQuatS1, a4_xQuatS2, _xT);
    }
    else if ((_p_stKey1->uwMask & SEB_xMaskIdQuatOri) == 0x0000)
        fn_v_ExpandQuat(a4_xQuatI, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatOri]);
    else
        memcpy(a4_xQuatI, a4_xQuater1, sizeof(a4_xQuatI));
    MAT_fn_vInitTransformationWithNormQuaternion(_p_stCompletePosition, (MTH4D_tdstVector *)a4_xQuatI);

    if (_xT != xZero && (_p_stKey1->uwMask & SEB_xMaskQuatSca) == 0x0000)
    {
        fn_v_ExpandQuat(a4_xQuatS1, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
        fn_v_ExpandQuat(a4_xQuatS2, gp_a4_xQuaternions[_p_stKey2->uwNumOfQuatSca]);
        fn_v_InterpolQuat(a4_xQuatI, a4_xQuatS1, a4_xQuatS2, _xT);
    }
    else if ((_xT == xZero && (_p_stKey1->uwMask & SEB_xMaskIdScaleValues) != 0x0000) || (_p_stKey1->uwMask & SEB_xMaskIdQuatSca) != 0x0000)
        memcpy(a4_xQuatI, a4_xQuater1, sizeof(a4_xQuatI));
    else
        fn_v_ExpandQuat(a4_xQuatI, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
    MTH3D_M_vLinearInterpolVector(&stScale, &gp_a3_xVectors[_p_stKey1->uwNumOfScaleValues], &gp_a3_xVectors[_p_stKey2->uwNumOfScaleValues], _xT);

    /* the original leaves the scale out as soon as one of its three values is 1 */
    if (!MTH_M_bEqualWithEpsilon(stScale.xX, 1.0f, 0.005f) && !MTH_M_bEqualWithEpsilon(stScale.xY, 1.0f, 0.005f) && !MTH_M_bEqualWithEpsilon(stScale.xZ, 1.0f, 0.005f))
    {
        if (MTH_M_bEqualWithEpsilon(stScale.xX, stScale.xY, 0.005f) && MTH_M_bEqualWithEpsilon(stScale.xX, stScale.xZ, 0.005f))
            MAT_fn_vZoom(_p_stCompletePosition, stScale.xX);
        else if (MTH_M_bEqualWithEpsilon(a4_xQuatI[0], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(a4_xQuatI[1], 0.0f, 0.005f)
            && MTH_M_bEqualWithEpsilon(a4_xQuatI[2], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(a4_xQuatI[3], 1.0f, 0.005f))
            MAT_fn_vSetScale(_p_stCompletePosition, &stScale);
        else
        {
            MAT_fn_vInitTransformationWithNonDiagonalScale(&stScaleTransform, &stScale, (MTH4D_tdstVector *)a4_xQuatI);
            MAT_fn_vCompose(_p_stCompletePosition, _p_stCompletePosition, &stScaleTransform);
        }
    }

    MTH3D_M_vLinearInterpolVector(&stPosition, &gp_a3_xVectors[_p_stKey1->uwNumOfPosition], &gp_a3_xVectors[_p_stKey2->uwNumOfPosition], _xT);
    MTH3D_M_vAddVector(&stPosition, &stPosition, p_stLocalPivot);
    MAT_fn_vApplyOnVector(&stPivot, _p_stCompletePosition, &gp_a3_xVectors[_p_stMainChannel->uwNumOfLocalPivotPos]);
    MTH3D_M_vSubVector(&stPosition, &stPosition, &stPivot);
    POS_fn_vSetTranslationVectorInlined(_p_stCompletePosition, &stPosition);
}

/* 0x00445A70 */
void fn_v_InterpolBetweenKeys(tdstKeyFrame *_p_stKey1, tdstKeyFrame *_p_stKey2, tdstChannel *_p_stChannel, POS_tdxHandleToPosition _p_stCompletePosition, unsigned short _uwInterpolated, float _xT)
{
    MTH3D_tdstVector stPosition;
    MTH3D_tdstVector stScale;
    tdxQuater4 a4_xQuatI;
    tdxQuater4 a4_xQuatS2;
    tdxQuater4 a4_xQuatS1;
    MAT_tdstTransformation stScaleTransform;
    double xSinOmega;     /* retail rounds only the inverse of the sine */
    double xCoef1;
    double xCoef2;
    MTH3D_tdstVector *p_Vect1;
    MTH3D_tdstVector *p_Vect2;
    signed short swOmega;
    signed short swCosOmega;
    signed short swTbyOmega;

    if (GAM_g_eEdition == GAM_eRaymanArena)
    {
        fn_v_InterpolBetweenFileKeys(_p_stKey1, _p_stKey2, _p_stChannel, _p_stChannel, _p_stCompletePosition, _xT);
        return;
    }

    if (_xT == xZero)
    {
        if ((_p_stKey1->uwMask & SEB_xMaskIdQuatOri) == 0x0000)
        {
            fn_v_ExpandQuat(a4_xQuatI, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatOri]);
            MAT_fn_vInitTransformationWithNormQuaternion(_p_stCompletePosition, (MTH4D_tdstVector *)a4_xQuatI);
        }
        else
            MAT_fn_vSetIdentity(_p_stCompletePosition);
    }
    else
    {
        fn_v_ExpandQuat(a4_xQuatS1, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatOri]);
        fn_v_ExpandQuat(a4_xQuatS2, gp_a4_xQuaternions[_p_stKey2->uwNumOfQuatOri]);
        fn_v_InterpolQuatWithOmega(a4_xQuatI, a4_xQuatS1, a4_xQuatS2, _xT, _p_stKey1->uwAngQuatOri);
        MAT_fn_vInitTransformationWithNormQuaternion(_p_stCompletePosition, (MTH4D_tdstVector *)a4_xQuatI);
    }
    MAT_fn_vNormalize(_p_stCompletePosition);

    if ((_xT != xZero) || ((_p_stKey1->uwMask & SEB_xMaskIdScaleValues) == 0x0000))
    {
        MTH3D_M_vLinearInterpolVector(&stScale, &gp_a3_xVectors[_p_stKey1->uwNumOfScaleValues], &gp_a3_xVectors[_p_stKey2->uwNumOfScaleValues], _xT);
        if ((_xT == xZero) || ((_p_stKey1->uwMask & SEB_xMaskQuatSca) != 0x0000))
        {
            if ((_p_stKey1->uwMask & SEB_xMaskIdQuatSca) != 0x0000)
                MAT_fn_vScale(_p_stCompletePosition, &stScale);
            else
            {
                fn_v_ExpandQuat(a4_xQuatI, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
                if (MTH_M_bEqualWithEpsilon(stScale.xX, stScale.xY, 0.001f) && MTH_M_bEqualWithEpsilon(stScale.xX, stScale.xZ, 0.001f))
                    MAT_fn_vZoom(_p_stCompletePosition, stScale.xX);
                else
                {
                    MAT_fn_vInitTransformationWithNonDiagonalScale(&stScaleTransform, &stScale, (MTH4D_tdstVector *)a4_xQuatI);
                    MAT_fn_vCompose(_p_stCompletePosition, _p_stCompletePosition, &stScaleTransform);
                }
            }
        }
        else
        {
            fn_v_ExpandQuat(a4_xQuatS1, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
            fn_v_ExpandQuat(a4_xQuatS2, gp_a4_xQuaternions[_p_stKey2->uwNumOfQuatSca]);
            fn_v_InterpolQuatWithOmega(a4_xQuatI, a4_xQuatS1, a4_xQuatS2, _xT, _p_stKey1->uwAngQuatSca);
            if (MTH_M_bEqualWithEpsilon(stScale.xX, stScale.xY, 0.001f) && MTH_M_bEqualWithEpsilon(stScale.xX, stScale.xZ, 0.001f))
                MAT_fn_vZoom(_p_stCompletePosition, stScale.xX);
            else
            {
                MAT_fn_vInitTransformationWithNonDiagonalScale(&stScaleTransform, &stScale, (MTH4D_tdstVector *)a4_xQuatI);
                MAT_fn_vCompose(_p_stCompletePosition, _p_stCompletePosition, &stScaleTransform);
            }
        }
    }
    if (_xT == xZero)
    {
        SEB_xReal r_xDistMaster;

        p_Vect1 = &gp_a3_xVectors[_p_stKey1->uwNumOfPosition];
        MTH3D_M_vMulScalarVector(&stPosition, _p_stKey1->xDistMaster, p_Vect1);
        POS_fn_vSetTranslationVectorInlined(_p_stCompletePosition, &stPosition);
    }
    else if (_uwInterpolated == 0x0000)
    {
        MTH3D_tdstVector stTrans;

        MAT_fn_vApplyOnVector(&stScale, _p_stCompletePosition, &gp_a3_xVectors[_p_stChannel->uwNumOfLocalPivotPos]);
        MTH3D_M_vLinearInterpolVector(&stPosition, (MTH3D_tdstVector *)_p_stKey1->a3_xWorldPivotPosition, (MTH3D_tdstVector *)_p_stKey2->a3_xWorldPivotPosition, _xT);
        MTH3D_M_vSubVector(&stTrans, &stPosition, &stScale);
        POS_fn_vSetTranslationVectorInlined(_p_stCompletePosition, &stTrans);
    }
    else if (MTH_M_bGreater(_p_stKey1->xDistMaster, xEps) || MTH_M_bGreater(_p_stKey2->xDistMaster, xEps))
    {
        p_Vect1 = &gp_a3_xVectors[_p_stKey1->uwNumOfPosition];
        if ((_p_stKey1->uwMask & SEB_xMaskZeroAngCentre) != 0x0000)
        {
            xCoef1 = MTH_M_xAdd(MTH_M_xMul(MTH_M_xSub(_p_stKey2->xDistMaster, _p_stKey1->xDistMaster), _xT), _p_stKey1->xDistMaster);
            stPosition.xX = MTH_M_xMul(xCoef1, p_Vect1->xX);
            stPosition.xY = MTH_M_xMul(xCoef1, p_Vect1->xY);
            stPosition.xZ = MTH_M_xMul(xCoef1, p_Vect1->xZ);
            POS_fn_vSetTranslationVectorInlined(_p_stCompletePosition, &stPosition);
        }
        else
        {
            p_Vect2 = &gp_a3_xVectors[_p_stKey2->uwNumOfPosition];
            swOmega = _p_stKey1->uwAngObjCentre;
            swCosOmega = ax_SinTab[swOmega];
            if (swCosOmega != 0)
            {
                xSinOmega = (float)MTH_M_xInv(swCosOmega);
                swTbyOmega = (signed short)MTH_M_xMul(_xT, swOmega);
                xCoef1 = MTH_M_xMul(ax_SinTab[swOmega - swTbyOmega], xSinOmega);
                xCoef2 = MTH_M_xMul(ax_SinTab[swTbyOmega], xSinOmega);
            }
            else
            {
                xCoef1 = MTH_M_xSub(xOne, _xT);
                xCoef2 = _xT;
            }
            xSinOmega = ((double)_p_stKey2->xDistMaster - _p_stKey1->xDistMaster) * _xT + _p_stKey1->xDistMaster;
            xCoef1 = xCoef1 * xSinOmega;
            xCoef2 = xCoef2 * xSinOmega;
            MTH3D_M_vMul2AddVector(&stPosition, xCoef1, p_Vect1, xCoef2, p_Vect2);
            POS_fn_vSetTranslationVectorInlined(_p_stCompletePosition, &stPosition);
        }
    }
}

/* 0x00446070 */
void fn_vUpdateFrame(void * _p_stSuperObject,tdstFrame3d * _p_stFrame,tdstAnim3d * _p_stAnim3d,unsigned short _uwFrame)
{
    tdstA3dGENERAL  *p_stCurrentA3dGENERAL;
    tdstOnlyFrame   *p_stCurrentOnlyFrame;
    tdstChannel  *p_stCurrentChannel;
    tdstElement3d   *p_stCurrentElement3d;
    unsigned short   uwT_NTTO;
    unsigned short   uwCnt1;
    unsigned short   uwCorrectedFrame;
    unsigned short   uwNumOfA3dGENERAL;

    (void)_p_stSuperObject;
    if (_p_stAnim3d->ucFlagMergeAnim)
    {
        fn_vUpdateFrameForInterAnim(_p_stSuperObject, _p_stFrame, _p_stAnim3d, _uwFrame);
        return;
    }

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return;
    if (_p_stFrame->p_stAnim == _p_stAnim3d && _p_stFrame->uwFrameNumber == _uwFrame)
        return;

    _p_stFrame->p_stAnim = _p_stAnim3d;
    _p_stFrame->uwFrameNumber = _uwFrame;
    _p_stFrame->ucMatrixUpdated = FALSE;

    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, _uwFrame);
    uwCorrectedFrame = (unsigned short)(_uwFrame - p_stCurrentA3dGENERAL->uwStartFrame);

    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwCorrectedFrame];
    uwT_NTTO = p_stCurrentOnlyFrame->uwNumOfSavedFrame;

    if (p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == SEB_Invalid)
    {
        if (_p_stFrame->p_stAngularSpeedMatrix != NULL)
            HMU_fn_vFree((void **)&_p_stFrame->p_stAngularSpeedMatrix, 1);
        _p_stFrame->p_stAngularSpeedMatrix = NULL;
    }
    else
    {
        float a4_xQuat[4];
        if (_p_stFrame->p_stAngularSpeedMatrix == NULL)
            _p_stFrame->p_stAngularSpeedMatrix = HMU_fn_p_vMalloc(sizeof(MTH3D_tdstMatrix), 1);
        fn_v_ExpandQuat(a4_xQuat,
            gp_a4_xQuaternions[p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat]);
        fn_v_QuatToMatrix((float (*)[3])_p_stFrame->p_stAngularSpeedMatrix, a4_xQuat);
    }

    if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == SEB_Invalid)
        _p_stFrame->p_stLinearSpeedVector = NULL;
    else
        _p_stFrame->p_stLinearSpeedVector = &gp_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector];

    if (p_stCurrentOnlyFrame->uwHierarchyNbCouples)
        _p_stFrame->stHierarchy.d_stCouples = &gp_stHierarchies[p_stCurrentOnlyFrame->uwNumOfFirstHierarchyCouple];
    else
        _p_stFrame->stHierarchy.d_stCouples = NULL;
    _p_stFrame->stHierarchy.ulNbOfCouples = p_stCurrentOnlyFrame->uwHierarchyNbCouples;

    _p_stFrame->stDeformation.ulNbOfDeformationLinks = p_stCurrentOnlyFrame->uwDeformationNb;
    if (p_stCurrentOnlyFrame->uwDeformationNb)
        _p_stFrame->stDeformation.d_stDeformationLinks = &gp_stDeformations[p_stCurrentOnlyFrame->uwNumOfFirstDeformation];
    else
        _p_stFrame->stDeformation.d_stDeformationLinks = NULL;

    p_stCurrentElement3d = _p_stFrame->p_stArrayOfElts3d;
    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; uwCnt1++)
    {
        unsigned short *p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwT_NTTO];

        if (*p_CurrentFrameNumOfNTTO != (unsigned short)0xFFFF)
        {
            p_stCurrentElement3d->wElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucNumberInTable;
            p_stCurrentElement3d->ucChannelNumber = (unsigned char)(p_stCurrentChannel->uwChannelNumber);
            p_stCurrentElement3d->bf1ActiveStatus = TRUE;
            p_stCurrentElement3d->eTypeOfElement = (tdeTypeOfElement)(gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject & 0x00FF);
            p_stCurrentElement3d->ucTransparency = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucTransparency;
            p_stCurrentElement3d->ucAnimLevel = 0;
        }
        else
        {
            p_stCurrentElement3d->wElement = 0x7FFF;
            p_stCurrentElement3d->ucChannelNumber = (unsigned char)p_stCurrentChannel->uwChannelNumber;
            p_stCurrentElement3d->bf1ActiveStatus = TRUE;
            p_stCurrentElement3d->eTypeOfElement = TE_EmptyObject;
            p_stCurrentElement3d->ucTransparency = 0;
            p_stCurrentElement3d->ucAnimLevel = 0xFF;
        }

        p_stCurrentChannel++;
        p_stCurrentElement3d++;
    }
}

/* 0x004462E0 */
void fn_vUpdateFrameMatrix(void *_p_stSuperObject, tdstFrame3d *_p_stFrame, tdstAnim3d *_p_stAnim3d, float _xFrame, unsigned char ucForceUpdate, tdstAChannel *d_stChannelArray)
{
    tdstA3dGENERAL *p_stCurrentA3dGENERAL;
    tdstChannel *p_stCurrentChannel;
    unsigned short uwNumOfSavedFrame;
    unsigned short uwFrameOffset;
    unsigned short uwCnt1;
    ACP_tdxBool bHierarchized;
    double xNoInterpol;
    unsigned short *p_CurrentFrameNumOfNTTO;
    tdstKeyFrame *p_stCurrentKeyFrame;
    tdstKeyFrame *p_stOldKeyFrame;
    double xDT;
    unsigned short uwNumOfA3dGENERAL;
    double xTmp;

    if (_p_stAnim3d->ucFlagMergeAnim)
    {
        fn_vUpdateFrameMatrixForInterAnim(_p_stSuperObject, _p_stFrame, _p_stAnim3d, _xFrame, ucForceUpdate, d_stChannelArray);
        return;
    }

    _p_stFrame->ucMatrixUpdated = 1;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, (int)_xFrame);
    uwFrameOffset = (unsigned short)((int)_xFrame - p_stCurrentA3dGENERAL->uwStartFrame);

    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwNumOfSavedFrame = gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwFrameOffset].uwNumOfSavedFrame;

    if (!PLA_bCheckDistForInterpol(_p_stSuperObject))
        xNoInterpol = 0.0f;
    else
        xNoInterpol = 1.0f;

    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; uwCnt1++)
    {
        if ((p_stCurrentChannel->uwChannelNumber != 0xFFFF) && !d_stChannelArray[p_stCurrentChannel->uwChannelNumber].bControlledChannel && !_p_stFrame->p_stArrayOfElts3d[uwCnt1].ucAnimLevel)
        {
            p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwNumOfSavedFrame];
            p_stOldKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF + uwFrameOffset]];

            if (p_stOldKeyFrame->uwMask & 0x80)
            {
                if (p_stOldKeyFrame->uwMask & 0x200)
                {
                    p_stCurrentKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF]];
                    xDT = MTH_M_xDiv(((double)_xFrame - p_stOldKeyFrame->uwFrameNumber), MTH_M_xLongToReal(p_stCurrentA3dGENERAL->uwNumberOfFrames + p_stCurrentKeyFrame->uwFrameNumber - p_stOldKeyFrame->uwFrameNumber));
                }
                else
                {
                    p_stCurrentKeyFrame = p_stOldKeyFrame;
                    xDT = 0.0f;
                }
            }
            else
            {
                p_stCurrentKeyFrame = p_stOldKeyFrame + 1;
                if (p_stCurrentKeyFrame->uwFrameNumber == p_stOldKeyFrame->uwFrameNumber)
                    xDT = 0.0f;
                else
                    xDT = MTH_M_xDiv(((double)_xFrame - p_stOldKeyFrame->uwFrameNumber), MTH_M_xLongToReal(p_stCurrentKeyFrame->uwFrameNumber - p_stOldKeyFrame->uwFrameNumber));
            }

            if ((p_stOldKeyFrame->swInterpolationParameter != 0) && (xDT != 0.0f))
            {
                xTmp = p_stCurrentKeyFrame->swInterpolationParameter * (1.0 / 8192.0f);
                xDT = xDT * (1.0f + xDT * xTmp - xTmp);
            }
            xDT *= xNoInterpol;

            if (gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject != (unsigned short)0xFFFF)
                bHierarchized = (ACP_tdxBool)(gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject & 0x0800);
            else
                bHierarchized = FALSE;

            fn_v_InterpolBetweenKeys(p_stOldKeyFrame, p_stCurrentKeyFrame, p_stCurrentChannel, d_stChannelArray[p_stCurrentChannel->uwChannelNumber].hSupObject->hLocalMatrix, bHierarchized, xDT);
        }
        p_stCurrentChannel++;
    }
}

/* 0x00446540 */
MTH3D_tdstVector* fn_p_stGetLinearSpeedVector(tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame)
{
    tdstA3dGENERAL* p_stCurrentA3dGENERAL;

    if (_p_stAnim3d->ucFlagMergeAnim)
        return fn_p_stGetLinearSpeedVectorForInterAnim(_p_stAnim3d, _uwFrame);
    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return NULL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(_p_stAnim3d->uwNumOfA3dGENERAL, _uwFrame);
    _uwFrame -= p_stCurrentA3dGENERAL->uwStartFrame;
    {
        tdstOnlyFrame* p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];
        if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == 0xFFFF)
            return NULL;
        return &gp_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector];
    }
}

/* 0x004465D0 */
MTH3D_tdstMatrix *fn_p_stGetAngularSpeedMatrix(tdstAnim3d *_p_stAnim3d, unsigned short _uwFrame,
                                                       MTH3D_tdstMatrix *p_stMatrix)
{
    unsigned short uwNumOfA3dGENERAL;
    tdstA3dGENERAL *p_stCurrentA3dGENERAL;
    tdstOnlyFrame *p_stCurrentOnlyFrame;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return NULL;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, _uwFrame);

    _uwFrame -= p_stCurrentA3dGENERAL->uwStartFrame;

    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];

    if (p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == SEB_Invalid)
    {
        return NULL;
    }
    else
    {
        float a4_xQuatOri[4];

        fn_v_ExpandQuat(a4_xQuatOri,gp_a4_xQuaternions[p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat]);
        fn_v_QuatToMatrix((float (*)[3])(p_stMatrix), a4_xQuatOri);

        return p_stMatrix;
    }
}

MTH3D_tdstVector g_stTempoVector;

/* 0x00446670 */
MTH3D_tdstVector* fn_p_stGetLinearSpeedVectorForInterAnim(tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame)
{
    tdstA3dGENERAL_ForTransitions* p_stCurrentA3dGENERAL;
    tdstA3dGENERAL* p_stPreviousA3dGeneral;
    tdstA3dGENERAL* p_stNextA3dGeneral;
    tdstOnlyFrame* p_stPreviousOnlyFrame;
    tdstOnlyFrame* p_stCurrentOnlyFrame;
    float fRatio;
    unsigned short uwNumOfA3dGENERAL;
    MTH3D_tdstVector stPreviousSpeed;
    MTH3D_tdstVector stNextSpeed;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return NULL;
    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERALForTransitions(uwNumOfA3dGENERAL);
    p_stPreviousA3dGeneral = fn_p_GetA3dGENERAL(p_stCurrentA3dGENERAL->uwPrevious, p_stCurrentA3dGENERAL->uwPreviousFrame);
    p_stNextA3dGeneral = fn_p_GetA3dGENERAL(p_stCurrentA3dGENERAL->uwNext, 0);
    p_stPreviousOnlyFrame = &gp_stOnlyFrames[p_stPreviousA3dGeneral->uwNumOfFirstOnlyFrame + p_stCurrentA3dGENERAL->uwPreviousFrame];
    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stNextA3dGeneral->uwNumOfFirstOnlyFrame];
    fRatio = (double)_uwFrame / (double)_p_stAnim3d->uwNumberOfFrames;
    if (fRatio != 0.0f)
        fRatio = ((double)fRatio * p_stCurrentA3dGENERAL->xNLParameter + 1.0f - p_stCurrentA3dGENERAL->xNLParameter) * fRatio;
    if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == 0xFFFF)
    {
        memset(&stNextSpeed, 0, sizeof(stNextSpeed));
    }
    else
        stNextSpeed = gp_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector];
    if (p_stPreviousOnlyFrame->uwNumOfSpeedVector == 0xFFFF)
    {
        memset(&stPreviousSpeed, 0, sizeof(stPreviousSpeed));
    }
    else
        stPreviousSpeed = gp_a3_xVectors[p_stPreviousOnlyFrame->uwNumOfSpeedVector];
    MTH3D_M_vSubVector(&g_stTempoVector, &stNextSpeed, &stPreviousSpeed);
    MTH3D_M_vMulScalarVector(&g_stTempoVector, fRatio, &g_stTempoVector);
    MTH3D_M_vAddVector(&g_stTempoVector, &stPreviousSpeed, &g_stTempoVector);
    return &g_stTempoVector;
}

/* 0x00446850 */
void fn_vUpdateFrameForInterAnim(void *_p_stSuperObject, tdstFrame3d *_p_stFrame, tdstAnim3d *_p_stAnim3d, unsigned short _uwFrame)
{
    float a4_xQuatOri[4];
    unsigned short uwT_NTTO;
    unsigned short uwCnt1;
    tdstElement3d *p_stCurrentElement3d;
    unsigned short *p_CurrentFrameNumOfNTTO;
    unsigned short uwNumOfA3dGENERAL;
    tdstA3dGENERAL_ForTransitions *p_stA3dGENERAL;
    tdstA3dGENERAL *p_stPreviousA3dGeneral;
    tdstOnlyFrame *p_stCurrentOnlyFrame;
    tdstChannel *p_stCurrentChannel;
    unsigned short uwNumOfSavedFrame;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return;
    if (_p_stFrame->p_stAnim == _p_stAnim3d && _p_stFrame->uwFrameNumber == _uwFrame)
        return;

    _p_stFrame->p_stAnim = _p_stAnim3d;
    _p_stFrame->uwFrameNumber = _uwFrame;
    _p_stFrame->ucMatrixUpdated = FALSE;

    p_stA3dGENERAL = fn_p_GetA3dGENERALForTransitions(uwNumOfA3dGENERAL);
    p_stPreviousA3dGeneral = fn_p_GetA3dGENERAL(p_stA3dGENERAL->uwPrevious, p_stA3dGENERAL->uwPreviousFrame);
    p_stCurrentChannel = &gp_stChannels[p_stPreviousA3dGeneral->uwNumOfFirstChannel];
    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stPreviousA3dGeneral->uwNumOfFirstOnlyFrame + p_stA3dGENERAL->uwPreviousFrame];
    uwNumOfSavedFrame = p_stCurrentOnlyFrame->uwNumOfSavedFrame;

    if (p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == 0xFFFF)
    {
        if (_p_stFrame->p_stAngularSpeedMatrix != NULL)
            HMU_fn_vFree((void **)&_p_stFrame->p_stAngularSpeedMatrix, 1);
        _p_stFrame->p_stAngularSpeedMatrix = NULL;
    }
    else
    {
        if (_p_stFrame->p_stAngularSpeedMatrix == NULL)
            _p_stFrame->p_stAngularSpeedMatrix = HMU_fn_p_vMalloc(sizeof(MTH3D_tdstMatrix), 1);
        fn_v_ExpandQuat(a4_xQuatOri, gp_a4_xQuaternions[p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat]);
        fn_v_QuatToMatrix((float (*)[3])_p_stFrame->p_stAngularSpeedMatrix, a4_xQuatOri);
    }

    if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == 0xFFFF)
        _p_stFrame->p_stLinearSpeedVector = NULL;
    else
        _p_stFrame->p_stLinearSpeedVector = &gp_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector];

    if (p_stCurrentOnlyFrame->uwHierarchyNbCouples != 0)
        _p_stFrame->stHierarchy.d_stCouples = &gp_stHierarchies[p_stCurrentOnlyFrame->uwNumOfFirstHierarchyCouple];
    else
        _p_stFrame->stHierarchy.d_stCouples = NULL;
    _p_stFrame->stHierarchy.ulNbOfCouples = p_stCurrentOnlyFrame->uwHierarchyNbCouples;

    _p_stFrame->stDeformation.ulNbOfDeformationLinks = p_stCurrentOnlyFrame->uwDeformationNb;
    if (p_stCurrentOnlyFrame->uwDeformationNb != 0)
        _p_stFrame->stDeformation.d_stDeformationLinks = &gp_stDeformations[p_stCurrentOnlyFrame->uwNumOfFirstDeformation];
    else
        _p_stFrame->stDeformation.d_stDeformationLinks = NULL;

    p_stCurrentElement3d = _p_stFrame->p_stArrayOfElts3d;
    for (uwCnt1 = 0; uwCnt1 < p_stPreviousA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwNumOfSavedFrame];
        if (*p_CurrentFrameNumOfNTTO != 0xFFFF)
        {
            p_stCurrentElement3d->wElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucNumberInTable;
            p_stCurrentElement3d->ucChannelNumber = (unsigned char)p_stCurrentChannel->uwChannelNumber;
            p_stCurrentElement3d->bf1ActiveStatus = TRUE;
            p_stCurrentElement3d->eTypeOfElement = (tdeTypeOfElement)(gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject & 0x00FF);
            p_stCurrentElement3d->ucTransparency = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucTransparency;
            p_stCurrentElement3d->ucAnimLevel = 0;
        }
        else
        {
            p_stCurrentElement3d->wElement = 0x7FFF;
            p_stCurrentElement3d->ucChannelNumber = (unsigned char)p_stCurrentChannel->uwChannelNumber;
            p_stCurrentElement3d->bf1ActiveStatus = TRUE;
            p_stCurrentElement3d->eTypeOfElement = TE_EmptyObject;
            p_stCurrentElement3d->ucTransparency = 0;
            p_stCurrentElement3d->ucAnimLevel = 0xFF;
        }
        p_stCurrentChannel++;
        p_stCurrentElement3d++;
    }
}

/* 0x00446AB0 */
void fn_vUpdateFrameMatrixForInterAnim(void *_p_stSuperObject, tdstFrame3d *_p_stFrame, tdstAnim3d *_p_stAnim3d, float _xFrame, unsigned char ucForceUpdate, tdstAChannel *d_stChannelArray)
{
    tdstKeyFrame OldKeyFrame2;
    tdstKeyFrame CurrentKeyFrame2;
    tdstA3dGENERAL_ForTransitions *p_stA3dGENERAL;
    tdstA3dGENERAL *p_stPreviousA3dGeneral;
    tdstA3dGENERAL *p_stNextA3dGeneral;
    tdstChannel *p_stPreviousChannel;
    tdstChannel *p_stNextChannel;
    unsigned short uwPreviousT_NTTO;
    unsigned short uwCnt1;
    ACP_tdxBool bHierarchized;
    unsigned short *p_PreviousFrameNumOfNTTO;
    tdstKeyFrame *p_stPreviousKeyFrame;
    tdstKeyFrame *p_stNextKeyFrame;
    tdstKeyFrame *p_stCurrentKeyFrame;
    tdstKeyFrame *p_stOldKeyFrame;
    float xDT;
    unsigned short uwNumOfA3dGENERAL;
    tdstAChannel *p_stAChannel;
    fn_vUpdateFrameForInterAnim(_p_stSuperObject, _p_stFrame, _p_stAnim3d, (unsigned short)_xFrame);

    if (_p_stFrame->ucMatrixUpdated && !ucForceUpdate)
        return;

    _p_stFrame->ucMatrixUpdated = 1;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stA3dGENERAL = fn_p_GetA3dGENERALForTransitions(uwNumOfA3dGENERAL);
    p_stPreviousA3dGeneral = fn_p_GetA3dGENERAL(p_stA3dGENERAL->uwPrevious, p_stA3dGENERAL->uwPreviousFrame);
    p_stNextA3dGeneral = fn_p_GetA3dGENERAL(p_stA3dGENERAL->uwNext, 0);

    p_stPreviousChannel = &gp_stChannels[p_stPreviousA3dGeneral->uwNumOfFirstChannel];
    uwPreviousT_NTTO = gp_stOnlyFrames[p_stPreviousA3dGeneral->uwNumOfFirstOnlyFrame + p_stA3dGENERAL->uwPreviousFrame].uwNumOfSavedFrame;
    p_stNextChannel = &gp_stChannels[p_stNextA3dGeneral->uwNumOfFirstChannel];

    for (uwCnt1 = 0; uwCnt1 < p_stPreviousA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        if ((p_stPreviousChannel->uwChannelNumber != 0xFFFF) && !d_stChannelArray[p_stPreviousChannel->uwChannelNumber].bControlledChannel)
        {
            p_stAChannel = &d_stChannelArray[p_stPreviousChannel->uwChannelNumber];
            p_PreviousFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stPreviousChannel->uwNumOfFirstFrame + uwPreviousT_NTTO];
            p_stOldKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stPreviousChannel->ulNumOfFirstFrameKF + p_stA3dGENERAL->uwPreviousFrame]];

            if (p_stOldKeyFrame->uwMask & 0x80)
            {
                if (p_stOldKeyFrame->uwMask & 0x200)
                    p_stPreviousKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stPreviousChannel->ulNumOfFirstFrameKF]];
                else
                    p_stPreviousKeyFrame = p_stOldKeyFrame;
            }
            else
                p_stPreviousKeyFrame = p_stOldKeyFrame;

            p_stCurrentKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stNextChannel->ulNumOfFirstFrameKF]];
            if (p_stCurrentKeyFrame->uwMask & 0x80)
            {
                if (p_stCurrentKeyFrame->uwMask & 0x200)
                    p_stNextKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stNextChannel->ulNumOfFirstFrameKF]];
                else
                    p_stNextKeyFrame = p_stCurrentKeyFrame;
            }
            else
                p_stNextKeyFrame = p_stCurrentKeyFrame;

            xDT = _xFrame / _p_stAnim3d->uwNumberOfFrames;

            if (xDT != 0.0f)
                xDT = xDT * (1.0f + (double)xDT * p_stA3dGENERAL->xNLParameter - p_stA3dGENERAL->xNLParameter);

            if (gp_stNTTO[*p_PreviousFrameNumOfNTTO].uwTypeOfObject != (unsigned short)0xFFFF)
                bHierarchized = (ACP_tdxBool)(gp_stNTTO[*p_PreviousFrameNumOfNTTO].uwTypeOfObject & 0x0800);
            else
                bHierarchized = FALSE;

            memcpy(&OldKeyFrame2, p_stPreviousKeyFrame, sizeof(tdstKeyFrame));
            memcpy(&CurrentKeyFrame2, p_stNextKeyFrame, sizeof(tdstKeyFrame));
            OldKeyFrame2.uwMask = 0x380;
            CurrentKeyFrame2.uwMask = 0x380;

            fn_v_InterpolBetweenKeys(&OldKeyFrame2, &CurrentKeyFrame2, p_stPreviousChannel, p_stAChannel->hSupObject->hLocalMatrix, bHierarchized, xDT);
        }
        p_stPreviousChannel++;
        p_stNextChannel++;
    }
}

/* 0x00446CD0 */
tdstCouple* fn_p_stGetHierarchy(tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame, unsigned int* p_ulNewNbCouples)
{
    tdstOnlyFrame* p_stCurrentOnlyFrame;
    tdstA3dGENERAL* p_stCurrentA3dGENERAL;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        _uwFrame = _p_stAnim3d->uwNumberOfFrames - 1;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(_p_stAnim3d->uwNumOfA3dGENERAL, _uwFrame);
    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];
    *p_ulNewNbCouples = p_stCurrentOnlyFrame->uwHierarchyNbCouples;
    if (p_stCurrentOnlyFrame->uwHierarchyNbCouples)
        return &gp_stHierarchies[p_stCurrentOnlyFrame->uwNumOfFirstHierarchyCouple];
    return NULL;
}


/* 0x00446D40 */
tdstAnim3d* fn_p_stCreateIntermediateAnimation(tdstAnim3d* p_stPreviousAnim, tdstAnim3d* p_stNextAnim, unsigned short uwPreviousFrame, unsigned int ulNumberOfFramesForIntermAnim, float xNLParameter)
{
    tdstAnim3d* p_stNewAnim;
    tdstA3dGENERAL_ForTransitions* p_stA3dGENERAL;
    tdstA3dGENERAL* p_stCurrentA3dGENERAL;
    tdstA3dGENERAL* p_stNextA3dGENERAL;
    tdstMorphData ax_stTempoMorphArray[64];
    tdstChannel* p_stCurrentChannel;
    tdstChannel* p_stNextChannel;
    unsigned short uwT_CurrentNTTO;
    unsigned short uwT_NextNTTO;
    int iNbMorphTask;
    unsigned short uwCnt1;
    unsigned short uwCnt2;
    unsigned short* p_CurrentFrameNumOfNTTO;
    unsigned short* p_NextFrameNumOfNTTO;
    unsigned short uwNumOfA3dGENERAL;

    if (p_stPreviousAnim->ucFlagMergeAnim == 1)
        return NULL;

    uwNumOfA3dGENERAL = p_stPreviousAnim->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, uwPreviousFrame);
    uwNumOfA3dGENERAL = p_stNextAnim->uwNumOfA3dGENERAL;
    p_stNextA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, 0);

    p_stNewAnim = (tdstAnim3d*)HMU_fn_p_vMalloc(sizeof(tdstAnim3d), 1);
    if (p_stNewAnim == NULL)
        return NULL;

    p_stNewAnim->uwNumberOfFrames = (unsigned short)ulNumberOfFramesForIntermAnim;
    p_stNewAnim->ucFrameRate = p_stPreviousAnim->ucFrameRate;
    p_stNewAnim->ucMaxNumberOfElements = p_stPreviousAnim->ucMaxNumberOfElements;
    p_stNewAnim->d_stAnimEvent = NULL;
    p_stNewAnim->ucNumberOfEvents = 0;

    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwT_CurrentNTTO = gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwPreviousFrame].uwNumOfSavedFrame;
    p_stNextChannel = &gp_stChannels[p_stNextA3dGENERAL->uwNumOfFirstChannel];
    uwT_NextNTTO = gp_stOnlyFrames[p_stNextA3dGENERAL->uwNumOfFirstOnlyFrame].uwNumOfSavedFrame;
    iNbMorphTask = 0;

    for (uwCnt1 = 0; (uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels) && (iNbMorphTask < 64); uwCnt1++)
    {
        p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwT_CurrentNTTO];
        p_NextFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stNextChannel->uwNumOfFirstFrame + uwT_NextNTTO];
        if (((unsigned char)gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject == 0) && ((unsigned char)gp_stNTTO[*p_NextFrameNumOfNTTO].uwTypeOfObject == 0)
            && (gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucNumberInTable != gp_stNTTO[*p_NextFrameNumOfNTTO].ucNumberInTable))
        {
            for (uwCnt2 = 0; (uwCnt2 < ulNumberOfFramesForIntermAnim) && (64 > iNbMorphTask); uwCnt2++)
            {
                ax_stTempoMorphArray[iNbMorphTask].ucNbTarget = 1;
                ax_stTempoMorphArray[iNbMorphTask].a_xIndexTargetMT[0] = gp_stNTTO[*p_NextFrameNumOfNTTO].ucNumberInTable;
                ax_stTempoMorphArray[iNbMorphTask].a_ucMorphingAmountMT[0] = (uwCnt2 * 100) / ulNumberOfFramesForIntermAnim;
                ax_stTempoMorphArray[iNbMorphTask].uwChannelNumber = uwCnt1;
                ax_stTempoMorphArray[iNbMorphTask].uwFrameNumber = uwCnt2;
                iNbMorphTask++;
            }
        }
        p_stCurrentChannel++;
        p_stNextChannel++;
    }

    if (iNbMorphTask == 0)
    {
        p_stNewAnim->d_stMorphDataArray = NULL;
    }
    else
    {
        p_stNewAnim->d_stMorphDataArray = (tdstMorphData*)HMU_fn_p_vMalloc(iNbMorphTask * sizeof(tdstMorphData), 1);
        if (p_stNewAnim->d_stMorphDataArray != NULL)
            memcpy(p_stNewAnim->d_stMorphDataArray, ax_stTempoMorphArray, iNbMorphTask * sizeof(tdstMorphData));
    }

    p_stNewAnim->ucFlagMergeAnim = 1;
    p_stA3dGENERAL = fn_p_stFindFreeMergeA3dGeneral(&p_stNewAnim->uwNumOfA3dGENERAL);
    if (p_stA3dGENERAL != NULL)
    {
        p_stA3dGENERAL->uwPrevious = p_stPreviousAnim->uwNumOfA3dGENERAL;
        p_stA3dGENERAL->uwNext = p_stNextAnim->uwNumOfA3dGENERAL;
        p_stA3dGENERAL->uwPreviousFrame = uwPreviousFrame;
        p_stA3dGENERAL->uwNumberOfMorphData = (unsigned short)iNbMorphTask;
        p_stA3dGENERAL->xNLParameter = xNLParameter;
        return p_stNewAnim;
    }
    return NULL;
}

/* 0x00447000 */
void fn_vDeleteIntermediateAnimation(tdstAnim3d* p_stTempoAnim)
{
    fn_vReleaseMergeA3dGeneral(p_stTempoAnim->uwNumOfA3dGENERAL);
    if (p_stTempoAnim->d_stMorphDataArray != NULL)
        HMU_fn_vFree(&p_stTempoAnim->d_stMorphDataArray, 1);
    HMU_fn_vFree(&p_stTempoAnim, 1);
}

/* 0x00447040 */
int fn_bTestSamePosition(tdstAnim3d *p_stPreviousAnim, tdstAnim3d *p_stNextAnim, unsigned short uwPreviousFrame)
{
    tdstA3dGENERAL *p_stPreviousA3dGeneral;
    tdstA3dGENERAL *p_stNextA3dGeneral;
    tdstChannel *p_stPreviousChannel;
    tdstChannel *p_stNextChannel;
    tdstKeyFrame *p_stOldKeyFrame;
    tdstKeyFrame *p_stNewKeyFrame;
    tdstKeyFrame *p_stPreviousKeyFrame;
    tdstKeyFrame *p_stNextKeyFrame;
    tdstKeyFrame *a256_p_stPrevKeyFrames[256];
    tdstKeyFrame *a256_p_stNextKeyFrames[256];
    unsigned short uwCnt1;
    int lPreviousFrame;
    int lNextFrame;
    int iKF;

    memset(a256_p_stPrevKeyFrames, 0, sizeof(a256_p_stPrevKeyFrames));
    memset(a256_p_stNextKeyFrames, 0, sizeof(a256_p_stNextKeyFrames));

    p_stPreviousA3dGeneral = fn_p_GetA3dGENERAL(p_stPreviousAnim->uwNumOfA3dGENERAL, uwPreviousFrame);
    p_stPreviousChannel = &gp_stChannels[p_stPreviousA3dGeneral->uwNumOfFirstChannel];
    lPreviousFrame = uwPreviousFrame;
    for (uwCnt1 = 0; uwCnt1 < p_stPreviousA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        if (p_stPreviousChannel->uwChannelNumber != 0xFFFF)
        {
            iKF = gp_FramesKFIndex[p_stPreviousChannel->ulNumOfFirstFrameKF + lPreviousFrame];
            p_stOldKeyFrame = &gp_stKeyFrames[iKF];
            if (p_stOldKeyFrame->uwMask & 0x80)
            {
                if (p_stOldKeyFrame->uwMask & 0x200)
                    p_stPreviousKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stPreviousChannel->ulNumOfFirstFrameKF]];
                else
                    p_stPreviousKeyFrame = p_stOldKeyFrame;
            }
            else
                p_stPreviousKeyFrame = p_stOldKeyFrame;
            a256_p_stPrevKeyFrames[uwCnt1] = p_stPreviousKeyFrame;
        }
    }

    p_stNextA3dGeneral = fn_p_GetA3dGENERAL(p_stNextAnim->uwNumOfA3dGENERAL, 0);
    p_stNextChannel = &gp_stChannels[p_stNextA3dGeneral->uwNumOfFirstChannel];
    lNextFrame = 0;
    for (uwCnt1 = 0; uwCnt1 < p_stNextA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        if (p_stNextChannel->uwChannelNumber != 0xFFFF)
        {
            iKF = gp_FramesKFIndex[p_stNextChannel->ulNumOfFirstFrameKF + lNextFrame];
            p_stNewKeyFrame = &gp_stKeyFrames[iKF];
            if (p_stNewKeyFrame->uwMask & 0x80)
            {
                if (p_stNewKeyFrame->uwMask & 0x200)
                    p_stNextKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stNextChannel->ulNumOfFirstFrameKF]];
                else
                    p_stNextKeyFrame = p_stNewKeyFrame;
            }
            else
                p_stNextKeyFrame = p_stNewKeyFrame;
            a256_p_stNextKeyFrames[uwCnt1] = p_stNextKeyFrame;
        }
    }

    for (uwCnt1 = 0; uwCnt1 < p_stPreviousA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        if (memcmp(&gp_a3_xVectors[a256_p_stPrevKeyFrames[uwCnt1]->uwNumOfPosition], &gp_a3_xVectors[a256_p_stNextKeyFrames[uwCnt1]->uwNumOfPosition], sizeof(MTH3D_tdstVector)))
            return FALSE;
        if (memcmp(&gp_a4_xQuaternions[a256_p_stPrevKeyFrames[uwCnt1]->uwNumOfQuatOri], &gp_a4_xQuaternions[a256_p_stNextKeyFrames[uwCnt1]->uwNumOfQuatOri], 8))
            return FALSE;
        if (memcmp(&gp_a3_xVectors[a256_p_stPrevKeyFrames[uwCnt1]->uwNumOfScaleValues], &gp_a3_xVectors[a256_p_stNextKeyFrames[uwCnt1]->uwNumOfScaleValues], sizeof(MTH3D_tdstVector)) || memcmp(&gp_a4_xQuaternions[a256_p_stPrevKeyFrames[uwCnt1]->uwNumOfQuatSca], &gp_a4_xQuaternions[a256_p_stNextKeyFrames[uwCnt1]->uwNumOfQuatSca], 8))
            return FALSE;
    }
    return TRUE;
}

/* 0x00447290 */
void fn_vUpdateFrameForSubAnim(void* _p_stSuperObject, tdstFrame3d* _p_stFrame, tdstAnim3d* _p_stAnim3d, unsigned short _uwFrame, unsigned char _ucAnimLevel)
{
    tdstA3dGENERAL* p_stCurrentA3dGENERAL;
    tdstChannel* p_stCurrentChannel;
    unsigned short uwT_NTTO;
    unsigned short uwCnt1;
    unsigned short uwCnt2;
    tdstElement3d* p_stCurrentElement3d;
    unsigned short* p_CurrentFrameNumOfNTTO;

    uwCnt1 = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwCnt1, _uwFrame);
    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwT_NTTO = *(unsigned short*)((int)gp_stOnlyFrames + (p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame) * sizeof(tdstOnlyFrame) + 0xc);

    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; p_stCurrentChannel++, uwCnt1++)
    {
        p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwT_NTTO];
        p_stCurrentElement3d = _p_stFrame->p_stArrayOfElts3d;
        for (uwCnt2 = 0; uwCnt2 < _p_stFrame->p_stAnim->ucMaxNumberOfElements; uwCnt2++)
        {
            if (p_stCurrentElement3d[uwCnt2].ucChannelNumber == p_stCurrentChannel->uwChannelNumber)
            {
                if (*p_CurrentFrameNumOfNTTO != 0xFFFF)
                {
                    p_stCurrentElement3d = (p_stCurrentElement3d[uwCnt2].wElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucNumberInTable, &p_stCurrentElement3d[uwCnt2]);
                    p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
                    p_stCurrentElement3d->bf1ActiveStatus = 1;
                    p_stCurrentElement3d->eTypeOfElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject;
                    p_stCurrentElement3d->ucTransparency = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucTransparency;
                    p_stCurrentElement3d->ucAnimLevel = _ucAnimLevel;
                }
                else
                {
                    p_stCurrentElement3d = &p_stCurrentElement3d[uwCnt2];
                    p_stCurrentElement3d->wElement = 0x7FFF;
                    p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
                    p_stCurrentElement3d->bf1ActiveStatus = 1;
                    p_stCurrentElement3d->eTypeOfElement = 2;
                    p_stCurrentElement3d->ucTransparency = 0;
                    p_stCurrentElement3d->ucAnimLevel = 0xFF;
                }
                break;
            }
        }
    }
}

/* the channel with this number in the animation shown */
static tdstChannel *fn_p_stGetChannelOfFrame(tdstFrame3d *_p_stFrame, unsigned short _uwChannelNumber)
{
    tdstA3dGENERAL_ForTransitions *p_stTransition;
    tdstA3dGENERAL *p_stA3dGENERAL;
    tdstChannel *p_stChannel;
    unsigned short uwCnt1;

    if (_p_stFrame->p_stAnim->ucFlagMergeAnim)
    {
        p_stTransition = fn_p_GetA3dGENERALForTransitions(_p_stFrame->p_stAnim->uwNumOfA3dGENERAL);
        p_stA3dGENERAL = fn_p_GetA3dGENERAL(p_stTransition->uwPrevious, p_stTransition->uwPreviousFrame);
    }
    else
        p_stA3dGENERAL = fn_p_GetA3dGENERAL(_p_stFrame->p_stAnim->uwNumOfA3dGENERAL, _p_stFrame->uwFrameNumber);

    p_stChannel = &gp_stChannels[p_stA3dGENERAL->uwNumOfFirstChannel];
    for (uwCnt1 = 0; uwCnt1 < p_stA3dGENERAL->uwNumberOfChannels; uwCnt1++, p_stChannel++)
        if (p_stChannel->uwChannelNumber == _uwChannelNumber)
            return p_stChannel;
    return NULL;
}

/* 0x00447410 */
void fn_vUpdateFrameMatrixForSubAnim(void *_p_stSuperObject, tdstFrame3d *_p_stFrame, tdstAnim3d *_p_stAnim3d, float _xFrame, tdstAChannel *d_stChannelArray, unsigned char _ucAnimLevel)
{
    tdstA3dGENERAL *p_stCurrentA3dGENERAL;
    tdstChannel *p_stCurrentChannel;
    tdstChannel *p_stMainChannel;
    unsigned short uwNumOfSavedFrame;
    unsigned short uwFrame;
    unsigned short uwCnt1;
    unsigned short *p_CurrentFrameNumOfNTTO;
    tdstKeyFrame *p_stCurrentKeyFrame;
    tdstKeyFrame *p_stOldKeyFrame;
    float xDT;
    unsigned short uwNumOfA3dGENERAL;
    double xTmp;
    ACP_tdxBool bHierarchized;

    uwFrame = (unsigned short)MTH_M_xRealToLong(_xFrame);
    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, MTH_M_xRealToLong(_xFrame));
    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwNumOfSavedFrame = gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwFrame].uwNumOfSavedFrame;

    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; uwCnt1++)
    {
        if ((p_stCurrentChannel->uwChannelNumber != 0xFFFF) && !d_stChannelArray[p_stCurrentChannel->uwChannelNumber].bControlledChannel)
        {
            p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwNumOfSavedFrame];
            p_stOldKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF + uwFrame]];

            if (p_stOldKeyFrame->uwMask & 0x80)
            {
                if (p_stOldKeyFrame->uwMask & 0x200)
                {
                    p_stCurrentKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF]];
                    xDT = MTH_M_xDiv(((double)_xFrame - p_stOldKeyFrame->uwFrameNumber), MTH_M_xLongToReal(p_stCurrentA3dGENERAL->uwNumberOfFrames + p_stCurrentKeyFrame->uwFrameNumber - p_stOldKeyFrame->uwFrameNumber));
                }
                else
                {
                    p_stCurrentKeyFrame = p_stOldKeyFrame;
                    xDT = 0.0f;
                }
            }
            else
            {
                p_stCurrentKeyFrame = p_stOldKeyFrame + 1;
                if (p_stCurrentKeyFrame->uwFrameNumber == p_stOldKeyFrame->uwFrameNumber)
                    xDT = 0.0f;
                else
                    xDT = MTH_M_xDiv(((double)_xFrame - p_stOldKeyFrame->uwFrameNumber), MTH_M_xLongToReal(p_stCurrentKeyFrame->uwFrameNumber - p_stOldKeyFrame->uwFrameNumber));
            }

            if ((p_stOldKeyFrame->swInterpolationParameter != 0) && (xDT != 0.0f))
            {
                xTmp = p_stCurrentKeyFrame->swInterpolationParameter * (1.0 / 8192.0f);
                xDT = xDT * (1.0f + xDT * xTmp - xTmp);
            }

            if (gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject != (unsigned short)0xFFFF)
                bHierarchized = (ACP_tdxBool)(gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject & 0x0800);
            else
                bHierarchized = FALSE;

            if (!PLA_bCheckDistForInterpol(_p_stSuperObject))
                xDT = 0.0f;

            if (GAM_g_eEdition == GAM_eRaymanArena)
            {
                /* there the matrices are made for the channels of the main animation only */
                p_stMainChannel = fn_p_stGetChannelOfFrame(_p_stFrame, p_stCurrentChannel->uwChannelNumber);
                if (p_stMainChannel != NULL)
                    fn_v_InterpolBetweenFileKeys(p_stOldKeyFrame, p_stCurrentKeyFrame, p_stCurrentChannel, p_stMainChannel, d_stChannelArray[p_stCurrentChannel->uwChannelNumber].hSupObject->hLocalMatrix, xDT);
            }
            else
                fn_v_InterpolBetweenKeys(p_stOldKeyFrame, p_stCurrentKeyFrame, p_stCurrentChannel, d_stChannelArray[p_stCurrentChannel->uwChannelNumber].hSupObject->hLocalMatrix, bHierarchized, xDT);
        }
        p_stCurrentChannel++;
    }
}

tdstEvent *fn_p_GetEventsAddress(struct tdstAnim3d_ *_p_stAnim3d, unsigned long _ulFrame, struct tdstObjectsTablesList_ *_h_ObjectsTablesListElement)
{
    return _p_stAnim3d->d_stAnimEvent;
}
