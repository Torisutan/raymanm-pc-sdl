#include "cpa_std.h"
#include "GLI/Cache.h"
#include "TEX.H"

extern int gs_lNumberOfTextureToCreate;

/* 0x0040EAE0 */
void GLI_vIniTextRead(void)
{
    GLI_fn_vUnallocAllTextures();
    gs_lNumberOfTextureToCreate = 0;
}
