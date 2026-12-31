#ifndef A3X_GLOB_H
#define A3X_GLOB_H

#include "GAM/PlayAnim/Interpol/Specif/a3x_pref.h"
#define	KillChannels

#define	SEB_Invalid	0xFFFF

#define xZero		MTH_C_ZERO
#define xOne		MTH_C_ONE
#define xHalfOne	MTH_C_Inv2

#define xHalfPi		MTH_C_PiBy2
#define xPi			MTH_C_Pi
#define	xTwoPi		((SEB_xReal) 6.28318530718)

#define	xExpandValue	((SEB_xReal)3.05185094759971922971282082583e-5)
#define xCompactValue 32767.0f

#define	lEps		1
#define	lOne		32767
#define	lOneSubEps	32766

#define	lDecSin		3
#define	lNbSin		8192
#define	lNbSinDiv2	(lNbSin >> 1)
#define	lNbSinDiv4	(lNbSin >> 2)
#define	lNbSin34	(lNbSinDiv4 * 3)
#define	lMaskNbSin	(lNbSin - 1)

#define	SEB_xMaskQuatOri		0x0001
#define	SEB_xMaskQuatSca		0x0002
#define	SEB_xMaskScaleValues	0x0004
#define	SEB_xMaskPosition		0x0008
#define	SEB_xMaskAllLow			0x000F
#define	SEB_xMaskIdQuatOri		0x0010
#define	SEB_xMaskIdQuatSca		0x0020
#define	SEB_xMaskIdScaleValues	0x0040
#define	SEB_xMaskLastKey		0x0080
#define	SEB_xMaskZeroAngCentre	0x0100

#define	SEB_xTypeWrapLastKey		0x0200
#define	SEB_xTypeChangeOfHierarchy	0x0400
#define	SEB_xTypeHierarchized	0x0800
#define	SEB_xTypeSoundEvent		0x1000

typedef SEB_xReal		tdxMatrix33[3][3];
typedef SEB_xReal		tdxVector3[3];
typedef SEB_xReal		tdxQuater4[4];
typedef unsigned int	tdxULongVector3[3];
typedef signed short	tdxSShortQuater4[4];

typedef char			tdFileName[256];

typedef struct	tdstStackInfos_ {
	unsigned int	ulPosAlloc;
	unsigned int	ulStackPos;
	unsigned int	ulMaxPos;
	unsigned int	ulResetPos;
	unsigned int	ulFamilyPos;
}	tdstStackInfos;

typedef struct	tdstCuttedAnim_ {
	unsigned short	uwStartFrame;
	unsigned short	uwEndFrame;
	unsigned short	uwPrevAnim;
	unsigned short	uwNextAnim;
	unsigned short	uwMaxNumberOfElements;
	unsigned short	uwAlign;
}	tdstCuttedAnim;

typedef struct	tdstFileNTTO_ {
	unsigned short	uwTypeOfObject;
	unsigned short	ucNumberInTable;
	unsigned char	ucTransparency;
}	tdstFileNTTO;

typedef struct	tdstNTTO_ {
	unsigned short	uwTypeOfObject;
	unsigned short	ucNumberInTable;
	unsigned char	ucTransparency;
}	tdstNTTO;

typedef struct	tdstFileHierarchy_ {
	unsigned short	uwChild;
	unsigned short	uwFather;
}	tdstFileHierarchy;

typedef struct	tdstBinHierarchy_ {
	unsigned short	uwChild;
	unsigned short	uwFather;
}	tdstBinHierarchy;

typedef struct tdstHierarchy_ {
	unsigned short	uwChild;
	unsigned short	uwFather;
}	tdstHierarchy;

typedef struct	tdstFileOnlyFrame_ {
	unsigned short	uwNumOfAngularSpeedQuat;
	unsigned short	uwNumOfSpeedVector;

	unsigned short	uwHierarchyNbCouples;
	unsigned short	uwNumOfHierarchyCouples;

	unsigned short	uwNumOfSavedFrame;
	unsigned short	uwAlign;
}	tdstFileOnlyFrame;

typedef struct	tdstBinOnlyFrame_ {
	signed int		slNumOfAngularSpeedQuat;
	signed int		slNumOfSpeedVector;

	unsigned short	uwHierarchyNbCouples;
	unsigned short	uwNumOfSavedFrame;

	signed int		slNumOfHierarchyCouples;

	tdxQuater4		tdxAngularSpeedQuat;
	tdxVector3		tdxSpeedVector;
}	tdstBinOnlyFrame;

typedef struct	tdstOnlyFrame_ {
	unsigned short	uwNumOfAngularSpeedQuat;
	unsigned short	uwNumOfSpeedVector;

	unsigned short	uwHierarchyNbCouples;
	unsigned short	uwNumOfFirstHierarchyCouple;

	unsigned short	uwDeformationNb;
	unsigned short	uwNumOfFirstDeformation;

	unsigned short	uwNumOfSavedFrame;
}	tdstOnlyFrame;

