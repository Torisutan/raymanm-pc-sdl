/* nodraw.c -- for test runs on Linux without a graphics card: a Vulkan driver that draws with the processor would need all of the
 * time for it. Loaded in front of SDL (LD_PRELOAD), it lets draw calls through only in the frames that become pictures (regress.py
 * --shots); the game is the same. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <SDL3/SDL_gpu.h>

int REGRESS_fn_bShot(unsigned int ulPicture); /* of the game */
unsigned int REGRESS_fn_ulFrame(void);

void SDL_DrawGPUIndexedPrimitives(SDL_GPURenderPass *p_stPass, Uint32 ulNbIndices, Uint32 ulNbInstances, Uint32 ulIndex, Sint32 lVertex,
                                  Uint32 ulInstance)
{
    static void (*s_pfn)(SDL_GPURenderPass *, Uint32, Uint32, Uint32, Sint32, Uint32);

    if (!REGRESS_fn_bShot(REGRESS_fn_ulFrame() + 1))
        return;
    if (s_pfn == NULL)
        *(void **)&s_pfn = dlsym(RTLD_NEXT, "SDL_DrawGPUIndexedPrimitives");
    s_pfn(p_stPass, ulNbIndices, ulNbInstances, ulIndex, lVertex, ulInstance);
}
