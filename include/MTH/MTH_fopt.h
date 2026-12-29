#ifndef MTH_FOPT_H
#define MTH_FOPT_H

#include "acp_base.h"

#if defined(__cplusplus)
    extern "C"
    {
#endif

#include "cpa_expt.h"

extern CPA_EXPORT unsigned long MTH_g_a2048_fSquareRootTable[1024*2];
extern CPA_EXPORT unsigned long MTH_g_a1024_fInverse[1024];
extern CPA_EXPORT unsigned long MTH_g_a2048_fInvSquareRootTable[1024*2];

INLINE float MTH_fn_fSquareRootOpt(float f)
{
  unsigned int ulBits = *(unsigned int *)&f;

  ulBits = ((((ulBits & 0x7F800000) + 0x3F800000) >> 1) & 0x7F800000) + MTH_g_a2048_fSquareRootTable[(ulBits & 0x00FFE000) >> 13];
  return *(float *)&ulBits;
}

INLINE float MTH_fn_fInverseOpt(float f)
{
  unsigned int ulBits = *(unsigned int *)&f;

  ulBits = 0x7E800000 - (ulBits & 0xFF800000) + MTH_g_a1024_fInverse[(ulBits & 0x007FE000) >> 13];
  return *(float *)&ulBits;
}

INLINE float MTH_fn_fInvSquareRootOpt(float f)
{
  unsigned int ulBits = *(unsigned int *)&f;

  ulBits = (((0xBD800000 - (ulBits & 0x7F800000)) >> 1) & 0x7F800000) + MTH_g_a2048_fInvSquareRootTable[(ulBits & 0x00FFE000) >> 13];
  return *(float *)&ulBits;
}

#define MTH_M_xQuickSqrt MTH_fn_fSquareRootOpt
#define MTH_M_xQuickInvSqrt MTH_fn_fInvSquareRootOpt

extern CPA_EXPORT void MTH_fn_vInit( void );

#if defined(__cplusplus)
    }
#endif

#endif
