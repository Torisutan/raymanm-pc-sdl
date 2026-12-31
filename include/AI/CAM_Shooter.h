#ifndef __CAM_SHOOTER_H__
#define __CAM_SHOOTER_H__

#include "MTH/MTH3D.h"

typedef struct CAM_Shooter_CV_
{
	float xTheta_Init;
	float xDistMax_Init;
	float xTheta_Init_mario;
	float xDistMax_Init_mario;
	float xTheta_Init_Climb;
	float xDistMax_Init_Climb;
	float xTheta_Init_Swim;
	float xDistMax_Init_Swim;
	float xMouseFactorX;
	float xMouseFactorY;
	struct GLI_tdstMaterial_ * hVMTViewFinder_white;
	struct GLI_tdstMaterial_ * hVMTViewFinder_red;
	MTH3D_tdstVector vViewFinderWhiteIconUV1;
	MTH3D_tdstVector vViewFinderWhiteIconUV2;
	MTH3D_tdstVector vViewFinderRedIconUV1;
	MTH3D_tdstVector vViewFinderRedIconUV2;
	float xAngleRotationCollisionShift[4];
	int iMouseSensitivity;
} CAM_Shooter_CV;

typedef struct CAM_Shooter_
{
	/* variables of the scripts */
	int * aiExternDsgVarInt[5];
	float * axExternDsgVarFloat[5];
	struct HIE_tdstSuperObject_ ** apExternDsgVarPerso[5];
	char * abExternDsgVarBoolean[5];
	MTH3D_tdstVector * avExternDsgVarVector[5];
	struct HIE_tdstSuperObject_ * pCamera;
	struct HIE_tdstSuperObject_ * pTargetActor;
	struct HIE_tdstSuperObject_ * pTargetSkin;
	struct HIE_tdstSuperObject_ * pMultiControl;
	struct HIE_tdstSuperObject_ * apMainActors[4];
	struct HIE_tdstSuperObject_ * apMainActorSkins[4];	/* Rayman Arena: the object of each of them that is hit */
	short iNumberOfMainActors;
	struct GLD_tdstViewportAttributes_ * p_stViewport;
	struct tdstCineinfo_ * hCineInfo;
	struct HIE_tdstSuperObject_ * pLockedActor;
	MTH3D_tdstVector* pTargetActor_position;
	MTH3D_tdstVector* pTargetActor_speed;
	MTH3D_tdstVector vStartProjectilePosition;
	MTH3D_tdstVector vViewFinderPosition;
	MTH3D_tdstVector v2DViewFinderPosition;
	MTH3D_tdstVector vRefAxis;
	MTH3D_tdstVector vDirection;
	MTH3D_tdstVector vNormalCollision;
	MTH3D_tdstVector vCollisionPoint;
	MTH3D_tdstVector vCheckCollisionShift;
	MTH3D_tdstVector vCheckCollisionShift1;
	MTH3D_tdstVector vCollisionPointWall;
	MTH3D_tdstVector vRayCastCeiling;
	MTH3D_tdstVector vNormalCollisionWall;
	MTH3D_tdstVector vTheoreticalPosition;
	MTH3D_tdstVector vOldPosition;
	MTH3D_tdstVector vProposedSpeed;
	MTH3D_tdstVector vActualSpeed;
	MTH3D_tdstVector vCollisionDirectionV;
	MTH3D_tdstVector vCollisionDirectionH;
	MTH3D_tdstVector vRayCastOrigin;
	MTH3D_tdstVector vRayCastDirection;
	MTH3D_tdstVector vCameraSighting;
	MTH3D_tdstVector vOldCameraSighting;	/* Rayman Arena: vCameraSighting of the frame before */
	MTH3D_tdstVector* vCameraPosition;
	int iIndexSector;
	float xTheta_Default;
	float xTheta_Min;
	float xTheta_Max;
	float xTheta_Current;
	float xTheta_User;
	float xDeltaTheta_User;
	float xTheta_Imposed;
	float xAlpha_User;
	float xDistMax_Default;
	float xDistMax;
	float xOldDistMax;
	float xTargetAngle;
	float xShift;
	float xAlphaLock;
	float xThetaLock;
	struct tdstComport_ * pMAComport_Climb;
	struct tdstComport_ * pMAComport_Fall;
	struct tdstComport_ * pMAComport_Reborn;
	struct tdstComport_ * pMAComport_Heli;
	struct tdstComport_ * pMAComport_Hang;
	struct tdstComport_ * pMAComport_Wait;
	struct tdstComport_ * pMAComport_Victory;
	struct tdstComport_ * pMAComport_Run;
	int bWasClimbing;
	int bMouseDriven;
	int bIsDigitalInput;
	int bAlignCamera;
	int bStartAlignCamera;
	int bAutoAlign;
	int bCollision;
	int bCollisionAlign;
	int bSideCollision;
	int bVerticalCollision;
	int bObstacleCollision;
	int bIsJumpFalling;
	int bFastAlign;
	int bLowCeiling;
	int bIsBot;
	int bRaiseCamera;
	int bAutoAim;
	float xFastAlign_StartDistance;
	unsigned int ulDelayTime;
	unsigned int ulAlignDelayTime;
	unsigned int ulZeroPadStartTime;
	unsigned int iTime;
	unsigned int iTimeToRaiseCamera;
	unsigned int iViewFinderIconId;
	int iViewportIndex;
	unsigned char iMode;
	MTH3D_tdstVector vCeilingCollisionPoint;
	int iOldInputAxisZ;
	unsigned int m_ulOldButtons;
	unsigned int m_ulJustPressedButtons;
	struct GMT_tdstGameMaterial_ * hWaterGMT;
	float xViewFinderWidth_2;
	float xViewFinderHeight_2;
} CAM_Shooter;

#endif
