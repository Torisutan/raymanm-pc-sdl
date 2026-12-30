#include "GLI/Object.h"
#include "GLI/GLI_BigGlobals.h"

struct GLI_tdstMaterial_ *gs_hDefaultMaterial;

/* 0x00415980 */
void GLI_vSetGlobalAlpha(float xAlpha)
{
    if (xAlpha > 255.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 1.0f;
    else if (xAlpha < 0.0f)
        GLI_BIG_GLOBALS->xGlobalAlpha = 0.0f;
    else
        GLI_BIG_GLOBALS->xGlobalAlpha = xAlpha * (float)(1.0f / 255.0f);
}

/* 0x00415A40 */
double GLI_vGetGlobalAlpha(void)
{
    return (double)GLI_BIG_GLOBALS->xGlobalAlpha * 255.0f;
}

void GLI_xComputeLightForObject(GEO_tdstGeometricObject *p_stObj, GEO_tdstColor *Tab_stColor, long bShadows)
{
}
