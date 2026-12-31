#include "SND/sndvalue.hpp"

#if UINTPTR_MAX > 0xFFFFFFFF
#include "SND/sndthread.hpp"
#include <stdlib.h>

/* The addresses the programs hold, each once: its number is its place + 1, 0 is NULL. An address keeps its number for ever, for nobody
 * says when a program has forgotten it; memory that is freed and allocated again brings the same addresses */
#define SND_C_uiProgPointerLists 4096

struct tdstProgPointer
{
    const void  *p_vPointer;
    unsigned int uiNext;
};

static tdstProgPointer *gs_d_stPointers = NULL;
static unsigned int gs_uiNbPointers = 0;
static unsigned int gs_uiMaxPointers = 0;
static unsigned int gs_a_uiFirst[SND_C_uiProgPointerLists];
static usnd::CCritSect gs_oPointerCritSect;

usnd::tdxProgPointer usnd::fn_xGetProgPointer(const void *p_vPointer)
{
    unsigned int uiList = (unsigned int)(((uintptr_t)p_vPointer >> 3) % SND_C_uiProgPointerLists);
    unsigned int uiPointer;

    if (!p_vPointer)
        return 0;
    gs_oPointerCritSect.f_vEnter();
    for (uiPointer = gs_a_uiFirst[uiList]; uiPointer; uiPointer = gs_d_stPointers[uiPointer - 1].uiNext)
        if (gs_d_stPointers[uiPointer - 1].p_vPointer == p_vPointer)
            break;
    if (!uiPointer)
    {
        if (gs_uiNbPointers == gs_uiMaxPointers)
        {
            unsigned int uiMax = gs_uiMaxPointers ? gs_uiMaxPointers * 2 : 1024;
            tdstProgPointer *d_stPointers = (tdstProgPointer *)realloc(gs_d_stPointers, uiMax * sizeof(tdstProgPointer));

            if (!d_stPointers)
            {
                gs_oPointerCritSect.f_vLeave();
                return 0;
            }
            gs_d_stPointers = d_stPointers;
            gs_uiMaxPointers = uiMax;
        }
        gs_d_stPointers[gs_uiNbPointers].p_vPointer = p_vPointer;
        gs_d_stPointers[gs_uiNbPointers].uiNext = gs_a_uiFirst[uiList];
        uiPointer = ++gs_uiNbPointers;
        gs_a_uiFirst[uiList] = uiPointer;
    }
    gs_oPointerCritSect.f_vLeave();
    return uiPointer;
}

void *usnd::fn_pvGetPointer(tdxProgPointer xPointer)
{
    const void *p_vPointer = NULL;

    gs_oPointerCritSect.f_vEnter();
    if (xPointer && xPointer <= gs_uiNbPointers)
        p_vPointer = gs_d_stPointers[xPointer - 1].p_vPointer;
    gs_oPointerCritSect.f_vLeave();
    return (void *)p_vPointer;
}
#endif
