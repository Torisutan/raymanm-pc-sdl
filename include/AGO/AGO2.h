#ifndef __AGO2_H__
#define __AGO2_H__

#include "MTH/MTH3D.h"

typedef struct AGO_V4D_
{
	float xX;
	float xY;
	float xZ;
	float xW;
} AGO_V4D;

typedef struct AGO2_Part_
{
	unsigned int ulType;
	unsigned int ulBaseID;
	unsigned int Channel;
	struct GLI_tdstMaterial_ * pMaterial1;
	struct GLI_tdstMaterial_ * pMaterial2;
	void (*pDisplayFnct)(struct AGO2_Part_*);
	void (*pProcessFnct)(struct AGO2_Part_*);
	void (*pTransparencyFunction)(struct AGO2_Part_*);
	void (*pSizingFunction)(struct AGO2_Part_*);
	struct HIE_tdstSuperObject_ * pLauchingCharacter;
	unsigned int AnimTime;
	unsigned int InternalHasBeenDisplayed;
	float fAnimTimeScale;
	unsigned int AssociatedViewport;
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	float xTransparency;
	float xTransparencySpeed;
	float xSize[2];
	float xShrinkingSpeed;
	float xLimit;
	unsigned int hGroup;
	unsigned int GroupNumber;
	struct AGO_V4D_ LightColor;
	float xLightNear;
	float xLightFar;
	struct AGO_V4D_ Vector1;
	struct AGO_V4D_ Vector2;
	struct AGO_V4D_ Vector3;
	struct AGO_V4D_ Vector4;
} AGO2_Part;

typedef struct AGO2_Types_
{
	unsigned char (*pCreationFunction)(unsigned int, struct AGO2_Part_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, struct AGO_V4D_*, void*, void*, float, float, float, float, struct HIE_tdstSuperObject_*, unsigned int);
	void (*pStartDisplayFunction)(struct GLD_tdstViewportAttributes_*);
	void (*pDisplayFunction)(struct AGO2_Part_*);
	void (*pEndDisplayFunction)(struct GLD_tdstViewportAttributes_*);
	void (*pProcessFunction)(struct AGO2_Part_*);
	void (*pTransparencyFunction)(struct AGO2_Part_*);
	void (*pSizingFunction)(struct AGO2_Part_*);
} AGO2_Types;

typedef struct AGO2_MEM_FreeZone_
{
	char * pStart;
	char * pEnd;
	unsigned int Size;
} AGO2_MEM_FreeZone;

typedef struct AGO2_RainParticle_
{
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	float xTransparency;
	unsigned int Flags;
	unsigned int Pads[2];
} AGO2_RainParticle;

typedef struct AGO2_BalloonPart_
{
	MTH3D_tdstVector CenterPosition;
	MTH3D_tdstVector Points[4];
	MTH3D_tdstVector RotationAngles;
	MTH3D_tdstVector Direction;
	float VertexUVs[2][2];
	float fTransparency;
	float fTransparencySpeed;
	unsigned int HasBeenDisplayed;
	float f_GSpeed;
} AGO2_BalloonPart;

typedef struct AGO2_FlowParticle_
{
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	float xTransparency;
	unsigned int Flags;
	unsigned int Pads[2];
	struct AGO_V4D_ PreviousPosition;
} AGO2_FlowParticle;

typedef struct AGO2_LeavesParticle_
{
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	struct AGO_V4D_ StillPosition;
	struct AGO_V4D_ V1;
	struct AGO_V4D_ V2;
	struct AGO_V4D_ UsedV1;
	struct AGO_V4D_ UsedV2;
	struct AGO_V4D_ Parameters;
	float xTransparency;
	unsigned int Flags;
	float Pads[2];
} AGO2_LeavesParticle;

typedef struct AGO2_BeeParticle_
{
	struct AGO_V4D_ Position;
	struct AGO_V4D_ Direction;
	float xTransparency;
	unsigned int Flags;
	int Pads[2];
	struct AGO_V4D_ PreviousPosition;
	struct AGO_V4D_ Parameters;
} AGO2_BeeParticle;

struct GLD_tdstViewportAttributes_;
struct HIE_tdstSuperObject_;
void AGO2_fn_vInit(void);
void AGO2_vProcessAllParts(void);
void AGO2_vClearParticlesOfThatType(unsigned int PartType);
void AGO2_vClearParticlesOfThatTypeWithChannel(unsigned int PartType, unsigned int Channel);
AGO2_Part *AGO2_vCreatePart(unsigned int ulParticleType, AGO_V4D *Position, AGO_V4D *Direction, AGO_V4D *Vector1, AGO_V4D *Vector2, AGO_V4D *Vector3, AGO_V4D *Vector4, void *pMaterial1, void *pMaterial2, float xParam1, float xParam2, float xParam3, float xParam4, struct HIE_tdstSuperObject_ *pLaunchingCharacter, unsigned int ParticleNumber);
void AGO2_vFirstInitAndRegisterAGO2Types(void);
void AGO2_vDisplayAllParts(struct GLD_tdstViewportAttributes_ *_p_stViewport);
AGO2_Part*AGO2_bIsTypeAlreadyExists(unsigned int PartType);

#endif