typedef struct	tdstFileChannel_ {
	unsigned short	uwNumberOfKeys;
	unsigned short	uwChannelNumber;
	unsigned short	uwNumOfLocalPivotPos;
	unsigned short	uwAlign;
}	tdstFileChannel;

typedef struct	tdstBinChannel_ {
	unsigned short	uwNumberOfKeys;
	unsigned short	uwChannelNumber;
	signed int		slNumOfLocalPivotPos;

	signed int		slNumOfFrames;

	unsigned short	uwUsedChannel;
	unsigned short	uwGenerateChannel;

	tdxVector3		a3_xLocalPivotPos;
}	tdstBinChannel;

typedef struct	tdstChannel_ {
	unsigned short	uwNumberOfKeys;
	unsigned short	uwChannelNumber;
	unsigned short	uwNumOfLocalPivotPos;

	unsigned short	uwNumOfFirstFrame;
	unsigned int	ulNumOfFirstFrameKF;
	unsigned short	uwNumOfFirstKeyFrame;
	unsigned short	uwAlign;
}	tdstChannel;

typedef struct	tdstFrameKF_ {
	unsigned int	ulNumOfKeyFrame;
}	tdstFrameKF;

typedef struct	tdstFileFrame_ {
	unsigned short	uwNumOfNTTO;
}	tdstFileFrame;

typedef struct	tdstBinFrame_ {
	signed short	swNumberInTable;
	unsigned short	uwTypeOfObject;
	unsigned short	uwFrameNumber;
	unsigned char	ucTransparency;
	unsigned char	ucAlign;

	tdxQuater4		a4_xQuatOri;
	tdxQuater4		a4_xQuatSca;
	tdxVector3		a3_xScaleValues;
	tdxVector3		a3_xPosition;
	tdxVector3		a3_xWorldPivotPosition;
	SEB_xReal		xDistMaster;
	SEB_xReal		xInterpolationParameter;
	unsigned short	uwMask;
	unsigned short	uwAttribute;
	unsigned short	uwChildrenInHierarchy;

	signed int		slNumOfNTTO;

	signed int		slNumOfQuatOri;
	signed int		slNumOfQuatSca;
	signed int		slNumOfScaleValues;
	signed int		slNumOfPosition;
}	tdstBinFrame;

typedef struct	tdstFrame_ {

	unsigned short	uwNumOfNTTO;
}	tdstFrame;

typedef struct	tdstFileKeyFrame_ {
	unsigned short	uwFrameNumber;
	unsigned short	uwMask;

	unsigned short	uwNumOfQuatOri;
	unsigned short	uwNumOfQuatSca;
	unsigned short	uwNumOfScaleValues;
	unsigned short	uwNumOfPosition;
	signed short	swInterpolationParameter;
}	tdstFileKeyFrame;

typedef struct	tdstKeyFrame_ {
	tdxVector3		a3_xWorldPivotPosition;
	SEB_xReal		xDistMaster;

	unsigned short	uwFrameNumber;
	unsigned short	uwMask;

	unsigned short	uwNumOfQuatOri;
	unsigned short	uwNumOfQuatSca;
	unsigned short	uwNumOfScaleValues;
	unsigned short	uwNumOfPosition;

	unsigned short	uwAngQuatOri;
	unsigned short	uwAngQuatSca;
	unsigned short	uwAngObjCentre;
	signed short	swInterpolationParameter;
}	tdstKeyFrame;

typedef struct	tdstFileA3dAnimationGENERAL_ {
	unsigned short	uwAnimationSpeed;

	unsigned short	uwNumberOfVectors;
	unsigned short	uwNumberOfQuaternions;
	unsigned short	uwNumberOfHierarchies;
	unsigned short	uwNumberOfSavedNTTO;
	unsigned short	uwNumberOfSavedFrames;

	unsigned short	uwNumberOfChannels;
	unsigned short	uwNumberOfFrames;
	unsigned short	uwNumberOfKeyFrames;
	unsigned short	uwNumberOfEvents;
	unsigned short	uwNumOfFirstPosition;

	unsigned short	uwStartFrame;
	unsigned short	uwEndFrame;
	unsigned short	uwFakeAnimSpeed;
	unsigned short	uwFlags;

	unsigned short	uwNumOfAnimationTranslationOffset;
	unsigned short	uwNumOfAnimationRotationOffset;

	unsigned short	uwNumberOfMorphData;
}	tdstFileA3dAnimationGENERAL;

