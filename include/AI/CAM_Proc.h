#ifndef AI_CAM_PROC_H
#define AI_CAM_PROC_H

struct MTH3D_tdstVector_;
struct tdstCineinfo_;
void CAM_fn_vChangeAVectorParameter (struct tdstCineinfo_ *_hCineInfo, struct MTH3D_tdstVector_ *_p_stInitialValue, struct MTH3D_tdstVector_ *_p_stCurrentValue, struct MTH3D_tdstVector_ *_p_stVisibilityValue, struct MTH3D_tdstVector_ *_p_stWorkValue, long _lTypeOfChange, long _lChangingMode, struct MTH3D_tdstVector_ *_p_stValue);

#endif
