#if !defined(__GamOpt_h__)
#define __GamOpt_h__

#include <stdlib.h>

#if defined(__cplusplus)
extern "C"
{
#endif

#define C_ucNbSaveGameSlots 3
#define C_ucSaveGameSlotNameLength 8

#if defined(WIN32)
#define CPA_MAX_PATH _MAX_PATH
#endif

typedef struct tdstGameOptions_
{
 unsigned long ulDetails;
 unsigned long ulScreenSize;
 unsigned long ulPal60;
 unsigned long ulScreenSizeLoad;
 long s32VolumeSound;
 long s32VolumeVoice;
 long s32VolumeMusic;
 long s32VolumeAmbiance;
 long s32VolumeMenu;
} tdstGameOptions;

extern tdstGameOptions g_stGameOptions;

extern void fn_vValidateAllOption(void);
extern void fn_vChangeDetailsValue(unsigned long _ulValue);

void GAM_fn_vSetVolumeMusic(long s32_Value);
void GAM_fn_vSetVolumeSound(long s32_Value);
void GAM_fn_vSetVolumeVoice(long s32_Value);
void GAM_fn_vSetVolumeAmbiance(long s32_Value);
void GAM_fn_vSetVolumeMenu(long s32_Value);
void fn_vInitDefaultValuesForSoundVolumes(void);

#if defined(__cplusplus)
}
#endif

#endif