typedef struct	tdstShortA3dGENERAL_
{
	unsigned short		uwNumberOfFrames;
	unsigned short		uwFrameRate;
	unsigned short		uwMaxNumberOfElements;
	unsigned short		uwNumberOfEvents;
	unsigned short		uwNumberOfMorphData;
	unsigned short		uwAlign;

	tdxVector3			a3_xAnimationTranslationOffset;
	tdxSShortQuater4	a4_uwAnimationRotationOffset;
}	tdstShortA3dGENERAL;

typedef struct	tdstBinA3dAnimationGENERAL_ {
	unsigned short	uwAnimationSpeed;

	unsigned short	uwNumberOfSavedVectors;
	unsigned short	uwNumberOfSavedQuaternions;
	unsigned short	uwNumberOfHierarchies;
	unsigned short	uwNumberOfSavedNTTO;
	unsigned short	uwNumberOfSavedFrames;

	unsigned short	uwNumberOfChannels;
	unsigned short	uwNumberOfFrames;
	unsigned short	uwNumberOfKeyFrames;
	unsigned short	uwNumberOfEvents;
	unsigned short	uwNumberOfMorphData;
	unsigned short	uwAlign;

	unsigned short	uwStartFrame;
	unsigned short	uwEndFrame;
	unsigned short	uwFlags;
	unsigned short	uwFakeAnimSpeed;

	signed int		slNumOfAnimationTranslationOffset;
	signed int		slNumOfAnimationRotationOffset;
	signed int		slNumOfPositions;

	signed int		slNumOfSavedVectors;
	signed int		slNumOfSavedQuaternions;
	signed int		slNumOfHierarchies;
	signed int		slNumOfSavedNTTO;
	signed int		slNumOfOnlyFrames;
	signed int		slNumOfChannels;
	signed int		slNumOfEvents;
	signed int		slNumOfMorphData;

	signed int		slNumOfFramesNTTO;

	unsigned short	uwNumberOfVectors;
	unsigned short	uwNumberOfQuaternions;
	signed int		slNumOfVectors;
	signed int		slNumOfQuaternions;

	tdxVector3		uwAnimationTranslationOffset;
	tdxQuater4		uwAnimationRotationOffset;
}	tdstBinA3dAnimationGENERAL;

typedef struct	tdstA3dGENERAL_ {
	unsigned short	uwAnimationSpeed;

	unsigned short	uwNumberOfVectors;
	unsigned short	uwNumberOfQuaternions;
	unsigned short	uwNumberOfHierarchies;
	unsigned short	uwNumberOfNTTO;
	unsigned short	uwNumberOfSavedFrames;
	unsigned short	uwNumberOfDeformations;

	unsigned short	uwNumberOfChannels;
	unsigned short	uwNumberOfFrames;
	unsigned int	ulNumberOfKeyFrames;
	unsigned short	uwNumberOfEvents;
	unsigned short	uwNumOfFirstPosition;

	unsigned short	uwStartFrame;
	unsigned short	uwEndFrame;
	unsigned short	uwFakeAnimSpeed;
	unsigned short	uwFlags;

	unsigned short	uwNumOfAnimationTranslationOffset;
	unsigned short	uwNumOfAnimationRotationOffset;

	unsigned short	uwNumberOfMorphData;

	unsigned short	uwNumOfFirstVector;
	unsigned short	uwNumOfFirstQuaternion;
	unsigned short	uwNumOfFirstHierarchy;
	unsigned short	uwNumOfFirstNTTO;
	unsigned short	uwNumOfFirstDeformation;

	unsigned short	uwNumOfFirstOnlyFrame;
	unsigned short	uwNumOfFirstChannel;
	unsigned short	uwNumOfFirstEvent;
	unsigned short	uwNumOfFirstMorphData;
}	tdstA3dGENERAL;

typedef struct tdstFileMorphData_ {
	unsigned char	ucTarget;
	unsigned char	ucMorphingAmount;
	unsigned short	uwChannelNumber;
	unsigned short	uwFrameNumber;
	unsigned short	uwAlign;
}	tdstFileMorphData;

typedef struct tdstBinMorphData_ {
	unsigned char	ucTarget;
	unsigned char	ucMorphingAmount;
	unsigned short	uwChannelNumber;
	unsigned short	uwFrameNumber;
	unsigned short	uwAlign;
}	tdstBinMorphData;

#define A3i_Version		0x1110

typedef struct tdstFileEvent_ {
	unsigned short		usEventNumberInTBL;
	unsigned short		uwFrameNumber;
	unsigned short      uwChannelNumber;
	unsigned short		uwAlign;
} tdstFileEvent;

typedef struct tdstBinEvent_ {
	unsigned short		usEventNumberInTBL;
	unsigned short		uwFrameNumber;
	unsigned short      uwChannelNumber;
} tdstBinEvent;

#endif
