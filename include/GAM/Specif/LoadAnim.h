/* GAM/Specif/LoadAnim.h -- storage banks of the animations from the image of an area */
#ifndef GAM_SPECIF_LOADANIM_H
#define GAM_SPECIF_LOADANIM_H

#include "MNC/load/loadobj.h"

/* the table of the banks lies at _xAddress */
void GAM_fn_vLoadAnimationsBanks(MNC_tdxAddress _xAddress, int _iStartBank, int _iNumberOfBanks);

#endif
