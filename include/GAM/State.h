/* GAM/State.h -- functions of GAM/State.c for other files. */
#ifndef GAM_STATE_H
#define GAM_STATE_H

struct tdstState_;
unsigned long fn_ulStateSizeOf(void);
void fn_vSetRepeatAnimationInState(struct tdstState_* h_State, unsigned char ucRepeatAnimation);
void fn_vSetSpeedInState(struct tdstState_* h_State, signed char scSpeedAnim);

#endif
