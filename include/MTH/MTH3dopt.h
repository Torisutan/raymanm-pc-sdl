#if !defined(MTH_ASM_H)
#define MTH_ASM_H
#include "acp_base.h"

/* VectDest = VectA + VectB */
INLINE void MTH3D_M_vAddVector(MTH3D_tdstVector *VectDest, MTH3D_tdstVector *VectA, MTH3D_tdstVector *VectB)
{
	VectDest->xX = (float)(VectA->xX + VectB->xX);
	VectDest->xY = (float)(VectA->xY + VectB->xY);
	VectDest->xZ = (float)(VectA->xZ + VectB->xZ);
}

/* VectDest = VectA - VectB */
INLINE void MTH3D_M_vSubVector(MTH3D_tdstVector *VectDest, MTH3D_tdstVector *VectA, MTH3D_tdstVector *VectB)
{
	VectDest->xX = (float)(VectA->xX - VectB->xX);
	VectDest->xY = (float)(VectA->xY - VectB->xY);
	VectDest->xZ = (float)(VectA->xZ - VectB->xZ);
}

/* VectDest = - VectA, by the sign bits */
#define MTH3D_M_vNegVector( VectDest, VectA) \
		{		long register NegMask=0x80000000; \
				*((long*) &((VectDest)->xX)) = *((long*) &((VectA)->xX )) ^ NegMask; \
				*((long*) &((VectDest)->xY)) = *((long*) &((VectA)->xY )) ^ NegMask; \
				*((long*) &((VectDest)->xZ)) = *((long*) &((VectA)->xZ )) ^ NegMask; \
		}

/* VectDest = a * VectA */
#define MTH3D_M_vMulScalarVector( VectDest, a, VectA) \
				{ double xTempMTH3D_M_vMulScalarVectorC=(a); \
		        (VectDest)->xX = MTH_M_xMul(xTempMTH3D_M_vMulScalarVectorC, (VectA)->xX); \
                (VectDest)->xY = MTH_M_xMul(xTempMTH3D_M_vMulScalarVectorC, (VectA)->xY); \
                (VectDest)->xZ = MTH_M_xMul(xTempMTH3D_M_vMulScalarVectorC, (VectA)->xZ); }

/* the same without the temporary: a keeps its precision */
#define MTH3D_M_vMulScalarVectorORG( VectDest, a, VectA) \
        {       (VectDest)->xX = MTH_M_xMul((a), (VectA)->xX); \
                (VectDest)->xY = MTH_M_xMul((a), (VectA)->xY); \
                (VectDest)->xZ = MTH_M_xMul((a), (VectA)->xZ); }

/* VectDest = VectA / a */
#define MTH3D_M_vDivScalarVector( VectDest, VectA, a) \
        {  double xTempMTH3D_M_vDivScalarVector=MTH_M_xDiv(MTH_C_ONE, (a)); \
		   MTH3D_M_vMulScalarVector( VectDest ,xTempMTH3D_M_vDivScalarVector, VectA);	}

/* VectDest = VectA * VectB, component by component */
INLINE void MTH3D_M_vScaleVector(MTH3D_tdstVector *VectDest, MTH3D_tdstVector *VectA, MTH3D_tdstVector *VectB)
{
	VectDest->xX = (float)(VectA->xX * VectB->xX);
	VectDest->xY = (float)(VectA->xY * VectB->xY);
	VectDest->xZ = (float)(VectA->xZ * VectB->xZ);
}

/* VectDest = x*VectA + VectB */
INLINE void MTH3D_M_vMulAddVector(MTH3D_tdstVector *VectDest, MTH_tdxReal x, MTH3D_tdstVector *VectA, MTH3D_tdstVector *VectB)
{
	VectDest->xX = (float)((double)VectA->xX * x + VectB->xX);
	VectDest->xY = (float)((double)VectA->xY * x + VectB->xY);
	VectDest->xZ = (float)((double)VectA->xZ * x + VectB->xZ);
}

/* VectDest = x*VectA + y*VectB */
INLINE void MTH3D_M_vMul2AddVector(MTH3D_tdstVector *VectDest, MTH_tdxReal x, MTH3D_tdstVector *VectA, MTH_tdxReal y, MTH3D_tdstVector *VectB)
{
	VectDest->xX = (float)((double)VectA->xX * x + (double)VectB->xX * y);
	VectDest->xY = (float)((double)VectA->xY * x + (double)VectB->xY * y);
	VectDest->xZ = (float)((double)VectA->xZ * x + (double)VectB->xZ * y);
}

