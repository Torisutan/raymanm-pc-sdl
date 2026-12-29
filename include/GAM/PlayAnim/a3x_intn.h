#ifndef __A3X_INTN_H__
#define __A3X_INTN_H__

#include "MTH/MTH3D.h"

typedef struct tdstA3dGENERAL_ForTransitions_
{
	unsigned short uwPrevious;
	unsigned short uwNext;
	unsigned short uwPreviousFrame;
	unsigned short uwNumberOfMorphData;
	float xNLParameter;
} tdstA3dGENERAL_ForTransitions;

struct tdstAChannel_;
struct tdstAnim3d_;
struct tdstCouple_;
struct tdstFrame3d_;
struct tdstCouple_*fn_p_stGetHierarchy(struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame, unsigned int* p_ulNewNbCouples);
struct tdstAnim3d_*fn_p_stCreateIntermediateAnimation(struct tdstAnim3d_* p_stPreviousAnim, struct tdstAnim3d_* p_stNextAnim, unsigned short uwPreviousFrame, unsigned int ulNumberOfFramesForIntermAnim, float xNLParameter);
void fn_vDeleteIntermediateAnimation(struct tdstAnim3d_* p_stTempoAnim);
int fn_bTestSamePosition(struct tdstAnim3d_ *p_stPreviousAnim, struct tdstAnim3d_ *p_stNextAnim, unsigned short uwPreviousFrame);
void fn_vUpdateFrameForSubAnim(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame, unsigned char _ucAnimLevel);
void fn_vUpdateFrameMatrixForSubAnim(void *_p_stSuperObject, struct tdstFrame3d_ *_p_stFrame, struct tdstAnim3d_ *_p_stAnim3d, float _xFrame, struct tdstAChannel_ *d_stChannelArray, unsigned char _ucAnimLevel);

#endif
