#ifndef FIL_SPECIF_PC_BYTEORDER_H
#define FIL_SPECIF_PC_BYTEORDER_H
#include <stdio.h>
#include <SDL3/SDL_endian.h>

/* in a union with a 4-byte number: the number's low bytes, where a little-endian machine has them by itself */
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
#define FIL_M_LowPart(xType, xName) struct { unsigned char a_ucHigh_##xName[4 - sizeof(xType)]; xType xName; }
#else
#define FIL_M_LowPart(xType, xName) xType xName
#endif

#if defined(__cplusplus)
extern "C" {
#endif

/* the numbers in the files are little-endian; ulSize is 2 or 4 */
void FIL_fn_vConvertNumbers(void *p_vNumbers, unsigned int ulSize, unsigned int ulCount);
size_t FIL_fn_ulReadNumbers(void *p_vNumbers, unsigned int ulSize, unsigned int ulCount, FILE *p_stFile);
void FIL_fn_vWriteNumbers(const void *p_vNumbers, unsigned int ulSize, unsigned int ulCount, FILE *p_stFile);

#if defined(__cplusplus)
}
#endif

#endif
