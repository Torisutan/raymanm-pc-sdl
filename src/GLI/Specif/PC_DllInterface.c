#include "GLI/Specif/PC_Globals.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/GLI_BigGlobals.h"

/* 0x0040DCA0 */
void GLI_fn_vDrawMirror(int bDetected)
{
    GLI_BIG_GLOBALS->lAMirrorIsDetected = (bDetected != 0) ? 3 : 0;
}

