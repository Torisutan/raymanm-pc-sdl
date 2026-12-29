#ifndef RAYMAN2_GAM_MS_MICRO_H
#define RAYMAN2_GAM_MS_MICRO_H

struct tdstMicro_
{
   void *hMicroMatrix;
   ACP_tdxBool bIsActive;
};

#include "LST/LstDef2.h"

#undef EXTERN
#undef extern
#if !defined(D_Micro_VariableDefine)
#define EXTERN extern
#else
#define EXTERN
#endif

typedef struct tdstIndexMicros_ * MIC_tdxHandleToMicro;

#if defined(D_Micro_StructureDefine)

LST2_M_DynamicUseListOf(MIC_tdxHandleToMicro);

typedef struct tdstIndexMicrosList_
{
 LST2_M_DynamicAnchorDeclaration(MIC_tdxHandleToMicro) hMicrosList;
} tdstIndexMicrosList;

typedef struct tdstIndexMicros_
{
 LST2_M_DynamicElementDeclaration(MIC_tdxHandleToMicro)
 long lIndex;
 struct tdstEngineObject_ * hMicroObj;
} tdstIndexMicros;

#endif

typedef struct tdstMicro_ * MS_tdxHandleToMicro;

#define C_MSMicro_MinVolume   0
#define C_MSMicro_MaxVolume   127

EXTERN struct tdstIndexMicrosList_ g_stIndexMicrosList;

#include "GAM/InitEnum.h"
struct tdstEngineObject_;
extern unsigned long fn_ulMicroSizeOf();
extern void fn_vMicroAlloc(struct tdstEngineObject_ *p_stObject);
extern MS_tdxHandleToMicro fn_h_MicroRealAlloc();
extern void fn_vMicroFree(struct tdstEngineObject_ *p_stObject);
extern void fn_vMicroInit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern void fn_vMicroDesinit(struct tdstEngineObject_ *p_stObject,enum tdeObjectTreeInit_ eObjectInit);
extern void fn_vMicroCopyClone(struct tdstEngineObject_ * _p_stObjectDest,struct tdstEngineObject_ * _p_stObjectSrc);
extern ACP_tdxBool fn_bMicroGetActivationFlag(MS_tdxHandleToMicro);

void                fn_vInitMicrosFunction(void);
extern void fn_vRemoveAllMicros();
extern void GAM_fn_vChangeCharacterForMicro(struct HIE_tdstSuperObject_ *);
extern struct tdstEngineObject_ * fn_p_stGetFirstEngineObjectInMicroList(void);
extern struct tdstEngineObject_ * fn_hReturnHandleMicroFromIndex(long lIndex);

typedef struct _stVector
{
	float f32x;
	float f32y;
	float f32z;
} _stVector;

struct tdstEngineObject_;
struct tdstMicro_;
void fn_vMicroSetActivationFlag(struct tdstEngineObject_* hEngObj, struct tdstMicro_* h_MS_Micro, unsigned char _bActive);

#endif
