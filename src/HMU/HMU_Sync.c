#include <SDL3/SDL.h>
#include "HMU/HMU_Priv.h"

unsigned char HMU_g_bInitialized = 0;
SDL_Mutex *g_p_stHMU_CS;

/* 0x00403410 */
void HMU_fn_vCreateCriticalSection(void)
{
	g_p_stHMU_CS = SDL_CreateMutex();
}

/* 0x00403420 */
void HMU_fn_vEnterCriticalSection(void)
{
	SDL_LockMutex(g_p_stHMU_CS);
}

/* 0x00403430 */
void HMU_fn_vLeaveCriticalSection(void)
{
	SDL_UnlockMutex(g_p_stHMU_CS);
}

/* 0x00403440 */
unsigned char HMU_fn_bIsInitialized(void)
{
	return HMU_g_bInitialized;
}
