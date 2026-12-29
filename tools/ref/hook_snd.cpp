/* Test only: where the sound library draws its random numbers (tools/ref/hook.c, fn_rand). */
#include "SND/sndproginstrs.hpp"

extern "C" void *g_pfnSoundRandom;
void *g_pfnSoundRandom = (void *)usnd::CProgExecLib::fs_vfRandom;
