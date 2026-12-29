/* nodraw.c -- for runs on Linux that compare the game's state, not its pictures: draw calls end here, before a Vulkan driver without
 * a graphics card spends all of the time on them. Loaded in front of SDL (LD_PRELOAD); the game is the same. */
#include <SDL3/SDL_gpu.h>

void SDL_DrawGPUPrimitives(SDL_GPURenderPass *p_stPass, Uint32 ulNbVertices, Uint32 ulNbInstances, Uint32 ulVertex, Uint32 ulInstance)
{
}

void SDL_DrawGPUIndexedPrimitives(SDL_GPURenderPass *p_stPass, Uint32 ulNbIndices, Uint32 ulNbInstances, Uint32 ulIndex, Sint32 lVertex,
                                  Uint32 ulInstance)
{
}