/* VectDest = VectA + t*(VectB - VectA) */
INLINE void MTH3D_M_vLinearInterpolVector(MTH3D_tdstVector *VectDest, MTH3D_tdstVector *VectA, MTH3D_tdstVector *VectB, MTH_tdxReal t)
{
	VectDest->xX = (float)(((double)VectB->xX - VectA->xX) * t + VectA->xX);
	VectDest->xY = (float)(((double)VectB->xY - VectA->xY) * t + VectA->xY);
	VectDest->xZ = (float)(((double)VectB->xZ - VectA->xZ) * t + VectA->xZ);
}

/* VectDest += t*(VectB - VectA) */
INLINE void MTH3D_M_vInterpolAddVector(MTH3D_tdstVector *VectDest, MTH_tdxReal t, MTH3D_tdstVector *VectA, MTH3D_tdstVector *VectB)
{
	VectDest->xX = (float)(((double)VectB->xX - VectA->xX) * t + VectDest->xX);
	VectDest->xY = (float)(((double)VectB->xY - VectA->xY) * t + VectDest->xY);
	VectDest->xZ = (float)(((double)VectB->xZ - VectA->xZ) * t + VectDest->xZ);
}

/* VectA . VectB */
#define MTH3D_M_xDotProductVector( VectA, VectB) \
	      MTH_M_xAdd( \
                 MTH_M_xAdd( \
                MTH_M_xMul((VectA)->xX, (VectB)->xX), \
            MTH_M_xMul((VectA)->xY, (VectB)->xY) \
                           ), \
			MTH_M_xMul((VectA)->xZ, (VectB)->xZ) )

/* VectDest = VectA ^ VectB (VectDest may be one of them) */
INLINE void MTH3D_M_vCrossProductVector(MTH3D_tdstVector *VectDest, MTH3D_tdstVector *VectA, MTH3D_tdstVector *VectB)
{
	double xX = (double)VectA->xY * VectB->xZ - (double)VectA->xZ * VectB->xY;
	double xY = (double)VectA->xZ * VectB->xX - (double)VectA->xX * VectB->xZ;
	double xZ = (double)VectA->xX * VectB->xY - (double)VectA->xY * VectB->xX;

	VectDest->xX = (float)xX;
	VectDest->xY = (float)xY;
	VectDest->xZ = (float)xZ;
}

/* VectDest = MatA * VectA (VectDest may be VectA) */
INLINE void MTH3D_M_vMulMatrixVector(MTH3D_tdstVector *VectDest, MTH3D_tdstMatrix *MatA, MTH3D_tdstVector *VectA)
{
	double xX = (double)VectA->xX * MatA->stCol_0.xX + (double)VectA->xY * MatA->stCol_1.xX + (double)VectA->xZ * MatA->stCol_2.xX;
	double xY = (double)VectA->xX * MatA->stCol_0.xY + (double)VectA->xY * MatA->stCol_1.xY + (double)VectA->xZ * MatA->stCol_2.xY;
	double xZ = (double)VectA->xX * MatA->stCol_0.xZ + (double)VectA->xY * MatA->stCol_1.xZ + (double)VectA->xZ * MatA->stCol_2.xZ;

	VectDest->xX = (float)xX;
	VectDest->xY = (float)xY;
	VectDest->xZ = (float)xZ;
}

/* VectDest = VectB + MatA * VectA */
INLINE void MTH3D_M_vTransformVectorWithoutBuffer(MTH3D_tdstVector *VectDest, MTH3D_tdstMatrix *MatA, MTH3D_tdstVector *VectA, MTH3D_tdstVector *VectB)
{
	double xX = VectB->xX + (double)VectA->xX * MatA->stCol_0.xX + (double)VectA->xY * MatA->stCol_1.xX + (double)VectA->xZ * MatA->stCol_2.xX;
	double xY = VectB->xY + (double)VectA->xX * MatA->stCol_0.xY + (double)VectA->xY * MatA->stCol_1.xY + (double)VectA->xZ * MatA->stCol_2.xY;
	double xZ = VectB->xZ + (double)VectA->xX * MatA->stCol_0.xZ + (double)VectA->xY * MatA->stCol_1.xZ + (double)VectA->xZ * MatA->stCol_2.xZ;

	VectDest->xX = (float)xX;
	VectDest->xY = (float)xY;
	VectDest->xZ = (float)xZ;
}

/* MatDest = MatA * MatB (MatDest may be one of them) */
INLINE void MTH3D_M_vMulMatrixMatrix(MTH3D_tdstMatrix *MatDest, MTH3D_tdstMatrix *MatA, MTH3D_tdstMatrix *MatB)
{
	MTH3D_tdstMatrix stA = *MatA;

	MTH3D_M_vMulMatrixVector(&MatDest->stCol_0, &stA, &MatB->stCol_0);
	MTH3D_M_vMulMatrixVector(&MatDest->stCol_1, &stA, &MatB->stCol_1);
	MTH3D_M_vMulMatrixVector(&MatDest->stCol_2, &stA, &MatB->stCol_2);
}

#endif /* MTH_ASM_H */
