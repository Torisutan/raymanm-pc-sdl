#if !defined(__PROCEDUR_H__)
#define __PROCEDUR_H__
#include "AI/Specif/AIOption.h"
#include "POS/PosPubSt.h"
#include "acp_base.h"

#if !defined(OPTIMIZED_COMMAND)
void fn_vInitProcedureEntries(void);
#endif

extern signed char g_cJoystickXcenter;
extern signed char g_cJoystickYcenter;

struct stPadOutput_
{
	MTH3D_tdstVector stPadVector;
	short wAxisValueX;
	short wAxisValueY;
	MTH_tdxReal xAnalogForce;
	MTH_tdxReal xTrueAnalogForce;
	MTH_tdxReal xRotationAngle;
	long lDirectionSector;
};
extern struct stPadOutput_ g_stPadOutput;

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
void __cdecl fn_vUpdateSuperObjectAfter3DChanges(struct HIE_tdstSuperObject_ *_p_SuperObj, POS_tdstCompletePosition *_hGLobalMovedMatrix, struct MTH3D_tdstVector_ *_p_stNewPosition, ACP_tdxBool _bIsAnActor);
void AI_vBatchProccessOrder(void);

#endif
