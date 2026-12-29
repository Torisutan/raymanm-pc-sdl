#ifndef __PROCEDU1_H__
#define __PROCEDU1_H__
#include "MTH/MTH3D.h"

typedef union AI_tduBatchOrderData_
{
	struct
	{
		struct HIE_tdstSuperObject_ *hRefPerso;
		unsigned char ucRefChannel;
	} stPerso;
	struct
	{
		float xX;
		float xY;
		float xZ;
		float xW;
		float xV;
		float xU;
	} stOrientation;
} AI_tduBatchOrderData;

typedef struct AI_tdstBatchOrder_
{
	struct HIE_tdstSuperObject_ *hPersoToMove;
	AI_tduBatchOrderData u;
	unsigned short uwChannel;
	unsigned char ucChannel;
	unsigned char ucPadding;
	unsigned char ucBatchOrderType;
} AI_tdstBatchOrder;

struct MAT_tdstTransformation_;
void AI_vComputeNewRotationMatrix(struct MAT_tdstTransformation_* hMatrix, MTH3D_tdstVector stImposedAxis, MTH3D_tdstVector stProposedAxis, unsigned short uwMode);

#endif
