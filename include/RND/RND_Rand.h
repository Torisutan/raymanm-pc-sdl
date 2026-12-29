/* RND/RND_Rand.h -- the numbers rand() of Microsoft's C library gives, on every system: the game counts on their size */
#ifndef __RND_Rand_H__
#define __RND_Rand_H__

#define RND_C_iMaxRand  0x7FFF

#if defined (__cplusplus)
extern "C"
{
#endif

void RND_fn_vSetRandSeed(unsigned int _uiSeed);
int  RND_fn_iRand(void);

#if defined (__cplusplus)
}
#endif

#endif
