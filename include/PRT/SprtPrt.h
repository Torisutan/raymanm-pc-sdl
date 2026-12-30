#ifndef D_THROW_PRT

#ifndef PRT_SPRTPRT_H
#define PRT_SPRTPRT_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef PRT_GLOBALS
 #define PRT_EXTERN extern
#else
 #define PRT_EXTERN
#endif

#include "PRT/PrtSyst.h"
#include "PRT/PrtSrc.h"
#include "PRT/PrtEnv.h"
#include "HDL/GmtHandl.h"
#include "MTH/MTH2D.h"

#define D_MSPrtSrc_StructureDefine
#include "GAM/Actions/MSPrtSrc.h"

typedef struct PRT_tdstSpriteParticle_
{
	MTH_tdxReal			xDeathDate;
	MTH_tdxReal			xChangeSpriteDate;
	char				cNextSpriteIndex;
	MTH2D_tdstVector	stSize;
	char				a2_cRotateSpeed[2];
	unsigned char		a2_ucRotateAngle[2];
} PRT_tdstSpriteParticle;

typedef struct PRT_tdstSpriteData_
{
	ACP_tdxHandleOfSprite	hSprite;
	MTH_tdxReal				xTime;
	char					cProba;
	char					cNextSprite;
} PRT_tdstSpriteData;

typedef struct PRT_tdstSpriteCommonData_
{
	ACP_tdxIndex				xNumberOfSprites;
	PRT_tdstSpriteData			*d_stSpriteData;

	ACP_tdxHandleOfSprite		hSprite;
	GMT_tdxHandleToGameMaterial hMaterial;
}
  PRT_tdstSpriteCommonData;

#ifdef __cplusplus
};
#endif

#endif
#endif
