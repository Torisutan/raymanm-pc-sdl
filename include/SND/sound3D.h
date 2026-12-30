#ifndef SND_SOUND3D_H
#define SND_SOUND3D_H

#include "SND/sndtype.h"
#include "SND/snddef.h"
#include "SND/sndreal.h"
#include "SND/sndactor.h"

#define SND_fn_lAddObjectTypeSound(ptrfn) SND_fn_lAddObjectTypeSound2(ptrfn,SND_C_LINE_FANTOME)

#define EVT_FANTOME_PTR NULL
#define SND_C_OBJET_FANTOME -1

#define SND_C_LINE_FANTOME ((long)NULL)

#define SND_C_POS_UNKNOWN -1
#define SND_C_POS_ENDED -2

#define SND_C_EVT_CALLBACK_FAILED -1
#define SND_C_EVT_FAILED -2

#define SND_C_NO_DOPPLER (M_IntToRealSnd(0))

#endif
